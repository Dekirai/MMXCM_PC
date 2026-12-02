// Frame interpolation (frame_interpolation): in-between pictures for displays faster than the game's
// 59.94 frames a second. The game computes and draws each frame once; while the option is on, the GX
// layer keeps a record of the frame (every draw with its GX state and assembled vertices, every EFB
// copy) and draws it again for the pictures shown between two game frames, with the matrices of the
// draws it finds in both frames blended (and the vertices of meshes skinned on the CPU and of 2D
// pictures that slide). The game, its display copy and screenshots never see any of this: a replay
// starts from a saved EFB, makes its EFB copies into textures of its own, ends in its own display copy
// and gives every piece of state back.
//
// A model of the 3D view (positions from arrays) is found again by its identity: the draw command
// that made it (exec_cmd: the command's function and the game memory its parameter block points to,
// such as the object's matrix, and the how-many-th command of that kind it is), its kind and size,
// the model data it reads its texture coordinates from, and the how-many-th draw of that signature in
// its command. Every other draw (2D, and 3D the CPU builds: particles, billboards, trails) is found by
// its look and its place: the same kind and size, textures and texture coordinates (a glyph, an
// image of an atlas, an animation step), nearest to where it was and clearly nearer than any other
// draw of that look; 2D of one draw command that moved together (a panel with its text) also where
// the command's common motion puts it. (The parameter blocks of these commands point to work areas
// the game fills anew each frame, so their identity moves to another draw when one more is drawn
// before them.) A draw found in both frames whose matrix did not jump gets the blend; any other draw
// of a perspective 3D view (newly made particles, objects that just appeared) gets the camera's blend
// only; everything else (2D that jumps, draws of another kind or size) is drawn as the last frame drew
// it. A camera cut, a movie frame, a frame of another scene or too many vertices make the whole
// picture the last frame's display copy.
//
// The matching of a frame with the one before (match) runs on a thread of its own: the display copy
// hands it over and goes on (the rest of the display copy, VIWaitForRetrace's alarms and sound), and
// whatever reads or records frames next waits for it (match_join; as a rule host_frame, which asks
// whether the frame can be blended). It is CPU work on the two frames' records and match()'s own
// buffers only, done with the main thread's floating-point control words, so its result is the
// same as on the main thread; a job the thread has not started yet when it is needed is done by the
// main thread itself (a busy PC).
#include "platform/gx/gx_internal.h"
#include "platform/gx/gx_present.h"

#include "common/log.h"
#include "platform/perf.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <limits>
#include <unordered_map>
#include <vector>

namespace gxi {
bool g_interpRecord = false;
bool g_interpReplay = false;
}  // namespace gxi

using namespace gxi;

namespace {

enum : u8 { kOpDraw = 0, kOpCopy = 1 };
// Op::flags
enum : u8 {
    kPersp = 1,         // perspective projection
    kFullView = 2,      // the full 640x448 viewport
    kIndexed = 4,       // positions from an array (a mesh; skinned meshes are skinned into one each frame)
    kInCommand = 8,     // made by a draw command (exec_cmd)
    kBlendVerts = 16,   // match(): the vertex positions are blended as well
    kLoose = 32,        // found again by its look and place (2D, 3D the CPU builds), not by its identity
    kMesh = kPersp | kFullView | kIndexed,  // a model of the 3D view
};

// A frame holds at most this many vertices (124 bytes each, about 31 MB); a larger one is not
// interpolated.
constexpr size_t kMaxVertices = 250000;
// 2D draws: vertex positions are blended while no vertex moved further than this (EFB pixels).
constexpr f32 kMax2dMove = 32.0f;
// A cut the camera test missed: the models on the screen moved by more than this in one frame (half
// of them; screen widths of 2), or grew or shrank by more than this factor.
constexpr f32 kCutScreenMove = 1.0f;  // (the field camera turning fast moves them by up to 0.5)
constexpr f32 kCutScale = 1.5f;
// ... counting the models whose centre is on the screen (normalised device coordinates within this)
// in both frames: one beside the camera (a wall of a corridor) moves far off the screen with a small
// turn.
constexpr f32 kOnScreen = 1.2f;
// ... or the camera moved further than kCutCameraMove units (turned by more than kCutCameraTurn
// degrees) and kCutSpeedUp times as far as in the frame before.
constexpr f32 kCutCameraMove = 300.0f;
constexpr f32 kCutCameraTurn = 10.0f;
constexpr f32 kCutSpeedUp = 6.0f;
// Draws found by their look and place: places closer than kSamePlace are the same (a draw drawn
// twice); the nearest draw of the look in the frame before is taken while it is nearer than
// kNearer times the next nearest place, both ways; a look drawn more than kMaxLookGroup times in a
// frame (rain) is not looked for; steps of 2D that agree within kSameStep EFB pixels are the same
// (find_by_neighbours).
constexpr f32 kSamePlace = 0.5f;
constexpr f32 kNearer = 0.5f;
constexpr size_t kMaxLookGroup = 128;
constexpr f32 kSameStep = 1.0f;
constexpr f32 kFar = std::numeric_limits<f32>::max();

struct Op {
    u8 type = kOpDraw;
    u8 flags = 0;
    int primitive = 0;
    int count = 0;
    int hint = 0;    // gx_ws_hint at the draw
    u32 state = 0;   // Frame::states
    u32 first = 0;   // Frame::verts
    u64 key = 0;     // identity of the draw across frames (not kLoose)
    u64 group = 0;   // the draw command that made it (draws of one command move together; this frame only)
    u64 look = 0;    // kLoose: its kind, size, textures and texture coordinates (look_of)
    f32 at[3] = {};  // kLoose: its place, the centre of its vertices in view space (2D: EFB pixels)
    s32 match = -1;  // the same draw in the frame before (its Op index), -1: none
    u16 texBlend = 0x3FF;  // match: the texture matrices (bits 0..9) that are blended (tex_blend)
    // its GL vertices in the frame's vertex buffer (gx_internal.h interp_uploaded; glBuf -1: not
    // there, placed: moved by the widescreen placement)
    int glBuf = -1;
    u32 glFirst = 0;
    int glCount = 0;
    bool placed = false;
    bool moved = false;  // found in the frame before, and its matrices or vertices changed
    f32 step = 0.0f;     // 2D: how far it moved since the frame before (move_2d)
    void* dest = nullptr;  // copy
    int clear = 0;
    int prio = -1;  // the priority of the draw command that made it (-1: outside commands; photo mode)
};

// A kLoose draw of a frame by its look (Frame::looks, sorted).
struct LookRef {
    u64 look;
    u32 op;
    bool operator<(const LookRef& o) const { return look != o.look ? look < o.look : op < o.op; }
};

struct Frame {
    std::vector<Op> ops;
    std::vector<State> states;
    std::vector<Vertex> verts;
    std::unordered_map<u64, u32> byKey;
    std::vector<LookRef> looks;
    RenderCounters start;  // gx_render.cpp's counters when the frame began
    f32 view[12] = {};     // the camera (g_view) at the frame's end
    f32 proj[16] = {};     // the projection of the frame's last perspective draw in the full viewport
    bool hasView = false;
    bool hasProj = false;
    bool movie = false;
    bool overflow = false;
    bool complete = false;
    bool cut = false;
    u32 texFrame = 0;
    EfbSnapshot end;  // the EFB after the frame's display copy: the next frame starts from it
    GxInterpStats stats;
};

Frame g_frames[2];
int g_rec = 0;          // the frame being recorded
int g_last = -1;        // the last complete frame (the one before it: g_last ^ 1)
bool g_pending = true;  // the next record starts with the next draw, copy or camera
bool g_newFrame = false;
RenderCounters g_nextStart;
// The identity of the draw command running (exec_cmd), its occurrences in this frame, and the draws
// it made so far by their signature.
u64 g_cmdKey = 0;
int g_cmdPrio = -1;
bool g_inCmd = false;
std::unordered_map<u64, u32> g_cmdSeen;
struct SigCount {
    u64 sig;
    u32 n;
};
std::vector<SigCount> g_sigs;
std::vector<Vertex> g_blended;
bool g_opUploading = false;  // interp_draw added an op whose GL vertices interp_uploaded places

// memcmp(a, b, n) == 0, 64 bytes a step (the compiler's inline memcmp compares 4 bytes a step:
// a frame compares the vertices of every model it found in the frame before).
bool same_bytes(const void* a, const void* b, size_t n) {
    const u8* p = static_cast<const u8*>(a);
    const u8* q = static_cast<const u8*>(b);
    size_t i = 0;
    for (; i + 64 <= n; i += 64) {
        const __m128i d0 = _mm_xor_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(p + i)),
                                         _mm_loadu_si128(reinterpret_cast<const __m128i*>(q + i)));
        const __m128i d1 = _mm_xor_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(p + i + 16)),
                                         _mm_loadu_si128(reinterpret_cast<const __m128i*>(q + i + 16)));
        const __m128i d2 = _mm_xor_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(p + i + 32)),
                                         _mm_loadu_si128(reinterpret_cast<const __m128i*>(q + i + 32)));
        const __m128i d3 = _mm_xor_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(p + i + 48)),
                                         _mm_loadu_si128(reinterpret_cast<const __m128i*>(q + i + 48)));
        const __m128i d = _mm_or_si128(_mm_or_si128(d0, d1), _mm_or_si128(d2, d3));
        if (_mm_movemask_epi8(_mm_cmpeq_epi8(d, _mm_setzero_si128())) != 0xFFFF) return false;
    }
    for (; i + 16 <= n; i += 16) {
        const __m128i d = _mm_xor_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(p + i)),
                                        _mm_loadu_si128(reinterpret_cast<const __m128i*>(q + i)));
        if (_mm_movemask_epi8(_mm_cmpeq_epi8(d, _mm_setzero_si128())) != 0xFFFF) return false;
    }
    return std::memcmp(p + i, q + i, n - i) == 0;
}

