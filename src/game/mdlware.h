// Mdlware.o: archive resources, 2D/3D drawing helpers, text, fade, camera.
#pragma once

#include "game/engine.h"
#include "game/efc/efc.h"
#include "game/memory.h"

// ------------------------------------------------------ original file data

// All archive data stays big-endian where it was loaded. These helpers read
// fields at byte offsets of such data.
inline u8 fd8(const void* p, u32 off) { return static_cast<const u8*>(p)[off]; }
inline s8 fds8(const void* p, u32 off) { return static_cast<s8>(static_cast<const u8*>(p)[off]); }
inline u16 fd16(const void* p, u32 off) { return rd16(static_cast<const u8*>(p) + off); }
inline s16 fds16(const void* p, u32 off) { return rds16(static_cast<const u8*>(p) + off); }
inline u32 fd32(const void* p, u32 off) { return rd32(static_cast<const u8*>(p) + off); }
inline s32 fds32(const void* p, u32 off) { return rds32(static_cast<const u8*>(p) + off); }
inline f32 fdf(const void* p, u32 off) { return rdf32(static_cast<const u8*>(p) + off); }
inline u64 fd64(const void* p, u32 off) {
    return (static_cast<u64>(fd32(p, off)) << 32) | fd32(p, off + 4);
}
// Absolute pointer from a relative offset stored at `off`.
inline u8* fdrel(void* base, u32 off) { return static_cast<u8*>(base) + fd32(base, off); }

// Reads from memory that is either original data (big-endian) or runtime
// data written by the port (native). Used where the original code accepts
// both kinds of buffers.
inline s16 any_s16(const void* p) { return is_original_data(p) ? rds16(p) : *static_cast<const s16*>(p); }
inline u32 any_u32(const void* p) { return is_original_data(p) ? rd32(p) : *static_cast<const u32*>(p); }
inline f32 any_f32(const void* p) { return is_original_data(p) ? rdf32(p) : *static_cast<const f32*>(p); }

// ---------------------------------------------------------- resource tables

// Static model (type 1), stage scene part (type 6), background model (0x15),
// collision (type 7): 40 bytes.
struct MdlEntry {
    u64 id;          // +0
    u8* pos;         // +8   VECTOR3D[]
    u8* color;       // +12  u32[]
    u8* uv;          // +16  VECTOR2D[]
    u8* mats;        // +20  material list, 16 bytes each
    u8* polys;       // +24  u16 index triples (9 per triangle)
    u16 w28, w30, w32;
    u16 matCount;    // +34
    u16 w36;         // +36  non-zero when present
    u16 pad;
};
static_assert(sizeof(MdlEntry) == 40);

// Morph object (type 2): 40 bytes.
struct ObjEntry {
    u64 id;          // +0
    u8* pos;         // +8
    u8* nrm;         // +12
    u8* uv;          // +16
    u8* mats;        // +20
    u8* polys;       // +24
    s16 vtxCount;    // +28
    s16 w30;
    s16 matCount;    // +32
    s16 w34;
    u32 pad;
};
static_assert(sizeof(ObjEntry) == 40);

// Type 3 entry (48 bytes).
struct Type3Entry {
    u64 id;
    u8* p[6];        // +8..+28
    u16 w[5];        // +32..+40
    u16 pad[3];
};
static_assert(sizeof(Type3Entry) == 48);

// Skinned model (type 4, "eob"): 48 bytes.
struct EobEntry {
    u64 id;          // +0
    u8* pos;         // +8
    u8* nrm;         // +12
    u8* weights;     // +16  {s16 bone, s16 bone2, s16 weight%, s16 count}
    u8* uv;          // +20
    u8* mats;        // +24
    u8* polys;       // +28  u16 index pairs (6 per triangle)
    u8* header;      // +32  -> file data +24
    s16 vtxCount;    // +36
    s16 w38;
    s16 matCount;    // +40
    s16 w42;
    u32 pad;
};
static_assert(sizeof(EobEntry) == 48);

// Skeleton / animation set (type 5, "chr"): 40 bytes.
struct ChrEntry {
    u64 id;          // +0
    u8* bones;       // +8   20 bytes per bone
    u8* anims;       // +12  8 bytes per animation
    u8* animData;    // +16
    u8* p20;         // +20
    s16 boneCount;   // +24
    u16 w26;         // +26
    u32 d28;         // +28
    u32 d32;         // +32
    u32 pad;
};
static_assert(sizeof(ChrEntry) == 40);

