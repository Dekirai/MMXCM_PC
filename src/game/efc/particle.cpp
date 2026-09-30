// particle.o: draft translation, see work/tools/dec2cpp.py.
#include "game/efc/efc.h"
#if __has_include("game/battle/battle.h")
#include "game/battle/battle.h"
#endif
#if __has_include("game/efc/efc.h")
#include "game/efc/efc.h"
#endif
#if __has_include("game/menu/menu.h")
#include "game/menu/menu.h"
#endif
#if __has_include("game/snd/snd.h")
#include "game/snd/snd.h"
#endif

#include "game/decl_auto.h"
#include "game/field.h"
#include "game/gimmick.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/subsystems.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

// 8017CFB4 make_particle__FsffffP6MATRIXPiPvP7task_st
void make_particle(s16 a1, f64 a2, f64 a3, f64 a4, f64 a5, u8* a6, s32* a7, u8* a8, task_st* t) {
    u8* result = nullptr;
    s32* v22 = nullptr;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;

  result = P((u8*)make_task(particle, P(t), G<s32>(0x805ABE48)));
  mem<f32>(result + 36) = a2;
  mem<f32>(result + 40) = a3;
  mem<f32>(result + 44) = a4;
  mem<u16>(result + 140) = 0;
  mem<u32>(result + 144) = 0;
  if ( a1 >= 0 )
  {
    mem<u16>(result + 24) = P(a1 - 2574);
    mem<u16>(result + 26) = P(mem<u16>((u32)((gc<u8>(0x80381AC8))) + 2 * (10 * mem<s16>(result + 24) + 3)));
  }
  else
  {
    mem<u16>(result + 24) = 10;
    mem<u16>(result + 26) = P((s32)a5);
  }
  mem<u16>(result + 32) = P(mem<u16>((u32)((gc<u8>(0x80381AC8))) + 2 * (10 * mem<s16>(result + 24))));
  mem<u16>(result + 30) = P(mem<u16>((u32)((gc<u8>(0x80381AC8))) + 2 * (10 * mem<s16>(result + 24) + 1)));
  mem<u16>(result + 34) = P(mem<u16>((u32)((gc<u8>(0x80381AC8))) + 2 * (10 * mem<s16>(result + 24) + 2)));
  mem<u16>(result + 28) = P(mem<u16>((u32)((gc<u8>(0x80381AC8))) + 2 * (10 * mem<s16>(result + 24) + 4)));
  mem<u32>(result + 120) = P(mem<u32>((u32)((gc<u8>(0x80381AC8))) + 4 * (5 * mem<s16>(result + 24) + 3)));
  mem<f32>(result + 48) = mem<f32>((u32)((gc<u8>(0x80381AC8))) + 4 * (5 * mem<s16>(result + 24) + 4));
  mem<u32>(result + 136) = P(mem<s32>(gc<u8>(0x80381A78) + 4 * (4 * mem<s16>(result + 30) + 2)));
  mem<u32>(result + 52) = P(mem<s32>(gc<u8>(0x80381A78) + 4 * (4 * mem<s16>(result + 30) + 3)));
  v22 = P((gc<u8>(0x80381A78) + 4 * (4 * mem<s16>(result + 30))));
  v23 = mem<s32>(v22);
  mem<u32>(result + 132) = P(mem<s32>(v22 + (1)));
  mem<u32>(result + 128) = P(v23);
  mem<u32>(result + 116) = P(a8);
  mem<u32>(result + 104) = P(a6);
  if ( a6 )
  {
    v24 = mem<u32>(a6 + 4);
    mem<u32>(result + 56) = P(mem<u32>(a6));
    mem<u32>(result + 60) = P(v24);
    v25 = mem<u32>(a6 + 12);
    mem<u32>(result + 64) = P(mem<u32>(a6 + 8));
    mem<u32>(result + 68) = P(v25);
    v26 = mem<u32>(a6 + 20);
    mem<u32>(result + 72) = P(mem<u32>(a6 + 16));
    mem<u32>(result + 76) = P(v26);
    v27 = mem<u32>(a6 + 28);
    mem<u32>(result + 80) = P(mem<u32>(a6 + 24));
    mem<u32>(result + 84) = P(v27);
    v28 = mem<u32>(a6 + 36);
    mem<u32>(result + 88) = P(mem<u32>(a6 + 32));
    mem<u32>(result + 92) = P(v28);
    v29 = mem<u32>(a6 + 44);
    mem<u32>(result + 96) = P(mem<u32>(a6 + 40));
    mem<u32>(result + 100) = P(v29);
  }
  mem<u32>(result + 112) = P(a7);
  return;
}