// Waits for the matching on its thread (or does it here when the thread has not started it).
void match_join();

u64 mix(u64 h, u64 v) {
    h ^= v + 0x9E3779B97F4A7C15ull + (h << 6) + (h >> 2);
    h *= 0xFF51AFD7ED558CCDull;
    return h ^ (h >> 33);
}

void begin_frame() {
    match_join();
    if (!g_pending) return;
    g_pending = false;
    Frame& f = g_frames[g_rec];
    f.ops.clear();
    f.states.clear();
    f.verts.clear();
    f.byKey.clear();
    f.looks.clear();
    f.hasView = f.hasProj = f.movie = f.overflow = f.complete = f.cut = false;
    f.stats = GxInterpStats{};
    f.start = g_nextStart;
    frame_buffer_begin();
    g_cmdSeen.clear();
    g_cmdKey = mix(0, 0x5EC7);
    g_inCmd = false;
    g_sigs.clear();
}

u32 push_state(Frame& f) {
    if (!f.states.empty() && same_bytes(&f.states.back(), &g, sizeof(State)))
        return static_cast<u32>(f.states.size() - 1);
    f.states.push_back(g);
    return static_cast<u32>(f.states.size() - 1);
}

f32 len3(f32 x, f32 y, f32 z) { return std::sqrt(x * x + y * y + z * z); }

// The matrix (3x4, rows) of a draw moved too far between two frames to be blended: another object
// with the same identity, a teleport, a camera cut. Perspective: the translation (the position in
// front of the camera) changed by more than a quarter of its distance, or an axis turned by more than
// 40 degrees; 2D: moved by more than 64 pixels.
bool matrix_jump(const f32* a, const f32* b, bool persp) {
    const f32 dx = b[3] - a[3], dy = b[7] - a[7], dz = b[11] - a[11];
    const f32 d = len3(dx, dy, dz);
    if (persp) {
        const f32 r = std::max(len3(a[3], a[7], a[11]), len3(b[3], b[7], b[11]));
        if (d > 0.25f * r + 1.0f) return true;
    } else if (d > 64.0f) {
        return true;
    }
    for (int c = 0; c < 3; ++c) {
        const f32 la = len3(a[c], a[4 + c], a[8 + c]), lb = len3(b[c], b[4 + c], b[8 + c]);
        if (la < 1e-6f || lb < 1e-6f) continue;
        const f32 cosine = (a[c] * b[c] + a[4 + c] * b[4 + c] + a[8 + c] * b[8 + c]) / (la * lb);
        if (cosine < 0.766f) return true;
    }
    return false;
}

// How far the camera turned (degrees, the largest of its three axes) and moved (world units) between
// two views (3x4 rows). Camera cut: turned by more than 30 degrees, or moved further than 1500 units
// (about the width of a room) in one frame.
void camera_change(const f32* a, const f32* b, f32& turn, f32& move) {
    f32 cosine = 1.0f;
    for (int c = 0; c < 3; ++c) {
        const f32 la = len3(a[c], a[4 + c], a[8 + c]), lb = len3(b[c], b[4 + c], b[8 + c]);
        const f32 k = la < 1e-6f || lb < 1e-6f ? -1.0f : (a[c] * b[c] + a[4 + c] * b[4 + c] + a[8 + c] * b[8 + c]) / (la * lb);
        cosine = std::min(cosine, k);
    }
    turn = std::acos(std::clamp(cosine, -1.0f, 1.0f)) * 57.29578f;
    // the camera position: -R^T t
    f32 ea[3], eb[3];
    for (int i = 0; i < 3; ++i) {
        ea[i] = -(a[i] * a[3] + a[4 + i] * a[7] + a[8 + i] * a[11]);
        eb[i] = -(b[i] * b[3] + b[4 + i] * b[7] + b[8 + i] * b[11]);
    }
    move = len3(eb[0] - ea[0], eb[1] - ea[1], eb[2] - ea[2]);
}

bool camera_cut(f32 turn, f32 move) { return turn > 30.0f || move > 1500.0f; }

// The field of view changed by more than a fifth in one frame (a cut to another shot; a zoom of the
// game takes longer).
bool zoom_cut(const f32* a, const f32* b) {
    for (int i : {0, 5}) {
        if (std::fabs(a[i]) < 1e-6f || std::fabs(b[i]) < 1e-6f) return true;
        const f32 r = b[i] / a[i];
        if (r < 0.8f || r > 1.25f) return true;
    }
    return false;
}

// A vertex in front of the camera: its position through its position matrix (view space).
void view_point(const State& s, const Vertex& v, f32* e) {
    const int m = std::clamp(static_cast<int>(v.mtxIdx + 0.5f), 0, 9);
    const f32* r = s.posMtx[m];
    for (int i = 0; i < 3; ++i) e[i] = r[i * 4] * v.pos[0] + r[i * 4 + 1] * v.pos[1] + r[i * 4 + 2] * v.pos[2] + r[i * 4 + 3];
}

// Where a model is on the screen and how large it looks: the centre of three of its vertices
// (first, middle, last) through the projection (normalised device coordinates, screen widths of
// 2) and their spread over their distance. False for a model that is close to the camera for its
// size (the floor and walls around it: their projection changes wildly with small moves) or whose
// centre is off the screen.
bool screen_place(const State& s, const Vertex* v, int count, f32& x, f32& y, f32& size) {
    const int idx[3] = {0, count / 2, count - 1};
    f32 e[3][3], c[3] = {0.0f, 0.0f, 0.0f};
    for (int k = 0; k < 3; ++k) {
        view_point(s, v[idx[k]], e[k]);
        for (int i = 0; i < 3; ++i) c[i] += e[k][i] / 3.0f;
    }
    f32 extent = 0.0f;
    for (int k = 0; k < 3; ++k) extent = std::max(extent, len3(e[k][0] - c[0], e[k][1] - c[1], e[k][2] - c[2]));
    const f32 depth = -c[2];  // (the camera looks down -z)
    if (depth <= 1e-3f || depth < 2.0f * extent) return false;
    f32 clip[4];
    for (int i = 0; i < 4; ++i) clip[i] = s.proj[i * 4] * c[0] + s.proj[i * 4 + 1] * c[1] + s.proj[i * 4 + 2] * c[2] + s.proj[i * 4 + 3];
    if (clip[3] < 1e-4f) return false;
    x = clip[0] / clip[3];
    y = clip[1] / clip[3];
    size = extent / depth;
    return std::fabs(x) <= kOnScreen && std::fabs(y) <= kOnScreen;
}

// How a model found in both frames moved on the screen (screen widths of 2) and how its size changed
// (last frame / frame before). False when it is too close to the camera or off the screen in either
// frame.
bool screen_motion(const State& a, const Vertex* va, const State& b, const Vertex* vb, int count, f32& move, f32& scale) {
    f32 xa, ya, sa, xb, yb, sb;
    if (!screen_place(a, va, count, xa, ya, sa) || !screen_place(b, vb, count, xb, yb, sb)) return false;
    move = std::hypot(xb - xa, yb - ya);
    scale = sa > 1e-6f && sb > 1e-6f ? sb / sa : 1.0f;
    return true;
}