// Dialogue set (type 8): 32 bytes.
struct KaiwaEntry {
    u64 id;
    u8* p8;          // +8   40 bytes per dialogue
    u8* p12;         // +12  line table
    u8* p16;         // +16  codes
    s16 count;       // +20
    s16 w22, w24;
    u16 pad;
};
static_assert(sizeof(KaiwaEntry) == 32);

// Message set (type 0xF) and dictionary (type 0x10): 24 bytes.
struct MesEntry {
    u64 id;
    u8* info;        // +8
    u8* codes;       // +12
    u16 count;       // +16
    u16 w18;
    u32 pad;
};
static_assert(sizeof(MesEntry) == 24);

// Animated character instance (6936 bytes).
struct chr_info {
    u64 id;               // +0
    s16 anim;             // +8
    s16 w10;              // +10
    s16 frame;            // +12
    s16 loop;             // +14
    s16 frameCount;       // +16
    s16 loopCount;        // +18
    u8* animPtr;          // +20
    s16 pose[64][6];      // +24  rx, ry, rz, tx, ty, tz per bone
    MATRIX world[64];     // +792
    MATRIX bind[64];      // +3864
    MMX_AT_ACCESSOR
};
static_assert(sizeof(chr_info) == 6936);

MMX_BSS(MdlEntry[160], g_mdl, 0x804A4338);
MMX_BSS(ObjEntry[64], g_obj, 0x804A5C38);
MMX_BSS(Type3Entry[32], g_type3, 0x804A6638);
MMX_BSS(EobEntry[96], g_eob, 0x804A6C38);
MMX_BSS(ChrEntry[64], g_chr, 0x804A7E38);
MMX_BSS(chr_info[64], g_chrInfo, 0x804A8838);
MMX_BSS(MdlEntry[16], g_scl, 0x80514E48);
MMX_BSS(MdlEntry[16][16], g_scm, 0x805150C8);
MMX_BSS(KaiwaEntry[8], g_kaiwa, 0x8051A2A8);
MMX_BSS(MesEntry[16], g_mes, 0x8051A5E0);
MMX_BSS(MesEntry[16], g_dic, 0x8051C7B0);
MMX_BSS(u8*[32], g_clp, 0x8051D98C);
MMX_BSS(u8*, g_sclBase, 0x805ABC98);
MMX_BSS(u8*, g_scmBase, 0x805ABC9C);
MMX_BSS(u8*, g_gimmickData, 0x805ABCA0);
MMX_BSS(u8*, g_camInfo, 0x805ABCA4);
MMX_BSS(s32, g_camInfoCount, 0x805ABCA8);
MMX_BSS(u8*, g_enemyDat, 0x805ABCAC);
MMX_BSS(s32, g_enemyDatCount, 0x805ABCB0);
MMX_BSS(s32, g_enemyDat2, 0x805ABCB4);
MMX_BSS(u8*, g_encTable, 0x8051C918);
MMX_BSS(u8*, g_encData, 0x8051C91C);
MMX_BSS(s32, g_encCount, 0x8051C920);

// ------------------------------------------------------------ camera state

MMX_BSS(MATRIX, g_camera, 0x804A40A0);
MMX_BSS(MATRIX, g_view, 0x804A40D0);
MMX_BSS(VECTOR3D, g_camPos, 0x804A4100);
MMX_BSS(f32, g_persp, 0x804A410C);
MMX_BSS(MATRIX, g_winView, 0x804A4110);
MMX_BSS(f32, g_winPersp, 0x804A4140);
MMX_BSS(s16, g_toonLightWorld, 0x804A4154);
MMX_BSS(VECTOR3D, g_toonLight, 0x804A4158);
MMX_BSS(MATRIX, g_shadowCam, 0x804A4164);
MMX_BSS(VECTOR3D, g_shadowPos, 0x804A41C4);
MMX_BSS(MATRIX, g_shadowView, 0x804A4194);
MMX_BSS(MATRIX, g_battleShadow, 0x804A41DC);
MMX_BSS(f32, g_shadowScale, 0x804A41D8);
MMX_BSS(s32, g_debugFont, 0x805ABC40);
MMX_BSS(s32, g_shadowMode, 0x805ABC44);
MMX_BSS(s32, g_blur, 0x805ABC48);
MMX_BSS(s32, g_glare, 0x805ABC4C);
MMX_BSS(s32, g_fxEnable, 0x805ABC50);
MMX_BSS(s32, g_lensFlare, 0x805ABC54);
MMX_BSS(s32, g_fogEnable, 0x805ABC58);
MMX_BSS(f32, g_bg3dProjection, 0x805ABC5C);

// -------------------------------------------------------------------- text

