// Effect functions reconstructed by hand (the draft translation could not
// express them); work/tools/gen_module.py skips the addresses listed here.
#include "game/efc/efc.h"

#include "game/field.h"
#include "game/game.h"
#include "game/gimmick.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/snd/snd.h"
#include "platform/gx/gx.h"

#include <cstdint>
#include <cstdlib>
#include <initializer_list>

// 8017D950 draw_part__FPvsi12_GXTexOffset
// Draws a linked list of particles (+0 position, +12 velocity, +34 texture
// cell, +36 colour, +44 point size, +60 next) as points, velocity streaks
// or textured point sprites. The original wrote the vertices straight into
// the GX write-gather pipe.
f32 draw_part(u8* list, s16 count, s32 mode, s32 texOffset) {
    f32 cells = 16.0f;
    switch (texOffset) {
    case 5: cells = 1.0f; break;
    case 4: cells = 2.0f; break;
    case 3: cells = 4.0f; break;
    case 2: cells = 8.0f; break;
    case 1: cells = 16.0f; break;
    default: break;
    }
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(11, 1);
    GXSetVtxDesc(13, 1);
    u8* p = list;
    if (mode == 0) {
        for (s32 i = 0; i < count; ++i, p = mem<u32>(p + 60)) {
            GXBegin(0xB8, 0, 1);
            GXPosition3f32(mem<f32>(p), mem<f32>(p + 4), mem<f32>(p + 8));
            GXColor1u32(mem<u32>(p + 36));
            GXTexCoord2f32(0.5f, 0.5f);
            GXEnd();
        }
    } else if (mode == 1) {
        for (s32 i = 0; i < count; ++i, p = mem<u32>(p + 60)) {
            const f32 x = mem<f32>(p), y = mem<f32>(p + 4), z = mem<f32>(p + 8);
            const f32 vx = mem<f32>(p + 12), vy = mem<f32>(p + 16), vz = mem<f32>(p + 20);
            GXBegin(0xA8, 0, 2);
            // the original's fnmsubs/fmadds, y with the constant -2
            GXPosition3f32(ppc_fnmsubs(2.0f, vx, x), ppc_fnmsubs(-2.0f, vy, y), ppc_fnmsubs(2.0f, vz, z));
            GXColor1u32(mem<u32>(p + 36));
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(ppc_fmadds(2.0f, vx, x), ppc_fmadds(-2.0f, vy, y), ppc_fmadds(2.0f, vz, z));
            GXColor1u32(mem<u32>(p + 36));
            GXTexCoord2f32(0.0f, 1.0f);
            GXEnd();
        }
    } else if (mode == 2) {
        GXEnableTexOffsets(0, 0, 1);
        const s16 n = static_cast<s16>(static_cast<s32>(cells));
        for (s32 i = 0; i < count; ++i, p = mem<u32>(p + 60)) {
            const s16 cell = mem<s16>(p + 34);
            GXSetPointSize(static_cast<u8>(mem<s16>(p + 44)), texOffset);
            GXBegin(0xB8, 0, 1);
            GXPosition3f32(mem<f32>(p), mem<f32>(p + 4), mem<f32>(p + 8));
            GXColor1u32(mem<u32>(p + 36));
            GXTexCoord2f32(ppc_fdivs(static_cast<f32>(cell % n), cells), ppc_fdivs(static_cast<f32>(cell / n), cells));
            GXEnd();
        }
    }
    return 0.0f;
}