f32 median(std::vector<f32>& v, f32 none) {
    if (v.empty()) return none;
    std::nth_element(v.begin(), v.begin() + static_cast<std::ptrdiff_t>(v.size() / 2), v.end());
    return v[v.size() / 2];
}

std::vector<f32> g_moves, g_scales;

// How far a 2D draw moved between two frames (EFB pixels): its matrix's translation and its
// furthest vertex.
f32 move_2d(const State& a, const Vertex* va, const State& b, const Vertex* vb, int count) {
    const u32 m = b.currentMtx < 10 ? b.currentMtx : 0;
    // The largest std::hypot(dx, dy) of the vertices, calling it (the C runtime's, slow) only for the
    // vertices whose squared move s (in double from the same float differences: the squares exact,
    // the sum rounded once) is within 2^-30 of the largest s: any other vertex's true move is shorter
    // by more than 2^-31 of it, and std::hypot is accurate to far better than 2^-52, so its result
    // cannot be larger (rounding to float keeps the order). All moves 0: hypot(+-0, +-0) is +0.
    // A NaN or infinite difference: every vertex as before.
    f64 big = 0.0;
    bool special = false;
    for (int i = 0; i < count; ++i) {
        const f64 dx = vb[i].pos[0] - va[i].pos[0], dy = vb[i].pos[1] - va[i].pos[1];
        const f64 s = dx * dx + dy * dy;
        if (!(s <= std::numeric_limits<f64>::max())) special = true;
        else if (s > big) big = s;
    }
    f32 d = 0.0f;
    if (special) {
        for (int i = 0; i < count; ++i)
            d = std::max(d, std::hypot(vb[i].pos[0] - va[i].pos[0], vb[i].pos[1] - va[i].pos[1]));
    } else if (big > 0.0) {
        const f64 from = big * (1.0 - 0x1p-30);
        for (int i = 0; i < count; ++i) {
            const f32 x = vb[i].pos[0] - va[i].pos[0], y = vb[i].pos[1] - va[i].pos[1];
            const f64 dx = x, dy = y;
            if (dx * dx + dy * dy >= from) d = std::max(d, std::hypot(x, y));
        }
    }
    return d + std::hypot(b.posMtx[m][3] - a.posMtx[m][3], b.posMtx[m][7] - a.posMtx[m][7]);
}

bool same_viewport(const State& a, const State& b) {
    return std::memcmp(a.viewport, b.viewport, sizeof(a.viewport)) == 0 &&
           std::memcmp(a.scissor, b.scissor, sizeof(a.scissor)) == 0;
}

// Whether the vertex positions of a draw found in both frames can be blended: meshes (positions from
// an array, such as a model skinned on the CPU) while no vertex moved further than half the mesh's
// size, 2D draws while none moved further than kMax2dMove. Positions of other 3D draws (particles,
// trails, billboards built on the CPU) are not: which of them is which can change between frames.
bool vertices_blend(const Vertex* a, const Vertex* b, int count, bool persp, bool indexed) {
    if (persp && !indexed) return false;
    f32 lo[3] = {b[0].pos[0], b[0].pos[1], b[0].pos[2]}, hi[3] = {lo[0], lo[1], lo[2]};
    // (the largest squared move, then one square root: the root is monotonic, so it is the largest
    // move to the bit)
    f32 maxSq = 0.0f;
    int i = 0;
    if (count >= 8) {
        // four vertices a step, their x, y and z in a register each: per vertex the same
        // single-precision operations as below, so the same bits; minps/maxps with the operands in
        // this order are std::min/std::max (a NaN keeps the value so far; lo and hi start at b[0] in
        // every lane). The lanes may differ from one vertex at a time only in the sign of a zero in lo
        // or hi, which hi - lo does not see.
        __m128 loX = _mm_set1_ps(lo[0]), loY = _mm_set1_ps(lo[1]), loZ = _mm_set1_ps(lo[2]);
        __m128 hiX = loX, hiY = loY, hiZ = loZ, sq = _mm_setzero_ps();
        for (; i + 4 <= count; i += 4) {
            // (pos and the normal's x of each vertex; the fourth row is not used)
            __m128 p0 = _mm_loadu_ps(b[i].pos), p1 = _mm_loadu_ps(b[i + 1].pos);
            __m128 p2 = _mm_loadu_ps(b[i + 2].pos), p3 = _mm_loadu_ps(b[i + 3].pos);
            __m128 q0 = _mm_loadu_ps(a[i].pos), q1 = _mm_loadu_ps(a[i + 1].pos);
            __m128 q2 = _mm_loadu_ps(a[i + 2].pos), q3 = _mm_loadu_ps(a[i + 3].pos);
            _MM_TRANSPOSE4_PS(p0, p1, p2, p3);
            _MM_TRANSPOSE4_PS(q0, q1, q2, q3);
            loX = _mm_min_ps(p0, loX);
            loY = _mm_min_ps(p1, loY);
            loZ = _mm_min_ps(p2, loZ);
            hiX = _mm_max_ps(p0, hiX);
            hiY = _mm_max_ps(p1, hiY);
            hiZ = _mm_max_ps(p2, hiZ);
            const __m128 x = _mm_sub_ps(p0, q0), y = _mm_sub_ps(p1, q1), z = _mm_sub_ps(p2, q2);
            sq = _mm_max_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(x, x), _mm_mul_ps(y, y)), _mm_mul_ps(z, z)), sq);
        }
        alignas(16) f32 l[3][4], h[3][4], s[4];
        _mm_store_ps(l[0], loX);
        _mm_store_ps(l[1], loY);
        _mm_store_ps(l[2], loZ);
        _mm_store_ps(h[0], hiX);
        _mm_store_ps(h[1], hiY);
        _mm_store_ps(h[2], hiZ);
        _mm_store_ps(s, sq);
        for (int j = 0; j < 4; ++j) {
            for (int k = 0; k < 3; ++k) {
                lo[k] = std::min(lo[k], l[k][j]);
                hi[k] = std::max(hi[k], h[k][j]);
            }
            maxSq = std::max(maxSq, s[j]);
        }
    }
    for (; i < count; ++i) {
        const f32* p = b[i].pos;
        const f32* q = a[i].pos;
        for (int k = 0; k < 3; ++k) {
            lo[k] = std::min(lo[k], p[k]);
            hi[k] = std::max(hi[k], p[k]);
        }
        const f32 x = p[0] - q[0], y = p[1] - q[1], z = p[2] - q[2];
        maxSq = std::max(maxSq, x * x + y * y + z * z);
    }
    const f32 maxMove = std::sqrt(maxSq);
    if (maxMove == 0.0f) return false;
    if (!persp) return maxMove <= kMax2dMove;
    return maxMove <= 0.5f * len3(hi[0] - lo[0], hi[1] - lo[1], hi[2] - lo[2]);
}

// The look of a kLoose draw (the current GX state): its kind and size, the textures its TEV stages
// read and the texture coordinates of its vertices; not its colours and positions.
u64 look_of(int primitive, const Vertex* v, int count) {
    u64 h = mix(mix(static_cast<u64>(primitive), static_cast<u64>(count)), 0x100C);
    for (int i = 0; i < g.numTevStages && i < kMaxTevStages; ++i) {
        const TevStage& s = g.tev[i];
        if (s.texMap == 0xFF || !g.texMapValid[s.texMap & 7]) continue;
        h = mix(h, static_cast<u64>(reinterpret_cast<std::uintptr_t>(g.texMaps[s.texMap & 7].image)));
    }
    for (int k = 0; k < 8; ++k) {
        if (g.vtxDesc[GX_VA_TEX0 + k] == GX_NONE) continue;
        for (int i = 0; i < count; ++i) {
            u32 bits[2];
            std::memcpy(bits, v[i].tex[k], sizeof(bits));
            h = mix(h, (static_cast<u64>(bits[0]) << 32) | bits[1]);
        }
    }
    return h;
}

// The place of a kLoose draw (the current GX state): the centre of its vertices (up to 64 of them)
// in view space; 2D in EFB pixels (depth left out).
void place_of(const Vertex* v, int count, bool persp, f32* at) {
    const int stride = std::max(1, count / 64);
    f32 sum[3] = {0.0f, 0.0f, 0.0f};
    int n = 0;
    for (int i = 0; i < count; i += stride, ++n) {
        f32 e[3];
        view_point(g, v[i], e);
        for (int k = 0; k < 3; ++k) sum[k] += e[k];
    }
    for (int k = 0; k < 3; ++k) at[k] = sum[k] / static_cast<f32>(n);
    if (!persp) at[2] = 0.0f;
}

f32 place_distance(const f32* a, const f32* b) { return len3(a[0] - b[0], a[1] - b[1], a[2] - b[2]); }