MMX_BSS(u16[100][21], g_strings, 0x8051C924);

s32 sjis_to_glyph(u16 sjis);
s32 glyph_width(s32 glyph, s32 size);

void set_string(s32 index, const u8* sjis);
void set_string_dic(s32 index, s32 dic, s32 entry);
void disp_dic2(s16 x, s16 y, s32 dic, s32 entry, s32 color, s32 a6, s32 prio, s32 w, s32 h);
void disp_dic(s16 x, s16 y, s32 dic, s32 entry, s32 color, s32 a6, s32 prio);
u16 get_dic2(s16 dic, s16 entry);
u8* get_dic(s16 dic, s16 entry, s16* count);
// port: one line of text codes in one draw command (port_text.h builds the codes): characters (their
// colour bits are ignored: `color` and the colour codes decide), 0x8B00 / 0x8C00 half and full width
// space, 0x83nn colour nn, 0x8400 back to `color`; other controls are skipped. The codes are read
// when the frame is drawn, so they must stay where they are until then (static storage).
void disp_codes2(s16 x, s16 y, const u16* codes, s16 count, s16 color, s16 alpha, s16 prio, s16 w, s16 h);
// port: the width in pixels of such a line in the font of `size` (24 or 16) pixels.
s32 codes_width(const u16* codes, s32 count, s32 size);
void* make_tag2(s16 x, s16 y, s16 lineStep, s16 centerX, s16 centerY, u64 mesId, s16 index, s16 size);
void disp_mes2(s16 x, s16 y, u64 mesId, s16 index, s16 color, s16 a6, s16 prio, s16 w, s16 h);
void disp_mes(s16 x, s16 y, u64 mesId, s16 index, s16 color, s16 a6, s16 prio);
void print_mes2(s16 x, s16 y, s16 lineStep, s16 centerX, s16 centerY, u64 mesId, s16 index, s16 prio);
void print_mes2_dummy(s16 x, s16 y, s16 lineStep, s16 centerX, s16 centerY, u64 mesId, s16 index, s16 prio);
// Message printer state (paging, typewriter timing).
struct PRINT_INFO {
    s16 x, y, lineStep, centerX, centerY;  // +0..+8
    s16 w10;                               // +10
    s16 timer;                             // +12
    s16 wait;                              // +14
    s16 page;                              // +16
    s16 w18;                               // +18
    s16 shown;                             // +20 glyphs shown (-1 all, -2 page done, -3 end)
    s16 next;                              // +22
};
static_assert(sizeof(PRINT_INFO) == 24);
s32 print_mes(PRINT_INFO* info, u64 mesId, s16 index, s16 prio);
u8* get_mes_info(u64 mesId, s16 index);
void init_mes();
void draw_moji2(s16 x, s16 y, u16 code, s16 alpha, s16 w, s16 h);
void print_number_font3(s16 x, s16 y, const char* s, s16 color, s16 alpha, s16 prio, s16 w, s16 h);
void print_number_font(s16 x, s16 y, const char* s, s16 color, s16 prio);
void print_font2(s16 x, s16 y, const char* sjis, s16 color, s16 alpha, s16 prio);
void print_font(s16 x, s16 y, const char* sjis, s16 color, s16 prio);
void print_kaiwa_line(PRINT_INFO* info, u64 id, s16 kaiwa, s16 line, s16 color, s16 prio);
s16 get_kaiwa_info(u64 id, s16 kaiwa, s16* a3, s16* a4, s16* a5, char** name);
u64 get_kaiwa_id(s16 index);
void init_kaiwa();
void init_dic();
void init_string();
void print_dfont(s16 x, s16 y, const char* s, u32 color, s32 blend, s16 prio);
char* make_str(const char* fmt, ...);
template <typename A0, typename... A>
inline char* make_str(const char* fmt, A0 a0, A... args) {
    return static_cast<char* (*)(const char*, ...)>(&make_str)(fmt, va_value(a0), va_value(args)...);
}
char* sgets(char* dst, char* src, char* start, u32 size);

// ------------------------------------------------------------- collision

struct CLG_RECT {
    s32 disabled;   // +0 (1 = ignore, 2 = does not block the camera)
    s32 hit;        // +4
    f32 x0, y0;     // +8, +12
    f32 x1, y1;     // +16, +20
};
struct CLG_CIRCLE {
    s32 w0;         // +0
    s32 hit;        // +4
    f32 x, z;       // +8, +12
    f32 r;          // +16
};
MMX_BSS(CLG_CIRCLE* [48], g_clgCircles, 0x8051A1A8);
MMX_BSS(CLG_RECT* [48], g_clgRects, 0x8051A0E8);

