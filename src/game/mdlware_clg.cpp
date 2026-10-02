// Mdlware.o: stage collision (floor triangles, wall segments, dynamic
// circles) and composite character drawing (disp_selecteob).
#include "game/mdlware.h"

#include <cstring>

namespace {
MMX_BSS(u8[4], g_clgTint, 0x805ABC60);

constexpr f32 kGridOrigin = 128000.0f;
constexpr f32 kGridCell = 8000.0f;

const u8* grid_cell(f32 x, f32 z) {
    s32 cx = static_cast<s32>((kGridOrigin + x) / kGridCell);
    s32 cz = static_cast<s32>((kGridOrigin + z) / kGridCell);
    s16 idx = static_cast<s16>(cx + 32 * (31 - cz));
    return g_collision.grid + 8 * idx;
}

const u8* floor_at(s16 index) { return g_collision.floors + 68 * index; }

// Point-in-triangle test on the XZ plane (edge functions <= eps).
bool inside_floor(const u8* f, f32 x, f32 z, f32 eps) {
    return normal_clip(fdf(f, 4), fdf(f, 12), fdf(f, 16), fdf(f, 24), x, z) <= eps &&
           normal_clip(fdf(f, 16), fdf(f, 24), fdf(f, 28), fdf(f, 36), x, z) <= eps &&
           normal_clip(fdf(f, 28), fdf(f, 36), fdf(f, 4), fdf(f, 12), x, z) <= eps;
}

// A floor above height y exists at (x, z) that is not covered by a
// camera-transparent rectangle.
bool floor_above(f32 x, f32 y, f32 z) {
    const u8* cell = grid_cell(x, z);
    s16 count = fds16(cell, 6);
    const u8* idx = g_collision.floorIdx + 2 * fds16(cell, 2);
    bool hit = false;
    for (s32 i = 0; i < count; ++i) {
        const u8* f = floor_at(fds16(idx, 2 * i));
        if (inside_floor(f, x, z, 0.0f) && fdf(f, 8) > y) {
            hit = true;
            break;
        }
    }
    return hit;
}

bool in_camera_rect(f32 x, f32 z) {
    for (CLG_RECT* r : g_clgRects) {
        if (r && r->disabled == 2 && x >= r->x0 && x <= r->x1 && z >= r->y0 && z <= r->y1) return true;
    }
    return false;
}
}  // namespace

f32 normal_clip(f32 x0, f32 z0, f32 x1, f32 z1, f32 x, f32 z) {
    return (x1 - x0) * (z - z0) - (z1 - z0) * (x - x0);
}

s32 clg_circle_check(f32* x, f32* z, f32 r) {
    s32 res = 0;
    for (CLG_CIRCLE* c : g_clgCircles) {
        if (!c) continue;
        f32 dz = c->z - *z;
        f32 dx = c->x - *x;
        f32 d = get_sqrt(dx * dx + dz * dz);
        f32 pen = (c->r + r) - d;
        if (pen > 0.0f) {
            res = 1;
            *x = *x - dx * pen / d;
            *z = *z - dz * pen / d;
            c->hit = 1;
        }
    }
    return res;
}

s32 clg_floor_check(f32 x, f32 z, f32* y, s16* attr, u32* color) {
    const u8* cell = grid_cell(x, z);
    s16 count = fds16(cell, 6);
    const u8* idx = g_collision.floorIdx + 2 * fds16(cell, 2);
    for (s32 i = 0; i < count; ++i) {
        const u8* f = floor_at(fds16(idx, 2 * i));
        if (!inside_floor(f, x, z, 0.01f)) continue;
        *y = -(fdf(f, 64) + (fdf(f, 40) * x + fdf(f, 48) * z)) / fdf(f, 44);
        if (attr) *attr = fds16(f, 0);
        if (color) *color = get_floor_color(x, z, f);
        return 1;
    }
    return 0;
}