// The draws of frame f with this look (f.looks).
struct LookRange {
    const LookRef* lo;
    const LookRef* hi;
    size_t size() const { return static_cast<size_t>(hi - lo); }
};
LookRange looks_of(const Frame& f, u64 look) {
    const auto r = std::equal_range(f.looks.begin(), f.looks.end(), LookRef{look, 0},
                                    [](const LookRef& a, const LookRef& b) { return a.look < b.look; });
    return {f.looks.data() + (r.first - f.looks.begin()), f.looks.data() + (r.second - f.looks.begin())};
}

// The draw of range r nearest to `at` (-1: none) and its distance, and the distance to the nearest
// draw of the range at another place than it (kFar: none).
struct Nearest {
    s32 op = -1;
    f32 d = kFar, other = kFar;
};
Nearest nearest(const Frame& f, LookRange r, const f32* at) {
    Nearest n;
    for (const LookRef* p = r.lo; p < r.hi; ++p) {
        const f32 d = place_distance(f.ops[p->op].at, at);
        if (d < n.d) {
            n.d = d;
            n.op = static_cast<s32>(p->op);
        }
    }
    if (n.op < 0) return n;
    const f32* best = f.ops[static_cast<size_t>(n.op)].at;
    for (const LookRef* p = r.lo; p < r.hi; ++p) {
        const f32* q = f.ops[p->op].at;
        if (place_distance(q, best) > kSamePlace) n.other = std::min(n.other, place_distance(q, at));
    }
    return n;
}

// A kLoose draw of `cur` in `prev`: the draw of its look nearest to its place, while that is clearly
// nearer than any other place of the look in `prev` and it is the nearest to that draw in `cur`
// too (-1: none, or not sure which one). certain: it is where it was, or the only draw of its look in
// both frames.
s32 find_by_look(const Frame& cur, const Frame& prev, u32 i, bool& certain) {
    const Op& op = cur.ops[i];
    certain = false;
    const LookRange inPrev = looks_of(prev, op.look), inCur = looks_of(cur, op.look);
    if (inPrev.size() == 0 || inPrev.size() > kMaxLookGroup || inCur.size() > kMaxLookGroup) return -1;
    const Nearest p = nearest(prev, inPrev, op.at);
    // (no nearest draw: a place that is not a number, such as the transmission overlay's quads at
    // an infinite depth after set_anten(0, -1), do_anten; the draw is not found)
    if (p.op < 0) return -1;
    certain = p.d <= kSamePlace || (inPrev.size() == 1 && inCur.size() == 1);
    if (p.d <= kSamePlace) return p.op;  // (where it was)
    const Nearest c = nearest(cur, inCur, prev.ops[static_cast<size_t>(p.op)].at);
    if (c.op < 0) {
        certain = false;
        return -1;
    }
    if (place_distance(cur.ops[static_cast<size_t>(c.op)].at, op.at) > kSamePlace) return -1;
    if (p.d > kNearer * p.other || p.d > kNearer * c.other) return -1;
    return p.op;
}

// 2D found by its look and place (cand) moves with the 2D around it (a panel sliding in with its
// text; a glyph is often a draw command of its own): a 2D draw that is not certain (a letter or digit
// that is there more than once, near the others of its look for the panel's speed) is taken at the
// step most of the found 2D within kNeighbourhood EFB pixels moved by (at least two of them, two
// thirds of them within kSameStep of it), or not at all when no draw of its look was there.
constexpr f32 kNeighbourhood = 48.0f;
constexpr int kGridW = 32, kGridH = 16;  // cells of kNeighbourhood pixels, from (-8, -4) cells on
struct Vote {
    f32 x, y, dx, dy;
    u32 op;
};
std::vector<Vote> g_votes;
std::vector<std::vector<u32>> g_grid(static_cast<size_t>(kGridW * kGridH));
std::vector<u8> g_certain;
std::vector<f32> g_dx, g_dy, g_sortX, g_sortY;

int grid_cell(f32 x, f32 y) {
    const int cx = std::clamp(static_cast<int>(std::floor(x / kNeighbourhood)) + 8, 0, kGridW - 1);
    const int cy = std::clamp(static_cast<int>(std::floor(y / kNeighbourhood)) + 4, 0, kGridH - 1);
    return cy * kGridW + cx;
}

void find_by_neighbours(const Frame& cur, const Frame& prev, std::vector<s32>& cand) {
    for (std::vector<u32>& c : g_grid) c.clear();
    g_votes.clear();
    const auto loose2d = [&](u32 i) {
        const Op& op = cur.ops[i];
        return op.type == kOpDraw && (op.flags & kLoose) && !(op.flags & kPersp);
    };
    bool unsure = false;
    for (u32 i = 0; i < cur.ops.size(); ++i) {
        if (!loose2d(i)) continue;
        if (!g_certain[i]) unsure = true;
        if (cand[i] < 0) continue;
        const f32* a = prev.ops[static_cast<size_t>(cand[i])].at;
        const f32* b = cur.ops[i].at;
        g_grid[static_cast<size_t>(grid_cell(b[0], b[1]))].push_back(static_cast<u32>(g_votes.size()));
        g_votes.push_back({b[0], b[1], b[0] - a[0], b[1] - a[1], i});
    }
    if (!unsure || g_votes.empty()) return;
    for (u32 i = 0; i < cur.ops.size(); ++i) {
        if (!loose2d(i) || g_certain[i]) continue;
        const Op& op = cur.ops[i];
        g_dx.clear();
        g_dy.clear();
        const int cx = grid_cell(op.at[0], op.at[1]) % kGridW, cy = grid_cell(op.at[0], op.at[1]) / kGridW;
        for (int y = std::max(0, cy - 1); y <= std::min(kGridH - 1, cy + 1); ++y)
            for (int x = std::max(0, cx - 1); x <= std::min(kGridW - 1, cx + 1); ++x)
                for (const u32 v : g_grid[static_cast<size_t>(y * kGridW + x)]) {
                    const Vote& w = g_votes[v];
                    if (w.op == i || std::hypot(w.x - op.at[0], w.y - op.at[1]) > kNeighbourhood) continue;
                    g_dx.push_back(w.dx);
                    g_dy.push_back(w.dy);
                }
        const size_t n = g_dx.size();
        if (n < 2) continue;
        g_sortX.assign(g_dx.begin(), g_dx.end());
        g_sortY.assign(g_dy.begin(), g_dy.end());
        const f32 sx = median(g_sortX, 0.0f), sy = median(g_sortY, 0.0f);
        size_t same = 0;
        for (size_t k = 0; k < n; ++k)
            if (std::hypot(g_dx[k] - sx, g_dy[k] - sy) <= kSameStep) ++same;
        if (same < 2 || same * 3 < n * 2) continue;
        if (cand[i] >= 0) {
            const f32* a = prev.ops[static_cast<size_t>(cand[i])].at;
            if (std::hypot(op.at[0] - a[0] - sx, op.at[1] - a[1] - sy) <= kSameStep) continue;
        }
        const LookRange inPrev = looks_of(prev, op.look);
        if (inPrev.size() > kMaxLookGroup) {
            cand[i] = -1;
            continue;
        }
        const f32 was[3] = {op.at[0] - sx, op.at[1] - sy, 0.0f};
        const Nearest p = nearest(prev, inPrev, was);
        cand[i] = p.op >= 0 && p.d <= kSameStep ? p.op : -1;
    }
}