// 801C2D84 eparts282_move__FP7task_st
// Ten sparks burst out in a ring, slow down and are drawn as sprites.
void eparts282_move(task_st* t) {
    u8* w = &t->at<u8>(24);
    auto fl = [&](s32 i) -> MemRef<f32> { return at<f32>(w, 4 * i); };
    const u8* table = gc<u8>(0x803C2D68);  // ESET_WORK entries, 20 bytes
    if (!g_pauseCount) {
        if (w[0] == 1) {
            for (s32 i = 0; i < 10; ++i) {
                fl(8 + i) = ppc_fadds(fl(8 + i), fl(46 + i));
                fl(28 + i) = ppc_fadds(fl(28 + i), fl(66 + i));
                fl(46 + i) = ppc_fmuls(fl(46 + i), 0.95f);
                fl(66 + i) = ppc_fmuls(fl(66 + i), 0.95f);
            }
            do_seq2(reinterpret_cast<SEQ_INFO*>(w + 340));
            if (at<u16>(w, 346)) {
                kill_task(t);
                return;
            }
        } else if (w[0] == 0) {
            at<s16>(w, 336) = get_set_no(const_cast<u8*>(table), at<s16>(w, 16));
            at<s16>(w, 328) = static_cast<s16>(
                static_cast<s32>(ppc_fadds(0.8f, ppc_fdivs(static_cast<f32>(game_rand() % 40), 100.0f))));
            fl(38) = 2.0f;
            for (s32 i = 0; i < 10; ++i) {
                fl(8 + i) = fl(5);
                fl(18 + i) = fl(6);
                fl(28 + i) = fl(7);
                // 65536 * (36 * i) in singles, then a double fdiv by 360.0
                s16 angle = static_cast<s16>(
                    static_cast<s32>(static_cast<f64>(ppc_fmuls(65536.0f, ppc_fmuls(36.0f, static_cast<f32>(i)))) / 360.0));
                at<s16>(w, 304 + 2 * i) = angle;
                fl(46 + i) = ppc_fmuls(ppc_fmuls(100.0f, fl(38)), get_cos(angle));
                fl(66 + i) = ppc_fmuls(ppc_fmuls(100.0f, fl(38)), get_sin(angle));
            }
            if (game_rand() & 1)
                at<s16>(w, 328) = static_cast<s16>(static_cast<s32>(ppc_fmuls(static_cast<f32>(at<s16>(w, 328)), -1.0f)));
            set_seq2(mem<u32>(table + 20 * at<s16>(w, 336) + 8), reinterpret_cast<SEQ_INFO*>(w + 340));
            ++w[0];
        }
    }
    if (!w[0]) return;
    const u8* entry = table + 20 * at<s16>(w, 336);
    const f32 scale = fl(38);
    const f32 sy = ppc_fdivs(static_cast<f32>(at<s16>(w, 354)), 100.0f);
    const f32 sx = ppc_fdivs(static_cast<f32>(at<s16>(w, 352)), 100.0f);
    const u32 color = set_rgba(mem<u32>(entry + 4), at<s16>(w, 358));
    for (s32 i = 0; i < 10; ++i) {
        // y = -(100 * sy * scale - y_i): fmuls then fnmsubs
        disp_sprite3d2(fl(8 + i), ppc_fnmsubs(ppc_fmuls(100.0f, sy), scale, fl(18 + i)), fl(28 + i), 0, 0,
                       mem<s16>(entry + 2), at<s16>(w, 350), ppc_fmuls(sx, scale), ppc_fmuls(sy, scale), color);
    }
}

namespace {
// Common part of make_efc/make_eparts: an effect task from the effect table
// (original code addresses, resolved by the task loop) with its position,
// scale, caller flag words and an optional matrix to follow.
task_st* start_effect(s16 id, u32 fn, void* matrix, void* a, void* b, task_st* parent, f32 x, f32 y, f32 z,
                      f32 scale, u32 prio) {
    task_st* t = make_task(nullptr, parent, prio);
    if (!t) return nullptr;
    t->func = reinterpret_cast<TaskFunc>(static_cast<std::uintptr_t>(fn));
    u8* w = &t->at<u8>(24);
    init_efc_work(w);
    at<s16>(w, 16) = id;
    at<f32>(w, 20) = x;
    at<f32>(w, 24) = y;
    at<f32>(w, 28) = z;
    at<f32>(w, 32) = scale;
    at<u32>(w, 172) = P(a);
    at<u32>(w, 176) = P(b);
    if (matrix) {
        auto* m = static_cast<u8*>(matrix);
        for (s32 i = 0; i < 12; ++i) at<u32>(w, 112 + 4 * i) = mem<u32>(m + 4 * i);
        at<u32>(w, 160) = P(m);
    } else {
        unit_matrix(reinterpret_cast<MATRIX*>(w + 112));
        at<u32>(w, 160) = P(w + 112);
    }
    return t;
}
}  // namespace