u32 get_floor_color(f32 x, f32 z, const u8* f) {
    // Vertex: x, z, r, g, b.
    f32 v[3][5];
    for (s32 k = 0; k < 3; ++k) {
        u32 c = fd32(f, 52 + 4 * k);
        v[k][0] = fdf(f, 4 + 12 * k);
        v[k][1] = fdf(f, 12 + 12 * k);
        v[k][2] = static_cast<f32>(c >> 24);
        v[k][3] = static_cast<f32>((c >> 16) & 0xFF);
        v[k][4] = static_cast<f32>((c >> 8) & 0xFF);
    }
    f32* a = v[0];
    f32* b = v[1];
    f32* c = v[2];
    bool swapped;
    do {  // sort by z, descending
        swapped = false;
        if (a[1] < b[1]) {
            std::swap(a, b);
            swapped = true;
        }
        if (b[1] < c[1]) {
            std::swap(b, c);
            swapped = true;
        }
    } while (swapped);
    auto ratio = [](f32 d0, f32 d1) {
        f32 n = d0 < 0.0f ? -d0 : d0;
        if (n != 0.0f) n = n / (n + (d1 < 0.0f ? -d1 : d1));
        return n;
    };
    // Left edge a -> c.
    f32 t = ratio(a[1] - z, c[1] - z);
    f32 lx = t * (c[0] - a[0]) + a[0];
    f32 lr = t * (c[2] - a[2]) + a[2];
    f32 lg = t * (c[3] - a[3]) + a[3];
    f32 lb = t * (c[4] - a[4]) + a[4];
    f32 rx, rr, rg, rb;
    if (b[1] >= z) {  // b -> c
        f32 s = ratio(b[1] - z, c[1] - z);
        rx = s * (c[0] - b[0]) + b[0];
        rr = s * (c[2] - b[2]) + b[2];
        rg = s * (c[3] - b[3]) + b[3];
        rb = s * (c[4] - b[4]) + b[4];
    } else {  // a -> b
        f32 s = ratio(a[1] - z, b[1] - z);
        rx = s * (b[0] - a[0]) + a[0];
        rr = s * (b[2] - a[2]) + a[2];
        rg = s * (b[3] - a[3]) + a[3];
        rb = s * (b[4] - a[4]) + a[4];
    }
    f32 u = ratio(lx - x, rx - x);
    f32 r = u * (rr - lr) + lr;
    f32 g = u * (rg - lg) + lg;
    f32 bl = u * (rb - lb) + lb;
    if (g_clgTint[0] != 255 || g_clgTint[1] != 255 || g_clgTint[2] != 255) {
        r = 255.0f * (r / 255.0f) * (g_clgTint[0] / 255.0f);
        g = 255.0f * (g / 255.0f) * (g_clgTint[1] / 255.0f);
        bl = 255.0f * (bl / 255.0f) * (g_clgTint[2] / 255.0f);
    }
    return ((static_cast<u32>(static_cast<s32>(bl)) << 8) & 0xFF00) | (static_cast<u32>(static_cast<s32>(r)) << 24) |
           ((static_cast<u32>(static_cast<s32>(g)) << 16) & 0xFF0000) | 0xFF;
}

s32 clg_wall_check(f32* x, f32* z, f32 r) {
    s32 res = 0;
    const u8* cell = grid_cell(*x, *z);
    s16 count = fds16(cell, 4);
    const u8* idx = g_collision.wallIdx + 2 * fds16(cell, 0);
    for (s32 i = 0; i < count; ++i) {
        const u8* w = g_collision.walls + 16 * fds16(idx, 2 * i);
        f32 wx = fdf(w, 0), wz = fdf(w, 4), len = fdf(w, 8);
        s16 ang = fds16(w, 12);
        f32 dx = *x - wx, dz = *z - wz;
        f32 along = dz * get_sin(static_cast<s16>(-ang)) + dx * get_cos(static_cast<s16>(-ang));
        f32 across = -(dx * get_sin(static_cast<s16>(-ang))) + dz * get_cos(static_cast<s16>(-ang));
        s32 hit = 0;
        if (across < len) {
            if (across <= 0.0f) {
                if (across > -r) {  // near the start point
                    f32 d = get_sqrt(dx * dx + dz * dz);
                    if (d < r) {
                        hit = 1;
                        *x = wx + dx * r / d;
                        *z = wz + dz * r / d;
                    }
                }
            } else if (along > 0.0f && along < r) {
                f32 bx = r * get_cos(ang) + wx;
                *x = across * get_sin(ang) + bx;
                f32 bz = -(r * get_sin(ang) - wz);
                hit = 1;
                *z = across * get_cos(ang) + bz;
            }
        }
        res |= hit;
    }
    return res;
}

s32 clg_wall_check3(f32 x, f32 y, f32 z, s16 angle, f32 dist, f32* free) {
    f32 ex = -dist * get_sin(angle) + x;
    f32 ez = -dist * get_cos(angle) + z;
    *free = 0.0f;
    for (f32 step = 1000.0f; step >= 1.0f; step *= 0.1f) {
        f32 sx = -step * get_sin(angle);
        f32 sz = -step * get_cos(angle);
        bool blocked = false;
        while (*free + step < dist) {
            f32 nx = x + sx, nz = z + sz;
            if (!floor_above(nx, y, nz) || in_camera_rect(nx, nz)) {
                blocked = true;
                break;
            }
            x = nx;
            z = nz;
            *free = *free + step;
        }
        if (blocked) continue;
        if (floor_above(ex, y, ez) && !in_camera_rect(ex, ez)) {
            *free = dist;
            return 0;
        }
    }
    return 1;
}

// ------------------------------------------------------------- facial

namespace {
struct FacialEntry {
    u64 id;        // +0
    s16 pattern;   // +8  clip index, or 0x1000+ packed eye/mouth indices
    s16 frame;     // +10
    MATRIX mtx;    // +12
    u8 pad[4];
};
static_assert(sizeof(FacialEntry) == 64);
MMX_BSS(FacialEntry[32], g_facial, 0x80530750);
}  // namespace