// The texture matrices (bits 0..9) of a draw found in both frames that are blended: not one that
// stepped through an atlas (the next image of an animation: blended, the draw shows parts of two
// images) or wrapped around in a scroll. A matrix of texture coordinates may move them by a quarter
// of the draw's extent in texture space at most (and by 0.25), other matrices (sphere maps,
// projected light) change by 0.25 per element at most.
u16 tex_blend(const State& a, const State& b, const Vertex* v, int count) {
    u16 mask = 0x3FF;
    for (int k = 0; k < b.numTexGens && k < kMaxTexGens; ++k) {
        const TexGen& tg = b.texGens[k];
        if (tg.mtx < GX_TEXMTX0 || tg.mtx >= GX_IDENTITY) continue;
        const int m = (tg.mtx - GX_TEXMTX0) / 3;
        const f32* ma = a.texMtx[m];
        const f32* mb = b.texMtx[m];
        if (std::memcmp(ma, mb, sizeof(a.texMtx[m])) == 0) continue;
        bool blend = true;
        for (int e = 0; e < 12 && blend; ++e) blend = std::fabs(ma[e] - mb[e]) <= 0.25f;
        if (blend && tg.src >= 4 && tg.src <= 11 && (tg.type == GX_MTX3x4 || tg.type == GX_MTX2x4)) {
            const int c = tg.src - 4;
            f32 lo[2] = {kFar, kFar}, hi[2] = {-kFar, -kFar}, step[2] = {0.0f, 0.0f};
            const int stride = std::max(1, count / 64);
            for (int j = 0; j < count; j += stride) {
                const f32 s = v[j].tex[c][0], t = v[j].tex[c][1];
                for (int r = 0; r < 2; ++r) {
                    const f32 ub = mb[r * 4] * s + mb[r * 4 + 1] * t + mb[r * 4 + 2] + mb[r * 4 + 3];
                    const f32 ua = ma[r * 4] * s + ma[r * 4 + 1] * t + ma[r * 4 + 2] + ma[r * 4 + 3];
                    lo[r] = std::min(lo[r], ub);
                    hi[r] = std::max(hi[r], ub);
                    step[r] = std::max(step[r], std::fabs(ub - ua));
                }
            }
            for (int r = 0; r < 2; ++r)
                if (step[r] > 0.0f && step[r] > 0.25f * (hi[r] - lo[r])) blend = false;
        }
        if (!blend) mask = static_cast<u16>(mask & ~(1u << m));
    }
    return mask;
}

std::vector<s32> g_cand;

// Finds each draw of `cur` in `prev` (by identity or look and place, the same kind of draw, a matrix
// that did not jump) and tells a frame that cannot be blended with the one before (a camera cut,
// another scene).
void match(Frame& cur, const Frame& prev) {
    GxInterpStats& st = cur.stats;
    cur.byKey.reserve(cur.ops.size());
    cur.looks.clear();
    for (u32 i = 0; i < cur.ops.size(); ++i) {
        const Op& op = cur.ops[i];
        if (op.type != kOpDraw) {
            ++st.copies;
            continue;
        }
        if (op.flags & kLoose) cur.looks.push_back({op.look, i});
        else cur.byKey.emplace(op.key, i);
        ++st.draws;
        if (op.flags & kInCommand) ++st.inCommands;
        if ((op.flags & (kPersp | kFullView)) == (kPersp | kFullView)) ++st.persp;
        if ((op.flags & kMesh) == kMesh) ++st.meshes;
    }
    std::sort(cur.looks.begin(), cur.looks.end());
    st.states = static_cast<unsigned>(cur.states.size());
    st.vertices = static_cast<unsigned>(cur.verts.size());
    st.movie = cur.movie;
    st.overflow = cur.overflow;
    if (!prev.complete || prev.overflow || cur.overflow) return;
    if (cur.hasView && prev.hasView) {
        camera_change(prev.view, cur.view, st.camTurn, st.camMove);
        if (camera_cut(st.camTurn, st.camMove)) cur.cut = true;
        // a jump far beyond the camera's speed of the frame before (a cut to a shot nearer or
        // further along the same line of sight; a moving camera speeds up over several frames)
        const GxInterpStats& ps = prev.stats;
        if ((st.camMove > kCutCameraMove && st.camMove > kCutSpeedUp * ps.camMove) ||
            (st.camTurn > kCutCameraTurn && st.camTurn > kCutSpeedUp * ps.camTurn))
            cur.cut = true;
    }
    if (cur.hasProj && prev.hasProj && zoom_cut(prev.proj, cur.proj)) cur.cut = true;
    // each draw's candidate in the frame before: by identity (models) or by look and place
    g_cand.assign(cur.ops.size(), -1);
    g_certain.assign(cur.ops.size(), 0);
    for (u32 i = 0; i < cur.ops.size(); ++i) {
        const Op& op = cur.ops[i];
        if (op.type != kOpDraw) continue;
        if (op.flags & kLoose) {
            bool certain = false;
            g_cand[i] = find_by_look(cur, prev, i, certain);
            g_certain[i] = certain ? 1 : 0;
        } else if (const auto it = prev.byKey.find(op.key); it != prev.byKey.end()) {
            g_cand[i] = static_cast<s32>(it->second);
        }
    }
    find_by_neighbours(cur, prev, g_cand);
    unsigned meshCandidates = 0, meshJumps = 0;
    g_moves.clear();
    g_scales.clear();
    for (u32 i = 0; i < cur.ops.size(); ++i) {
        Op& op = cur.ops[i];
        if (op.type != kOpDraw || g_cand[i] < 0) continue;
        const Op& p = prev.ops[static_cast<size_t>(g_cand[i])];
        if (p.primitive != op.primitive || p.count != op.count ||
            ((p.flags ^ op.flags) & (kPersp | kFullView | kIndexed | kLoose)))
            continue;
        const State& a = prev.states[p.state];
        const State& b = cur.states[op.state];
        if (a.projType != b.projType || a.currentMtx != b.currentMtx || !same_viewport(a, b)) continue;
        const bool persp = (op.flags & kPersp) != 0, mesh = (op.flags & kMesh) == kMesh;
        if (mesh) ++meshCandidates;
        const u32 m = b.currentMtx < 10 ? b.currentMtx : 0;
        if (matrix_jump(a.posMtx[m], b.posMtx[m], persp)) {
            ++st.jumps;
            if (mesh) ++meshJumps;
            continue;
        }
        op.match = g_cand[i];
        ++st.matched;
        if ((op.flags & (kPersp | kFullView)) == (kPersp | kFullView)) ++st.perspMatched;
        const Vertex* va = &prev.verts[p.first];
        const Vertex* vb = &cur.verts[op.first];
        if (mesh) {
            ++st.meshMatched;
            f32 move = 0.0f, scale = 1.0f;
            if (screen_motion(a, va, b, vb, op.count, move, scale)) {
                g_moves.push_back(move);
                g_scales.push_back(scale);
            }
        }
        bool moving = !same_bytes(a.posMtx, b.posMtx, sizeof(a.posMtx)) || std::memcmp(a.proj, b.proj, sizeof(a.proj)) != 0;
        const bool vertsChanged = !same_bytes(va, vb, sizeof(Vertex) * static_cast<size_t>(op.count));
        moving = moving || vertsChanged;
        op.moved = moving;
        if (moving) ++st.moving;
        // 2D that did not move between the two frames before, or moved much further now (a menu
        // cursor stepping to the next entry, also one that pulses; a text box that appears): drawn
        // as the last frame drew it, where a blend would slide it; 2D that keeps moving (panels
        // sliding in, scrolling) is blended from its second frame of motion on
        if (!persp && moving) op.step = move_2d(a, va, b, vb, op.count);
        if (!persp && moving && (!p.moved || op.step > 2.0f * p.step + 2.0f)) {
            op.match = -1;
            --st.matched;
            ++st.held2d;
            continue;
        }
        if (std::memcmp(a.texMtx, b.texMtx, sizeof(a.texMtx)) != 0) {
            op.texBlend = tex_blend(a, b, vb, op.count);
            if (op.texBlend != 0x3FF) ++st.texHeld;
        }
        if (vertsChanged && vertices_blend(va, vb, op.count, persp, (op.flags & kIndexed) != 0)) {
            op.flags |= kBlendVerts;
            if (persp) ++st.skinned;
            else ++st.moved2d;
        }
    }
    // most of the 3D models moved too far, or are not in the frame before: a cut the camera test
    // missed (a shot with a camera of its own), another scene. (Models only: particles and rain,
    // drawn from vertices the CPU builds, are found again in another order from frame to frame.)
    if (st.meshes >= 4 && (meshJumps * 2 > meshCandidates || st.meshMatched * 4 < st.meshes)) cur.cut = true;
    // the models on the screen found in both frames jumped across it or grew or shrank at once (a
    // cut to another shot along the same line of sight: models skinned on the CPU sit in world space,
    // their matrices are only the camera's)
    st.screenModels = static_cast<unsigned>(g_moves.size());
    st.screenMove = median(g_moves, 0.0f);
    st.screenScale = median(g_scales, 1.0f);
    if (g_moves.size() >= 2 && (st.screenMove > kCutScreenMove || st.screenScale > kCutScale || st.screenScale < 1.0f / kCutScale))
        cur.cut = true;
    st.cut = cur.cut;
    // nothing moved and nothing came or went: the game showed the same picture again
    st.still = !cur.cut && st.moving == 0 && st.matched == st.draws && st.draws == prev.stats.draws;
}