// 8017D204 init_particle__FP7task_sti
void init_particle(task_st* t, s32 a2) {
    s32 v4 = 0;
    u32* v5 = nullptr;
    s32 v6 = 0;
    char* v7 = nullptr;
    s32 v8 = 0;
    char* v9 = nullptr;
    s32 v10 = 0;

  v4 = 0;
  v5 = P(&G<s32>(0x80564E68));
  v6 = 127;
  do
  {
    mem<u32>(v5 + (15)) = P(&(&G<s32>(0x80564E68))[16 * v4 + 16]);
    mem<u32>(v5 + (31)) = P(&(&G<s32>(0x80564E68))[16 * v4 + 32]);
    mem<u32>(v5 + (47)) = P(&(&G<s32>(0x80564E68))[16 * v4 + 48]);
    mem<u32>(v5 + (63)) = P(&(&G<s32>(0x80564E68))[16 * v4 + 64]);
    mem<u32>(v5 + (79)) = P(&(&G<s32>(0x80564E68))[16 * v4 + 80]);
    v7 = P((char*)&(&G<s32>(0x80564E68))[16 * v4 + 96]);
    v8 = (v4 + 7) << 6;
    v4 += 8;
    mem<u32>(v5 + (95)) = P(v7);
    mem<u32>(v5 + (111)) = P((char*)&G<s32>(0x80564E68) + v8);
    mem<u32>(v5 + (127)) = P(&(&G<s32>(0x80564E68))[16 * v4]);
    v5 += 128;
    --v6;
  }
  while ( v6 );
  v9 = P((char*)&(&G<s32>(0x80564E68))[16 * v4]);
  v10 = 1023 - v4;
  if ( v4 < 1023 )
  {
    do
    {
      mem<u32>(reinterpret_cast<u8*>(v9) + 60) = P(&(&G<s32>(0x80564E68))[16 * ++v4]);
      v9 += 64;
      --v10;
    }
    while ( v10 );
  }
  G<s32>(0x805ABE40) = P((s32)&G<s32>(0x80564E68));
  (&G<s32>(0x80564E68))[16 * v4 + 15] = 0;
  G<s32>(0x805ABE48) = P(a2);
  { make_task(particle_sub, P(t), a2 + 1); return; }
}

// 8017D33C particle_sub__FP7task_st
void particle_sub(task_st* t) {
    char* str__FPce = nullptr;

  str__FPce = P((char*)make_str("PART:%6d", G<s16>(0x805ABE44)));
  print_dfont(432, 96, P(str__FPce), 0xFFFFFFFF, 17, 0);
  G<s16>(0x805ABE44) = 0;
  return;
}