// 801759F8 make_efc (sub_801759F8)
// Starts effect `id` at x/y/z with a scale, optionally attached to a matrix;
// a/b are the caller's flag words.
s32 make_efc(s16 id, void* matrix, void* a, void* b, task_st* parent, f32 x, f32 y, f32 z, f32 scale) {
    if (id < 0) return 0;
    const u32 fn = mem<u32>(0x8037D590u + 4u * static_cast<u32>(id));
    if (fn) start_effect(id, fn, matrix, a, b, parent, x, y, z, scale, 0x24291000u);
    return 0;
}

// 801756EC make_eparts__FsffffP6MATRIXPiPvP7task_st
// Effect parts (ids from 550 on), only while enough tasks are free.
void make_eparts(s16 id, f32 x, f32 y, f32 z, f32 scale, void* matrix, s32* a, void* b, task_st* parent) {
    if (get_task_count() <= 20 || id - 550 < 0) return;
    const u32 fn = mem<u32>(0x8037D590u + 4u * static_cast<u32>(id));
    if (fn) start_effect(id, fn, matrix, a, b, parent, x, y, z, scale, 0x24298000u);
}

// 80175B84 make_part_effect (sub_80175B84)
// Runs a part effect script; registered in the part effect list.
s32 make_part_effect(u8* info, task_st* parent) {
    task_st* t = make_task(reinterpret_cast<TaskFunc>(resolve_fn(0x80175B38u)), parent, 0x24290000u);
    t->at<u32>(40) = P(info);
    t->at<u16>(44) = 0;
    t->at<u32>(32) = 0;
    t->at<u8>(24) = 0;
    s32 n = G<s32>(0x805ABE3C)++;
    (&G<s32>(0x80564E48))[n] = P(&t->at<u8>(24));
    return P(&G<s32>(0x80564E48));
}

namespace {
struct RingPoint {
    s32 angle;
    u32 cosAddr, sinAddr;
};
}  // namespace

// 80158900 __sinit_ef177_cpp
// 801A34DC __sinit_ef449_cpp
// Static initializers of ef177/ef449: points on rings in their effect
// sequence tables (DOL data), computed at startup.
void efc_static_init() {
    // __sinit_ef177_cpp
    for (const auto& e : std::initializer_list<RingPoint>{
             {54613, 0x8036C054u, 0x8036C058u},
             {57344, 0x8036C064u, 0x8036C068u},
             {60074, 0x8036C074u, 0x8036C078u},
             {62805, 0x8036C084u, 0x8036C088u},
             {0, 0x8036C094u, 0x8036C098u},
             {2730, 0x8036C0A4u, 0x8036C0A8u},
             {5461, 0x8036C0B4u, 0x8036C0B8u},
             {8192, 0x8036C0C4u, 0x8036C0C8u},
             {10922, 0x8036C0D4u, 0x8036C0D8u},
             {54613, 0x8036C124u, 0x8036C128u},
             {54613, 0x8036C134u, 0x8036C138u},
             {60074, 0x8036C144u, 0x8036C148u},
             {0, 0x8036C154u, 0x8036C158u},
             {5461, 0x8036C164u, 0x8036C168u},
             {10922, 0x8036C174u, 0x8036C178u},
         }) {
        mem<s16>(e.cosAddr) = static_cast<s16>(static_cast<s32>(ppc_fmuls(6000.0f, get_cos(static_cast<s16>(e.angle)))));
        mem<s16>(e.sinAddr) = static_cast<s16>(static_cast<s32>(ppc_fmuls(6000.0f, get_sin(static_cast<s16>(e.angle)))));
    }
    // __sinit_ef449_cpp
    for (const auto& e : std::initializer_list<RingPoint>{
             {38229, 0x803ACFFCu, 0x803AD000u},
             {38229, 0x803AD00Cu, 0x803AD010u},
             {49152, 0x803AD04Cu, 0x803AD050u},
             {49152, 0x803AD05Cu, 0x803AD060u},
             {60074, 0x803AD09Cu, 0x803AD0A0u},
             {60074, 0x803AD0ACu, 0x803AD0B0u},
             {5461, 0x803AD0ECu, 0x803AD0F0u},
             {5461, 0x803AD0FCu, 0x803AD100u},
             {16384, 0x803AD13Cu, 0x803AD140u},
             {16384, 0x803AD14Cu, 0x803AD150u},
             {27306, 0x803AD18Cu, 0x803AD190u},
             {27306, 0x803AD19Cu, 0x803AD1A0u},
         }) {
        mem<s16>(e.cosAddr) = static_cast<s16>(static_cast<s32>(ppc_fmuls(2000.0f, get_cos(static_cast<s16>(e.angle)))));
        mem<s16>(e.sinAddr) = static_cast<s16>(static_cast<s32>(ppc_fmuls(2000.0f, get_sin(static_cast<s16>(e.angle)))));
    }
}