// match() of the frame just recorded on its thread (see the top). state: kIdle, kQueued (handed
// over), kRunning (taken by the thread or by match_join), kDone (the thread finished it). The
// semaphores are never destroyed (the thread waits on them until the process ends).
enum : int { kIdle, kQueued, kRunning, kDone };
struct MatchJob {
    SDL_Semaphore* go = nullptr;
    SDL_Semaphore* done = nullptr;
    bool started = false;  // the thread was made (or could not be: started with go == nullptr)
    std::atomic<int> state{kIdle};
    Frame* cur = nullptr;
    const Frame* prev = nullptr;
    unsigned mxcsr = 0;
    u16 x87 = 0;
};
MatchJob g_job;

int SDLCALL match_thread(void*) {
    for (;;) {
        SDL_WaitSemaphore(g_job.go);
        int queued = kQueued;
        if (!g_job.state.compare_exchange_strong(queued, kRunning)) continue;  // (match_join did it)
        // the main thread's floating-point control words (rounding, precision, denormals)
        _mm_setcsr(g_job.mxcsr);
#if defined(_M_IX86)
        u16 cw = g_job.x87;
        __asm fldcw cw;
#endif
        match(*g_job.cur, *g_job.prev);
        g_job.state.store(kDone);
        SDL_SignalSemaphore(g_job.done);
    }
}

// Hands match(cur, prev) to the thread (made on first use); without it, matches here.
void match_start(Frame& cur, const Frame& prev) {
    if (!g_job.started) {
        g_job.started = true;
        g_job.go = SDL_CreateSemaphore(0);
        g_job.done = SDL_CreateSemaphore(0);
        SDL_Thread* t = g_job.go && g_job.done ? SDL_CreateThread(match_thread, "interp match", nullptr) : nullptr;
        if (t) {
            SDL_DetachThread(t);
            // (a job still running at the exit would read the frames while they are destroyed)
            std::atexit([] { match_join(); });
        } else {
            log_warn("frame interpolation: no thread for the matching (%s); matching on the main thread", SDL_GetError());
            g_job.go = nullptr;
        }
    }
    if (!g_job.go) {
        match(cur, prev);
        return;
    }
    g_job.cur = &cur;
    g_job.prev = &prev;
    g_job.mxcsr = _mm_getcsr();
#if defined(_M_IX86)
    u16 cw;
    __asm fnstcw cw;
    g_job.x87 = cw;
#endif
    g_job.state.store(kQueued);
    SDL_SignalSemaphore(g_job.go);
}

void match_join() {
    if (g_job.state.load(std::memory_order_relaxed) == kIdle) return;
    int queued = kQueued;
    if (g_job.state.compare_exchange_strong(queued, kRunning)) {
        // (the thread has not started it: done here)
        match(*g_job.cur, *g_job.prev);
    } else {
        perf::Scope zone(perf::kMatchWait);
        SDL_WaitSemaphore(g_job.done);
    }
    g_job.state.store(kIdle);
}

inline f32 lerp(f32 a, f32 b, f32 t) { return a + (b - a) * t; }

void lerp_array(f32* out, const f32* a, const f32* b, int n, f32 t) {
    for (int i = 0; i < n; ++i) out[i] = lerp(a[i], b[i], t);
}

// A 3x4 matrix (rows) between a and b: the elements blended, then each axis (column) scaled to the
// blended length of its two axes, so a turning object keeps its size (a plain blend shrinks it).
void blend_affine(f32* out, const f32* a, const f32* b, f32 t) {
    if (std::memcmp(a, b, 12 * sizeof(f32)) == 0) return;  // (out holds b already)
    lerp_array(out, a, b, 12, t);
    for (int c = 0; c < 3; ++c) {
        const f32 la = len3(a[c], a[4 + c], a[8 + c]), lb = len3(b[c], b[4 + c], b[8 + c]);
        const f32 lo = len3(out[c], out[4 + c], out[8 + c]);
        if (lo < 1e-12f) continue;
        const f32 s = lerp(la, lb, t) / lo;
        out[c] *= s;
        out[4 + c] *= s;
        out[8 + c] *= s;
    }
}

// The GX state of an in-between draw: the recorded one (out = b) with the matrices, the projection
// and the lights blended from the frame before (a); of the texture matrices (sphere maps, projected
// light, scrolling) those in texBlend (tex_blend).
void blend_state(State& out, const State& a, const State& b, f32 t, u16 texBlend) {
    for (int i = 0; i < 10; ++i) {
        blend_affine(out.posMtx[i], a.posMtx[i], b.posMtx[i], t);
        blend_affine(out.nrmMtx[i], a.nrmMtx[i], b.nrmMtx[i], t);
    }
    for (int i = 0; i < 10; ++i) {
        bool nearby = (texBlend >> i) & 1;
        for (int k = 0; k < 12 && nearby; ++k) nearby = std::fabs(a.texMtx[i][k] - b.texMtx[i][k]) <= 0.25f;
        if (nearby) lerp_array(out.texMtx[i], a.texMtx[i], b.texMtx[i], 12, t);
    }
    if (a.projType == b.projType) lerp_array(out.proj, a.proj, b.proj, 16, t);
    for (int i = 0; i < kMaxLights; ++i) {
        lerp_array(out.lights[i].pos, a.lights[i].pos, b.lights[i].pos, 4, t);
        lerp_array(out.lights[i].dir, a.lights[i].dir, b.lights[i].dir, 4, t);
    }
}

// m = c * m for 3x4 affine matrices (rows)
void apply_affine(const f32* c, f32* m) {
    f32 r[12];
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 4; ++j)
            r[i * 4 + j] = c[i * 4] * m[j] + c[i * 4 + 1] * m[4 + j] + c[i * 4 + 2] * m[8 + j] + (j == 3 ? c[i * 4 + 3] : 0.0f);
    std::memcpy(m, r, sizeof(r));
}

// The inverse of a 3x4 affine matrix (false: singular).
bool invert_affine(const f32* m, f32* out) {
    const f32 a = m[0], b = m[1], c = m[2], d = m[4], e = m[5], f = m[6], g_ = m[8], h = m[9], i = m[10];
    const f32 A = e * i - f * h, B = -(d * i - f * g_), C = d * h - e * g_;
    const f32 det = a * A + b * B + c * C;
    if (std::fabs(det) < 1e-12f) return false;
    const f32 k = 1.0f / det;
    out[0] = A * k;
    out[1] = -(b * i - c * h) * k;
    out[2] = (b * f - c * e) * k;
    out[4] = B * k;
    out[5] = (a * i - c * g_) * k;
    out[6] = -(a * f - c * d) * k;
    out[8] = C * k;
    out[9] = -(a * h - b * g_) * k;
    out[10] = (a * e - b * d) * k;
    for (int r = 0; r < 3; ++r)
        out[r * 4 + 3] = -(out[r * 4] * m[3] + out[r * 4 + 1] * m[7] + out[r * 4 + 2] * m[11]);
    return true;
}

}  // namespace

// ---------------------------------------------------------------- recording

