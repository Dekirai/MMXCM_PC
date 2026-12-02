// Core engine types shared by all reconstructed modules (gclib.o / Mdlware.o).
#pragma once

#include "common/bss.h"
#include "common/dol.h"
#include "common/types.h"
#include "platform/gx/gx.h"
#include "platform/sdk/dolphin.h"

#include <cmath>
#include <cstring>

// ------------------------------------------------------------------ basics

struct VECTOR2D {
    f32 x, y;
};
struct VECTOR3D {
    f32 x, y, z;
};
struct MATRIX {
    f32 m[3][4];
};
// Clip rectangle in screen pixels (right/bottom edges exclusive).
struct RECT {
    s16 x0, y0, x1, y1;
};

// Accessor for the untyped work areas of tasks and commands: the original
// code addresses these fields by byte offset. ref<T> is a plain reference
// for hand-written code that names a field.
#define MMX_REF_ACCESSOR                                                              \
    template <typename T>                                                             \
    T& ref(u32 offset) {                                                              \
        return *reinterpret_cast<T*>(reinterpret_cast<u8*>(this) + offset);           \
    }                                                                                 \
    template <typename T>                                                             \
    const T& at(u32 offset) const {                                                   \
        return *reinterpret_cast<const T*>(reinterpret_cast<const u8*>(this) + offset); \
    }
#ifdef MMXCM_WIDTH_CHECK
// Width-check builds see the scalar work fields through MemRef, so mixed-size
// accesses to them are reported too (not 64-bit ones: MemRef keeps the
// console's word order for those, task work holds them natively).
#include "game/memory.h"
#define MMX_AT_ACCESSOR                                                               \
    MMX_REF_ACCESSOR                                                                  \
    template <typename T>                                                             \
    decltype(auto) at(u32 offset) {                                                   \
        if constexpr ((std::is_arithmetic_v<T> || std::is_pointer_v<T>) && sizeof(T) <= 4) \
            return MemRef<T>{reinterpret_cast<std::uintptr_t>(this) + offset};        \
        else                                                                          \
            return ref<T>(offset);                                                    \
    }
#else
#define MMX_AT_ACCESSOR                                                               \
    MMX_REF_ACCESSOR                                                                  \
    template <typename T>                                                             \
    T& at(u32 offset) {                                                               \
        return ref<T>(offset);                                                        \
    }
#endif

// ------------------------------------------------------------------- tasks

struct task_st;
typedef void (*TaskFunc)(task_st*);

// 512-byte task node. The header is common; the rest is per-task work data.
struct task_st {
    TaskFunc func;      // 0x00
    task_st* prev;      // 0x04
    task_st* next;      // 0x08
    task_st* parent;    // 0x0C
    s32 child_done;     // 0x10  set to 1 by a child task when it finishes
    u32 prio;           // 0x14  execution order key
    s8 mode;            // 0x18  state machine step
    u8 work[0x200 - 0x19];
    MMX_AT_ACCESSOR
};
static_assert(sizeof(task_st) == 0x200);

s32 get_task_count();
s32 task_loop();
void ex_kill_task(u32 prioLow, u32 prioHigh);
void kill_task(task_st* task);
task_st* make_task(TaskFunc func, task_st* parent, u32 prio);
void init_task();

// ---------------------------------------------------------------- commands

// 64-byte deferred draw command. Commands are queued per priority and
// executed from 34 down to 0 when the frame is drawn.
struct cmd_st;
typedef void (*CmdFunc)(cmd_st*);
struct cmd_st {
    cmd_st* next;   // 0x00
    CmdFunc func;   // 0x04
    u8 data[56];
    MMX_AT_ACCESSOR
};
static_assert(sizeof(cmd_st) == 64);

void exec_cmd(s32 mode);
void entry_cmd(cmd_st* cmd, s16 prio);
cmd_st* alloc_cmd();
void init_cmd();
// Port specific, native widescreen with widescreen_hud=edges: the commands allocated from here on
// belong to the HUD at that screen edge (kHudLeft, kHudRight; kHudNone ends the group). exec_cmd
// draws them with gx_ws_hint LEFT / RIGHT (gx.h), which moves them outward by the side columns'
// width. A port side table, not game memory; commands allocated while a tagged one runs inherit
// its tag. Without the option, or with widescreen_hud=center, nothing is tagged. Returns the edge
// in effect before (for helpers that draw for several callers: restore it afterwards).
enum { kHudNone = 0, kHudLeft = 1, kHudRight = 2 };
s32 hud_edge(s32 edge);
// ... and tasks whose whole HUD belongs to one screen edge (the battle menus beside the party status
// panel, btl_cockpit_manual.cpp): task_loop runs them with that edge in effect (kHudNone: untagged).
// Only asked while HUD tags are on.
s32 hud_task_edge(TaskFunc func);
// Port specific: the field minimap's panel (minimap_manual.cpp) in the game's 640x448 screen (x0, y0,
// x1, y1; it belongs to the right edge, hud_edge), or false when no frame of the last two drew it.
// The GBA radar's corner picture keeps clear of it (gba_view.cpp).
bool minimap_panel(s32 rect[4]);

// ---------------------------------------------------------------- controls

// Processed controller state (0x80478580, 20 bytes per pad).
struct PadState {
    u16 held;          // +0
    u16 trig;          // +2 newly pressed
    u16 repeat;        // +4 pressed with key repeat
    u16 pad6;          // +6
    s16 stickLevel;    // +8  0..7
    s16 stickAngle;    // +10
    s16 cstickLevel;   // +12
    s16 cstickAngle;   // +14
    s16 repeatTimer;   // +16
    s16 ignoreStick;   // +18
};
static_assert(sizeof(PadState) == 20);
MMX_BSS(PadState[3], g_pad, 0x80478580);
MMX_BSS(PADStatus[4], g_padStatus, 0x804785BC);

