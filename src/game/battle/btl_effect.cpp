// btl_effect.o: draft translation, see work/tools/dec2cpp.py.
#include "game/battle/battle.h"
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

// 8010A710 b_damage_disp_pass_add__FP17B_DAMAGE_EFC_WORKii
s32 b_damage_disp_pass_add(u8* a1, s32 a2, s32 a3) {
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s16 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s16 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s16 v18 = 0;
    s32 v19 = 0;
    s16 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s16 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;

  if ( a2 == 139 )
  {
    v3 = -mem<s16>(gc<u8>(0x802B89D4));
  }
  else if ( a2 >= 139 )
  {
    if ( a2 < 141 )
      v3 = -mem<s16>(gc<u8>(0x802B89EC));
  }
  else if ( a2 == 137 )
  {
    v3 = -mem<s16>(gc<u8>(0x802B89A4));
  }
  else if ( a2 >= 137 )
  {
    v3 = -mem<s16>(gc<u8>(0x802B89BC));
  }
  v4 = -14803201;
  if ( a3 >= 0 )
    v4 = 2097151743;
  v5 = mem<s16>(a1 + 124);
  if ( v5 < 10 )
  {
    mem<u16>(&a1[2 * v5 + 64]) = v3;
    mem<u16>(&a1[2 * mem<s16>(a1 + 124) + 44]) = a2;
    mem<u32>(&a1[4 * (s16)(mem<u16>(a1 + 124))++ + 84]) = v4;
  }
  if ( a3 == 1000 )
  {
    v6 = mem<s16>(a1 + 124);
    if ( v6 < 10 )
    {
      mem<u16>(&a1[2 * v6 + 64]) = 4;
      mem<u16>(&a1[2 * mem<s16>(a1 + 124) + 44]) = 125;
      mem<u32>(&a1[4 * (s16)(mem<u16>(a1 + 124))++ + 84]) = v4;
    }
  }
  else if ( a3 == -1000 )
  {
    v7 = mem<s16>(a1 + 124);
    if ( v7 < 10 )
    {
      mem<u16>(&a1[2 * v7 + 64]) = 4;
      mem<u16>(&a1[2 * mem<s16>(a1 + 124) + 44]) = 126;
      mem<u32>(&a1[4 * (s16)(mem<u16>(a1 + 124))++ + 84]) = v4;
    }
  }
  else
  {
    if ( a3 < 0 )
    {
      v10 = mem<s16>(a1 + 124);
      if ( v10 < 10 )
      {
        mem<u16>(&a1[2 * v10 + 64]) = 4;
        mem<u16>(&a1[2 * mem<s16>(a1 + 124) + 44]) = 123;
        mem<u32>(&a1[4 * (s16)(mem<u16>(a1 + 124))++ + 84]) = v4;
      }
      v9 = mem<s16>(gc<u8>(0x802B8854)) + 4;
    }
    else
    {
      v8 = mem<s16>(a1 + 124);
      if ( v8 < 10 )
      {
        mem<u16>(&a1[2 * v8 + 64]) = 4;
        mem<u16>(&a1[2 * mem<s16>(a1 + 124) + 44]) = 122;
        mem<u32>(&a1[4 * (s16)(mem<u16>(a1 + 124))++ + 84]) = v4;
      }
      v9 = mem<s16>(gc<u8>(0x802B883C)) + 4;
    }
    v11 = abs32(a3);
    if ( v11 < 100 )
    {
      if ( v11 < 10 )
      {
        v26 = mem<s16>(a1 + 124);
        v27 = v11 % 10;
        if ( v26 < 10 )
        {
          mem<u16>(&a1[2 * v26 + 64]) = v9;
          mem<u16>(&a1[2 * mem<s16>(a1 + 124) + 44]) = v27 + 111;
          mem<u32>(&a1[4 * (s16)(mem<u16>(a1 + 124))++ + 84]) = v4;
        }
        v20 = v9 + mem<u16>((gc<u8>(0x802B7CC0)) + 2 * (12 * v27 + 1338));
      }
      else
      {
        v21 = mem<s16>(a1 + 124);
        v22 = v11 / 10;
        if ( v21 < 10 )
        {
          mem<u16>(&a1[2 * v21 + 64]) = v9;
          mem<u16>(&a1[2 * mem<s16>(a1 + 124) + 44]) = v22 + 111;
          mem<u32>(&a1[4 * (s16)(mem<u16>(a1 + 124))++ + 84]) = v4;
        }
        v23 = mem<s16>(a1 + 124);
        v24 = v9 + mem<s16>(gc<u8>(0x802B8734) + 2 * (12 * v22));
        v25 = v11 % 10;
        if ( v23 < 10 )
        {
          mem<u16>(&a1[2 * v23 + 64]) = v24;
          mem<u16>(&a1[2 * mem<s16>(a1 + 124) + 44]) = v25 + 111;
          mem<u32>(&a1[4 * (s16)(mem<u16>(a1 + 124))++ + 84]) = v4;
        }
        v20 = v24 + mem<s16>(gc<u8>(0x802B8734) + 2 * (12 * v25));
      }
    }
    else
    {
      v12 = mem<s16>(a1 + 124);
      v13 = v11 / 100;
      if ( v12 < 10 )
      {
        mem<u16>(&a1[2 * v12 + 64]) = v9;
        mem<u16>(&a1[2 * mem<s16>(a1 + 124) + 44]) = v13 + 111;
        mem<u32>(&a1[4 * (s16)(mem<u16>(a1 + 124))++ + 84]) = v4;
      }
      v14 = mem<s16>(a1 + 124);
      v15 = v9 + mem<s16>(gc<u8>(0x802B8734) + 2 * (12 * v13));
      v16 = v11 % 100;
      if ( v14 < 10 )
      {
        mem<u16>(&a1[2 * v14 + 64]) = v15;
        mem<u16>(&a1[2 * mem<s16>(a1 + 124) + 44]) = (s16)v16 / 10 + 111;
        mem<u32>(&a1[4 * (s16)(mem<u16>(a1 + 124))++ + 84]) = v4;
      }
      v17 = mem<s16>(a1 + 124);
      v18 = v15 + mem<s16>(gc<u8>(0x802B8734) + 2 * (12 * (v16 / 10)));
      v19 = v11 % 10;
      if ( v17 < 10 )
      {
        mem<u16>(&a1[2 * v17 + 64]) = v18;
        mem<u16>(&a1[2 * mem<s16>(a1 + 124) + 44]) = v19 + 111;
        mem<u32>(&a1[4 * (s16)(mem<u16>(a1 + 124))++ + 84]) = v4;
      }
      v20 = v18 + mem<s16>(gc<u8>(0x802B8734) + 2 * (12 * v19));
    }
    v28 = mem<s16>(a1 + 124);
    if ( v28 < 10 )
    {
      mem<u16>(&a1[2 * v28 + 64]) = v20;
      mem<u16>(&a1[2 * mem<s16>(a1 + 124) + 44]) = 121;
      mem<u32>(&a1[4 * (s16)(mem<u16>(a1 + 124))++ + 84]) = v4;
    }
  }
  return (s32)a1;
}