// 8017D390 particle__FP7task_st
void particle(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32* v4 = nullptr;
    s32 v5 = 0;
    s16 v6 = 0;
    s32 result = 0;
    bool v8 = 0;
    u16* v9 = nullptr;
    s16 v10 = 0;
    s32 v11 = 0;
    u16* v12 = nullptr;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    u8* v16 = nullptr;

  v2 = P(&t->at<u8>(24));
  v3 = 0;
  v4 = P(&t->at<u8>(144));
  while ( at<s16>(v2, 116) < at<s16>(v2, 2) )
  {
    v5 = G<s32>(0x805ABE40);
    if ( G<s32>(0x805ABE40) )
      G<s32>(0x805ABE40) = P(mem<u32>(G<s32>(0x805ABE40) + 60));
    else
      v5 = 0;
    if ( v5 )
    {
      mem<u32>(v5 + 60) = P(at<u32>(v2, 120));
      at<u32>(v2, 120) = P(v5);
      ++at<u16>(v2, 116);
      mem<u16>(v5 + 46) = 0;
      set_seq(P((u8*)mem<u32>(gc<u8>(0x80381A18) + 4 * (at<s16>(v2, 8)))), P((u8*)(v5 + 24)));
      call_fn<void>(mem<u32>(gc<u8>(0x8037FD70) + 4 * (at<s16>(v2, 10))), v2, v5, v3++);
    }
    else
    {
      v6 = at<u16>(v2, 2) - 1;
      at<u16>(v2, 2) = P(v6);
      if ( !v6 )
        return kill_task(P(t));
    }
  }
  result = (s32)&G<u8>(0x804A0000);
  while ( 1 )
  {
    v14 = mem<s32>(v4);
    if ( !mem<s32>(v4) )
      break;
    v8 = 0;
    if ( g_pauseCount )
    {
      if ( mem<u16>(v2) == 22 )
        v8 = check_fade() != 0;
    }
    else
    {
      v8 = 1;
    }
    if ( v8 )
    {
      v9 = P(mem<u32>(v14 + 24));
      v10 = mem<u16>(v14 + 28) + 1;
      mem<u16>(v14 + 28) = P(v10);
      if ( v10 == (s16)mem<u16>(v9) )
      {
        v11 = (s16)mem<u16>(v9 + (1));
        if ( (u16)v11 )
        {
          mem<u32>(v14 + 24) += 16 * v11;
          v12 = P(mem<u32>(v14 + 24));
          mem<u16>(v14 + 34) = P(mem<u16>(v12 + (2)));
          mem<u16>(v14 + 36) = P(mem<u16>(v12 + (3)));
          mem<u16>(v14 + 38) = P(mem<u16>(v12 + (4)));
        }
        else
        {
          mem<u16>(v14 + 30) = 1;
        }
        mem<u16>(v14 + 28) = 0;
      }
      call_fn<void>(mem<u32>(gc<u8>(0x8037FDE4) + 4 * (at<s16>(v2, 10))), v2, v14);
      ++mem<u16>(v14 + 46);
    }
    if ( mem<u16>(v14 + 30) || (result = mem<s16>(v14 + 46), result >= at<s16>(v2, 4)) )
    {
      mem<s32>(v4) = P(mem<u32>(v14 + 60));
      --at<u16>(v2, 116);
      v13 = G<s32>(0x805ABE40);
      G<s32>(0x805ABE40) = P(v14);
      mem<u32>(v14 + 60) = P(v13);
      result = at<s16>(v2, 2) - 1;
      at<u16>(v2, 2) = P(result);
      if ( !(u16)result )
        return kill_task(P(t));
    }
    else
    {
      if ( at<f32>(v2, 24) < (f64)0.0f )
      {
        result = G<s16>(0x805ABE44);
        if ( G<s16>(0x805ABE44) < 1024 )
        {
          if ( at<u16>(v2, 116) )
          {
            if ( G<s16>(0x805ABE44) + 1 > 1024 )
              at<u16>(v2, 116) = P(1024 - G<s16>(0x805ABE44));
            result = ++G<s16>(0x805ABE44);
            if ( g_dispMode != 3 )
              disp_sprite3d2( (f32)(at<f32>(v2, 12) + mem<f32>(v14)), (f32)(at<f32>(v2, 16) + mem<f32>(v14 + 4)), (f32)(at<f32>(v2, 20) + mem<f32>(v14 + 8)), 0, 0, at<u16>(v2, 6) + 3, mem<u16>(v14 + 34), (f32)(-1.0 * at<f32>(v2, 24)), (f32)(-1.0 * at<f32>(v2, 24)), P(mem<u32>(v14 + 36)));
          }
        }
      }
      v4 = P((s32*)(v14 + 60));
    }
  }
  if ( at<f32>(v2, 24) > (f64)0.0f )
  {
    result = G<s16>(0x805ABE44);
    if ( G<s16>(0x805ABE44) < 1024 )
    {
      v15 = at<s16>(v2, 116);
      if ( (u16)v15 )
      {
        if ( v15 + G<s16>(0x805ABE44) > 1024 )
          at<u16>(v2, 116) = P(1024 - G<s16>(0x805ABE44));
        result = at<s16>(v2, 116);
        G<s16>(0x805ABE44) += result;
        if ( g_dispMode != 3 )
        {
          v16 = P((u8*)alloc_cmd());
          mem<u32>(v16 + 4) = P(reinterpret_cast<u32>(&draw_particle));
          mem<u32>(v16 + 8) = P(v2);
          if ( at<u32>(v2, 28) == 17 )
            return entry_cmd(P((u8*)v16), 22);
          else
            return entry_cmd(P((u8*)v16), 19);
        }
      }
    }
  }
  return;
}