// Stage collision (arc chunk 7): a 32x32 grid of 8000-unit cells over
// [-128000, 128000] with wall segments and floor triangles (BE data).
struct CollisionData {
    u8* grid;       // 8 bytes per cell: wallStart, floorStart, wallCount, floorCount
    u8* wallIdx;    // s16 wall indices
    u8* floorIdx;   // s16 floor indices
    u8* walls;      // 16 bytes: x, z, length, s16 angle
    u8* floors;     // 68 bytes: s16 attr, 3 vertices, normal, 3 colors, d
    s16 w20, w22, w24, w26, w28;
};
MMX_BSS(CollisionData, g_collision, 0x8051A0C8);
f32 normal_clip(f32 x0, f32 z0, f32 x1, f32 z1, f32 x, f32 z);
s32 clg_circle_check(f32* x, f32* z, f32 r);
s32 clg_floor_check(f32 x, f32 z, f32* y, s16* attr, u32* color);
u32 get_floor_color(f32 x, f32 z, const u8* floor);
s32 clg_wall_check(f32* x, f32* z, f32 r);
s32 clg_wall_check3(f32 x, f32 y, f32 z, s16 angle, f32 dist, f32* free);
void remove_clg_circle(CLG_CIRCLE* c);
void entry_clg_circle(CLG_CIRCLE* c);
void clear_clg_circle();
void init_clg_circle();
s32 clg_rect_check(f32* x, f32* y, f32 r);
void remove_clg_rect(CLG_RECT* r);
void entry_clg_rect(CLG_RECT* r);
void clear_clg_rect();
void init_clg_rect();
void set_clg_color(u8 r, u8 g, u8 b);
void init_clg();

// ------------------------------------------------------------- drawing

void disp_free_circle(MATRIX* m, f32 scale, u32 c0, u32 c1, u32 c2, u32 c3, s32 blend);
void init_lens();
void disp_sprite3d3(f32 x, f32 y, f32 z, s16 offset, f32 size, f32 aspect, u32 c0, u32 c1, u32 c2, u32 c3, s32 blend);
void disp_sprite3d2(f32 x, f32 y, f32 z, s16 a4, s16 a5, s16 pattern, s16 a7, f32 a8, f32 a9, u32 color);
void disp_sprite3d(f32 x, f32 y, f32 z, s16 rot, f32 size, s16 cell, u32 color, s32 blend);
void init_sprite3d();
void disp_scm(s16 group, s16 index);
void init_scm();
void disp_scl(s16 index);
void init_scl();
void set_bone(chr_info* info);
u8* get_bone(chr_info* info);
void do_chr_anim(chr_info* info);
void set_chr_anim(chr_info* info);
chr_info* alloc_chr_info(u64 id);
void clear_chr_info();
u64 get_chr_id(s16 index);
void init_chr();
void set_toon_texture(u64 objId, u64 texId);
void reset_toon_texture();
struct EOB_EXTRA_COM;
void disp_eob_extra(MATRIX* world, MATRIX* bones, u64 id, u32 color, s32 blend, s32 mode, u8* extra);
void disp_eob(MATRIX* world, MATRIX* bones, u64 id, u32 color, s32 blend, s32 mode);
void disp_selecteob(MATRIX* world, MATRIX* bones, MATRIX* bind, u64 id, u32 color, s32 blend, s32 mode);
s32 disp_facial(MATRIX* m, u64 id, const char* tex, u32 color, s32 blend, s32 mode);
void facial_proc();
void entry_facial(u64 id, s16 pattern);
void clear_facial();
f32 get_clp_pat(s16 clip, s16 frame, s16* p0, s16* q0, s16* r0, s16* p1, s16* q1, s16* r1, f32* t, f32* w);
u32 set_rgba(u32 color, s16 percent);
u32 set_rgba2(u32 color, s16 percent);
void init_eob();
void init_emd();
void disp_obj2(MATRIX* m, u64 id, s16 a3, s16 a4, s16 a5, s16 a6, s16 a7, s16 a8, f32 a9, f32 a10, u32 color, s32 blend, s32 mode);
void disp_obj(MATRIX* m, u64 id, u32 color, s32 blend, s32 mode);
u64 get_obj_id(s16 index);
void init_obj();
void disp_mdl3(MATRIX* m, u64 id, u32 color, s32 blend, s32 a5, s32 a6, s32 a7);
void disp_mdl2_billboard(MATRIX* m, u64 id, u32 color, s32 a4, s32 blend, s32 a6, f32 a7, f32 a8, s16 a9);
void trans_matrix2(f32 x, f32 y, f32 z, MATRIX* m);
void disp_mdl2(MATRIX* m, u64 id, u32 color, s32 a4, s32 blend, s32 a6, f32 a7, f32 a8, s16 a9);
void disp_mdl_gyogan(MATRIX* m, u64 id);
void disp_mdl(MATRIX* m, u64 id, s32 mode, s32 shadow, s32 prio);
MdlEntry* get_mdl_array(u64 id);
u64 get_mdl_id(s16 index);
void init_mdl();
void flash_proc();
void init_flash();
void fade_proc();
s32 check_fade();
void set_fade_out2();
void set_fade_in2();
void set_fade_out_fast();
void set_fade_out();
void set_fade_in_fast();
void set_fade_in();
s32 get_fade_alpha();
void set_fade_shape(s16 shape);
void set_fade_prio(s16 prio);
void set_fade_color(u8 r, u8 g, u8 b);