// 8010AF64 b_make_damage_disp__Fiiii
s32 b_make_damage_disp(s32 a1, s32 a2, s32 a3, s32 a4) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    u8 (&v121)[24] = *reinterpret_cast<u8 (*)[24]>(frame_ + 8);
    s32 result = 0;
    f32* v9 = nullptr;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s16 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s16 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    s16 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s16 v43 = 0;
    s32 v44 = 0;
    s16 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    s32 v48 = 0;
    s16 v49 = 0;
    s32 v50 = 0;
    s32 v51 = 0;
    s32 v52 = 0;
    s32 v53 = 0;
    s32 v54 = 0;
    u32* v55 = nullptr;
    u32 v56 = 0;
    s32* v57 = nullptr;
    s32 v58 = 0;
    s32* v59 = nullptr;
    bool v60 = 0;
    u32 v61 = 0;
    s32 v62 = 0;
    s32 v63 = 0;
    s32 v64 = 0;
    s32 v65 = 0;
    s32 v66 = 0;
    s32 v67 = 0;
    s32 v68 = 0;
    s32 v69 = 0;
    s32 v70 = 0;
    s32 v71 = 0;
    s32 v72 = 0;
    s32 v73 = 0;
    u32 v74 = 0;
    s32 v75 = 0;
    s32 v76 = 0;
    s32 v77 = 0;
    s32 v78 = 0;
    s32 v79 = 0;
    s32 v80 = 0;
    s32 v81 = 0;
    s32 v82 = 0;
    s32 v83 = 0;
    s32 v84 = 0;
    s16 v85 = 0;
    s32 v86 = 0;
    s32 v87 = 0;
    s32 v88 = 0;
    u32* v89 = nullptr;
    u32 v90 = 0;
    s32* v91 = nullptr;
    s32 v92 = 0;
    s32* v93 = nullptr;
    u32 v94 = 0;
    s32 v95 = 0;
    s32 v96 = 0;
    s32 v97 = 0;
    s32 v98 = 0;
    s32 v99 = 0;
    s32 v100 = 0;
    s32 v101 = 0;
    s32 v102 = 0;
    s32 v103 = 0;
    s32 v104 = 0;
    s32 v105 = 0;
    s32 v106 = 0;
    u32 v107 = 0;
    s32 v108 = 0;
    s32 v109 = 0;
    s32 v110 = 0;
    s32 v111 = 0;
    s16 v112 = 0;
    s32 v113 = 0;
    s32 v114 = 0;
    s32 v115 = 0;
    s32 v116 = 0;
    s32 v117 = 0;
    s32 v118 = 0;
    s16 v119 = 0;
    s32 v120 = 0;

  result = b_make_task(damage_mess_disp, nullptr, 0x24270081u) + 24;
  v9 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * a1));
  mem<f32>(result + 16) = mem<f32>(v9 + (15)) + mem<f32>(v9 + (21));
  mem<f32>(result + 20) = mem<f32>(v9 + (16)) + mem<f32>(v9 + (22));
  mem<f32>(result + 24) = mem<f32>(v9 + (17)) + mem<f32>(v9 + (23));
  if ( a2 < 10 )
  {
    v12 = 0.0f;
    mem<u16>(result + 126) = P(-mem<s16>(gc<u8>(0x802B8736)) / 2);
    mem<f32>(result + 28) = v12;
    mem<f32>(result + 32) = v12;
    mem<f32>(result + 36) = v12;
    mem<f32>(result + 40) = v12;
  }
  else
  {
    v10 = 0.0f;
    mem<u16>(result + 126) = 0;
    v11 = -6.0f;
    mem<f32>(result + 28) = v10;
    mem<f32>(result + 32) = v11;
    mem<f32>(result + 36) = v10;
    mem<f32>(result + 40) = v10;
  }
  switch ( a2 )
  {
    case 0:
      v13 = mem<s16>(result + 124);
      if ( v13 < 10 )
      {
        mem<u16>(result + 2 * v13 + 64) = P(-mem<s16>(gc<u8>(0x802B8944)) / 2);
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 133;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = -14803201;
      }
      break;
    case 1:
      v14 = 721300223;
      if ( a3 >= 0 )
        v14 = -1;
      v15 = mem<s16>(result + 124);
      if ( v15 < 10 )
      {
        mem<u16>(result + 2 * v15 + 64) = P(-mem<s16>(gc<u8>(0x802B892C)) / 2);
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 132;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = P(v14);
      }
      break;
    case 2:
      v16 = mem<s16>(result + 124);
      if ( v16 < 10 )
      {
        mem<u16>(result + 2 * v16 + 64) = P(-mem<s16>(gc<u8>(0x802B895C)) / 2);
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 134;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = -1;
      }
      break;
    case 3:
      v17 = mem<s16>(result + 124);
      if ( v17 < 10 )
      {
        mem<u16>(result + 2 * v17 + 64) = P(-mem<s16>(gc<u8>(0x802B8974)) / 2);
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 135;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = 721300223;
      }
      break;
    case 4:
      v40 = mem<s16>(result + 124);
      v41 = -mem<s16>(gc<u8>(0x802B8A34)) / 2;
      if ( v40 < 10 )
      {
        mem<u16>(result + 2 * v40 + 64) = P(v41);
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 143;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = 2097151743;
      }
      v42 = mem<s16>(result + 124);
      v43 = v41 + mem<s16>(gc<u8>(0x802B8A34));
      if ( v42 < 10 )
      {
        mem<u16>(result + 2 * v42 + 64) = P(v43);
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 124;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = 2097151743;
      }
      v44 = mem<s16>(result + 124);
      v45 = v43 + mem<s16>(gc<u8>(0x802B886C));
      if ( v44 < 10 )
      {
        mem<u16>(result + 2 * v44 + 64) = P(v45);
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 112;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = 2097151743;
      }
      break;
    case 5:
      v46 = mem<s16>(result + 124);
      v47 = -mem<s16>(gc<u8>(0x802B8A34)) / 2;
      if ( v46 < 10 )
      {
        mem<u16>(result + 2 * v46 + 64) = P(v47);
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 143;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = 2097151743;
      }
      v48 = mem<s16>(result + 124);
      v49 = v47 + mem<s16>(gc<u8>(0x802B8A34));
      if ( v48 < 10 )
      {
        mem<u16>(result + 2 * v48 + 64) = P(v49 + 4);
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 125;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = 2097151743;
      }
      break;
    case 6:
      v19 = mem<s16>(result + 124);
      if ( v19 < 10 )
      {
        mem<u16>(result + 2 * v19 + 64) = P(-mem<s16>(gc<u8>(0x802B898C)) / 2);
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 136;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = -1;
      }
      break;
    case 7:
      v28 = mem<s16>(result + 124);
      v29 = -mem<s16>(gc<u8>(0x802B8A64)) / 2;
      if ( v28 < 10 )
      {
        mem<u16>(result + 2 * v28 + 64) = P(v29);
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 145;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = -14803201;
      }
      v30 = mem<s16>(result + 124);
      v31 = v29 + mem<s16>(gc<u8>(0x802B8A64));
      if ( v30 < 10 )
      {
        mem<u16>(result + 2 * v30 + 64) = P(v31);
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 129;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = -14803201;
      }
      break;
    case 8:
      v32 = mem<s16>(result + 124);
      v33 = -mem<s16>(gc<u8>(0x802B8A1C)) / 2;
      if ( v32 < 10 )
      {
        mem<u16>(result + 2 * v32 + 64) = P(v33);
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 142;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = -14803201;
      }
      v34 = mem<s16>(result + 124);
      v35 = v33 + mem<s16>(gc<u8>(0x802B8A1C));
      if ( v34 < 10 )
      {
        mem<u16>(result + 2 * v34 + 64) = P(v35);
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 129;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = -14803201;
      }
      break;
    case 9:
      v36 = mem<s16>(result + 124);
      v37 = -mem<s16>(gc<u8>(0x802B8A4C)) / 2;
      if ( v36 < 10 )
      {
        mem<u16>(result + 2 * v36 + 64) = P(v37);
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 144;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = -14803201;
      }
      v38 = mem<s16>(result + 124);
      v39 = v37 + mem<s16>(gc<u8>(0x802B8A4C));
      if ( v38 < 10 )
      {
        mem<u16>(result + 2 * v38 + 64) = P(v39);
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 129;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = -14803201;
      }
      break;
    case 10:
      v51 = 721300223;
      if ( a3 >= 0 )
        v51 = -1;
      v52 = abs32(a3);
      if ( v52 >= 99999 )
        v52 = 99999;
      v53 = v52;
      v54 = 0;
      if ( v52 < mem<s32>(gc<u8>(0x8031D0F0) + 4 * (0)) )
      {
        v54 = 1;
        if ( v52 < mem<s32>(gc<u8>(0x8031D0F4)) )
        {
          v54 = 2;
          if ( v52 < mem<s32>(gc<u8>(0x8031D0F8)) )
          {
            v54 = 3;
            if ( v52 < mem<s32>(gc<u8>(0x8031D0FC)) )
              v54 = 4;
          }
        }
      }
      v55 = P(v121);
      v57 = P((s32*)v121);
      v58 = 0;
      v59 = P((gc<u8>(0x8031D0F0) + 4 * (v54)));
      v60 = v54 >= 5;
      v56 = 5 - v54;
      if ( !v60 )
      {
        v61 = v56 >> 2;
        if ( !(v56 >> 2) )
          goto LABEL_76;
        do
        {
          v58 += 4;
          v62 = v53 / mem<s32>(v59);
          v63 = v62 * mem<s32>(v59);
          v64 = mem<s32>(v59 + (1));
          mem<s32>(v57) = P(v62);
          v65 = v53 - v63;
          v66 = v65 / v64;
          v67 = v65 / v64 * v64;
          v68 = mem<s32>(v59 + (2));
          mem<s32>(v57 + (1)) = P(v66);
          v69 = v65 - v67;
          v70 = v69 / v68;
          v71 = v69 / v68 * v68;
          v72 = mem<s32>(v59 + (3));
          mem<s32>(v57 + (2)) = P(v70);
          v59 += 4;
          v73 = v69 - v71;
          mem<s32>(v57 + (3)) = P(v73 / v72);
          v57 += 4;
          v53 = v73 % v72;
          --v61;
        }
        while ( v61 );
        v56 &= 3u;
        if ( v56 )
        {
LABEL_76:
          v74 = v56;
          do
          {
            ++v58;
            v75 = v53 / mem<s32>(v59);
            v76 = v75 * mem<s32>(v59++);
            mem<s32>(v57++) = P(v75);
            v53 -= v76;
            --v74;
          }
          while ( v74 );
        }
      }
      v77 = -(mem<s16>(gc<u8>(0x802B8734) + 2 * (0)) * v58) / 2;
      v78 = v58;
      if ( v58 > 0 )
      {
        do
        {
          v79 = mem<s16>(result + 124);
          v80 = mem<u32>(v55) + 111;
          if ( v79 < 10 )
          {
            mem<u16>(result + 2 * v79 + 64) = P(v77);
            mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = P(v80);
            mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = P(v51);
          }
          ++v55;
          v77 = set_loword(P(v77), v77 + mem<s16>(gc<u8>(0x802B8734) + 2 * (0)));
          --v78;
        }
        while ( v78 );
      }
      if ( a4 )
      {
        v81 = mem<s16>(result + 124);
        if ( v81 < 10 )
        {
          mem<u16>(result + 2 * v81 + 64) = P(v77);
          mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 127;
          mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = -130817;
        }
      }
      break;
    case 11:
      v50 = mem<s16>(result + 124);
      if ( v50 < 10 )
      {
        mem<u16>(result + 2 * v50 + 64) = P(-mem<s16>(gc<u8>(0x802B8884)) / 2);
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 125;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = 721300223;
      }
      break;
    case 12:
      v86 = 721300223;
      if ( a3 > 0 )
        v86 = -1;
      v87 = abs32(a3);
      if ( v87 >= 100 )
        v87 = 100;
      v88 = 0;
      if ( v87 < mem<s32>(gc<u8>(0x8031D0F0) + 4 * (0)) )
      {
        v88 = 1;
        if ( v87 < mem<s32>(gc<u8>(0x8031D0F4)) )
        {
          v88 = 2;
          if ( v87 < mem<s32>(gc<u8>(0x8031D0F8)) )
          {
            v88 = 3;
            if ( v87 < mem<s32>(gc<u8>(0x8031D0FC)) )
              v88 = 4;
          }
        }
      }
      v89 = P(v121);
      v90 = 5 - v88;
      v91 = P((s32*)v121);
      v93 = P((gc<u8>(0x8031D0F0) + 4 * (v88)));
      v60 = v88 >= 5;
      v92 = 0;
      if ( !v60 )
      {
        v94 = v90 >> 2;
        if ( !(v90 >> 2) )
          goto LABEL_102;
        do
        {
          v92 += 4;
          v95 = v87 / mem<s32>(v93);
          v96 = v95 * mem<s32>(v93);
          v97 = mem<s32>(v93 + (1));
          mem<s32>(v91) = P(v95);
          v98 = v87 - v96;
          v99 = v98 / v97;
          v100 = v98 / v97 * v97;
          v101 = mem<s32>(v93 + (2));
          mem<s32>(v91 + (1)) = P(v99);
          v102 = v98 - v100;
          v103 = v102 / v101;
          v104 = v102 / v101 * v101;
          v105 = mem<s32>(v93 + (3));
          mem<s32>(v91 + (2)) = P(v103);
          v93 += 4;
          v106 = v102 - v104;
          mem<s32>(v91 + (3)) = P(v106 / v105);
          v91 += 4;
          v87 = v106 % v105;
          --v94;
        }
        while ( v94 );
        v90 &= 3u;
        if ( v90 )
        {
LABEL_102:
          v107 = v90;
          do
          {
            ++v92;
            v108 = v87 / mem<s32>(v93);
            v109 = v108 * mem<s32>(v93++);
            mem<s32>(v91++) = P(v108);
            v87 -= v109;
            --v107;
          }
          while ( v107 );
        }
      }
      v110 = -(mem<s16>(gc<u8>(0x802B8734) + 2 * (0)) * v92) / 2 - mem<s16>(gc<u8>(0x802B8854)) / 2 - mem<s16>(gc<u8>(0x802B8824)) / 2 - mem<s16>(gc<u8>(0x802B8914)) / 2;
      if ( v86 == -1 )
      {
        v111 = mem<s16>(result + 124);
        if ( v111 < 10 )
        {
          mem<u16>(result + 2 * v111 + 64) = P(v110);
          mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 123;
          mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = -1;
        }
        v112 = v110 + mem<s16>(gc<u8>(0x802B8854));
      }
      else
      {
        v113 = mem<s16>(result + 124);
        if ( v113 < 10 )
        {
          mem<u16>(result + 2 * v113 + 64) = P(v110);
          mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 122;
          mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = P(v86);
        }
        v112 = v110 + mem<s16>(gc<u8>(0x802B883C));
      }
      v114 = v92;
      if ( v92 > 0 )
      {
        do
        {
          v115 = mem<s16>(result + 124);
          v116 = mem<u32>(v89) + 111;
          if ( v115 < 10 )
          {
            mem<u16>(result + 2 * v115 + 64) = P(v112);
            mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = P(v116);
            mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = P(v86);
          }
          ++v89;
          v112 += mem<s16>(gc<u8>(0x802B8734) + 2 * (0));
          --v114;
        }
        while ( v114 );
      }
      v117 = mem<s16>(result + 124);
      if ( v117 < 10 )
      {
        mem<u16>(result + 2 * v117 + 64) = P(v112);
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 121;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = P(v86);
      }
      v118 = mem<s16>(result + 124);
      v119 = v112 + mem<s16>(gc<u8>(0x802B8824));
      if ( v118 < 10 )
      {
        mem<u16>(result + 2 * v118 + 64) = P(v119);
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 131;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = P(v86);
      }
      break;
    case 13:
      v82 = mem<s16>(result + 124);
      v83 = -(mem<s16>(gc<u8>(0x802B8884)) + mem<s16>(gc<u8>(0x802B8914))) / 2;
      if ( v82 < 10 )
      {
        mem<u16>(result + 2 * v82 + 64) = P(v83);
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 125;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = 721300223;
      }
      v84 = mem<s16>(result + 124);
      v85 = v83 + mem<s16>(gc<u8>(0x802B8884));
      if ( v84 < 10 )
      {
        mem<u16>(result + 2 * v84 + 64) = P(v85);
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 131;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = 721300223;
      }
      break;
    case 14:
      v18 = mem<s16>(result + 124);
      if ( v18 < 10 )
      {
        mem<u16>(result + 2 * v18 + 64) = P(-mem<s16>(gc<u8>(0x802B88FC)) / 2);
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 130;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = -1;
      }
      break;
    case 15:
      result = b_damage_disp_pass_add(P((u8*)result), 137, a3);
      break;
    case 16:
      result = b_damage_disp_pass_add(P((u8*)result), 138, a3);
      break;
    case 17:
      result = b_damage_disp_pass_add(P((u8*)result), 139, a3);
      break;
    case 18:
      result = b_damage_disp_pass_add(P((u8*)result), 140, a3);
      break;
    case 19:
      v20 = mem<s16>(result + 124);
      if ( v20 < 10 )
      {
        mem<u16>(result + 2 * v20 + 64) = P(-mem<s16>(gc<u8>(0x802B89A4)));
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 137;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = 2097151743;
      }
      v21 = mem<s16>(result + 124);
      if ( v21 < 10 )
      {
        mem<u16>(result + 2 * v21 + 64) = 4;
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 146;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = 2097151743;
      }
      break;
    case 20:
      v22 = mem<s16>(result + 124);
      if ( v22 < 10 )
      {
        mem<u16>(result + 2 * v22 + 64) = P(-mem<s16>(gc<u8>(0x802B89BC)));
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 138;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = 2097151743;
      }
      v23 = mem<s16>(result + 124);
      if ( v23 < 10 )
      {
        mem<u16>(result + 2 * v23 + 64) = 4;
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 146;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = 2097151743;
      }
      break;
    case 21:
      v24 = mem<s16>(result + 124);
      if ( v24 < 10 )
      {
        mem<u16>(result + 2 * v24 + 64) = P(-mem<s16>(gc<u8>(0x802B89D4)));
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 139;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = 2097151743;
      }
      v25 = mem<s16>(result + 124);
      if ( v25 < 10 )
      {
        mem<u16>(result + 2 * v25 + 64) = 4;
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 146;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = 2097151743;
      }
      break;
    case 22:
      v26 = mem<s16>(result + 124);
      if ( v26 < 10 )
      {
        mem<u16>(result + 2 * v26 + 64) = P(-mem<s16>(gc<u8>(0x802B89EC)));
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 140;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = 2097151743;
      }
      v27 = mem<s16>(result + 124);
      if ( v27 < 10 )
      {
        mem<u16>(result + 2 * v27 + 64) = 4;
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 146;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = 2097151743;
      }
      break;
    default:
      v120 = mem<s16>(result + 124);
      if ( v120 < 10 )
      {
        mem<u16>(result + 2 * v120 + 64) = 0;
        mem<u16>(result + 2 * mem<s16>(result + 124) + 44) = 88;
        mem<u32>(result + 4 * (s16)(mem<u16>(result + 124))++ + 84) = -1;
      }
      break;
  }
  return result;
}