// 80165284 lens_flare__Fv
// The lens flare of efc_lens_flare.o (the draft translation, moved here for the port's native
// widescreen range: the sun counts as on screen in the side columns of the wider view as well).
s32 lens_flare() {
    alignas(8) u8 frame_[2560] = {};  // original stack layout
    u8 (&v34)[28] = *reinterpret_cast<u8 (*)[28]>(frame_ + 8);
    u8 (&v35)[24] = *reinterpret_cast<u8 (*)[24]>(frame_ + 36);
    MATRIX (&v36)[52] = *reinterpret_cast<MATRIX (*)[52]>(frame_ + 60);
    s32& v38 = *reinterpret_cast<s32*>(frame_ + 116);
    s32& v40 = *reinterpret_cast<s32*>(frame_ + 124);
    s32& v42 = *reinterpret_cast<s32*>(frame_ + 132);
    s32& v44 = *reinterpret_cast<s32*>(frame_ + 140);
    f64& v45 = *reinterpret_cast<f64*>(frame_ + 144);
    f64& v46 = *reinterpret_cast<f64*>(frame_ + 152);
    s32 result = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f32* v14 = nullptr;
    u16* v15 = nullptr;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    s32 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    s32 v25 = 0;
    f32* v26 = nullptr;
    s16* v27 = nullptr;
    s32 v28 = 0;
    s16 v29 = 0;
    f64 v30 = 0;

  result = (s32)&g_frameCount;
  if ( !g_gameDisp2 )
  {
    if ( !g_pauseCount )
    {
      v4 = G<f32>(0x80564060);
      v5 = G<f32>(0x8056405C);
      v6 = G<f32>(0x80564058);
      set_projection(g_persp);
      GXGetProjectionv(P(v34));
      GXGetViewportv(P(v35));
      unit_matrix(P(v36));
      mul_matrix(P(&G<u8>(0x804A40D0)), P(v36), P(v36));
      GXProject(v6, v5, v4, reinterpret_cast<const float(*)[4]>(v36), reinterpret_cast<const f32*>(v34), reinterpret_cast<const f32*>(v35), reinterpret_cast<f32*>(&G<f32>(0x80564064)), reinterpret_cast<f32*>(&G<f32>(0x80564068)), reinterpret_cast<f32*>(&G<f32>(0x8056406C)));
      set_projection(0.0f);
      v7 = G<f32>(0x80564064);
      G<u8>(0x805640A0) = 0;
      G<u8>(0x805640A1) = 0;
      // (port, native widescreen: the sun shines from the side columns as well, gx.h; the flare's
      // sprites are drawn unclipped there, draw_section)
      const f32 wsOff = gx_ws_on() ? gx_ws_off() : 0.0f;
      if ( (f32)(1.0f - wsOff) < (f64)G<f32>(0x80564064) && v7 < (f32)(638.0f + wsOff) )
      {
        v8 = G<f32>(0x80564068);
        if ( 1.0f < (f64)G<f32>(0x80564068) && v8 < 446.0f )
        {
          G<f32>(0x805ABE2C) = 1.0f;
          v38 = (s32)v7;
          v40 = (s32)v8;
          GXPeekZ((s32)v7, (s32)v8, P(&G<s32>(0x8056409C)));
          if ( (u32)G<s32>(0x8056409C) >= 0xFF0000 )
          {
            G<u8>(0x805640A0) = 1;
            G<u8>(0x805640A1) = 1;
            G<s16>(0x80564098) += 30;
            if ( G<s16>(0x80564098) > 255 )
              G<s16>(0x80564098) = 255;
          }
          else
          {
            G<u8>(0x805640A0) = 0;
            G<u8>(0x805640A1) = 0;
          }
        }
      }
      v9 = (f32)(223.0f - G<f32>(0x80564068));
      if ( v9 < 0.0f )
        v10 = -v9;
      else
        v10 = (f32)(223.0f - G<f32>(0x80564068));
      if ( v9 < 0.0f )
        v9 = -v9;
      v11 = (f32)(319.0f - G<f32>(0x80564064));
      if ( v11 < 0.0f )
        v12 = -v11;
      else
        v12 = (f32)(319.0f - G<f32>(0x80564064));
      if ( v11 < 0.0f )
        v11 = -v11;
      v13 = (f32)ppc_fmadds((f32)v11, (f32)v12, (f32)((f32)v9 * (f32)v10));
      v14 = P((f32*)(gc<u8>(0x80374FD8)));
      v15 = P(&G<u8>(0x80564048));
      v16 = 320.0f;
      G<f32>(0x805ABE20) = v13;
      G<f32>(0x805ABE24) = 151490.0f;
      v18 = 100.0f;
      v19 = 224.0f;
      G<f32>(0x805ABE28) = ppc_fnmsubs(0.4f, (f32)((f32)v13 / 151490.0f), 1.2f);
      v17 = 2.0f;
      v20 = 3;
      do
      {
        v21 = (f32)((f32)v17 * mem<f32>(v14 + (1)));
        v22 = (f32)((f32)v17 * mem<f32>(v14 + (4)));
        v23 = (f32)((f32)v17 * mem<f32>(v14 + (7)));
        v24 = (f32)(G<f32>(0x80564064) + (f32)((f32)((f32)((f32)v16 - G<f32>(0x80564064)) * (f32)((f32)v17 * mem<f32>(v14 + (1)))) / (f32)v18));
        v14 += 9;
        v40 = (s32)v24;
        mem<u16>(v15 + (22)) = P((s32)v24);
        v38 = (s32)(f32)(G<f32>(0x80564068) + (f32)((f32)((f32)((f32)v19 - G<f32>(0x80564068)) * (f32)v21) / (f32)v18));
        mem<u16>(v15 + (31)) = P(v38);
        v42 = (s32)(f32)(G<f32>(0x80564064) + (f32)((f32)((f32)((f32)v16 - G<f32>(0x80564064)) * (f32)v22) / (f32)v18));
        mem<u16>(v15 + (23)) = P(v42);
        v44 = (s32)(f32)(G<f32>(0x80564068) + (f32)((f32)((f32)((f32)v19 - G<f32>(0x80564068)) * (f32)v22) / (f32)v18));
        mem<u16>(v15 + (32)) = P(v44);
        v45 = (s32)(f32)(G<f32>(0x80564064) + (f32)((f32)((f32)((f32)v16 - G<f32>(0x80564064)) * (f32)v23) / (f32)v18));
        mem<u16>(v15 + (24)) = P((u16)(s64)(v45));
        v46 = (s32)(f32)(G<f32>(0x80564068) + (f32)((f32)((f32)((f32)v19 - G<f32>(0x80564068)) * (f32)v23) / (f32)v18));
        mem<u16>(v15 + (33)) = P((u16)(s64)(v46));
        v15 += 3;
        --v20;
      }
      while ( v20 );
      if ( !G<u8>(0x805640A1) )
      {
        G<s16>(0x80564098) -= 13;
        if ( G<s16>(0x80564098) < 0 )
          G<s16>(0x80564098) = 0;
      }
    }
    result = (s32)&G<u8>(0x80560000);
    if ( G<f32>(0x8056406C) < (f64)1.0f )
    {
      if ( G<u8>(0x805640A0) )
      {
        v46 = (s32)(f32)(255.0f * G<f32>(0x805ABE2C));
        draw_sprite_custom( G<f32>(0x80564064), G<f32>(0x80564068), (f32)(mem<f32>(gc<u8>(0x8037504C)) * G<f32>(0x805ABE2C)), mem<s32>(gc<u8>(0x80375044)), (u8)(s64)(v46) | ((u32)(s64)(v46) << 8) & 0xFF00 | ((u32)(s64)(v46) << 24) | ((u32)(s64)(v46) << 16) & 0xFF0000, 20);
      }
      v25 = 0;
      v26 = P((f32*)(gc<u8>(0x80374FD8)));
      v27 = P((s16*)&G<u8>(0x80564048));
      do
      {
        v28 = mem<s16>(v27 + (31));
        v46 = mem<s16>(v27 + (22)) ^ 0x80000000;
        v29 = mem<u32>(v26);
        v45 = v28 ^ 0x80000000;
        if ( v25 )
        {
          v30 = mem<f32>(v26 + (2));
          result = draw_sprite_custom( (f32)((f64)(s32)(((u32)(s64)(v46)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v45)) ^ 0x80000000)), v30, v29, (u8)G<s16>(0x80564098) | (G<s16>(0x80564098) << 8) & 0xFF00 | (G<s16>(0x80564098) << 24) | (G<s16>(0x80564098) << 16) & 0xFF0000, 20);
        }
        else
        {
          result = draw_sprite_custom( (f32)((f64)(s32)(((u32)(s64)(v46)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v45)) ^ 0x80000000)), (f32)(G<f32>(0x805ABE28) * mem<f32>(v26 + (2))), v29, (u8)G<s16>(0x80564098) | (G<s16>(0x80564098) << 8) & 0xFF00 | (G<s16>(0x80564098) << 24) | (G<s16>(0x80564098) << 16) & 0xFF0000, 20);
        }
        ++v25;
        ++v27;
        v26 += 3;
      }
      while ( v25 < 9 );
    }
  }
  return result;
}