// Battle data chunks: enemy stats (880 bytes each), battle cameras and
// encounter tables (arc data, BE).
// The original copies the table's two BE words to the caller's stack and
// the callers read them back as one u64 (the battle background's name2id
// value: high word first). Keeping it as a u64 gives the callers the same
// value on a little-endian host; the data pointer stays at +8.
struct ENC_INFO {
    u64 back;
    u8* data;
};
u8* get_enemy_dat(s32 index);
u8* get_cam_info(s32 index);
s32 get_enc_info(s32 index, ENC_INFO* out);
s32 get_enc_cnt();
void init_fade();
MMX_BSS(s32, g_flashMode, 0x805ABC88);
MMX_BSS(s32, g_flashValue, 0x805ABC8C);
void do_blur();

struct SEQ_INFO {
    u8* seq;     // +0  original sequence data
    s16 frame;   // +4
    s16 end;     // +6
    s16 time;    // +8
    s16 v[7];    // +10..+22 current values
};
void do_seq3(SEQ_INFO* s);
void do_seq2(SEQ_INFO* s);
void do_seq(SEQ_INFO* s);
void set_seq3(u8* seq, SEQ_INFO* s);
void set_seq2(u8* seq, SEQ_INFO* s);
void set_seq(u8* seq, SEQ_INFO* s);

void disp_section();
void disp_free_polyline(LINE* lines, s16 count, MATRIX* m, s16 width, s32 z, s32 blend);
void disp_free_line(LINE* lines, s16 count, s16 width, s32 blend, s16 prio);
void disp_free_poly(POLY_DIRECT* v, s16 count, MATRIX* m, u64 tex, s32 cull, s32 z, s32 blend);
void disp_free_sprite(POLY_DIRECT* v, s16 count, u64 tex, s32 blend, s16 prio);
void disp_panel2(s16 x, s16 y, s16 w, s16 h, s16 u, s16 v, f32 z, s32 blend, u32 color, u64 tex, f32 t0, f32 t1, s16 prio);
void disp_panel(s16 x, s16 y, s16 w, s16 h, u32 color, s32 blend, s16 prio);
struct SPPAT2_TBL;
void disp_sprite2(s16 x, s16 y, SPPAT2_TBL* tbl, u32 color, s32 blend, s16 prio);
void disp_sprite(s16 x, s16 y, s16 pattern, u32 color, s32 blend, s16 prio, RECT* clip);
void set_bg3d_projection(f32 v);
void fog_disable();
void lens_flare_on();
void set_blur();
void set_anten(f32 v, s16 a2);
void set_focus(s16 a1, f32 v);
void set_battle_shadow(VECTOR3D* eye, VECTOR3D* target);
void set_shadow(f32 x, f32 y, f32 z, s16 rx, s16 ry, f32 scale);
void set_win_camera(MATRIX* m, f32 persp);
void set_camera(MATRIX* m, f32 persp);
void shake_camera(s16 index);
void init_sub();

// ---------------------------------------------------------------- archives

MMX_BSS(u8*[32], g_arcBase, 0x804A3A20);
MMX_BSS(s16[32][24], g_arcCount, 0x804A3AA0);

void set_arc();
u8* alloc_arc_memory(s32 level, s32 size);
s32 arc_sync(s32 wait);
void load_arc(s16 list);
void make_arc_tbl(s16 index, s16 level, const char* name);
s32 get_arc_size(s16 level);
s16 get_arc_index(s16 level, s16 type, s16* first, s16* last);
void init_arc();

// Texture offsets for animated materials (scl_efc.o).