// 8017D714 draw_particle__FP6cmd_st
s32 draw_particle(u8* a1) {
    alignas(8) u8 frame_[2312] = {};  // original stack layout
    MATRIX (&v7)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 8);
    s32& v9 = *reinterpret_cast<s32*>(frame_ + 60);
    s32 v1 = 0;
    u8* v2 = nullptr;
    s64 v3 = 0;
    s16 v4 = 0;
    s32 v5 = 0;
    s32 result = 0;

  v1 = mem<u32>(a1 + 8);
  v2 = P(mem<u32>(v1 + 120));
  set_render_state(2);
  set_render_state(4);
  set_render_state(7);
  set_render_state(10);
  set_render_state(12);
  set_render_state(P(mem<u32>(v1 + 28)));
  unit_matrix(P(v7));
  trans_matrix(mem<f32>(v1 + 12), mem<f32>(v1 + 16), mem<f32>(v1 + 20), P(v7));
  mul_matrix(P(&G<u8>(0x804A40D0)), P(v7), P(v7));
  set_matrix(P(v7));
  v3 = mem<u64>(v1 + 104);
  if ( v3 == 0x1111111111111111LL )
  {
    v4 = 0;
  }
  else if ( v3 == 0x2222222222222222LL )
  {
    v4 = 1;
  }
  else
  {
    v4 = 2;
  }
  if ( v4 <= 1 )
  {
    GXSetNumTexGens(1u);
    GXSetNumTevStages(1u);
  }
  if ( v4 == 1 )
  {
    v9 = (s32)mem<f32>(v1 + 24);
    GXSetLineWidth(v9, 0);
    GXSetTevOp(0, 4);
    GXSetTevOrder(0, 255, 255, 4);
  }
  else if ( v4 >= 1 )
  {
    if ( v4 < 3 )
    {
      v5 = mem<u32>(v1 + 112);
      v9 = (s32)mem<f32>(v1 + 24);
      GXSetPointSize(v9, v5);
      set_current_texture(mem<u64>(v1 + 104), 0);
    }
  }
  else if ( v4 >= 0 )
  {
    GXSetTevOp(0, 4);
    GXSetTevOrder(0, 255, 255, 4);
    v9 = (s32)mem<f32>(v1 + 24);
    GXSetPointSize(v9, 0);
  }
  set_texel_offset(0.0f, 0.0f);
  draw_part(P(v2), mem<u16>(v1 + 116), v4, P(mem<u32>(v1 + 112)));
  if ( v4 <= 1 )
  {
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOp(0, 0);
    set_render_state(13);
    { set_render_state(12); return 0; }
  }
  return result;
}