namespace gxi {

void interp_draw(int primitive, const Vertex* v, int count) {
    begin_frame();
    Frame& f = g_frames[g_rec];
    g_opUploading = false;
    if (f.overflow) return;
    if (f.verts.size() + static_cast<size_t>(count) > kMaxVertices) {
        f.overflow = true;
        return;
    }
    Op op;
    op.type = kOpDraw;
    op.primitive = primitive;
    op.count = count;
    op.hint = render_counters().hint;
    op.state = push_state(f);
    op.first = static_cast<u32>(f.verts.size());
    op.group = g_cmdKey;
    op.prio = g_inCmd ? g_cmdPrio : -1;
    f.verts.insert(f.verts.end(), v, v + count);
    const bool indexed = g.vtxDesc[GX_VA_POS] >= GX_INDEX8;
    const bool persp = g.projType == GX_PERSPECTIVE;
    if (persp) op.flags |= kPersp;
    if (g.viewport[0] == 0.0f && g.viewport[1] == 0.0f && g.viewport[2] == 640.0f && g.viewport[3] == 448.0f)
        op.flags |= kFullView;
    if (indexed) op.flags |= kIndexed;
    if (g_inCmd) op.flags |= kInCommand;
    if ((op.flags & (kPersp | kFullView)) == (kPersp | kFullView)) {
        std::memcpy(f.proj, g.proj, sizeof(f.proj));
        f.hasProj = true;
    }
    if (!(persp && indexed)) {
        // 2D and 3D built on the CPU: found again by its look and place (find_by_look)
        op.flags |= kLoose;
        op.look = look_of(primitive, v, count);
        place_of(v, count, persp, op.at);
    } else {
        // a model: its signature, its kind and size and its texture coordinates' array (model data,
        // the same for every frame of the model); the n-th draw of a signature in its command
        u64 sig = mix(mix(static_cast<u64>(primitive), static_cast<u64>(count)), 1);
        if (g.vtxDesc[GX_VA_TEX0] >= GX_INDEX8)
            sig = mix(sig, static_cast<u64>(reinterpret_cast<std::uintptr_t>(g.arrays[GX_VA_TEX0].base)));
        u32 n = 0;
        bool seen = false;
        for (SigCount& s : g_sigs)
            if (s.sig == sig) {
                n = ++s.n;
                seen = true;
                break;
            }
        if (!seen) g_sigs.push_back({sig, 0});
        op.key = mix(mix(g_cmdKey, sig), n);
    }
    f.ops.push_back(op);
    g_opUploading = true;
}

void interp_uploaded(int buf, u32 first, int n, bool placed) {
    match_join();
    if (!g_opUploading) return;
    g_opUploading = false;
    Op& op = g_frames[g_rec].ops.back();
    op.glBuf = buf;
    op.glFirst = first;
    op.glCount = n;
    op.placed = placed;
}

void interp_copy(void* dest, int clear) {
    begin_frame();
    Frame& f = g_frames[g_rec];
    Op op;
    op.type = kOpCopy;
    op.state = push_state(f);
    op.dest = dest;
    op.clear = clear;
    op.prio = g_inCmd ? g_cmdPrio : -1;
    f.ops.push_back(op);
}

void interp_movie() {
    begin_frame();
    g_frames[g_rec].movie = true;
}

void interp_frame_end(bool cleared) {
    begin_frame();
    Frame& f = g_frames[g_rec];
    f.texFrame = texture_frame();
    f.complete = true;
    // (on its thread while the EFB is saved and the frame goes on; f.end is not read by match)
    match_start(f, g_frames[g_rec ^ 1]);
    efb_save(f.end, cleared);
    g_last = g_rec;
    g_rec ^= 1;
    g_pending = true;
    g_newFrame = true;
    g_nextStart = render_counters();
    g_opUploading = false;
}

void interp_reset() {
    match_join();
    for (Frame& f : g_frames) f.complete = false;
    g_last = -1;
    g_pending = true;
    g_newFrame = false;
}

}  // namespace gxi

void gx_interp_cmd(const void* func, const void* data, int prio) {
    if (!g_interpRecord || g_interpReplay) return;
    begin_frame();
    if (func) {
        // the command's function and the game memory its parameters point to (the object's
        // matrices, model and work areas); the n-th command of that identity in the frame
        u64 h = mix(0xC0DE, static_cast<u64>(reinterpret_cast<std::uintptr_t>(func)));
        u32 words[14];
        std::memcpy(words, data, sizeof(words));
        for (int i = 0; i < 14; ++i)
            if (words[i] >= 0x80000000u && words[i] < 0x81800000u) h = mix(h, (static_cast<u64>(i) << 32) | words[i]);
        const u32 occurrence = g_cmdSeen[h]++;
        g_cmdKey = mix(h, occurrence);
        g_cmdPrio = prio;
        g_inCmd = true;
    } else {
        g_cmdKey = mix(g_cmdKey, 0xAF7E);  // draws after the command, outside commands
        g_cmdPrio = -1;
        g_inCmd = false;
    }
    g_sigs.clear();
}

void gx_interp_camera(const f32 (*view)[4]) {
    if (!g_interpRecord || g_interpReplay) return;
    begin_frame();
    Frame& f = g_frames[g_rec];
    std::memcpy(f.view, view, sizeof(f.view));
    f.hasView = true;
}

// ---------------------------------------------------------------- host side

void gx_interp_enable(bool on) {
    match_join();
    if (on == g_interpRecord) return;
    g_interpRecord = on;
    interp_reset();
    if (on) return;
    for (Frame& f : g_frames) {
        f.ops = {};
        f.states = {};
        f.verts = {};
        f.byKey = {};
        f.looks = {};
        efb_snapshot_free(f.end);
    }
    g_blended = {};
    g_cand = {};
    g_certain = {};
    g_votes = {};
    for (std::vector<u32>& c : g_grid) c = {};
    frame_buffers_free();
    texture_interp_free();
}

void gx_interp_release() {
    gx_interp_enable(false);
    interp_targets_free();
}

bool gx_interp_enabled() { return g_interpRecord; }

bool gx_interp_new_frame() {
    const bool n = g_newFrame;
    g_newFrame = false;
    return n;
}

GxInterpStats gx_interp_stats() {
    match_join();
    return g_last >= 0 ? g_frames[g_last].stats : GxInterpStats{};
}

bool gx_interp_blendable() {
    match_join();
    // (between two frames only: the next record reuses the older frame's buffers)
    if (!g_interpRecord || g_last < 0 || !g_pending) return false;
    const Frame& cur = g_frames[g_last];
    const Frame& prev = g_frames[g_last ^ 1];
    return cur.complete && prev.complete && !cur.movie && !cur.cut && !cur.overflow && !prev.overflow;
}

bool gx_interp_render(float alpha) {
    if (!gx_interp_blendable()) return false;
    const Frame& cur = g_frames[g_last];
    const Frame& prev = g_frames[g_last ^ 1];
    const f32 t = std::clamp(alpha, 0.0f, 1.0f);
    const GLuint dst = interp_xfb_framebuffer();
    const State saved = g;
    const RenderCounters counters = render_counters();
    // the EFB as the frame found it
    if (!efb_load(prev.end)) return false;
    g_interpReplay = true;
    texture_replay_begin(cur.texFrame);
    set_render_counters(cur.start);
    // draws only in the last frame: the camera's blend applied to them (world space: newly made
    // particles, objects that just appeared): camera = blended view * inverse(last view)
    f32 camera[12];
    bool cameraFix = false;
    if (cur.hasView && prev.hasView && std::memcmp(cur.view, prev.view, sizeof(cur.view)) != 0) {
        f32 inv[12], v[12];
        if (invert_affine(cur.view, inv)) {
            std::memcpy(v, cur.view, sizeof(v));
            blend_affine(v, prev.view, cur.view, t);
            apply_affine(v, inv);
            std::memcpy(camera, inv, sizeof(camera));
            cameraFix = true;
        }
    }
    for (size_t i = 0; i < cur.ops.size(); ++i) {
        const Op& op = cur.ops[i];
        g = cur.states[op.state];
        if (op.type == kOpCopy) {
            copy_tex(op.dest, op.clear);
            continue;
        }
        const Vertex* v = &cur.verts[op.first];
        // the draw's GL vertices from the last frame's vertex buffer (none uploaded); a mesh's
        // positions blended on the GPU from the frame before's, 2D ones on the CPU (and uploaded)
        ReplaySource src;
        bool fromBuffer = op.glBuf >= 0 && !op.placed;
        src.buf = op.glBuf;
        src.first = op.glFirst;
        src.n = op.glCount;
        src.t = t;
        if (op.match >= 0) {
            const Op& p = prev.ops[static_cast<size_t>(op.match)];
            blend_state(g, prev.states[p.state], cur.states[op.state], t, op.texBlend);
            if ((op.flags & kBlendVerts) && (op.flags & kPersp) && fromBuffer && p.glBuf >= 0 && !p.placed &&
                p.glCount == op.glCount) {
                src.prevBuf = p.glBuf;
                src.prevFirst = p.glFirst;
            } else if (op.flags & kBlendVerts) {
                fromBuffer = false;
                const Vertex* a = &prev.verts[p.first];
                g_blended.assign(v, v + op.count);
                const bool normals = (op.flags & kPersp) != 0;
                for (int j = 0; j < op.count; ++j) {
                    Vertex& o = g_blended[static_cast<size_t>(j)];
                    for (int k = 0; k < 3; ++k) o.pos[k] = lerp(a[j].pos[k], v[j].pos[k], t);
                    if (normals)
                        for (int k = 0; k < 3; ++k) o.nrm[k] = lerp(a[j].nrm[k], v[j].nrm[k], t);
                }
                v = g_blended.data();
            }
        } else if (cameraFix && (op.flags & (kPersp | kFullView)) == (kPersp | kFullView)) {
            for (int m = 0; m < 10; ++m) {
                apply_affine(camera, g.posMtx[m]);
                f32 n[12];
                std::memcpy(n, g.nrmMtx[m], sizeof(n));
                n[3] = n[7] = n[11] = 0.0f;
                apply_affine(camera, n);
                n[3] = n[7] = n[11] = 0.0f;
                std::memcpy(g.nrmMtx[m], n, sizeof(n));
            }
        }
        gx_ws_hint(op.hint);
        g_replaySource = fromBuffer ? &src : nullptr;
        render_draw(op.primitive, v, op.count);
    }
    g_replaySource = nullptr;
    display_copy(dst);
    efb_load(cur.end);  // the EFB as the next frame starts from it
    set_render_counters(counters);
    g = saved;
    texture_replay_end();
    g_interpReplay = false;
    efb_bind();
    return true;
}