// 8010C1B8 make_battle_dmg_mess__FP7task_st
void make_battle_dmg_mess(task_st* t) {
  { b_make_task(b_damage_mess, P(t), 0x24270080u); return; }
}

// 8010C1EC b_damage_mess__FP7task_st
void b_damage_mess(task_st* t) {
    u8* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 result = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u32* v9 = nullptr;
    u32* v10 = nullptr;

  v1 = P(&t->at<u8>(24));
  v2 = 0;
  v3 = 0;
  v4 = 0;
  do
  {
    result = at<u32>(v1, 16);
    if ( result )
      at<u32>(v1, 16) = P(result - 1);
    if ( !at<u32>(v1, 16) )
    {
      result = v2 + 615028;
      if ( mem<u32>(G<s32>(0x805ABDF8) + v2 + 615028) )
      {
        at<u32>(v1, 16) = 12;
        b_make_damage_disp( v4, P(mem<u32>(G<s32>(0x805ABDF8) + v3 + 615056)), P(mem<u32>(G<s32>(0x805ABDF8) + v3 + 615060)), P(mem<u32>(G<s32>(0x805ABDF8) + v3 + 615064)));
        result = v2 + 615028;
        if ( --mem<u32>(G<s32>(0x805ABDF8) + v2 + 615028) )
        {
          v6 = 0;
          v7 = 0;
          while ( 1 )
          {
            result = G<s32>(0x805ABDF8) + 615028;
            if ( v6 >= mem<u32>(v2 + G<s32>(0x805ABDF8) + 615028) )
              break;
            v8 = 12 * ++v6 + 615056;
            v9 = P((u32*)(G<s32>(0x805ABDF8) + v3 + v7 + 615056));
            v7 += 12;
            v10 = P((u32*)(G<s32>(0x805ABDF8) + v3 + v8));
            mem<u32>(v9) = P(mem<u32>(v10));
            mem<u32>(v9 + (1)) = P(mem<u32>(v10 + (1)));
            mem<u32>(v9 + (2)) = P(mem<u32>(v10 + (2)));
          }
        }
      }
    }
    ++v4;
    v2 += 4;
    v3 += 240;
    v1 += 4;
  }
  while ( v4 < 7 );
  return;
}