enum : u16 {
    BTN_LEFT = 0x0001,
    BTN_RIGHT = 0x0002,
    BTN_DOWN = 0x0004,
    BTN_UP = 0x0008,
    BTN_Z = 0x0010,
    BTN_R = 0x0020,
    BTN_L = 0x0040,
    BTN_A = 0x0100,
    BTN_B = 0x0200,
    BTN_X = 0x0400,
    BTN_Y = 0x0800,
    BTN_START = 0x1000,
};

void vibration_set_mode(s32 mode);
void vibration_entry(s32 pattern);
void vibration_stop();
void vibration_start(s16 frames);
void vibration_control();
void get_control(s32 chan);
void get_control();
void init_control();

// -------------------------------------------------------------------- math

void rot_vects(VECTOR3D* src, VECTOR3D* dst, MATRIX* m, s16 count);
void rot_vect(VECTOR3D* src, VECTOR3D* dst, MATRIX* m);
void rot_trans_vects(VECTOR3D* src, VECTOR3D* dst, MATRIX* m, s16 count);
void rot_trans_vect(VECTOR3D* src, VECTOR3D* dst, MATRIX* m);
void make_view_matrix(MATRIX* src, MATRIX* dst);
void inverse_matrix(MATRIX* src, MATRIX* dst);
void mul_matrix(MATRIX* a, MATRIX* b, MATRIX* ab);
void trans_matrix(f32 x, f32 y, f32 z, MATRIX* m);
void rot_z_matrix(s16 angle, MATRIX* m);
void rot_y_matrix(s16 angle, MATRIX* m);
void rot_x_matrix(s16 angle, MATRIX* m);
void scale_matrix(f32 x, f32 y, f32 z, MATRIX* m);
void unit_matrix(MATRIX* m);
void get_lagrange(f32* t, VECTOR3D* points, s16 count, f32 at, f32* x, f32* y, f32* z);
f32 get_sqrt(f32 v);
s32 get_atan2(f32 y, f32 x);
f32 get_tan(s16 angle);
f32 get_cos(s16 angle);
f32 get_sin(s16 angle);

// Angle unit: 0x8000 = pi.
constexpr f32 kPi = 3.14159274101257324f;
inline f32 angle_to_rad(s32 a) { return kPi * static_cast<f32>(a) / 32768.0f; }

// ---------------------------------------------------------------- graphics

// Screen-space vertex used by the 2D drawing helpers (24 bytes).
struct POLY_DIRECT {
    f32 x, y, z;
    u32 color;  // 0xRRGGBBAA
    f32 u, v;
};
static_assert(sizeof(POLY_DIRECT) == 24);

// Line vertex pair (32 bytes).
struct LINE {
    f32 x0, y0, z0;
    u32 color0;
    f32 x1, y1, z1;
    u32 color1;
};
static_assert(sizeof(LINE) == 32);

// Texture table entry (56 bytes, 271 entries).
struct TextureEntry {
    u64 id;             // +0 8-character name id or numeric id
    GXTexObj texObj;    // +8
    GXTlutObj tlutObj;  // +40
    s32 hasTlut;        // +52
};
static_assert(sizeof(TextureEntry) == 56);
constexpr int kTextureCount = 271;
// [271] (0x803EB4F0) is the frame copy texture.
MMX_BSS(TextureEntry[kTextureCount + 1], g_textures, 0x803E79A8);

void init_3d();
s32 serch_texture(u64 id);
void vsync();
void screenshot();
void fmb_clear_off();
void draw_poly(void* data, s32 type, s16 count);
void set_line_width(s16 width);
void set_texel_offset(f32 u, f32 v);
void set_current_texture2(u64 id, s16 index, s16 map);
void set_current_texture(u64 id, s16 index);
void set_vertex_array(VECTOR3D* pos, VECTOR3D* nrm, u32* color, VECTOR2D* uv);
void* alloc_color_buf(s32 size);
void* alloc_coord_buf(s32 size);
void set_matrix(MATRIX* m);
void set_projection(f32 value);
void fog_off();
void fog_on();
void set_fog(f32 start, f32 end, u32 color, s16 frames);
void set_material(u32 color, s16 which);
void set_toon_light(f32 x, f32 y, f32 z);
void set_light();
void set_render_state(s32 state);
void fmb2texture(s32 mode);
void set_view(s16 x, s16 y, s16 w, s16 h, s16 sx, s16 sy, s16 sw, s16 sh);
u64 get_texture_id(s16 index);
s16 set_texture(u8* tpl, s32 size, u64 id, s16 index);
void set_eurgb60();
void init_graphics();

MMX_BSS(f32, g_projection, 0x805ABBA8);        // last perspective value
MMX_BSS(u64, g_currentTexture, 0x805ABB88);
MMX_BSS(u8[640 * 448 * 2], g_frameCopy, 0x803EB540);  // RGB5A3 frame copy
MMX_BSS(s32, g_copyClearDisp, 0x805ABB70);

// ------------------------------------------------------------------ files

s32 check_load_err();
s32 load_sync(s32 wait);
s32 load_file(const char* name, void* dest);
void init_file();
void* alloc_memory(s32 size);
void init_memory();
void ARAMInit();

// True for memory holding original big-endian data (main.dol data sections
// and loaded archives); runtime buffers are native-endian.
bool is_original_data(const void* p);

// --------------------------------------------------------------- id names

u64 name2id(const char* name);
const char* id2name(u64 id);