// ---------------------------------------------------------------- photo mode
//
// Photo mode (photo_mode.cpp) draws the last recorded frame again from another viewpoint while the
// game waits: the record frame interpolation keeps (switched on for photo mode as well), replayed
// with an eye-space transform on the scene's perspective draws instead of a blend. Nothing of the
// game is touched: the frame's matrices, lights and projection are changed on the replay's copy of
// its GX state only.

namespace {

// The parts of a recorded frame by the priority of the draw command that made it (exec_cmd runs
// priorities 34 down to 0, disp_section's sections between them): 32 and above the shadow pass
// (section 0's light view and the shadow casters, section 1's copy into the frame copy); 10 to 31
// the scene (backgrounds, models, effects and the screen effects of sections 6 to 9); 9 and below the
// windows, menus and the HUD (section 11's window projection on). Draws outside commands count as
// scene.
constexpr int kPhotoShadowPrio = 32;
constexpr int kPhotoHudPrio = 9;

enum PhotoPart { kPhotoShadowPass, kPhotoScene3d, kPhotoScreenEffect, kPhotoHud };

// A TEV stage of the state samples an EFB copy (the frame copy: glare, focus, blur, heat haze).
bool samples_efb_copy(const State& s) {
    for (int i = 0; i < s.numTevStages && i < kMaxTevStages; ++i) {
        const int map = s.tev[i].texMap;
        if (map < 8 && s.texMapValid[map] && texture_is_efb_copy(s.texMaps[map].image)) return true;
    }
    return false;
}

// What a recorded draw is to photo mode: the shadow pass (drawn as recorded: it makes the shadow
// texture), the 3D scene (a perspective draw in the full viewport: seen from the photo camera), a
// screen effect of the scene (2D over the whole picture that samples the frame copy: drawn as
// recorded, so it works on the copy of the new view) or HUD (any other 2D, 3D windows; hidden unless
// the HUD is shown, then drawn as recorded).
PhotoPart photo_part(const Op& op, const State& s) {
    if (op.prio >= kPhotoShadowPrio) return kPhotoShadowPass;
    const bool hud = op.prio >= 0 && op.prio <= kPhotoHudPrio;
    if (!hud && (op.flags & (kPersp | kFullView)) == (kPersp | kFullView)) return kPhotoScene3d;
    if (!hud && !(op.flags & kPersp) && samples_efb_copy(s)) return kPhotoScreenEffect;
    return kPhotoHud;
}

// The photo camera on a scene draw's state: position matrices times the eye transform, normal
// matrices and light directions times its rotation, light positions times the whole transform (GX
// lights are in eye space), and the focal length (projection rows 0 and 1) times the zoom.
void photo_transform(State& s, const GxPhotoView& v) {
    for (int m = 0; m < 10; ++m) {
        apply_affine(v.eye, s.posMtx[m]);
        f32 n[12];
        std::memcpy(n, s.nrmMtx[m], sizeof(n));
        n[3] = n[7] = n[11] = 0.0f;
        apply_affine(v.eye, n);
        n[3] = n[7] = n[11] = 0.0f;
        std::memcpy(s.nrmMtx[m], n, sizeof(n));
    }
    const f32* e = v.eye;
    for (Light& l : s.lights) {
        f32 p[3], d[3];
        for (int r = 0; r < 3; ++r) {
            p[r] = e[r * 4] * l.pos[0] + e[r * 4 + 1] * l.pos[1] + e[r * 4 + 2] * l.pos[2] + e[r * 4 + 3];
            d[r] = e[r * 4] * l.dir[0] + e[r * 4 + 1] * l.dir[1] + e[r * 4 + 2] * l.dir[2];
        }
        std::memcpy(l.pos, p, sizeof(p));
        std::memcpy(l.dir, d, sizeof(d));
    }
    s.proj[0] *= v.zoom;
    s.proj[5] *= v.zoom;
}

}  // namespace

GxPhotoInfo gx_photo_info() {
    match_join();
    GxPhotoInfo info;
    // (between two frames only, as gx_interp_blendable)
    if (!g_interpRecord || g_last < 0 || !g_pending) return info;
    const Frame& cur = g_frames[g_last];
    const Frame& prev = g_frames[g_last ^ 1];
    info.ready = cur.complete && prev.complete;
    info.drawable = info.ready && !cur.movie && !cur.overflow;
    if (cur.hasView) {
        // the world's vertical axis in the frame's eye space (the view matrix's second column), the way
        // that points up on the screen (this game's world has y pointing down)
        const f32 sign = cur.view[5] < 0.0f ? -1.0f : 1.0f;
        const f32 x = sign * cur.view[1], y = sign * cur.view[5], z = sign * cur.view[9];
        const f32 l = len3(x, y, z);
        if (l > 1e-6f) {
            info.up[0] = x / l;
            info.up[1] = y / l;
            info.up[2] = z / l;
        }
    }
    if (cur.hasProj && cur.proj[5] > 1e-6f) info.fovY = 2.0f * std::atan(1.0f / cur.proj[5]) * 57.29578f;
    return info;
}

bool gx_photo_render(const GxPhotoView& v) {
    if (!gx_photo_info().drawable) return false;
    const Frame& cur = g_frames[g_last];
    const Frame& prev = g_frames[g_last ^ 1];
    const GLuint dst = interp_xfb_framebuffer();
    const State saved = g;
    const RenderCounters counters = render_counters();
    if (!efb_load(prev.end)) return false;  // (the EFB as the frame found it)
    g_interpReplay = true;
    texture_replay_begin(cur.texFrame);
    set_render_counters(cur.start);
    for (const Op& op : cur.ops) {
        g = cur.states[op.state];
        if (op.type == kOpCopy) {
            copy_tex(op.dest, op.clear);
            continue;
        }
        const PhotoPart part = photo_part(op, g);
        if (part == kPhotoHud && !v.hud) continue;
        if (part == kPhotoScene3d) photo_transform(g, v);
        ReplaySource src;
        src.buf = op.glBuf;
        src.first = op.glFirst;
        src.n = op.glCount;
        const bool fromBuffer = op.glBuf >= 0 && !op.placed;
        gx_ws_hint(op.hint);
        g_replaySource = fromBuffer ? &src : nullptr;
        render_draw(op.primitive, &cur.verts[op.first], op.count);
    }
    g_replaySource = nullptr;
    display_copy(dst);
    efb_load(cur.end);  // the EFB as the next frame starts from it
    set_render_counters(counters);
    g = saved;
    texture_replay_end();
    g_interpReplay = false;
    efb_bind();
    return true;
}

void gx_photo_dump() {
    if (!gx_photo_info().ready) {
        log_info("photo dump: no recorded frame");
        return;
    }
    const Frame& cur = g_frames[g_last];
    static const char* const kParts[] = {"shadow pass", "scene 3D", "screen effect", "HUD"};
    unsigned counts[4] = {};
    log_info("photo dump: %u ops, %u vertices, movie %d, overflow %d", static_cast<unsigned>(cur.ops.size()),
             static_cast<unsigned>(cur.verts.size()), cur.movie ? 1 : 0, cur.overflow ? 1 : 0);
    for (size_t i = 0; i < cur.ops.size(); ++i) {
        const Op& op = cur.ops[i];
        const State& s = cur.states[op.state];
        if (op.type == kOpCopy) {
            log_info("photo dump: %4u prio %2d copy clear %d", static_cast<unsigned>(i), op.prio, op.clear);
            continue;
        }
        const PhotoPart part = photo_part(op, s);
        ++counts[part];
        const int map = s.tev[0].texMap;
        const char* tex = map < 8 && s.texMapValid[map] ? texture_name(s.texMaps[map].image) : "";
        log_info("photo dump: %4u prio %2d %s%s%s prim %d n %d vp %.0f,%.0f,%.0f,%.0f %s %s", static_cast<unsigned>(i),
                 op.prio, (op.flags & kPersp) ? "P" : "o", (op.flags & kFullView) ? "F" : "-",
                 (op.flags & kIndexed) ? "I" : "-", op.primitive, op.count, s.viewport[0], s.viewport[1],
                 s.viewport[2], s.viewport[3], kParts[part], tex && *tex ? tex : "-");
    }
    log_info("photo dump: shadow pass %u, scene 3D %u, screen effects %u, HUD %u draws", counts[0], counts[1], counts[2],
             counts[3]);
}