// 8010C348 b_damage_mess_busy_check__Fv
s32 b_damage_mess_busy_check() {
  if ( mem<u32>(G<s32>(0x805ABDF8) + 615028) )
    return 1;
  if ( mem<u32>(G<s32>(0x805ABDF8) + 615032) )
    return 1;
  if ( mem<u32>(G<s32>(0x805ABDF8) + 615036) )
    return 1;
  if ( mem<u32>(G<s32>(0x805ABDF8) + 615040) )
    return 1;
  if ( mem<u32>(G<s32>(0x805ABDF8) + 615044) )
    return 1;
  if ( mem<u32>(G<s32>(0x805ABDF8) + 615048) )
    return 1;
  return mem<u32>(G<s32>(0x805ABDF8) + 615052) != 0;
}

// 8010C414 b_damage_mess_entry__Fiiii
s32 b_damage_mess_entry(s32 a1, s32 a2, s32 a3, s32 a4) {
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;

  v4 = mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * a1 + 25204);
  if ( a2 < 10 )
    return b_make_damage_disp(a1, a2, a3, a4);
  if ( v4 < 20 )
  {
    v5 = 12 * v4;
    mem<u32>(G<s32>(0x805ABDF8) + 589824 + 240 * a1 + v5 + 25232) = P(a2);
    mem<u32>(G<s32>(0x805ABDF8) + 589824 + 240 * a1 + v5 + 25236) = P(a3);
    mem<u32>(G<s32>(0x805ABDF8) + 589824 + 240 * a1 + v5 + 25240) = P(a4);
    v6 = G<s32>(0x805ABDF8) + 589824 + 4 * a1;
    a1 = mem<u32>(v6 + 25204);
    mem<u32>(v6 + 25204) = P(a1 + 1);
  }
  return a1;
}