// One corner of a screen quad in game memory, stored through mem<T> (moyamoya's quads are in
// archive memory: big-endian, the byte order draw_poly reads there).
namespace {
void store_corner(POLY_DIRECT* d, f32 x, f32 y, u32 color, f32 u, f32 v) {
    const auto a = reinterpret_cast<std::uintptr_t>(d);
    mem<f32>(a) = x;
    mem<f32>(a + 4) = y;
    mem<f32>(a + 8) = 0.0f;
    mem<u32>(a + 12) = color;
    mem<f32>(a + 16) = u;
    mem<f32>(a + 20) = v;
}
}  // namespace

// 80044388 moyamoya__FP7task_st
// Heat haze over the furnace of stage 5 area 3 (gadget 57): 64 diamonds of the frame copy drift up
// the screen, each showing the diamond 16 pixels smaller (a slight magnification); their alpha
// grows towards the bottom and with the haze level, which rises to 32 while the player stands in
// the gadget's square (x and z, half its y each way) and falls back outside. Work (from +24):
// +0 state, +20/+28 centre x/z, +24 square size, +32 64 x s16 x/y screen positions, +288 64
// rise speeds, +352 the quads (archive memory), +356 the haze level.
// (port: the quads live in archive memory, which the port keeps big-endian. draw_poly read
// POLY_DIRECT natively at first, so the draft translation's big-endian vertices came out as
// denormals near 0 and the haze was never seen; it now reads quads in a big-endian region
// big-endian, and they are stored through mem<T> here like the original's stores.)
void moyamoya(task_st* t) {
    u8* w = &t->at<u8>(24);
    if (w[0] == 1) {
        f32& level = *reinterpret_cast<f32*>(w + 356);
        if (!g_pauseCount) {
            const f32 x = at<f32>(w, 20), size = at<f32>(w, 24), z = at<f32>(w, 28);
            if (check_on((f32)(x - (f32)(size * 0.5f)), (f32)(z - (f32)(size * 0.5f)), (f32)(x + (f32)(size * 0.5f)),
                         (f32)(z + (f32)(size * 0.5f)))) {
                const bool top = (f32)(level + 0.5f) > 32.0;
                level = level + 0.5f;
                if (top) level = 32.0f;
            } else {
                const bool bottom = (f32)(level - 0.5f) < 0.0;
                level = level - 0.5f;
                if (bottom) level = 0.0f;
            }
            for (s32 i = 0; i < 64; ++i) {
                s16& y = *reinterpret_cast<s16*>(w + 34 + 4 * i);
                y = static_cast<s16>(y - w[288 + i]);
                if (y < 74) y = 560;
            }
        }
        auto* q = reinterpret_cast<POLY_DIRECT*>(static_cast<std::uintptr_t>(at<u32>(w, 352)));
        const f32 k = (f32)(level / 486.0f);
        for (s32 i = 0; i < 64; ++i, q += 4) {
            const s32 x = *reinterpret_cast<const s16*>(w + 32 + 4 * i);
            const s32 y = *reinterpret_cast<const s16*>(w + 34 + 4 * i);
            const u32 color = static_cast<u32>(static_cast<s32>((f32)(k * static_cast<f32>(y - 74)))) | 0xFFFFFF00u;
            // top, right, left, bottom (draw_poly draws them as 0, 1, 3, 2)
            store_corner(&q[0], static_cast<f32>(x), static_cast<f32>(y - 112), color, static_cast<f32>(x) / 639.0f,
                         static_cast<f32>(y - 96) / 447.0f);
            store_corner(&q[1], static_cast<f32>(x + 112), static_cast<f32>(y), color,
                         static_cast<f32>(x + 96) / 639.0f, static_cast<f32>(y) / 447.0f);
            store_corner(&q[2], static_cast<f32>(x - 112), static_cast<f32>(y), color,
                         static_cast<f32>(x - 96) / 639.0f, static_cast<f32>(y) / 447.0f);
            store_corner(&q[3], static_cast<f32>(x), static_cast<f32>(y + 112), color, static_cast<f32>(x) / 639.0f,
                         static_cast<f32>(y + 96) / 447.0f);
            if (!g_gameDisp2) disp_free_sprite(q, 1, 123456789, 18, 12);
        }
    } else if (!w[0]) {
        at<u32>(w, 352) = static_cast<u32>(reinterpret_cast<std::uintptr_t>(alloc_arc_memory(g_word21CE++, 6144)));
        for (s32 i = 0; i < 64; ++i) {
            const u32 r = static_cast<u32>(game_rand());
            *reinterpret_cast<s16*>(w + 32 + 4 * i) =
                static_cast<s16>(static_cast<s16>(i * (rol32((r << 26) - (r >> 31), 6) + (r >> 31))) % 640);
            *reinterpret_cast<s16*>(w + 34 + 4 * i) = static_cast<s16>(game_rand() % 486 + 74);
            w[288 + i] = static_cast<u8>(2 * (game_rand() % 3) + 6);
        }
        at<f32>(w, 356) = 0.0f;
        Se_On(0, 502, nullptr);
        ++w[0];
    }
    if (g_pauseCount)
        Se_Change(0, 502, 0, 64, 64);
    else
        Se_Change(0, 502, static_cast<s16>(static_cast<s32>(3.4375 * at<f32>(w, 356))), 64, 64);
}