s32 disp_facial(MATRIX* m, u64 id, const char* tex, u32 color, s32 blend, s32 mode) {
    for (FacialEntry& e : g_facial) {
        if (e.id != id) continue;
        e.mtx = *m;
        u64 texId = name2id(tex);
        if (e.pattern < 4096) {
            s16 p0, q0, r0, p1, q1, r1;
            f32 t, w;
            get_clp_pat(e.pattern, e.frame, &p0, &q0, &r0, &p1, &q1, &r1, &t, &w);
            disp_obj2(&e.mtx, texId, p0, q0, r0, p1, q1, r1, t, w, color, blend, mode);
        } else {
            s16 a = rds16(gc<u8>(0x802FA508) + ((2 * (e.pattern >> 8)) & 0x1E));
            s16 b = rds16(gc<u8>(0x802FA514) + ((2 * (e.pattern >> 4)) & 0x1E));
            s16 c = rds16(gc<u8>(0x805AB7E8) + ((2 * e.pattern) & 0x1E));
            disp_obj2(&e.mtx, texId, a, b, c, a, b, c, 1.0f, 1.0f, color, blend, mode);
        }
        return 1;
    }
    return 0;
}

// ------------------------------------------------------------- selecteob

// Characters made of several parts (body, face, weapons): a DOL table maps
// the character id to a list of (kind, part path) entries.
void disp_selecteob(MATRIX* world, MATRIX* bones, MATRIX* bind, u64 id, u32 color, s32 blend, s32 mode) {
    const u8* tbl = gc<u8>(0x802AA8F8);
    s16 fade = static_cast<s16>(100 - 100 * (color & 0xFF) / 255);
    for (;; tbl += 76) {
        u32 name = rd32(tbl);
        if (!name) break;
        if (name2id(gc_str(name)) != id) continue;
        const char* facial = gc_str(rd32(tbl + 68));
        s16 bone = rds16(tbl + 72);
        for (const u8* p = tbl + 4;; p += 8) {
            s32 kind = rds32(p);
            if (kind == -1) return;
            u64 part = name2id(gc_str(rd32(p + 4)));
            MATRIX tmp;
            switch (kind) {
            case 0: disp_eob(world, bind, part, color, blend, mode); break;
            case 1: disp_eob(world, bind, part, color, blend, 12); break;
            case 2:
                if (blend >= 0) disp_eob(world, bind, part, color, blend, -1);
                break;
            case 3:
                mul_matrix(world, &bones[bone], &tmp);
                if (!disp_facial(&tmp, id, facial, color, blend, mode)) disp_eob(world, bind, part, color, blend, mode);
                break;
            case 4: disp_eob(world, bind, part, color | 0xFFFFFF00u, blend, mode); break;
            case 5: {
                VECTOR3D v{0.0f, 0.0f, 0.0f};
                rot_trans_vect(&v, &v, world);
                f32 d = v.x < 0.0f ? -v.x : v.x;
                d = d / 10.0f;
                if (d < 0.0f) d = 0.0f;
                if (d > 100.0f) d = 100.0f;
                disp_eob(world, bind, part, set_rgba(color, static_cast<s16>(static_cast<s32>(d))), blend, 12);
                break;
            }
            case 6:
                mul_matrix(world, &bones[bone], &tmp);
                if (!disp_facial(&tmp, id, facial, color | 0xFFFFFF00u, blend, mode))
                    disp_eob(world, bind, part, color | 0xFFFFFF00u, blend, mode);
                break;
            case 7:
                if (blend >= 0)
                    disp_eob(world, bind, part, color, blend, mode);
                else
                    disp_eob(world, bind, part, color, -17, mode);
                break;
            case 8:
                if (blend >= 0)
                    disp_eob(world, bind, part, set_rgba((color & 0xFFFFFF00u) | 0x64, fade), 20, 100);
                else
                    disp_eob(world, bind, part, set_rgba((color & 0xFFFFFF00u) | 0x64, fade), -21, 100);
                break;
            case 9:
                if (blend >= 0) disp_eob(world, bind, part, 0xFFFFFFFFu, 18, -1);
                break;
            default: break;
            }
        }
    }
    disp_eob(world, bind, id, color, blend, mode);
}

// Facial animation slots: characters register a face pattern; the frame
// counter runs while the slot is in use.
void facial_proc() {
    for (FacialEntry& e : g_facial) {
        if (!e.id) continue;
        ++e.frame;  // the original writes 2000 back only when the counter equals 2000: no cap
    }
}

void entry_facial(u64 id, s16 pattern) {
    // a slot registered for this id is reused (-1 releases it)
    for (FacialEntry& e : g_facial) {
        if (e.id != id) continue;
        if (pattern == -1) {
            e.id = 0;
        } else {
            e.pattern = pattern;
            e.frame = 0;
        }
        return;
    }
    if (pattern == -1) return;
    for (FacialEntry& e : g_facial) {
        if (e.id) continue;
        e.id = id;
        e.pattern = pattern;
        e.frame = 0;
        return;
    }
}

void clear_facial() {
    for (FacialEntry& e : g_facial) e.id = 0;
}
