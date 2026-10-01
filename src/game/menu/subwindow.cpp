// subwindow.o: draft translation, see work/tools/dec2cpp.py.
#include "game/menu/menu.h"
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

// 8009C908 sw_debug_cont__FP12COCKPIT_WORK
s32 sw_debug_cont(u8* a1) {
    alignas(8) u8 frame_[1136] = {};  // original stack layout
    u32 (&v134)[4] = *reinterpret_cast<u32 (*)[4]>(frame_ + 8);
    s32& v135 = *reinterpret_cast<s32*>(frame_ + 24);
    char& v136 = *reinterpret_cast<char*>(frame_ + 28);
    char& v137 = *reinterpret_cast<char*>(frame_ + 264);
    char& v138 = *reinterpret_cast<char*>(frame_ + 268);
    char& v139 = *reinterpret_cast<char*>(frame_ + 740);
    u8 (&v140)[368] = *reinterpret_cast<u8 (*)[368]>(frame_ + 744);
    char* v1 = nullptr;
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 result = 0;
    s32* v6 = nullptr;
    s32* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s16 v11 = 0;
    s32* v12 = nullptr;
    s32* v13 = nullptr;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    char* v18 = nullptr;
    s32* v19 = nullptr;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    char* v24 = nullptr;
    s32 v25 = 0;
    s32 i = 0;
    s32 j = 0;
    s32 v28 = 0;
    char* v29 = nullptr;
    s32 k = 0;
    s32 m = 0;
    s32* v32 = nullptr;
    s32 v33 = 0;
    s32* v34 = nullptr;
    s32 v35 = 0;
    s32 v36 = 0;
    s32* v37 = nullptr;
    s32 v38 = 0;
    s32* v39 = nullptr;
    s32 v40 = 0;
    s32* v41 = nullptr;
    s32 v42 = 0;
    s32* v43 = nullptr;
    s32 v44 = 0;
    s32* v45 = nullptr;
    s32 v46 = 0;
    s32* v47 = nullptr;
    s32 v48 = 0;
    s32* v49 = nullptr;
    s32 v50 = 0;
    s32* v51 = nullptr;
    s32 v52 = 0;
    s32* v53 = nullptr;
    s32* v54 = nullptr;
    s32 v55 = 0;
    s32 v56 = 0;
    s32 v57 = 0;
    s32* v58 = nullptr;
    s32 v59 = 0;
    s32* v60 = nullptr;
    s32 v61 = 0;
    s32* v62 = nullptr;
    s32 v63 = 0;
    s32* v64 = nullptr;
    s32 v65 = 0;
    s32* v66 = nullptr;
    s32 v67 = 0;
    s32* v68 = nullptr;
    s32 v69 = 0;
    s32* v70 = nullptr;
    s32 v71 = 0;
    s32* v72 = nullptr;
    s32 v73 = 0;
    s32* v74 = nullptr;
    s32 v75 = 0;
    s32 v76 = 0;
    s32 v77 = 0;
    s32* v78 = nullptr;
    s32 v79 = 0;
    s32* v80 = nullptr;
    s32 v81 = 0;
    s32* v82 = nullptr;
    s32 v83 = 0;
    s32* v84 = nullptr;
    s32 v85 = 0;
    s32* v86 = nullptr;
    s32 v87 = 0;
    s32* v88 = nullptr;
    s32 v89 = 0;
    s32* v90 = nullptr;
    s32 v91 = 0;
    s32* v92 = nullptr;
    s32 v93 = 0;
    s32* v94 = nullptr;
    s32 v95 = 0;
    u16* v96 = nullptr;
    s32 v97 = 0;
    u16* v98 = nullptr;
    s32 v99 = 0;
    u8* v100 = nullptr;
    char* v101 = nullptr;
    s32 v102 = 0;
    s32 v103 = 0;
    s32 v104 = 0;
    s32 v105 = 0;
    s32 v106 = 0;
    s8 v107 = 0;
    s32 v108 = 0;
    s32 v109 = 0;
    s32 v110 = 0;
    u32 v111 = 0;
    s32 v112 = 0;
    char* v113 = nullptr;
    s32 v114 = 0;
    s32 v115 = 0;
    s32 v116 = 0;
    s32 v117 = 0;
    u32 v118 = 0;
    s32 v119 = 0;
    s32 v120 = 0;
    s32 v121 = 0;
    u32 v122 = 0;
    char* v123 = nullptr;
    s32 v124 = 0;
    s32 v125 = 0;
    s32 v126 = 0;
    s8 v127 = 0;
    s32 v128 = 0;
    s32 v129 = 0;
    s32 v130 = 0;
    u32 v131 = 0;
    char* v132 = nullptr;
    char* str__FPce = nullptr;

  v3 = 0;
  result = (s32)"FLAG_KEY_ID00";
  if ( !G<u8>(0x805ABD94) )
  {
    G<s32>(0x805ABD90) = 0;
    G<u8>(0x805ABD94) = 1;
  }
  v6 = P(&v135);
  v7 = P((gc<u8>(0x802699EC)));
  v8 = 29;
  do
  {
    v9 = mem<s32>(v7 + (1));
    v7 += 2;
    v10 = mem<s32>(v7);
    mem<s32>(v6 + (1)) = P(v9);
    v6 += 2;
    mem<s32>(v6) = P(v10);
    --v8;
  }
  while ( v8 );
  mem<s32>(v6 + (1)) = P(mem<s32>(v7 + (1)));
  mem<u16>(reinterpret_cast<u8*>(v6) + 8) = P(mem<u16>(reinterpret_cast<u8*>(v7) + 8));
  v11 = g_pad[1].trig;
  if ( (g_pad[1].trig & 0x1000) != 0 && !a1[55] && a1[52] == 1 )
  {
    G<s32>(0x805ABD7C) = 0;
    G<s32>(0x805ABD78) = P(G<s32>(0x805ABD78) == 0);
  }
  if ( G<s32>(0x805ABD78) == 1 )
  {
    v12 = P((s32*)&v139);
    v13 = P((gc<u8>(0x80269AF0)));
    v14 = 0;
    v134[0] = mem<s32>(gc<u8>(0x80269AE0));
    v134[1] = mem<s32>(gc<u8>(0x80269AE4));
    v134[2] = mem<s32>(gc<u8>(0x80269AE8));
    v134[3] = mem<s32>(gc<u8>(0x80269AEC));
    v135 = mem<s32>(gc<u8>(0x80269AF0));
    v15 = 46;
    do
    {
      v16 = mem<s32>(v13 + (1));
      v13 += 2;
      v17 = mem<s32>(v13);
      mem<s32>(v12 + (1)) = P(v16);
      v12 += 2;
      mem<s32>(v12) = P(v17);
      --v15;
    }
    while ( v15 );
    v18 = P(&v137);
    v19 = P((s32*)(gc<u8>(0x80269C60)));
    v20 = 59;
    do
    {
      v21 = mem<s32>(v19 + (1));
      v19 += 2;
      v22 = mem<s32>(v19);
      mem<u32>(reinterpret_cast<u8*>(v18) + 4) = P(v21);
      v18 += 8;
      mem<u32>(v18) = v22;
      --v20;
    }
    while ( v20 );
    mem<u32>(reinterpret_cast<u8*>(v18) + 4) = P(mem<s32>(v19 + (1)));
    v23 = (s8)a1[382];
    if ( v23 == 2 )
    {
      v1 = P(v140);
      v2 = P((gc<u8>(0x804A3698)));
LABEL_45:
      v25 = (s8)a1[376] + (s8)a1[379];
      if ( (g_pad[1].held & 0x10) == 0 || a1[55] || a1[381] )
      {
        if ( (g_pad[1].repeat & 8) == 0 || a1[55] )
        {
          if ( (g_pad[1].repeat & 4) == 0 || a1[55] )
          {
            if ( (g_pad[1].repeat & 1) == 0 || a1[55] )
            {
              if ( (g_pad[1].repeat & 2) == 0 || a1[55] )
              {
                if ( (g_pad[1].repeat & 0x40) == 0 || a1[55] || a1[381] )
                {
                  if ( (g_pad[1].repeat & 0x20) == 0 || a1[55] || a1[381] )
                  {
                    if ( (v11 & 0x400) == 0 || a1[55] || a1[381] )
                    {
                      if ( (v11 & 0x800) != 0 && !a1[55] && !a1[381] )
                      {
                        G<s32>(0x805ABD7C) += 10;
                        v124 = sw_item_operation( P(a1), (s8)a1[382], mem<u32>(&v1[4 * G<s32>(0x805ABD7C)]), 0);
                        while ( v124 != -1 )
                        {
                          v125 = G<s32>(0x805ABD7C) + 1;
                          G<s32>(0x805ABD7C) = P(v125);
                          v126 = (s8)a1[382];
                          if ( v125 <= v134[v126] )
                          {
                            v124 = sw_item_operation(P(a1), v126, mem<u32>(&v1[4 * v125]), 0);
                          }
                          else
                          {
                            G<s32>(0x805ABD7C) = P(v134[v126]);
                            v124 = -1;
                          }
                        }
                        v127 = a1[382];
                        v128 = G<s32>(0x805ABD7C);
                        v129 = v134[v127];
                        v130 = (G<s32>(0x805ABD7C) ^ v129) >> 1;
                        v131 = (v130 - ((G<s32>(0x805ABD7C) ^ v129) & (u32)G<s32>(0x805ABD7C))) >> 31;
                        if ( v130 - ((G<s32>(0x805ABD7C) ^ v129) & G<s32>(0x805ABD7C)) < 0 )
                          G<s32>(0x805ABD7C) = P(v134[v127]);
                        if ( !v131 )
                          v124 = sw_item_operation(P(a1), v127, mem<u32>(&v1[4 * v128]), 0);
                        if ( v124 == -1 )
                        {
                          v132 = P(&v2[4 * v25]);
                          mem<u16>(v132) = mem<u32>(&v1[4 * G<s32>(0x805ABD7C)]);
                          v132[2] = 1;
                        }
                      }
                    }
                    else
                    {
                      G<s32>(0x805ABD7C) -= 10;
                      v119 = sw_item_operation( P(a1), (s8)a1[382], mem<u32>(&v1[4 * G<s32>(0x805ABD7C)]), 0);
                      while ( v119 != -1 )
                      {
                        v120 = --G<s32>(0x805ABD7C);
                        if ( G<s32>(0x805ABD7C) >= 0 )
                        {
                          v119 = sw_item_operation(P(a1), (s8)a1[382], mem<u32>(&v1[4 * v120]), 0);
                        }
                        else
                        {
                          G<s32>(0x805ABD7C) = 0;
                          v119 = -1;
                        }
                      }
                      v121 = G<s32>(0x805ABD7C);
                      v122 = (u32)G<s32>(0x805ABD7C) >> 31;
                      if ( G<s32>(0x805ABD7C) < 0 )
                        G<s32>(0x805ABD7C) = 0;
                      if ( !v122 )
                        v119 = sw_item_operation(P(a1), (s8)a1[382], mem<u32>(&v1[4 * v121]), 0);
                      if ( v119 == -1 )
                      {
                        v123 = P(&v2[4 * v25]);
                        mem<u16>(v123) = mem<u32>(&v1[4 * G<s32>(0x805ABD7C)]);
                        v123[2] = 1;
                      }
                    }
                  }
                  else
                  {
                    if ( (s8)++a1[382] > 4 )
                      a1[382] = 0;
                    a1[376] = 0;
                    a1[379] = 0;
                    at<u16>(a1, 40) = 0;
                  }
                }
                else
                {
                  if ( (--a1[382] & 0x80u) != 0 )
                    a1[382] = 4;
                  a1[376] = 0;
                  a1[379] = 0;
                  at<u16>(a1, 40) = 0;
                }
              }
              else if ( (u8)v2[4 * v25 + 2] < 9u )
              {
                ++v2[4 * v25 + 2];
              }
            }
            else if ( v2[4 * v25 + 2] )
            {
              --v2[4 * v25 + 2];
            }
          }
          else
          {
            v112 = 4 * v25;
            if ( (u8)v2[v112 + 2] + (u8)v2[v112 + 3] <= 0 )
            {
              --G<s32>(0x805ABD7C);
              v114 = sw_item_operation(P(a1), (s8)a1[382], mem<u32>(&v1[4 * G<s32>(0x805ABD7C)]), 0);
              while ( v114 != -1 )
              {
                v116 = --G<s32>(0x805ABD7C);
                if ( G<s32>(0x805ABD7C) >= 0 )
                {
                  v114 = sw_item_operation(P(a1), (s8)a1[382], mem<u32>(&v1[4 * v116]), 0);
                }
                else
                {
                  G<s32>(0x805ABD7C) = 0;
                  v114 = -1;
                }
              }
            }
            else
            {
              v113 = P(v1);
              while ( !v3 )
              {
                if ( mem<u32>(v113) == mem<u16>(&v2[v112]) )
                {
                  v3 = 1;
                  G<s32>(0x805ABD7C) = P(v14 - 1);
                }
                v113 += 4;
                ++v14;
              }
              v114 = sw_item_operation(P(a1), (s8)a1[382], mem<u32>(&v1[4 * G<s32>(0x805ABD7C)]), 0);
              while ( v114 != -1 )
              {
                v115 = --G<s32>(0x805ABD7C);
                if ( G<s32>(0x805ABD7C) >= 0 )
                {
                  v114 = sw_item_operation(P(a1), (s8)a1[382], mem<u32>(&v1[4 * v115]), 0);
                }
                else
                {
                  G<s32>(0x805ABD7C) = 0;
                  v114 = -1;
                }
              }
            }
            v117 = G<s32>(0x805ABD7C);
            v118 = (u32)G<s32>(0x805ABD7C) >> 31;
            if ( G<s32>(0x805ABD7C) < 0 )
              G<s32>(0x805ABD7C) = 0;
            if ( !v118 )
              v114 = sw_item_operation(P(a1), (s8)a1[382], mem<u32>(&v1[4 * v117]), 0);
            if ( v114 == -1 )
            {
              mem<u16>(&v2[v112]) = mem<u32>(&v1[4 * G<s32>(0x805ABD7C)]);
              v2[v112 + 2] = 1;
            }
          }
        }
        else
        {
          v95 = 4 * v25;
          v96 = P((u16*)&v2[4 * v25]);
          v97 = mem<u8>(reinterpret_cast<u8*>(v96) + 2);
          v98 = P(v96);
          v99 = mem<u8>(reinterpret_cast<u8*>(v96) + 3);
          v100 = P(v96 + 1);
          if ( v97 + v99 <= 0 )
          {
            ++G<s32>(0x805ABD7C);
            v102 = sw_item_operation(P(a1), (s8)a1[382], mem<u32>(&v1[4 * G<s32>(0x805ABD7C)]), 0);
            while ( v102 != -1 )
            {
              v105 = G<s32>(0x805ABD7C) + 1;
              G<s32>(0x805ABD7C) = P(v105);
              v106 = (s8)a1[382];
              if ( v105 <= v134[v106] )
              {
                v102 = sw_item_operation(P(a1), v106, mem<u32>(&v1[4 * v105]), 0);
              }
              else
              {
                G<s32>(0x805ABD7C) = P(v134[v106]);
                v102 = -1;
              }
            }
          }
          else
          {
            v101 = P(v1);
            while ( !v3 )
            {
              if ( mem<u32>(v101) == mem<u16>(v98) )
              {
                v3 = 1;
                G<s32>(0x805ABD7C) = P(v14 + 1);
              }
              v101 += 4;
              ++v14;
            }
            v102 = sw_item_operation(P(a1), (s8)a1[382], mem<u32>(&v1[4 * G<s32>(0x805ABD7C)]), 0);
            while ( v102 != -1 )
            {
              v103 = G<s32>(0x805ABD7C) + 1;
              G<s32>(0x805ABD7C) = P(v103);
              v104 = (s8)a1[382];
              if ( v103 <= v134[v104] )
              {
                v102 = sw_item_operation(P(a1), v104, mem<u32>(&v1[4 * v103]), 0);
              }
              else
              {
                G<s32>(0x805ABD7C) = P(v134[v104]);
                v102 = -1;
              }
            }
          }
          v107 = a1[382];
          v108 = G<s32>(0x805ABD7C);
          v109 = v134[v107];
          v110 = (G<s32>(0x805ABD7C) ^ v109) >> 1;
          v111 = (v110 - ((G<s32>(0x805ABD7C) ^ v109) & (u32)G<s32>(0x805ABD7C))) >> 31;
          if ( v110 - ((G<s32>(0x805ABD7C) ^ v109) & G<s32>(0x805ABD7C)) < 0 )
            G<s32>(0x805ABD7C) = P(v134[v107]);
          if ( !v111 )
            v102 = sw_item_operation(P(a1), v107, mem<u32>(&v1[4 * v108]), 0);
          if ( v102 == -1 )
          {
            mem<u16>(&v2[v95]) = mem<u32>(&v1[4 * G<s32>(0x805ABD7C)]);
            *v100 = 1;
          }
        }
      }
      else if ( (v11 & 0x40) != 0 )
      {
        for ( i = 1; i <= 31; ++i )
          item_add(i);
        for ( j = 1; j < 93; ++j )
          item_add(j | 0x20000);
        v28 = 0;
        v29 = P(&v136);
        do
        {
          item_add(mem<s16>(v29) | 0x10000);
          ++v28;
          v29 += 2;
        }
        while ( v28 < 118 );
        for ( k = 1; k < 44; ++k )
          item_add(k | 0x30000);
      }
      else if ( (v11 & 0x20) != 0 )
      {
        for ( m = 0; m <= 32; ++m )
          item_sub(m);
        v32 = P(&g_frameCount);
        v33 = 0;
        v34 = P(&g_frameCount);
        v35 = 10;
        do
        {
          if ( mem<u8>(reinterpret_cast<u8*>(v34) + 4810) )
            --mem<u8>(reinterpret_cast<u8*>(v34) + 4810);
          v36 = mem<u8>(reinterpret_cast<u8*>(v34) + 4814);
          v37 = P(v34 + 1);
          if ( v36 )
            mem<u8>(reinterpret_cast<u8*>(v37) + 4810) = P(v36 - 1);
          v38 = mem<u8>(reinterpret_cast<u8*>(v37) + 4814);
          v39 = P(v37 + 1);
          if ( v38 )
            mem<u8>(reinterpret_cast<u8*>(v39) + 4810) = P(v38 - 1);
          v40 = mem<u8>(reinterpret_cast<u8*>(v39) + 4814);
          v41 = P(v39 + 1);
          if ( v40 )
            mem<u8>(reinterpret_cast<u8*>(v41) + 4810) = P(v40 - 1);
          v42 = mem<u8>(reinterpret_cast<u8*>(v41) + 4814);
          v43 = P(v41 + 1);
          if ( v42 )
            mem<u8>(reinterpret_cast<u8*>(v43) + 4810) = P(v42 - 1);
          v44 = mem<u8>(reinterpret_cast<u8*>(v43) + 4814);
          v45 = P(v43 + 1);
          if ( v44 )
            mem<u8>(reinterpret_cast<u8*>(v45) + 4810) = P(v44 - 1);
          v46 = mem<u8>(reinterpret_cast<u8*>(v45) + 4814);
          v47 = P(v45 + 1);
          if ( v46 )
            mem<u8>(reinterpret_cast<u8*>(v47) + 4810) = P(v46 - 1);
          v48 = mem<u8>(reinterpret_cast<u8*>(v47) + 4814);
          v49 = P(v47 + 1);
          if ( v48 )
            mem<u8>(reinterpret_cast<u8*>(v49) + 4810) = P(v48 - 1);
          v50 = mem<u8>(reinterpret_cast<u8*>(v49) + 4814);
          v51 = P(v49 + 1);
          if ( v50 )
            mem<u8>(reinterpret_cast<u8*>(v51) + 4810) = P(v50 - 1);
          v52 = mem<u8>(reinterpret_cast<u8*>(v51) + 4814);
          v53 = P((s32)(v51 + 1));
          if ( v52 )
            mem<u8>(v53 + 4810) = P(v52 - 1);
          v34 = P((s32*)(v53 + 4));
          v33 += 9;
          --v35;
        }
        while ( v35 );
        v54 = P(&g_frameCount);
        v55 = 0;
        v56 = 12;
        do
        {
          if ( mem<u8>(reinterpret_cast<u8*>(v54) + 5210) )
            --mem<u8>(reinterpret_cast<u8*>(v54) + 5210);
          v57 = mem<u8>(reinterpret_cast<u8*>(v54) + 5214);
          v58 = P(v54 + 1);
          if ( v57 )
            mem<u8>(reinterpret_cast<u8*>(v58) + 5210) = P(v57 - 1);
          v59 = mem<u8>(reinterpret_cast<u8*>(v58) + 5214);
          v60 = P(v58 + 1);
          if ( v59 )
            mem<u8>(reinterpret_cast<u8*>(v60) + 5210) = P(v59 - 1);
          v61 = mem<u8>(reinterpret_cast<u8*>(v60) + 5214);
          v62 = P(v60 + 1);
          if ( v61 )
            mem<u8>(reinterpret_cast<u8*>(v62) + 5210) = P(v61 - 1);
          v63 = mem<u8>(reinterpret_cast<u8*>(v62) + 5214);
          v64 = P(v62 + 1);
          if ( v63 )
            mem<u8>(reinterpret_cast<u8*>(v64) + 5210) = P(v63 - 1);
          v65 = mem<u8>(reinterpret_cast<u8*>(v64) + 5214);
          v66 = P(v64 + 1);
          if ( v65 )
            mem<u8>(reinterpret_cast<u8*>(v66) + 5210) = P(v65 - 1);
          v67 = mem<u8>(reinterpret_cast<u8*>(v66) + 5214);
          v68 = P(v66 + 1);
          if ( v67 )
            mem<u8>(reinterpret_cast<u8*>(v68) + 5210) = P(v67 - 1);
          v69 = mem<u8>(reinterpret_cast<u8*>(v68) + 5214);
          v70 = P(v68 + 1);
          if ( v69 )
            mem<u8>(reinterpret_cast<u8*>(v70) + 5210) = P(v69 - 1);
          v71 = mem<u8>(reinterpret_cast<u8*>(v70) + 5214);
          v72 = P(v70 + 1);
          if ( v71 )
            mem<u8>(reinterpret_cast<u8*>(v72) + 5210) = P(v71 - 1);
          v73 = mem<u8>(reinterpret_cast<u8*>(v72) + 5214);
          v74 = P((s32)(v72 + 1));
          if ( v73 )
            mem<u8>(v74 + 5210) = P(v73 - 1);
          v54 = P((s32*)(v74 + 4));
          v55 += 9;
          --v56;
        }
        while ( v56 );
        v75 = 0;
        v76 = 5;
        do
        {
          if ( mem<u8>(reinterpret_cast<u8*>(v32) + 5690) )
            --mem<u8>(reinterpret_cast<u8*>(v32) + 5690);
          v77 = mem<u8>(reinterpret_cast<u8*>(v32) + 5694);
          v78 = P(v32 + 1);
          if ( v77 )
            mem<u8>(reinterpret_cast<u8*>(v78) + 5690) = P(v77 - 1);
          v79 = mem<u8>(reinterpret_cast<u8*>(v78) + 5694);
          v80 = P(v78 + 1);
          if ( v79 )
            mem<u8>(reinterpret_cast<u8*>(v80) + 5690) = P(v79 - 1);
          v81 = mem<u8>(reinterpret_cast<u8*>(v80) + 5694);
          v82 = P(v80 + 1);
          if ( v81 )
            mem<u8>(reinterpret_cast<u8*>(v82) + 5690) = P(v81 - 1);
          v83 = mem<u8>(reinterpret_cast<u8*>(v82) + 5694);
          v84 = P(v82 + 1);
          if ( v83 )
            mem<u8>(reinterpret_cast<u8*>(v84) + 5690) = P(v83 - 1);
          v85 = mem<u8>(reinterpret_cast<u8*>(v84) + 5694);
          v86 = P(v84 + 1);
          if ( v85 )
            mem<u8>(reinterpret_cast<u8*>(v86) + 5690) = P(v85 - 1);
          v87 = mem<u8>(reinterpret_cast<u8*>(v86) + 5694);
          v88 = P(v86 + 1);
          if ( v87 )
            mem<u8>(reinterpret_cast<u8*>(v88) + 5690) = P(v87 - 1);
          v89 = mem<u8>(reinterpret_cast<u8*>(v88) + 5694);
          v90 = P(v88 + 1);
          if ( v89 )
            mem<u8>(reinterpret_cast<u8*>(v90) + 5690) = P(v89 - 1);
          v91 = mem<u8>(reinterpret_cast<u8*>(v90) + 5694);
          v92 = P(v90 + 1);
          if ( v91 )
            mem<u8>(reinterpret_cast<u8*>(v92) + 5690) = P(v91 - 1);
          v93 = mem<u8>(reinterpret_cast<u8*>(v92) + 5694);
          v94 = P((s32)(v92 + 1));
          if ( v93 )
            mem<u8>(v94 + 5690) = P(v93 - 1);
          v32 = P((s32*)(v94 + 4));
          v75 += 9;
          --v76;
        }
        while ( v76 );
      }
      print_dfont(0, 0, "DEBUG", 0xFFFFFFFF, 17, 4);
      str__FPce = P((char*)make_str("%d", mem<u32>(&v1[4 * G<s32>(0x805ABD7C)])));
      { print_dfont(95, 0, P(str__FPce), 0xFFFFFFFF, 17, 4); return 0; }
    }
    if ( v23 < 2 )
    {
      if ( a1[382] )
      {
        if ( v23 >= 0 )
        {
          v1 = P(&v138);
          v2 = P((gc<u8>(0x804A34B8)));
        }
      }
      else
      {
        v1 = P(v140);
        v2 = P((gc<u8>(0x804A32A8)));
      }
      goto LABEL_45;
    }
    if ( v23 != 4 )
    {
      if ( v23 < 4 )
      {
        v1 = P(v140);
        v2 = P((gc<u8>(0x804A3328)));
      }
      goto LABEL_45;
    }
    if ( (v11 & 0x100) == 0 || a1[55] )
    {
      if ( (v11 & 0x200) == 0 || a1[55] )
      {
        if ( (g_pad[1].repeat & 1) == 0 || a1[55] )
        {
          if ( (g_pad[1].repeat & 2) != 0 && !a1[56] )
          {
            if ( G<s32>(0x805ABD90) >= 35 )
              G<s32>(0x805ABD90) = 0;
            else
              ++G<s32>(0x805ABD90);
          }
        }
        else if ( G<s32>(0x805ABD90) <= 0 )
        {
          G<s32>(0x805ABD90) = 35;
        }
        else
        {
          --G<s32>(0x805ABD90);
        }
      }
      else
      {
        flag_off(G<s32>(0x805ABD90) + 1914);
        if ( G<s32>(0x805ABD90) == 12 )
          g_word21BC = 0;
      }
    }
    else
    {
      flag_on(G<s32>(0x805ABD90) + 1914);
      if ( G<s32>(0x805ABD90) == 12 )
        g_word21BC = 1;
    }
    print_dfont(0, 0, "DEBUG", 0xFFFFFFFF, 17, 4);
    v24 = P((char*)make_str("%2d", G<s32>(0x805ABD90)));
    print_dfont(95, 0, P(v24), 0xFFFFFFFF, 17, 4);
    print_dfont(150, 0, P(mem<u32>(gc<u8>(0x80311B50) + 4 * (G<s32>(0x805ABD90)))), 0xFFFFFFFF, 17, 4);
    result = check_flag(G<s32>(0x805ABD90) + 1914);
    if ( result )
      { print_dfont(550, 0, "ON", 0xFFFFFFFF, 17, 4); return 0; }
  }
  return result;
}

// 8009D7A0 recipe_open__Fv
s32 recipe_open() {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    s32 (&v78)[8] = *reinterpret_cast<s32 (*)[8]>(frame_ + 8);
    f32& v79 = *reinterpret_cast<f32*>(frame_ + 16);
    u32 (&v80)[6] = *reinterpret_cast<u32 (*)[6]>(frame_ + 24);
    s32 v0 = 0;
    s32 v1 = 0;
    s16* v2 = nullptr;
    s32* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    u8* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u8* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    u8* v13 = nullptr;
    s32 v14 = 0;
    s32 v15 = 0;
    u8* v16 = nullptr;
    s32 v17 = 0;
    s32 v18 = 0;
    u8* v19 = nullptr;
    s32 v20 = 0;
    s32 v21 = 0;
    u8* v22 = nullptr;
    s32 v23 = 0;
    s32 v24 = 0;
    u8* v25 = nullptr;
    s32 v26 = 0;
    s32 v27 = 0;
    u8* v28 = nullptr;
    s32 v29 = 0;
    s32 v30 = 0;
    u8* v31 = nullptr;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    u32* v36 = nullptr;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    u8* v40 = nullptr;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    u8* v44 = nullptr;
    s32 v45 = 0;
    s32 v46 = 0;
    u8* v47 = nullptr;
    s32 v48 = 0;
    s32 v49 = 0;
    u8* v50 = nullptr;
    s32 v51 = 0;
    s32 v52 = 0;
    u8* v53 = nullptr;
    s32 v54 = 0;
    s32 v55 = 0;
    u8* v56 = nullptr;
    s32 v57 = 0;
    s32 v58 = 0;
    u8* v59 = nullptr;
    s32 v60 = 0;
    s32 v61 = 0;
    u8* v62 = nullptr;
    s32 v63 = 0;
    s32 v64 = 0;
    u8* v65 = nullptr;
    s32 v66 = 0;
    s32 v67 = 0;
    s32 v68 = 0;
    s32 v69 = 0;
    s32 v70 = 0;
    s32 v71 = 0;
    s32 i = 0;
    s32 v73 = 0;
    s32 v74 = 0;
    s32 j = 0;
    s32 item_data__FiP12ITEMGET_INFOi = 0;
    s32 result = 0;

  v0 = 0;
  if ( mem<s32>(gc<u8>(0x804A3760)) >= 250 )
    flag_on(1252);
  if ( mem<s32>(gc<u8>(0x804A3760)) >= 500 )
    flag_on(1253);
  if ( (u32)&g_skipFrames >= 0x20F580 )
    flag_on(1256);
  if ( (u32)&g_skipFrames >= 0x317040 )
    flag_on(1257);
  if ( (u32)&g_skipFrames >= 0x41EB00 )
    flag_on(1258);
  v1 = 0;
  v2 = P((s16*)&g_frameCount);
  v3 = P(&g_frameCount);
  do
  {
    v0 += mem<s32>(v3 + (1494));
    if ( v0 >= 200 )
      flag_on(1264);
    if ( v0 >= 400 )
      flag_on(1265);
    if ( v0 >= 600 )
      flag_on(1266);
    ++v1;
    ++v3;
  }
  while ( v1 < 7 );
  v4 = 0;
  v5 = 0;
  v6 = P((u8*)&g_frameCount);
  v7 = 12;
  do
  {
    if ( v6[5210] + v6[5211] > 0 )
      ++v4;
    v8 = v6[5214];
    v9 = v6[5215];
    v10 = P(v6 + 4);
    if ( v8 + v9 > 0 )
      ++v4;
    v11 = v10[5214];
    v12 = v10[5215];
    v13 = P(v10 + 4);
    if ( v11 + v12 > 0 )
      ++v4;
    v14 = v13[5214];
    v15 = v13[5215];
    v16 = P(v13 + 4);
    if ( v14 + v15 > 0 )
      ++v4;
    v17 = v16[5214];
    v18 = v16[5215];
    v19 = P(v16 + 4);
    if ( v17 + v18 > 0 )
      ++v4;
    v20 = v19[5214];
    v21 = v19[5215];
    v22 = P(v19 + 4);
    if ( v20 + v21 > 0 )
      ++v4;
    v23 = v22[5214];
    v24 = v22[5215];
    v25 = P(v22 + 4);
    if ( v23 + v24 > 0 )
      ++v4;
    v26 = v25[5214];
    v27 = v25[5215];
    v28 = P(v25 + 4);
    if ( v26 + v27 > 0 )
      ++v4;
    v29 = v28[5214];
    v30 = v28[5215];
    v31 = P((s32)(v28 + 4));
    if ( v29 + v30 > 0 )
      ++v4;
    v32 = at<u8>(v31, 5214);
    v33 = at<u8>(v31, 5215);
    v34 = P(v31 + 4);
    if ( v32 + v33 > 0 )
      ++v4;
    v6 = P((u8*)(v34 + 4));
    v5 += 9;
    --v7;
  }
  while ( v7 );
  if ( v4 >= 15 )
    flag_on(1272);
  if ( v4 >= 30 )
    flag_on(1273);
  if ( v4 >= 70 )
    flag_on(1274);
  if ( mem<s32>(gc<u8>(0x804A3824)) >= 60 )
    flag_on(1276);
  if ( mem<s32>(gc<u8>(0x804A3824)) >= 100 )
    flag_on(1277);
  if ( mem<s32>(gc<u8>(0x804A3824)) >= 180 )
    flag_on(1278);
  if ( mem<s32>(gc<u8>(0x804A3828)) >= 7500 )
    flag_on(1279);
  if ( mem<s32>(gc<u8>(0x804A3828)) >= 15000 )
    flag_on(1280);
  if ( mem<s32>(gc<u8>(0x804A3828)) >= 100000 )
    flag_on(1281);
  if ( mem<s32>(gc<u8>(0x804A3828)) >= 200000 )
    flag_on(1282);
  v35 = 0;
  v36 = P(v80);
  v37 = 0;
  v80[0] = mem<s32>(gc<u8>(0x802699D8));
  v80[1] = mem<s32>(gc<u8>(0x802699DC));
  v80[2] = mem<s32>(gc<u8>(0x802699E0));
  v80[3] = mem<s32>(gc<u8>(0x802699E4));
  v80[4] = mem<s32>(gc<u8>(0x802699E8));
  v80[5] = mem<s32>(gc<u8>(0x802699EC));
  do
  {
    if ( check_flag(P(mem<u32>(v36))) )
      ++v35;
    ++v37;
    ++v36;
  }
  while ( v37 < 6 );
  if ( v35 == 6 )
    flag_on(1311);
  v38 = 0;
  v39 = 0;
  v40 = P((u8*)&g_frameCount);
  v41 = 10;
  do
  {
    if ( v40[4810] + v40[4811] > 0 )
      ++v38;
    v42 = v40[4814];
    v43 = v40[4815];
    v44 = P(v40 + 4);
    if ( v42 + v43 > 0 )
      ++v38;
    v45 = v44[4814];
    v46 = v44[4815];
    v47 = P(v44 + 4);
    if ( v45 + v46 > 0 )
      ++v38;
    v48 = v47[4814];
    v49 = v47[4815];
    v50 = P(v47 + 4);
    if ( v48 + v49 > 0 )
      ++v38;
    v51 = v50[4814];
    v52 = v50[4815];
    v53 = P(v50 + 4);
    if ( v51 + v52 > 0 )
      ++v38;
    v54 = v53[4814];
    v55 = v53[4815];
    v56 = P(v53 + 4);
    if ( v54 + v55 > 0 )
      ++v38;
    v57 = v56[4814];
    v58 = v56[4815];
    v59 = P(v56 + 4);
    if ( v57 + v58 > 0 )
      ++v38;
    v60 = v59[4814];
    v61 = v59[4815];
    v62 = P(v59 + 4);
    if ( v60 + v61 > 0 )
      ++v38;
    v63 = v62[4814];
    v64 = v62[4815];
    v65 = P((s32)(v62 + 4));
    if ( v63 + v64 > 0 )
      ++v38;
    v66 = at<u8>(v65, 4814);
    v67 = at<u8>(v65, 4815);
    v68 = P(v65 + 4);
    if ( v66 + v67 > 0 )
      ++v38;
    v40 = P((u8*)(v68 + 4));
    v39 += 9;
    --v41;
  }
  while ( v41 );
  if ( v38 >= 10 )
    flag_on(1316);
  if ( v38 >= 20 )
    flag_on(1317);
  if ( mem<s16>(gc<u8>(0x804A329E)) >= 600 )
    flag_on(1318);
  if ( mem<s16>(gc<u8>(0x804A329E)) >= 800 )
    flag_on(1319);
  v69 = 0;
  v70 = 25;
  do
  {
    if ( mem<s16>(v2 + (1318)) > 0 )
      ++v69;
    if ( mem<s16>(v2 + (1319)) > 0 )
      ++v69;
    if ( mem<s16>(v2 + (1320)) > 0 )
      ++v69;
    if ( mem<s16>(v2 + (1321)) > 0 )
      ++v69;
    if ( mem<s16>(v2 + (1322)) > 0 )
      ++v69;
    if ( mem<s16>(v2 + (1323)) > 0 )
      ++v69;
    v2 += 6;
    --v70;
  }
  while ( v70 );
  if ( v69 >= 30 )
    flag_on(1324);
  if ( mem<s32>(gc<u8>(0x804A3820)) >= 100 )
    flag_on(1326);
  if ( mem<s32>(gc<u8>(0x804A3820)) >= 50 )
    flag_on(1327);
  if ( mem<s32>(gc<u8>(0x804A2CB0) + 4 * (0)) + mem<s32>(gc<u8>(0x804A2D84)) + mem<s32>(gc<u8>(0x804A2E58)) + mem<s32>(gc<u8>(0x804A2F2C)) + mem<s32>(gc<u8>(0x804A3000)) + mem<s32>(gc<u8>(0x804A30D4)) + mem<s32>(gc<u8>(0x804A31A8)) >= 70000 )
    flag_on(1329);
  v71 = 0;
  for ( i = 0; i < 93; ++i )
  {
    v73 = dv_check_flag(P((u32*)&G<s32>(0x804A2BEC)), i, 1000);
    v71 += v73;
  }
  if ( v71 >= 30 )
    flag_on(1339);
  gc_memset(P((s32)v78), 0, 16);
  v74 = 0;
  for ( j = 0; j < 10; ++j )
  {
    item_data__FiP12ITEMGET_INFOi = dv_get_item_data(j, P(v78), 3);
    v74 += item_data__FiP12ITEMGET_INFOi;
  }
  if ( v79 >= (f64)100.0f )
    flag_on(1340);
  result = mem<s32>(gc<u8>(0x804A2CB0) + 4 * (53 * mem<u8>(gc<u8>(0x804A329B))));
  if ( mem<s32>(gc<u8>(0x804A2CB0) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295)))) + mem<s32>(gc<u8>(0x804A2CB0) + 4 * (53 * mem<u8>(gc<u8>(0x804A3296)))) + mem<s32>(gc<u8>(0x804A2CB0) + 4 * (53 * mem<u8>(gc<u8>(0x804A3297)))) + mem<s32>(gc<u8>(0x804A2CB0) + 4 * (53 * mem<u8>(gc<u8>(0x804A3298)))) + mem<s32>(gc<u8>(0x804A2CB0) + 4 * (53 * mem<u8>(gc<u8>(0x804A3299)))) + mem<s32>(gc<u8>(0x804A2CB0) + 4 * (53 * mem<u8>(gc<u8>(0x804A329A)))) + result >= 250000 )
    { flag_on(1341); return 0; }
  return result;
}

// 8009DEE0 sw_sort_control__FP12COCKPIT_WORKii
s32 sw_sort_control(u8* a1, s32 a2, s32 a3) {
    char* v3 = nullptr;
    s32 v4 = 0;
    s32 result = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s8 v11 = 0;
    s8 v12 = 0;
    s32 v13 = 0;
    s8 v14 = 0;
    char* v15 = nullptr;
    char* v16 = nullptr;
    s16 v17 = 0;
    char v18 = 0;
    char v19 = 0;
    char* v20 = nullptr;
    s32 v21 = 0;
    s8 v22 = 0;
    s8 v23 = 0;
    s8 v24 = 0;
    s8 v25 = 0;
    s8 v26 = 0;
    s8 v27 = 0;

  v4 = 0;
  result = 0;
  if ( a2 == 1 )
  {
    v7 = (s8)a1[382];
    if ( v7 == 2 )
    {
      a3 = 40;
      result = 5;
      v3 = P((char*)(gc<u8>(0x804A3698)));
    }
    else if ( v7 >= 2 )
    {
      if ( v7 == 4 )
      {
        v3 = P((char*)(gc<u8>(0x804A32A8)));
      }
      else if ( v7 < 4 )
      {
        a3 = 88;
        result = 5;
        v3 = P((char*)(gc<u8>(0x804A3328)));
      }
    }
    else if ( a1[382] )
    {
      if ( v7 >= 0 )
      {
        a3 = 112;
        v3 = P((char*)(gc<u8>(0x804A34B8)));
        result = (s8)a1[76];
      }
    }
    else
    {
      a3 = 24;
      result = 3;
      v3 = P((char*)(gc<u8>(0x804A32A8)));
    }
    v4 = (s8)a1[382];
    if ( a1[381] != 3 )
      result = 7;
  }
  if ( a2 == 2 )
  {
    a3 = 40;
    result = 9;
    v3 = P((char*)(gc<u8>(0x804A3698)));
    if ( a1[381] == 3 )
      result = 5;
    v4 = 2;
  }
  else if ( a2 == 3 )
  {
    a3 = 90;
    result = 9;
    v3 = P((char*)(gc<u8>(0x804A3328)));
    if ( a1[381] == 3 )
      result = 5;
    v4 = 3;
  }
  v8 = -1;
  if ( (&G<s16>(0x8047858C))[0] )
  {
    if ( !at<u32>(a1, 8) )
    {
      v9 = a1[381];
      if ( !v9 || v9 == 4 )
        v8 = (u16)(g_pad[0].cstickAngle + 0x2000) >> 14;
    }
  }
  if ( (g_pad[0].trig & 0x100) != 0 )
  {
    v10 = (s8)a1[381];
    if ( v10 == 3 )
    {
      v11 = a1[71];
      if ( v11 )
      {
        result = call_fn<s32>(mem<u32>(gc<u8>(0x80312180) + 4 * (v4)), v11 - 1);
      }
      else
      {
        a1[381] = 4;
        if ( a2 == 1 )
          a1[71] = a1[376];
        else
          a1[71] = 0;
      }
    }
    else if ( v10 == 4 )
    {
      v12 = a1[72];
      if ( v12 == -1 )
      {
        at<u16>(a1, 42) = P((s8)a1[71]);
        at<u16>(a1, 44) = P((s8)a1[379]);
        a1[72] = a1[71] + 1;
        v13 = (s8)a1[72];
        if ( v13 > result && (s8)a1[379] == a3 )
        {
          result = a1[71];
          a1[72] = result - 1;
        }
        else if ( v13 > result )
        {
          if ( (s8)++a1[379] > a3 )
            a1[379] = a3;
          a1[72] = result;
          v14 = a1[72];
          result = at<s16>(a1, 42);
          if ( v14 + (s8)a1[379] == result + at<s16>(a1, 44) )
            a1[72] = v14 - 1;
        }
      }
      else
      {
        result = -1;
        v15 = P(&v3[4 * at<s16>(a1, 42) + 4 * at<s16>(a1, 44)]);
        v16 = P(&v3[4 * v12 + 4 * (s8)a1[379]]);
        v17 = mem<u16>(v15);
        v18 = v15[2];
        v19 = v15[3];
        mem<u16>(v15) = mem<u16>(v16);
        v15[2] = v16[2];
        v15[3] = v16[3];
        v20 = P(&v3[4 * (s8)a1[72] + 4 * (s8)a1[379]]);
        mem<u16>(v20) = v17;
        v20[2] = v18;
        v20[3] = v19;
        a1[71] = a1[72];
        at<u16>(a1, 44) = -1;
        at<u16>(a1, 42) = -1;
        a1[72] = -1;
      }
    }
    at<u16>(a1, 40) = 1;
  }
  else if ( (g_pad[0].trig & 0x200) != 0 )
  {
    if ( a1[381] == 4 )
    {
      if ( (s8)a1[72] <= -1 )
      {
        a1[57] = 1;
        result = 0;
        a1[381] = 3;
        mem<u16>(a1 + 71) = 255;
      }
      else
      {
        a1[71] = at<u16>(a1, 42);
        result = at<s16>(a1, 44);
        a1[379] = result;
        at<u16>(a1, 42) = -1;
        a1[72] = -1;
      }
    }
    else
    {
      v21 = (s8)a1[52];
      a1[381] = v21 == 2 || v21 == 3;
      a1[57] = -1;
    }
    at<u16>(a1, 40) = 2;
  }
  else if ( (g_pad[0].repeat & 8) != 0 )
  {
    if ( a1[381] == 4 )
    {
      v22 = a1[72];
      if ( v22 == -1 )
      {
        if ( (--a1[71] & 0x80u) != 0 )
        {
          if ( (--a1[379] & 0x80u) == 0 )
          {
            a1[71] = 0;
          }
          else
          {
            a1[379] = a3;
            a1[71] = result;
          }
        }
      }
      else
      {
        a1[72] = v22 - 1;
        v23 = a1[72];
        if ( v23 + (s8)a1[379] == at<s16>(a1, 42) + at<s16>(a1, 44) )
          a1[72] = v23 - 1;
        if ( (a1[72] & 0x80u) != 0 )
        {
          if ( (--a1[379] & 0x80u) == 0 )
          {
            a1[72] = 0;
          }
          else
          {
            a1[379] = a3;
            a1[72] = result;
          }
        }
        v24 = a1[72];
        result = at<s16>(a1, 42);
        if ( v24 + (s8)a1[379] == result + at<s16>(a1, 44) )
          a1[72] = v24 - 1;
      }
    }
    else if ( (--a1[71] & 0x80u) != 0 )
    {
      a1[71] = result;
    }
    at<u16>(a1, 40) = 0;
  }
  else if ( (g_pad[0].repeat & 4) != 0 )
  {
    if ( a1[381] == 4 )
    {
      v25 = a1[72];
      if ( v25 == -1 )
      {
        if ( (s8)++a1[71] > result )
        {
          if ( (s8)++a1[379] <= a3 )
          {
            a1[71] = result;
          }
          else
          {
            a1[379] = 0;
            a1[71] = 0;
          }
        }
      }
      else
      {
        a1[72] = v25 + 1;
        v26 = a1[72];
        if ( v26 + (s8)a1[379] == at<s16>(a1, 42) + at<s16>(a1, 44) )
          a1[72] = v26 + 1;
        if ( (s8)a1[72] > result )
        {
          if ( (s8)++a1[379] <= a3 )
          {
            a1[72] = result;
          }
          else
          {
            a1[379] = 0;
            a1[72] = 0;
          }
        }
        v27 = a1[72];
        result = at<s16>(a1, 42);
        if ( v27 + (s8)a1[379] == result + at<s16>(a1, 44) )
          a1[72] = v27 + 1;
      }
    }
    else if ( (s8)++a1[71] > result )
    {
      a1[71] = 0;
    }
    at<u16>(a1, 40) = 0;
  }
  else if ( (g_pad[0].repeat & 2) != 0 || v8 == 2 )
  {
    a1[379] += result + 1;
    if ( (s8)a1[379] > a3 )
    {
      a1[379] = a3;
      a1[71] = result;
    }
    at<u32>(a1, 8) = 10;
  }
  else if ( (g_pad[0].repeat & 1) != 0 || !v8 )
  {
    a1[379] -= ++result;
    if ( (a1[379] & 0x80u) != 0 )
    {
      a1[379] = 0;
      a1[71] = 0;
    }
    at<u32>(a1, 8) = 10;
  }
  return result;
}

// 8009E624 sw_equip_remove__FP12COCKPIT_WORKs
s32 sw_equip_remove(u8* a1, s16 a2) {
    s8 v2 = 0;
    s32 v3 = 0;
    u16* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    char* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    u16* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    char* v13 = nullptr;

  v2 = a1[376];
  at<u16>(a1, 40) = 3;
  if ( a2 == 2 )
  {
    v8 = 2 * v2;
    v9 = mem<s16>((char*)(gc<u8>(0x804A2D68)) + 212 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])) + v8);
    if ( (s16)v9 > 0 )
    {
      v10 = P((u16*)(gc<u8>(0x804A3328)));
      v11 = 0;
      v12 = 100;
      while ( v9 != mem<u16>(v10) )
      {
        v10 += 2;
        ++v11;
        if ( !--v12 )
          return (s32)a1;
      }
      v13 = P((char*)(gc<u8>(0x804A3328)) + 4 * v11);
      ++v13[2];
      --v13[3];
      mem<u16>((char*)(gc<u8>(0x804A2D68)) + 212 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])) + v8) = -1;
      at<u16>(a1, 40) = 4;
    }
    else
    {
      at<u16>(a1, 40) = 3;
    }
  }
  else if ( a2 == 1 )
  {
    v3 = mem<s16>(gc<u8>(0x804A2D60) + 2 * (106 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])) + (s8)a1[376]));
    if ( (s16)v3 > 0 )
    {
      v4 = P((u16*)(gc<u8>(0x804A3698)));
      v5 = 0;
      v6 = 50;
      while ( v3 != mem<u16>(v4) )
      {
        v4 += 2;
        ++v5;
        if ( !--v6 )
          return (s32)a1;
      }
      v7 = P((char*)(gc<u8>(0x804A3698)) + 4 * v5);
      ++v7[2];
      --v7[3];
      mem<s16>(gc<u8>(0x804A2D60) + 2 * (106 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])) + (s8)a1[376])) = -1;
      at<u16>(a1, 40) = 4;
    }
    else
    {
      at<u16>(a1, 40) = 3;
    }
  }
  return (s32)a1;
}

// 8009E7D8 sw_equip__FP12COCKPIT_WORKs
s32 sw_equip(u8* a1, s16 a2) {
    alignas(8) u8 frame_[528] = {};  // original stack layout
    u8 (&v62)[492] = *reinterpret_cast<u8 (*)[492]>(frame_ + 8);
    u8* v2 = nullptr;
    u8* v5 = nullptr;
    s16 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32* v9 = nullptr;
    char v10 = 0;
    char v11 = 0;
    s32 result = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    u16* v16 = nullptr;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    u16* v21 = nullptr;
    s32 v22 = 0;
    s32 v23 = 0;
    u16* v24 = nullptr;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    u16* v28 = nullptr;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    u16* v33 = nullptr;
    s32 v34 = 0;
    s32 v35 = 0;
    u16* v36 = nullptr;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    u16* v40 = nullptr;
    s32 v41 = 0;
    u16* v42 = nullptr;
    s32 v43 = 0;
    u16* v44 = nullptr;
    s32 v45 = 0;
    u16* v46 = nullptr;
    s32 v47 = 0;
    s32 v48 = 0;
    s32 v49 = 0;
    u16* v50 = nullptr;
    s32 v51 = 0;
    s32 v52 = 0;
    s32 v53 = 0;
    u16* v54 = nullptr;
    s32 v55 = 0;
    u16* v56 = nullptr;
    s32 v57 = 0;
    u16* v58 = nullptr;
    s32 v59 = 0;
    u16* v60 = nullptr;
    s32 v61 = 0;

  v2 = P(v62);
  v5 = P(v62);
  v6 = -2;
  v7 = 15;
  do
  {
    v8 = 0;
    v5[3] = 0;
    v5[2] = 0;
    mem<u16>(v5) = 0;
    v5[7] = 0;
    v5[6] = 0;
    at<u16>(v5, 4) = 0;
    v5[11] = 0;
    v5[10] = 0;
    at<u16>(v5, 8) = 0;
    v5[15] = 0;
    v5[14] = 0;
    at<u16>(v5, 12) = 0;
    v5[19] = 0;
    v5[18] = 0;
    at<u16>(v5, 16) = 0;
    v5[23] = 0;
    v5[22] = 0;
    at<u16>(v5, 20) = 0;
    v5[27] = 0;
    v5[26] = 0;
    at<u16>(v5, 24) = 0;
    v5[31] = 0;
    v5[30] = 0;
    at<u16>(v5, 28) = 0;
    v5 += 32;
    --v7;
  }
  while ( v7 );
  v9 = P(&g_frameCount);
  do
  {
    if ( b_wep_equip_check( mem<u16>(reinterpret_cast<u8*>(v9) + 5208), mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[58] + 1) + 787))) == 1 && mem<u8>(reinterpret_cast<u8*>(v9) + 5210) + mem<u8>(reinterpret_cast<u8*>(v9) + 5211) > 0 )
    {
      v10 = mem<u8>(reinterpret_cast<u8*>(v9) + 5210);
      mem<u16>(v2) = mem<u16>(reinterpret_cast<u8*>(v9) + 5208);
      v11 = mem<u8>(reinterpret_cast<u8*>(v9) + 5211);
      v2[2] = v10;
      v2[3] = v11;
      v2 += 4;
    }
    ++v8;
    ++v9;
  }
  while ( v8 < 120 );
  result = (s8)a1[379];
  v13 = (s8)a1[377] + result;
  v14 = (s8)a1[376];
  if ( a2 == 1 )
  {
    v34 = 4 * v13;
    result = b_sub_wep_equip_check( mem<u16>((gc<u8>(0x804A3698)) + 2 * (2 * v13)), mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])) + 787)));
    if ( !mem<u8>((gc<u8>(0x804A3698)) + 1 * (v34 + 2)) )
      result = 0;
    if ( result )
    {
      v35 = mem<s16>(gc<u8>(0x804A2D60) + 2 * (106 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])) + (s8)a1[376]));
      if ( (s16)v35 > 0 )
      {
        v36 = P((u16*)(gc<u8>(0x804A3698)));
        v37 = 0;
        v38 = 10;
        do
        {
          if ( v35 == mem<u16>(v36) )
          {
            v39 = mem<u8>(reinterpret_cast<u8*>(v36) + 2);
            if ( v39 + mem<u8>(reinterpret_cast<u8*>(v36) + 3) > 0 )
            {
              mem<u8>(reinterpret_cast<u8*>(v36) + 2) = P(v39 + 1);
              --mem<u8>(reinterpret_cast<u8*>(v36) + 3);
            }
          }
          v40 = P(v36 + 2);
          if ( v35 == mem<u16>(v40) )
          {
            v41 = mem<u8>(reinterpret_cast<u8*>(v40) + 2);
            if ( v41 + mem<u8>(reinterpret_cast<u8*>(v40) + 3) > 0 )
            {
              mem<u8>(reinterpret_cast<u8*>(v40) + 2) = P(v41 + 1);
              --mem<u8>(reinterpret_cast<u8*>(v40) + 3);
            }
          }
          v42 = P(v40 + 2);
          if ( v35 == mem<u16>(v42) )
          {
            v43 = mem<u8>(reinterpret_cast<u8*>(v42) + 2);
            if ( v43 + mem<u8>(reinterpret_cast<u8*>(v42) + 3) > 0 )
            {
              mem<u8>(reinterpret_cast<u8*>(v42) + 2) = P(v43 + 1);
              --mem<u8>(reinterpret_cast<u8*>(v42) + 3);
            }
          }
          v44 = P(v42 + 2);
          if ( v35 == mem<u16>(v44) )
          {
            v45 = mem<u8>(reinterpret_cast<u8*>(v44) + 2);
            if ( v45 + mem<u8>(reinterpret_cast<u8*>(v44) + 3) > 0 )
            {
              mem<u8>(reinterpret_cast<u8*>(v44) + 2) = P(v45 + 1);
              --mem<u8>(reinterpret_cast<u8*>(v44) + 3);
            }
          }
          v46 = P(v44 + 2);
          if ( v35 == mem<u16>(v46) )
          {
            v47 = mem<u8>(reinterpret_cast<u8*>(v46) + 2);
            if ( v47 + mem<u8>(reinterpret_cast<u8*>(v46) + 3) > 0 )
            {
              mem<u8>(reinterpret_cast<u8*>(v46) + 2) = P(v47 + 1);
              --mem<u8>(reinterpret_cast<u8*>(v46) + 3);
            }
          }
          v36 = P(v46 + 2);
          v37 += 4;
          --v38;
        }
        while ( v38 );
      }
      mem<s16>(gc<u8>(0x804A2D60) + 2 * (106 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])) + (s8)a1[376])) = P(mem<u16>((char*)(gc<u8>(0x804A3698)) + v34));
      --mem<u8>((gc<u8>(0x804A3698)) + 1 * (v34 + 2));
      result = mem<u8>((gc<u8>(0x804A3698)) + 1 * (v34 + 3)) + 1;
      mem<u8>((gc<u8>(0x804A3698)) + 1 * (v34 + 3)) = P(result);
      at<u16>(a1, 40) = 4;
    }
    else
    {
      at<u16>(a1, 40) = 3;
    }
  }
  else if ( a2 >= 1 )
  {
    if ( a2 < 3 )
    {
      v48 = 4 * v13;
      result = b_fm_equip_check( mem<u16>((gc<u8>(0x804A3328)) + 2 * (2 * v13)), mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])) + 787)));
      if ( !mem<u8>((gc<u8>(0x804A3328)) + 1 * (v48 + 2)) )
        result = 0;
      if ( result )
      {
        v49 = mem<s16>((u32)((gc<u8>(0x804A2D68))) + 2 * (106 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])) + v14));
        if ( (s16)v49 > 0 )
        {
          v50 = P((u16*)(gc<u8>(0x804A3328)));
          v51 = 0;
          v52 = 20;
          do
          {
            if ( v49 == mem<u16>(v50) )
            {
              v53 = mem<u8>(reinterpret_cast<u8*>(v50) + 2);
              if ( v53 + mem<u8>(reinterpret_cast<u8*>(v50) + 3) > 0 )
              {
                mem<u8>(reinterpret_cast<u8*>(v50) + 2) = P(v53 + 1);
                --mem<u8>(reinterpret_cast<u8*>(v50) + 3);
              }
            }
            v54 = P(v50 + 2);
            if ( v49 == mem<u16>(v54) )
            {
              v55 = mem<u8>(reinterpret_cast<u8*>(v54) + 2);
              if ( v55 + mem<u8>(reinterpret_cast<u8*>(v54) + 3) > 0 )
              {
                mem<u8>(reinterpret_cast<u8*>(v54) + 2) = P(v55 + 1);
                --mem<u8>(reinterpret_cast<u8*>(v54) + 3);
              }
            }
            v56 = P(v54 + 2);
            if ( v49 == mem<u16>(v56) )
            {
              v57 = mem<u8>(reinterpret_cast<u8*>(v56) + 2);
              if ( v57 + mem<u8>(reinterpret_cast<u8*>(v56) + 3) > 0 )
              {
                mem<u8>(reinterpret_cast<u8*>(v56) + 2) = P(v57 + 1);
                --mem<u8>(reinterpret_cast<u8*>(v56) + 3);
              }
            }
            v58 = P(v56 + 2);
            if ( v49 == mem<u16>(v58) )
            {
              v59 = mem<u8>(reinterpret_cast<u8*>(v58) + 2);
              if ( v59 + mem<u8>(reinterpret_cast<u8*>(v58) + 3) > 0 )
              {
                mem<u8>(reinterpret_cast<u8*>(v58) + 2) = P(v59 + 1);
                --mem<u8>(reinterpret_cast<u8*>(v58) + 3);
              }
            }
            v60 = P(v58 + 2);
            if ( v49 == mem<u16>(v60) )
            {
              v61 = mem<u8>(reinterpret_cast<u8*>(v60) + 2);
              if ( v61 + mem<u8>(reinterpret_cast<u8*>(v60) + 3) > 0 )
              {
                mem<u8>(reinterpret_cast<u8*>(v60) + 2) = P(v61 + 1);
                --mem<u8>(reinterpret_cast<u8*>(v60) + 3);
              }
            }
            v50 = P(v60 + 2);
            v51 += 4;
            --v52;
          }
          while ( v52 );
        }
        mem<u16>((u32)((gc<u8>(0x804A2D68))) + 2 * (106 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])) + v14)) = mem<u16>((char*)(gc<u8>(0x804A3328)) + v48);
        --mem<u8>((gc<u8>(0x804A3328)) + 1 * (v48 + 2));
        result = mem<u8>((gc<u8>(0x804A3328)) + 1 * (v48 + 3));
        mem<u8>((gc<u8>(0x804A3328)) + 1 * (v48 + 3)) = P(result + 1);
        at<u16>(a1, 40) = 5;
      }
      else
      {
        at<u16>(a1, 40) = 3;
      }
    }
  }
  else if ( a2 >= 0 )
  {
    v15 = 4 * v13;
    result = (s32)(gc<u8>(0x804A34B8));
    if ( v62[4 * v13 + 2] )
    {
      v16 = P((u16*)(gc<u8>(0x804A34B8)));
      v17 = 0;
      v18 = shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[58] + 1) + 832)));
      v19 = 40;
      do
      {
        if ( v18 == mem<u16>(v16) )
        {
          v20 = mem<u8>(reinterpret_cast<u8*>(v16) + 2);
          if ( v20 + mem<u8>(reinterpret_cast<u8*>(v16) + 3) > 0 )
          {
            v6 = -1;
            mem<u8>(reinterpret_cast<u8*>(v16) + 2) = P(v20 + 1);
            --mem<u8>(reinterpret_cast<u8*>(v16) + 3);
          }
        }
        if ( v6 == -2 && !mem<u16>(v16) )
          v6 = v17;
        v21 = P(v16 + 2);
        v22 = v17 + 1;
        if ( v18 == mem<u16>(v21) )
        {
          v23 = mem<u8>(reinterpret_cast<u8*>(v21) + 2);
          if ( v23 + mem<u8>(reinterpret_cast<u8*>(v21) + 3) > 0 )
          {
            v6 = -1;
            mem<u8>(reinterpret_cast<u8*>(v21) + 2) = P(v23 + 1);
            --mem<u8>(reinterpret_cast<u8*>(v21) + 3);
          }
        }
        if ( v6 == -2 && !mem<u16>(v21) )
          v6 = v22;
        v24 = P(v21 + 2);
        v25 = v22 + 1;
        if ( v18 == mem<u16>(v24) )
        {
          v26 = mem<u8>(reinterpret_cast<u8*>(v24) + 2);
          if ( v26 + mem<u8>(reinterpret_cast<u8*>(v24) + 3) > 0 )
          {
            v6 = -1;
            mem<u8>(reinterpret_cast<u8*>(v24) + 2) = P(v26 + 1);
            --mem<u8>(reinterpret_cast<u8*>(v24) + 3);
          }
        }
        if ( v6 == -2 && !mem<u16>(v24) )
          v6 = v25;
        v16 = P(v24 + 2);
        v17 = v25 + 1;
        --v19;
      }
      while ( v19 );
      if ( v6 > -1 )
      {
        v27 = 4 * v6;
        mem<u16>(gc<u8>(0x804A34B8) + 1 * (v27)) = P(v18);
        ++mem<u8>(gc<u8>(0x804A34B8) + 1 * (v27 + 2));
      }
      v28 = P((u16*)(gc<u8>(0x804A34B8)));
      v29 = 0;
      v30 = 60;
      do
      {
        v31 = mem<u16>(v28);
        if ( mem<u16>(&v62[v15]) == v31 && mem<u8>(reinterpret_cast<u8*>(v28) + 2) + mem<u8>(reinterpret_cast<u8*>(v28) + 3) > 0 )
        {
          mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[58] + 1) + 832)) = P(set_hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[58] + 1) + 832)), v31));
          --mem<u8>(reinterpret_cast<u8*>(v28) + 2);
          ++mem<u8>(reinterpret_cast<u8*>(v28) + 3);
        }
        result = mem<u16>(&v62[v15]);
        v33 = P(v28 + 2);
        v32 = mem<u16>(v33);
        if ( result == v32 )
        {
          result = mem<u8>(reinterpret_cast<u8*>(v33) + 2) + mem<u8>(reinterpret_cast<u8*>(v33) + 3);
          if ( result > 0 )
          {
            mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[58] + 1) + 832)) = P(set_hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[58] + 1) + 832)), v32));
            --mem<u8>(reinterpret_cast<u8*>(v33) + 2);
            result = mem<u8>(reinterpret_cast<u8*>(v33) + 3) + 1;
            mem<u8>(reinterpret_cast<u8*>(v33) + 3) = P(result);
          }
        }
        v28 = P(v33 + 2);
        ++v29;
        --v30;
      }
      while ( v30 );
      at<u16>(a1, 40) = 4;
    }
    else
    {
      at<u16>(a1, 40) = 3;
    }
  }
  return result;
}

// 8009EF90 sw_recipe_cheak__FP12COCKPIT_WORKiPii
s32 sw_recipe_cheak(u8* a1, s32 a2, s32* a3, s32 a4) {
    alignas(8) u8 frame_[96] = {};  // original stack layout
    u32 (&v15)[17] = *reinterpret_cast<u32 (*)[17]>(frame_ + 8);
    s32 v6 = 0;
    s32 v7 = 0;
    u32* v8 = nullptr;
    s32 i = 0;
    s32 v10 = 0;
    s32* v11 = nullptr;
    s32 v12 = 0;
    s32* v13 = nullptr;

  v6 = 0;
  v7 = 0;
  gc_memset(P((s32)v15), 0, 60);
  b_get_fm_recipe(P((u8*)v15), a2);
  if ( check_flag(a2 + 1249) )
  {
    mem<s32>(a3) = 0;
  }
  else
  {
    v6 = 1;
    mem<s32>(a3) = 1;
  }
  v8 = P(v15);
  for ( i = 0; i < v15[0]; ++i )
  {
    v10 = mem<u32>(v8 + (3));
    if ( v10 == 2 )
    {
      if ( shop_search_num(P(mem<u32>(v8 + (4))), 3, 0) < mem<u32>(v8 + (5)) )
        ++v6;
    }
    else if ( v10 >= 2 )
    {
      if ( v10 < 4 && shop_search_num(P(mem<u32>(v8 + (4))), 2, 0) < mem<u32>(v8 + (5)) )
        ++v6;
    }
    else if ( v10 )
    {
      if ( v10 >= 0 && shop_search_num(P(mem<u32>(v8 + (4))), 1, 0) < mem<u32>(v8 + (5)) )
        ++v6;
    }
    else if ( shop_search_num(P(mem<u32>(v8 + (4))), 0, 0) < mem<u32>(v8 + (5)) )
    {
      ++v6;
    }
    v8 += 3;
  }
  v11 = P(&g_frameCount);
  v12 = mem<u8>(gc<u8>(0x804A3294));
  if ( mem<u8>(gc<u8>(0x804A3294)) > 0 )
  {
    do
    {
      v13 = P(&(&g_frameCount)[53 * mem<s8>(reinterpret_cast<u8*>(v11) + 4661)]);
      if ( mem<s32>(v13 + (787)) == 5 )
      {
        if ( mem<s32>(v13 + (786)) < v15[2] )
          ++v6;
        v7 = 1;
      }
      v11 = P((s32*)((char*)v11 + 1));
      --v12;
    }
    while ( v12 );
  }
  if ( !v7 )
    ++v6;
  if ( mem<s32>(gc<u8>(0x804A2C98)) < v15[1] )
    ++v6;
  if ( shop_search_num(a2, 3, 2) >= 9 )
    ++v6;
  return v6;
}

// 8009F184 sw_item_operation__FP12COCKPIT_WORKiii
s32 sw_item_operation(u8* a1, s32 a2, s32 a3, s32 a4) {
    s32 result = 0;
    u8* v7 = nullptr;

  result = -1;
  if ( a3 <= 0 )
    return 1;
  if ( a2 == 2 )
  {
    if ( a4 == 2 )
    {
      item_add(a3 | 0x30000);
      return a3;
    }
    result = b_search_sub_wep(a3);
    a2 = (s32)(gc<u8>(0x804A3698));
  }
  else if ( a2 >= 2 )
  {
    if ( a2 < 4 )
    {
      if ( a4 == 2 )
      {
        item_add(a3 | 0x20000);
        return a3;
      }
      result = b_search_fm(a3);
      a2 = (s32)(gc<u8>(0x804A3328));
    }
  }
  else if ( a2 )
  {
    if ( a2 >= 0 )
    {
      if ( a4 == 2 )
      {
        item_add(a3 | 0x10000);
        return a3;
      }
      result = b_search_wep(a3);
      a2 = (s32)(gc<u8>(0x804A34B8));
    }
  }
  else
  {
    if ( a4 == 2 )
    {
      item_add(a3);
      return a3;
    }
    result = b_search_item(a3);
    a2 = (s32)(gc<u8>(0x804A32A8));
  }
  if ( result != -1 && a4 )
  {
    v7 = P((u8*)(a2 + 4 * result + 2));
    if ( *v7 && a4 == 3 )
    {
      --*v7;
    }
    else if ( *v7 )
    {
      if ( a4 > 3 )
        *v7 -= a4 - 3;
    }
    return (u8)*v7;
  }
  return result;
}

// 8009F314 sw_kaiwawin_mini__FP12COCKPIT_WORKii
s32 sw_kaiwawin_mini(u8* a1, s32 a2, s32 a3) {
    s16 v3 = 0;
    s16 v4 = 0;
    char v6 = 0;
    s8 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;

  v3 = a3;
  v4 = a2;
  if ( (g_pad[0].repeat & 8) != 0 )
  {
    v6 = a1[377] - 1;
    a1[377] = v6;
    if ( v6 >= 0 )
      at<u16>(a1, 40) = 0;
    else
      a1[377] = 0;
  }
  else if ( (g_pad[0].repeat & 4) != 0 )
  {
    v7 = a1[377] + 1;
    a1[377] = v7;
    if ( v7 <= 1 )
      at<u16>(a1, 40) = 0;
    else
      a1[377] = 1;
  }
  else if ( (g_pad[0].trig & 0x100) != 0 )
  {
    a1[75] = a1[377] + 2;
    at<u16>(a1, 40) = 1;
  }
  else if ( (g_pad[0].trig & 0x200) != 0 )
  {
    a1[75] = 3;
    at<u16>(a1, 40) = 2;
  }
  disp_sprite( a2 + 18, a3 + 32 * (s8)a1[377] + 11, 475, at<s16>(a1, 36) | 0xFF000000, 18, 2, nullptr);
  v8 = name2id("subgamen");
  print_mes2(v4 + 60, v3 + 13, 32, -1, -1, v8, 200, 2);
  at<u16>(a1, 24) += 4;
  if ( at<s16>(a1, 24) >= 194 )
    at<u16>(a1, 24) = -4;
  disp_sprite(v4, v3, 466, 0xFFFFFFFF, 18, 2, nullptr);
  v9 = name2id("white");
  disp_panel2( v4 - 30, v3, v4 + 18, v3 + 82, at<u16>(a1, 24), 0, 300.0f, 20, 0x80000000, v9, 0.0f, 1.0f, 3);
  v10 = name2id("new2");
  { disp_panel2( v4 - 30, v3, v4 + 214, v3 + 82, 0, 0, 200.0f, 21, 0xFFFFFFFF, v10, 0.0f, 1.0f, 3); return 0; }
}

// 8009F570 sw_disp_spkazu__FP12COCKPIT_WORKiiiii
s32 sw_disp_spkazu(u8* a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    alignas(8) u8 frame_[144] = {};  // original stack layout
    char (&v14)[32] = *reinterpret_cast<char (*)[32]>(frame_ + 8);
    s32 (&v15)[4] = *reinterpret_cast<s32 (*)[4]>(frame_ + 40);
    s32& v16 = *reinterpret_cast<s32*>(frame_ + 44);
    u32& v17 = *reinterpret_cast<u32*>(frame_ + 48);
    s16 v7 = 0;
    s16 v8 = 0;
    u32 v10 = 0;
    char* v11 = nullptr;
    s32 i = 0;

  v7 = a3;
  v8 = a4;
  v10 = -1;
  if ( a6 )
  {
    switch ( a6 )
    {
      case -1:
        a1 = P((u8*)-65536);
        v10 = -65281;
        break;
      case -2:
        a1 = P((u8*)-9568256);
        v10 = -9558529;
        break;
      case -3:
        a1 = P((u8*)-16711680);
        v10 = -16743681;
        break;
      case -4:
        a1 = P((u8*)16580608);
        v10 = 16578815;
        break;
      case -7:
        a1 = P((u8*)2021130240);
        v10 = 2021161215;
        break;
      case -10:
        a1 = P((u8*)-10158080);
        v10 = -10172161;
        break;
      default:
        if ( a6 >= 0 )
        {
          b_get_status( P(v15), mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *((char*)&(&g_frameCount)[1140] + a6 + 1) + 787)));
          a1 = P(v17);
          if ( v16 < (s32)v17 )
          {
            if ( v16 < (s32)v17 / 2 )
            {
              if ( v16 )
              {
                a1 = P((u8*)-65536);
                v10 = -65281;
              }
              else
              {
                a1 = P((u8*)-16777216);
                v10 = -16776961;
              }
            }
            else
            {
              v10 = -1;
            }
          }
          else
          {
            v10 = -1;
          }
        }
        break;
    }
  }
  else
  {
    v10 = -1;
  }
  switch ( a5 )
  {
    case 1:
      a1 = P((u8*)sprintf(P(v14), "%d", a2));
      break;
    case 2:
      a1 = P((u8*)sprintf(P(v14), "%2d", a2));
      break;
    case 3:
      a1 = P((u8*)sprintf(P(v14), "%3d", a2));
      break;
    case 4:
      a1 = P((u8*)sprintf(P(v14), "%4d", a2));
      break;
    case 5:
      a1 = P((u8*)sprintf(P(v14), "%5d", a2));
      break;
    case 6:
      a1 = P((u8*)sprintf(P(v14), "%6d", a2));
      break;
    case 7:
      a1 = P((u8*)sprintf(P(v14), "%7d", a2));
      break;
    default:
      break;
  }
  v11 = P(v14);
  for ( i = 0; i < a5; ++i )
  {
    a1 = P((u8*)*v11);
    if ( (s32)a1 >= 48 && *v11 <= 57 )
      disp_sprite(v7, v8, (u16)a1 + 47, v10, 18, 4, nullptr);
    ++v11;
    v7 += 13;
  }
  return (s32)a1;
}

// 8009F7D0 sw_set_config__FP12COCKPIT_WORKi
s32 sw_set_config(u8* a1, s32 a2) {
    f32* v2 = nullptr;
    f64 v4 = 0;
    s32 v5 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;

  v2 = P((f32*)a1);
  if ( a2 )
  {
    if ( a2 == 1 )
    {
      v7 = g_textSpeed ^ 0x80000000;
      at<f32>(a1, 128) = (f64)(s32)(g_textSpeed);
      v8 = g_vibrationOff ^ 0x80000000;
      at<f32>(a1, 132) = (f64)(s32)(g_vibrationOff);
      v9 = g_soundMode ^ 0x80000000;
      at<f32>(a1, 136) = (f64)(s32)(g_soundMode);
      v10 = g_seVolume ^ 0x80000000;
      at<f32>(a1, 140) = (f64)(s32)(g_seVolume);
      v11 = g_bgmVolume ^ 0x80000000;
      at<f32>(a1, 144) = (f64)(s32)(g_bgmVolume);
      v12 = g_option21C6 ^ 0x80000000;
      at<f32>(a1, 148) = (f64)(s32)(g_option21C6);
      v13 = g_option21C5 ^ 0x80000000;
      at<f32>(a1, 152) = (f64)(s32)(g_option21C5);
      Se_Master_Vol((s32)at<f32>(a1, 140));
      return P(Stream_Vol_All((s32)mem<f32>(v2 + (36))));
    }
    else if ( a2 == 2 )
    {
      v14 = g_vibrationOff ^ 0x80000000;
      g_textSpeed = (u32)(s32)at<f32>(a1, 128) >> 24;
      v4 = at<f32>(a1, 132);
      g_vibrationOff = (s32)v4;
      if ( (f32)((f64)(s32)(g_vibrationOff)) != v4 )
        vibration_set_mode((s8)(s32)v4);
      g_soundMode = (s32)mem<f32>(v2 + (34));
      v5 = (s32)mem<f32>(v2 + (35));
      g_seVolume = v5;
      g_bgmVolume = (s32)mem<f32>(v2 + (36));
      g_option21C6 = (s32)mem<f32>(v2 + (37));
      g_option21C5 = (s32)mem<f32>(v2 + (38));
      Se_Master_Vol(v5);
      return P(Stream_Vol_All((s32)mem<f32>(v2 + (36))));
    }
  }
  else
  {
    g_textSpeed = 1;
    g_vibrationOff = 0;
    g_bgmVolume = 100;
    g_seVolume = 127;
    g_option21C6 = 0;
    g_option21C7 = 0;
    g_option21C5 = 2;
    { vibration_set_mode(0); return 0; }
  }
  return (s32)a1;
}

// 8009FA78 sw_disp_caption__FP12COCKPIT_WORK
s32 sw_disp_caption(u8* a1) {
    alignas(8) u8 frame_[640] = {};  // original stack layout
    u32 (&v94)[7] = *reinterpret_cast<u32 (*)[7]>(frame_ + 16);
    u32 (&v95)[6] = *reinterpret_cast<u32 (*)[6]>(frame_ + 44);
    u32 (&v96)[11] = *reinterpret_cast<u32 (*)[11]>(frame_ + 68);
    u8 (&v97)[480] = *reinterpret_cast<u8 (*)[480]>(frame_ + 112);
    s32 v1 = 0;
    s32 v2 = 0;
    s32* v4 = nullptr;
    s32 a7 = 0;
    s16 v6 = 0;
    s16 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 result = 0;
    s32 v11 = 0;
    u64 v12 = 0;
    s32 v13 = 0;
    s16 waza_caption__Fi = 0;
    u64 v15 = 0;
    s32 v16 = 0;
    u64 v17 = 0;
    s16 v18 = 0;
    u64 v19 = 0;
    u64 v20 = 0;
    s8 v21 = 0;
    s8 v22 = 0;
    s32* v23 = nullptr;
    s32* v24 = nullptr;
    s32* v25 = nullptr;
    s32* v26 = nullptr;
    u64 v27 = 0;
    s32 v28 = 0;
    u64 v29 = 0;
    s8 v30 = 0;
    u8* v31 = nullptr;
    u8* v32 = nullptr;
    s32 v33 = 0;
    s32 v34 = 0;
    s32* v35 = nullptr;
    char v36 = 0;
    char v37 = 0;
    s32 v38 = 0;
    s16 v39 = 0;
    u64 v40 = 0;
    s32 v41 = 0;
    s32 wep_caption__Fi = 0;
    s16 v43 = 0;
    s32 v44 = 0;
    u64 v45 = 0;
    s32 v46 = 0;
    u64 v47 = 0;
    s32 v48 = 0;
    s32 v49 = 0;
    s16 v50 = 0;
    u64 v51 = 0;
    s32 v52 = 0;
    s32 v53 = 0;
    s32 v54 = 0;
    s16 v55 = 0;
    s32 sub_wep_caption__Fi = 0;
    s16 v57 = 0;
    u64 v58 = 0;
    u64 v59 = 0;
    u64 v60 = 0;
    u64 v61 = 0;
    s32 v62 = 0;
    u64 v63 = 0;
    u64 v64 = 0;
    s32 v65 = 0;
    s32* v66 = nullptr;
    s32 v67 = 0;
    s32 v68 = 0;
    s16 v69 = 0;
    char* v70 = nullptr;
    s32 v71 = 0;
    s32 v72 = 0;
    s16 v73 = 0;
    u64 v74 = 0;
    s32 fm_caption__Fi = 0;
    s32 v76 = 0;
    u64 v77 = 0;
    u64 v78 = 0;
    u64 v79 = 0;
    s8 v80 = 0;
    u64 v81 = 0;
    u64 v82 = 0;
    u64 v83 = 0;
    u64 v84 = 0;
    u64 v85 = 0;
    u64 v86 = 0;
    s32 v87 = 0;
    bool v88 = 0;
    u64 v89 = 0;
    u64 v90 = 0;
    u64 v91 = 0;
    s32 v92 = 0;
    u64 v93 = 0;

  v4 = P(v96);
  a7 = 0;
  v6 = 0;
  v7 = 0;
  v8 = 0;
  v9 = 0;
  result = mem<s32>(gc<u8>(0x802699C0));
  v95[0] = mem<s32>(gc<u8>(0x80269994));
  v95[1] = mem<s32>(gc<u8>(0x80269998));
  v95[2] = mem<s32>(gc<u8>(0x8026999C));
  v95[3] = mem<s32>(gc<u8>(0x802699A0));
  v95[4] = mem<s32>(gc<u8>(0x802699A4));
  v95[5] = mem<s32>(gc<u8>(0x802699A8));
  v94[0] = mem<s32>(gc<u8>(0x802699AC));
  v94[1] = mem<s32>(gc<u8>(0x802699B0));
  v94[2] = mem<s32>(gc<u8>(0x802699B4));
  v94[3] = mem<s32>(gc<u8>(0x802699B8));
  v94[4] = mem<s32>(gc<u8>(0x802699BC));
  v94[5] = mem<s32>(gc<u8>(0x802699C0));
  v94[6] = mem<s32>(gc<u8>(0x802699C4));
  do
  {
    v11 = 0;
    switch ( v9 )
    {
      case 3:
        result = check_flag(22);
        v11 = result == 0;
        break;
      case 4:
        result = check_flag(1352);
        v11 = result == 0;
        break;
      case 9:
        result = check_flag(1353);
        v11 = result == 0;
        break;
      case 10:
        result = check_flag(1921);
        v11 = result == 0;
        break;
    }
    if ( !v11 )
      mem<s32>(v4++) = P(v9);
    ++v9;
  }
  while ( v9 < 11 );
  switch ( a1[52] )
  {
    case 0u:
      if ( a1[381] )
      {
        if ( (s8)a1[376] <= 2 )
          v8 = 153;
        else
          v8 = 533;
      }
      else if ( mem<s16>(gc<u8>(0x804A329E)) - v95[(s8)a1[376]] >= 0 )
      {
        v8 = 61;
      }
      else
      {
        v8 = 152;
      }
      v13 = (s8)a1[376] + 1;
      b_set_waza_caption_string(v13);
      waza_caption__Fi = b_get_waza_caption(v13);
      v15 = name2id("caption");
      disp_mes(20, 380, v15, waza_caption__Fi, 0, 255, 4);
      goto LABEL_185;
    case 1u:
      v16 = a1[381];
      if ( v16 == 3 )
      {
        v17 = name2id("subgamen");
        disp_mes(24, 20, v17, 339, 0, 255, 4);
        v18 = 342;
        if ( !a1[71] )
          v18 = 340;
        goto LABEL_131;
      }
      if ( v16 )
      {
        if ( v16 == 4 )
          v8 = 343;
        else
          v8 = 77;
      }
      else
      {
        v8 = (s8)a1[382] + 71;
      }
      if ( a1[382] != 4 && !v16 )
      {
        if ( g_language )
        {
          v19 = name2id("subgamen");
          disp_mes(456, 20, v19, 76, 0, 255, 4);
        }
        else
        {
          v20 = name2id("subgamen");
          disp_mes(480, 20, v20, 76, 0, 255, 4);
        }
      }
      v21 = a1[381];
      if ( v21 >= 3 )
      {
        if ( v21 == 4 && (s8)a1[72] == -1 )
        {
          v6 = (s8)a1[71];
        }
        else if ( v21 == 4 && (s8)a1[72] != -1 )
        {
          v6 = (s8)a1[72];
        }
      }
      else
      {
        v6 = (s8)a1[376];
      }
      v22 = a1[382];
      if ( v22 == 2 )
      {
        v25 = P(&(&g_frameCount)[v6 + (s8)a1[379]]);
        v2 = mem<u16>(reinterpret_cast<u8*>(v25) + 5688);
        v1 = mem<u8>(reinterpret_cast<u8*>(v25) + 5690);
        v7 = mem<u8>(reinterpret_cast<u8*>(v25) + 5691);
      }
      else if ( v22 >= 2 )
      {
        if ( v22 == 4 )
        {
          v2 = v6 + (s8)a1[379];
          v1 = v2;
        }
        else if ( v22 < 4 )
        {
          v26 = P(&(&g_frameCount)[v6 + (s8)a1[379]]);
          v2 = mem<u16>(reinterpret_cast<u8*>(v26) + 4808);
          v1 = mem<u8>(reinterpret_cast<u8*>(v26) + 4810);
          v7 = mem<u8>(reinterpret_cast<u8*>(v26) + 4811);
        }
      }
      else if ( v22 )
      {
        if ( v22 >= 0 )
        {
          v24 = P(&(&g_frameCount)[v6 + (s8)a1[379]]);
          v2 = mem<u16>(reinterpret_cast<u8*>(v24) + 5208);
          v1 = mem<u8>(reinterpret_cast<u8*>(v24) + 5210);
          v7 = mem<u8>(reinterpret_cast<u8*>(v24) + 5211);
        }
      }
      else
      {
        v23 = P(&(&g_frameCount)[v6 + (s8)a1[379]]);
        v2 = mem<u16>(reinterpret_cast<u8*>(v23) + 4680);
        v1 = mem<u8>(reinterpret_cast<u8*>(v23) + 4682);
        v7 = mem<u8>(reinterpret_cast<u8*>(v23) + 4683);
      }
      result = v22;
      if ( v22 )
      {
        switch ( v22 )
        {
          case 1:
            b_set_wep_caption_string(v2);
            result = b_get_wep_caption(v2);
            a7 = result;
            break;
          case 2:
            b_set_sub_wep_caption_string(v2);
            result = b_get_sub_wep_caption(v2);
            a7 = result;
            break;
          case 3:
            b_set_fm_caption_string(v2);
            result = b_get_fm_caption(v2);
            a7 = result;
            break;
        }
      }
      else
      {
        b_set_item_caption_string(v2);
        result = b_get_item_caption(v2);
        a7 = result;
        if ( a1[381] == 2 )
        {
          result = b_item_soro_check(v2);
          if ( !result )
            v8 = 534;
        }
      }
      if ( a7 > 0 && a1[382] != 4 && v7 + v1 || a1[382] != 4 && v1 > 0 )
      {
        v27 = name2id("caption");
        print_mes2(20, 380, 24, -1, -1, v27, a7, 4);
      }
      goto LABEL_185;
    case 2u:
      v28 = a1[381];
      if ( v28 == 3 )
      {
        v29 = name2id("subgamen");
        disp_mes(24, 20, v29, 339, 0, 255, 4);
        v18 = 342;
        if ( !a1[71] )
          v18 = 340;
        goto LABEL_131;
      }
      if ( mem<u8>(gc<u8>(0x804A3294)) > 1 )
        v8 = 155;
      v30 = a1[376];
      if ( v30 )
      {
        if ( (u8)v28 )
        {
          if ( (s8)v28 >= 3 )
            v52 = (s8)a1[71] + (s8)a1[379];
          else
            v52 = (s8)a1[377] + (s8)a1[379];
          v53 = hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (v52 + 1422)));
          v54 = byte2(mem<s32>(gc<u8>(0x804A2060) + 4 * (v52 + 1422)));
          v55 = lobyte(mem<s32>(gc<u8>(0x804A2060) + 4 * (v52 + 1422)));
          b_set_sub_wep_caption_string(v53);
          sub_wep_caption__Fi = b_get_sub_wep_caption(v53);
          v57 = sub_wep_caption__Fi;
          if ( sub_wep_caption__Fi > 0 && v54 + v55 > 0 )
          {
            v58 = name2id("caption");
            print_mes2(20, 380, 24, -1, -1, v58, v57, 4);
          }
          if ( v54 + v55 > 0 && (s8)a1[381] < 3 )
          {
            set_string_dic(1, 11, hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * ((s8)a1[377] + 1422 + (s8)a1[379]))));
            v59 = name2id("subgamen");
            print_mes2(20, 20, 24, -1, -1, v59, 157, 4);
          }
          if ( a1[381] == 4 )
            v8 = 343;
        }
        else
        {
          v48 = *((s16*)&(&g_frameCount)[53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[58] + 1) + 832] + v30);
          b_set_sub_wep_caption_string(v48);
          v49 = b_get_sub_wep_caption(v48);
          v50 = v49;
          if ( v49 > 0 && v48 > 0 )
          {
            v51 = name2id("caption");
            print_mes2(20, 380, 24, -1, -1, v51, v50, 4);
          }
        }
      }
      else
      {
        v31 = P(v97);
        v32 = P(v97);
        v33 = 15;
        do
        {
          v34 = 0;
          v32[3] = 0;
          v32[2] = 0;
          mem<u16>(v32) = 0;
          v32[7] = 0;
          v32[6] = 0;
          at<u16>(v32, 4) = 0;
          v32[11] = 0;
          v32[10] = 0;
          at<u16>(v32, 8) = 0;
          v32[15] = 0;
          v32[14] = 0;
          at<u16>(v32, 12) = 0;
          v32[19] = 0;
          v32[18] = 0;
          at<u16>(v32, 16) = 0;
          v32[23] = 0;
          v32[22] = 0;
          at<u16>(v32, 20) = 0;
          v32[27] = 0;
          v32[26] = 0;
          at<u16>(v32, 24) = 0;
          v32[31] = 0;
          v32[30] = 0;
          at<u16>(v32, 28) = 0;
          v32 += 32;
          --v33;
        }
        while ( v33 );
        v35 = P(&g_frameCount);
        do
        {
          if ( b_wep_equip_check( mem<u16>(reinterpret_cast<u8*>(v35) + 5208), mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[58] + 1) + 787))) == 1 && mem<u8>(reinterpret_cast<u8*>(v35) + 5210) + mem<u8>(reinterpret_cast<u8*>(v35) + 5211) > 0 )
          {
            v36 = mem<u8>(reinterpret_cast<u8*>(v35) + 5210);
            mem<u16>(v31) = mem<u16>(reinterpret_cast<u8*>(v35) + 5208);
            v37 = mem<u8>(reinterpret_cast<u8*>(v35) + 5211);
            v31[2] = v36;
            v31[3] = v37;
            v31 += 4;
          }
          ++v34;
          ++v35;
        }
        while ( v34 < 120 );
        if ( a1[381] )
        {
          v41 = mem<u16>(&v97[4 * (s8)a1[377] + 4 * (s8)a1[379]]);
          b_set_wep_caption_string(v41);
          wep_caption__Fi = b_get_wep_caption(v41);
          v43 = wep_caption__Fi;
          if ( wep_caption__Fi > 0 )
          {
            v44 = 4 * ((s8)a1[377] + (s8)a1[379]);
            if ( (u8)v97[v44 + 2] + (u8)v97[v44 + 3] > 0 )
            {
              v45 = name2id("caption");
              print_mes2(20, 380, 24, -1, -1, v45, v43, 4);
            }
          }
          v46 = 4 * ((s8)a1[377] + (s8)a1[379]);
          if ( (u8)v97[v46 + 2] + (u8)v97[v46 + 3] > 0 )
          {
            set_string_dic(1, 4, mem<u16>(&v97[v46]));
            v47 = name2id("subgamen");
            print_mes2(20, 20, 24, -1, -1, v47, 157, 4);
          }
        }
        else
        {
          v38 = shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[58] + 1) + 832)));
          b_set_wep_caption_string(v38);
          v39 = b_get_wep_caption(v38);
          v40 = name2id("caption");
          print_mes2(20, 380, 24, -1, -1, v40, v39, 4);
        }
      }
      result = a1[381];
      if ( !(u8)result && a1[376] )
        goto LABEL_122;
      if ( (s8)result != 1 || !a1[376] )
        goto LABEL_185;
      if ( !g_language )
        goto LABEL_154;
      goto LABEL_126;
    case 3u:
      v62 = a1[381];
      if ( v62 == 3 )
      {
        v63 = name2id("subgamen");
        disp_mes(24, 20, v63, 339, 0, 255, 4);
        v18 = 342;
        if ( !a1[71] )
          v18 = 340;
LABEL_131:
        v64 = name2id("subgamen");
        { disp_mes(24, 380, v64, v18, 0, 255, 4); return 0; }
      }
      else
      {
        if ( mem<u8>(gc<u8>(0x804A3294)) > 1 )
          v8 = 155;
        if ( (s8)v62 == 1 )
          v65 = (s8)a1[377];
        else
          v65 = (s8)a1[71];
        v66 = P(&(&g_frameCount)[v65 + (s8)a1[379]]);
        v67 = mem<u16>(reinterpret_cast<u8*>(v66) + 4808);
        v68 = mem<u8>(reinterpret_cast<u8*>(v66) + 4810);
        v69 = mem<u8>(reinterpret_cast<u8*>(v66) + 4811);
        if ( (u8)v62 )
        {
          if ( (s8)v62 == 1 || (s8)v62 == 4 )
          {
            b_set_fm_caption_string(v67);
            fm_caption__Fi = b_get_fm_caption(v67);
            v76 = b_fm_equip_check( mem<s16>(gc<u8>(0x804A3328) + 2 * (2 * (s8)a1[377] + 2 * (s8)a1[379])), mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[58] + 1) + 787)));
            if ( v68 + v69 > 0 )
            {
              if ( fm_caption__Fi > 0 )
              {
                v77 = name2id("caption");
                print_mes2(20, 380, 24, -1, -1, v77, fm_caption__Fi, 4);
              }
              set_string_dic(2, 5, mem<s16>(gc<u8>(0x804A3328) + 2 * (2 * (s8)a1[377] + 2 * (s8)a1[379])));
              if ( (s8)a1[381] < 3 )
              {
                v78 = name2id("subgamen");
                if ( v76 )
                  print_mes2(20, 20, 24, -1, -1, v78, 83, 4);
                else
                  print_mes2(20, 20, 24, -1, -1, v78, 158, 4);
              }
            }
          }
        }
        else
        {
          v70 = P((char*)&(&g_frameCount)[53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[58] + 1)] + 2 * (s8)a1[376]);
          v71 = mem<s16>(reinterpret_cast<u8*>(v70) + 3336);
          if ( v71 >= 0 )
          {
            b_set_fm_caption_string(mem<s16>(reinterpret_cast<u8*>(v70) + 3336));
            v72 = b_get_fm_caption(v71);
            v73 = v72;
            if ( v72 > 0 )
            {
              v74 = name2id("caption");
              print_mes2(20, 380, 24, -1, -1, v74, v73, 4);
            }
            set_string_dic(2, 5, hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * ((s8)a1[377] + 1202 + (s8)a1[379]))));
          }
        }
        result = a1[381];
        if ( (u8)result )
        {
          if ( (s8)result == 1 )
          {
            if ( g_language )
            {
LABEL_126:
              v61 = name2id("subgamen");
              disp_mes(456, 20, v61, 76, 0, 255, 4);
            }
            else
            {
LABEL_154:
              v79 = name2id("subgamen");
              disp_mes(480, 20, v79, 76, 0, 255, 4);
            }
          }
          else if ( (s8)result == 4 )
          {
            v8 = 343;
          }
        }
        else
        {
LABEL_122:
          v60 = name2id("subgamen");
          disp_mes(400, 20, v60, 156, 0, 255, 4);
        }
LABEL_185:
        v92 = (s8)a1[52];
        if ( v92 != 2 && v92 != 3 || a1[381] != 1 )
        {
          if ( v8 )
          {
            v93 = name2id("subgamen");
            { disp_mes(24, 20, v93, v8, 0, 255, 4); return 0; }
          }
        }
      }
      return result;
    case 4u:
      v80 = a1[7];
      result = -(a1[381] == 0);
      if ( v80 != 12 && v80 <= 13 )
      {
        if ( v80 == 13 )
        {
          set_string_dic(2, 5, (s8)a1[376] + (s8)a1[379] + 1);
          v81 = name2id("subgamen");
          { disp_mes(24, 20, v81, 94, 0, 255, 4); return 0; }
        }
        else if ( v80 >= 13 || a1[381] )
        {
          if ( a1[381] )
          {
            set_string_dic(2, 5, (s8)a1[376] + (s8)a1[379] + 1);
            v84 = name2id("subgamen");
            { disp_mes(24, 20, v84, 93, 0, 255, 4); return 0; }
          }
        }
        else if ( shop_search_num((s8)a1[376] + (s8)a1[379] + 1, 3, 2) < 9 )
        {
          v83 = name2id("subgamen");
          { disp_mes(24, 20, v83, 92, 0, 255, 4); return 0; }
        }
        else
        {
          v82 = name2id("subgamen");
          { disp_mes(24, 20, v82, 95, 0, 255, 4); return 0; }
        }
      }
      return result;
    case 5u:
      if ( mem<u8>(gc<u8>(0x804A3294)) > 1 )
      {
        v85 = name2id("subgamen");
        disp_mes(24, 20, v85, 99, 0, 255, 4);
      }
      goto LABEL_170;
    case 6u:
      if ( a1[381] )
        v8 = 119;
      else
        v8 = 67;
      goto LABEL_185;
    case 7u:
      result = a1[7];
      if ( !(u8)result )
        return result;
      v87 = (s8)result;
      v88 = (s8)result == 1;
      v8 = v94[(s8)a1[379]];
      result = (s32)v94;
      if ( v88 || v87 == 10 )
      {
        v89 = name2id("subgamen");
        disp_mes(504, 410, v89, 114, 0, 255, 4);
      }
      else
      {
        v8 = 112;
      }
      goto LABEL_185;
    case 8u:
      v90 = name2id("subgamen");
      { disp_mes(528, 20, v90, 360, 0, 255, 4); return 0; }
    case 9u:
      v8 = 70;
      goto LABEL_185;
    case 0xAu:
      v8 = 0;
      goto LABEL_185;
    case 0xBu:
      if ( mem<u8>(gc<u8>(0x804A3294)) > 1 )
      {
        v91 = name2id("subgamen");
        disp_mes(24, 20, v91, 99, 0, 255, 4);
      }
LABEL_170:
      v86 = name2id("subgamen");
      { disp_mes(408, 20, v86, 100, 0, 255, 4); return 0; }
    case 0xCu:
      result = v96[(s8)a1[49] + (s8)a1[50]];
      v8 = result + 61;
      if ( result == 10 )
      {
        if ( a1[54] == 99 )
          v8 = 129;
        else
          v8 = 530;
      }
      if ( (s8)a1[54] < 99 && (!a1[381] && !a1[55] && !a1[1] || at<u32>(a1, 124) == 1) )
      {
        v12 = name2id("subgamen");
        disp_mes(424, 410, v12, 60, 0, 255, 4);
      }
      goto LABEL_185;
    default:
      goto LABEL_185;
  }
}

// 800A0F28 sw_disp_cursor__FP12COCKPIT_WORKiiii
s32 sw_disp_cursor(u8* a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    alignas(8) u8 frame_[416] = {};  // original stack layout
    u32 (&v44)[7] = *reinterpret_cast<u32 (*)[7]>(frame_ + 8);
    u32 (&v45)[7] = *reinterpret_cast<u32 (*)[7]>(frame_ + 36);
    u32 (&v46)[7] = *reinterpret_cast<u32 (*)[7]>(frame_ + 64);
    u32 (&v47)[7] = *reinterpret_cast<u32 (*)[7]>(frame_ + 92);
    u32 (&v48)[8] = *reinterpret_cast<u32 (*)[8]>(frame_ + 120);
    u32 (&v49)[8] = *reinterpret_cast<u32 (*)[8]>(frame_ + 152);
    u32 (&v50)[8] = *reinterpret_cast<u32 (*)[8]>(frame_ + 184);
    f64& v51 = *reinterpret_cast<f64*>(frame_ + 216);
    f64& v52 = *reinterpret_cast<f64*>(frame_ + 224);
    s32& v54 = *reinterpret_cast<s32*>(frame_ + 236);
    s32& v55 = *reinterpret_cast<s32*>(frame_ + 240);
    s32& v56 = *reinterpret_cast<s32*>(frame_ + 244);
    s32& v57 = *reinterpret_cast<s32*>(frame_ + 248);
    s32& v58 = *reinterpret_cast<s32*>(frame_ + 252);
    s32& v59 = *reinterpret_cast<s32*>(frame_ + 256);
    s32& v60 = *reinterpret_cast<s32*>(frame_ + 260);
    s32& v61 = *reinterpret_cast<s32*>(frame_ + 264);
    s32& v62 = *reinterpret_cast<s32*>(frame_ + 268);
    s32& v63 = *reinterpret_cast<s32*>(frame_ + 272);
    s32& v64 = *reinterpret_cast<s32*>(frame_ + 276);
    s32& v65 = *reinterpret_cast<s32*>(frame_ + 280);
    s32& v66 = *reinterpret_cast<s32*>(frame_ + 284);
    s32& v67 = *reinterpret_cast<s32*>(frame_ + 288);
    s32& v68 = *reinterpret_cast<s32*>(frame_ + 292);
    s32& v69 = *reinterpret_cast<s32*>(frame_ + 296);
    s32& v70 = *reinterpret_cast<s32*>(frame_ + 300);
    s32& v71 = *reinterpret_cast<s32*>(frame_ + 304);
    s32& v72 = *reinterpret_cast<s32*>(frame_ + 308);
    s32& v73 = *reinterpret_cast<s32*>(frame_ + 312);
    s32& v74 = *reinterpret_cast<s32*>(frame_ + 316);
    s32& v75 = *reinterpret_cast<s32*>(frame_ + 320);
    s32& v76 = *reinterpret_cast<s32*>(frame_ + 324);
    s32& v77 = *reinterpret_cast<s32*>(frame_ + 328);
    s32& v78 = *reinterpret_cast<s32*>(frame_ + 332);
    s32& v79 = *reinterpret_cast<s32*>(frame_ + 336);
    s32& v80 = *reinterpret_cast<s32*>(frame_ + 340);
    s16 v6 = 0;
    s16 v7 = 0;
    s16 v9 = 0;
    s16 v10 = 0;
    s16 v11 = 0;
    s16 v12 = 0;
    s16 v13 = 0;
    s16 v14 = 0;
    s16 v15 = 0;
    s16 v16 = 0;
    s16 v17 = 0;
    s16 v18 = 0;
    s16 v19 = 0;
    s32 v20 = 0;
    s32 result = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    u8* v26 = nullptr;
    u8* v27 = nullptr;
    s32* v28 = nullptr;
    s32* v29 = nullptr;
    s32* v30 = nullptr;
    s32* v31 = nullptr;
    s32* v32 = nullptr;
    s32* v33 = nullptr;
    u32* v34 = nullptr;
    s32 v35 = 0;
    u8* v36 = nullptr;
    s32 v37 = 0;
    f64 v38 = 0;
    s16 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s16 v42 = 0;
    s16 v43 = 0;

  v6 = a2;
  v7 = a3;
  v9 = a5;
  v10 = 0;
  v11 = 0;
  v12 = 0;
  v13 = 0;
  v14 = 0;
  if ( mem<u8>(gc<u8>(0x804A3294)) == 7 )
  {
    v11 = 0;
    v10 = 0;
  }
  else if ( a4 == 12 || (u32)a4 <= 1 )
  {
    v11 = 6;
    v10 = 7;
  }
  if ( (s8)a1[381] > 2 && (a4 == 2 || a4 == 3) )
  {
    v15 = 27;
    if ( a4 == 2 )
      v15 = 47;
    v16 = at<u16>(a1, 370);
    v10 = v15;
    v17 = at<u16>(a1, 368);
    v18 = 630;
    v19 = v16 + (s8)a1[376] * v15;
    if ( a4 == 3 )
      v18 = 589;
    disp_sprite(v17, v19, v18, 0xFFFFu, 18, 4, nullptr);
  }
  v20 = set_lobyte(v20, a1[381]);
  if ( (s8)v20 <= 2 || a1[57] )
  {
    if ( a4 == 7 )
    {
      v80 = mem<s32>(gc<u8>(0x8026991C));
      v55 = mem<s32>(gc<u8>(0x80269920));
      v48[7] = mem<s32>(gc<u8>(0x80269914));
      v56 = mem<s32>(gc<u8>(0x80269924));
      v47[1] = mem<s32>(gc<u8>(0x8026991C));
      v57 = mem<s32>(gc<u8>(0x80269928));
      v47[2] = mem<s32>(gc<u8>(0x80269920));
      v58 = mem<s32>(gc<u8>(0x8026992C));
      v47[3] = mem<s32>(gc<u8>(0x80269924));
      v59 = mem<s32>(gc<u8>(0x80269930));
      v47[4] = mem<s32>(gc<u8>(0x80269928));
      v60 = mem<s32>(gc<u8>(0x80269934));
      v47[5] = mem<s32>(gc<u8>(0x8026992C));
      v61 = mem<s32>(gc<u8>(0x80269938));
      v47[6] = mem<s32>(gc<u8>(0x80269930));
      v62 = mem<s32>(gc<u8>(0x8026993C));
      v46[0] = mem<s32>(gc<u8>(0x80269934));
      v63 = mem<s32>(gc<u8>(0x80269940));
      v46[1] = mem<s32>(gc<u8>(0x80269938));
      v64 = mem<s32>(gc<u8>(0x80269944));
      v46[2] = mem<s32>(gc<u8>(0x8026993C));
      v65 = mem<s32>(gc<u8>(0x80269948));
      v46[3] = mem<s32>(gc<u8>(0x80269940));
      v66 = mem<s32>(gc<u8>(0x8026994C));
      v46[4] = mem<s32>(gc<u8>(0x80269944));
      v67 = mem<s32>(gc<u8>(0x80269950));
      v46[5] = mem<s32>(gc<u8>(0x80269948));
      v68 = mem<s32>(gc<u8>(0x80269954));
      v46[6] = mem<s32>(gc<u8>(0x8026994C));
      v69 = mem<s32>(gc<u8>(0x80269958));
      v45[0] = mem<s32>(gc<u8>(0x80269950));
      v70 = mem<s32>(gc<u8>(0x8026995C));
      v45[1] = mem<s32>(gc<u8>(0x80269954));
      v71 = mem<s32>(gc<u8>(0x80269960));
      v45[2] = mem<s32>(gc<u8>(0x80269958));
      v72 = mem<s32>(gc<u8>(0x80269964));
      v45[3] = mem<s32>(gc<u8>(0x8026995C));
      v73 = mem<s32>(gc<u8>(0x80269968));
      v45[4] = mem<s32>(gc<u8>(0x80269960));
      v74 = mem<s32>(gc<u8>(0x8026996C));
      v45[5] = mem<s32>(gc<u8>(0x80269964));
      v75 = mem<s32>(gc<u8>(0x80269970));
      v45[6] = mem<s32>(gc<u8>(0x80269968));
      v76 = mem<s32>(gc<u8>(0x80269974));
      v44[0] = mem<s32>(gc<u8>(0x8026996C));
      v77 = mem<s32>(gc<u8>(0x80269978));
      v44[1] = mem<s32>(gc<u8>(0x80269970));
      v78 = mem<s32>(gc<u8>(0x8026997C));
      v44[2] = mem<s32>(gc<u8>(0x80269974));
      v79 = mem<s32>(gc<u8>(0x80269980));
      v44[3] = mem<s32>(gc<u8>(0x80269978));
      v50[0] = mem<s32>(gc<u8>(0x802698B8));
      v44[4] = mem<s32>(gc<u8>(0x8026997C));
      v50[1] = mem<s32>(gc<u8>(0x802698BC));
      v50[2] = mem<s32>(gc<u8>(0x802698C0));
      v50[3] = mem<s32>(gc<u8>(0x802698C4));
      v50[4] = mem<s32>(gc<u8>(0x802698C8));
      v50[5] = mem<s32>(gc<u8>(0x802698CC));
      v50[6] = mem<s32>(gc<u8>(0x802698D0));
      v50[7] = mem<s32>(gc<u8>(0x802698D4));
      v49[0] = mem<s32>(gc<u8>(0x802698D8));
      v49[1] = mem<s32>(gc<u8>(0x802698DC));
      v49[2] = mem<s32>(gc<u8>(0x802698E0));
      v49[3] = mem<s32>(gc<u8>(0x802698E4));
      v49[4] = mem<s32>(gc<u8>(0x802698E8));
      v49[5] = mem<s32>(gc<u8>(0x802698EC));
      v49[6] = mem<s32>(gc<u8>(0x802698F0));
      v49[7] = mem<s32>(gc<u8>(0x802698F4));
      v48[0] = mem<s32>(gc<u8>(0x802698F8));
      v48[1] = mem<s32>(gc<u8>(0x802698FC));
      v48[2] = mem<s32>(gc<u8>(0x80269900));
      v48[3] = mem<s32>(gc<u8>(0x80269904));
      v48[4] = mem<s32>(gc<u8>(0x80269908));
      v48[5] = mem<s32>(gc<u8>(0x8026990C));
      v48[6] = mem<s32>(gc<u8>(0x80269910));
      v47[0] = mem<s32>(gc<u8>(0x80269918));
      v44[5] = mem<s32>(gc<u8>(0x80269980));
      v44[6] = mem<s32>(gc<u8>(0x80269984));
      v23 = 0;
      v24 = 0;
      v25 = (s8)a1[379];
      v51 = (s32)mem<f32>(&a1[4 * v25 + 128]);
      if ( v25 == 3 || v25 == 4 )
      {
        v26 = P((u8*)(gc<u8>(0x80311EC8)));
      }
      else if ( v25 == 2 || v25 == 6 )
      {
        v26 = P((u8*)(gc<u8>(0x80311E88)));
      }
      else if ( (v25 == 1 || v25 == 5) && g_language == 1 )
      {
        v26 = P((u8*)(gc<u8>(0x80311E48)));
      }
      else if ( v25 )
      {
        v26 = P((u8*)(gc<u8>(0x80311E08)));
      }
      else
      {
        v26 = P((u8*)(gc<u8>(0x80311E28)));
      }
      if ( g_language )
      {
        if ( g_language == 1 )
        {
          v23 = v49[v25];
          v24 = v46[v25];
        }
        else if ( g_language == 2 )
        {
          v23 = v48[v25];
          v24 = v45[v25];
        }
      }
      else
      {
        v23 = v50[v25];
        v24 = v47[v25];
      }
      if ( a1[7] == 3 )
        disp_sprite2(v24 + loword(v51) * v23 + 24, v44[v25] + 3, P(v26), 0xFFFFu, 18, 4);
      else
        disp_sprite2( v24 + loword(v51) * v23 + 24, v44[v25] + 3, P(v26), at<s16>(a1, 36) | 0xFF000000, 18, 4);
      v27 = P(a1);
      v28 = P(v50);
      v29 = P(v47);
      v30 = P(v49);
      v31 = P(v46);
      v32 = P(v48);
      v33 = P(v45);
      v34 = P(v44);
      v35 = 0;
      do
      {
        if ( g_language )
        {
          if ( g_language == 1 )
          {
            v23 = mem<s32>(v30);
            v24 = mem<s32>(v31);
          }
          else if ( g_language == 2 )
          {
            v23 = mem<s32>(v32);
            v24 = mem<s32>(v33);
          }
        }
        else
        {
          v23 = mem<s32>(v28);
          v24 = mem<s32>(v29);
        }
        switch ( v35 )
        {
          case 2:
            v36 = P((u8*)(gc<u8>(0x80311E88)));
            break;
          case 3:
          case 4:
            v36 = P((u8*)(gc<u8>(0x80311EC8)));
            break;
          case 6:
            v36 = P((u8*)(gc<u8>(0x80311E88)));
            break;
          default:
            if ( v35 )
            {
              if ( (v35 == 1 || v35 == 5) && g_language == 1 )
                v36 = P((u8*)(gc<u8>(0x80311E48)));
              else
                v36 = P((u8*)(gc<u8>(0x80311E08)));
            }
            else
            {
              v36 = P((u8*)(gc<u8>(0x80311E28)));
            }
            break;
        }
        if ( v35 != 3 && v35 != 4 && v35 != 2 && v35 != 6 && v35 != (s8)a1[379] )
        {
          v51 = v23 ^ 0x80000000;
          v37 = mem<u32>(v34) + 3;
          v52 = (v24 + 24) ^ 0x80000000;
          v38 = at<f32>(v27, 128);
          v54 = (s32)(f32)((f32)((f32)v38 * (f32)((f64)(s32)(v23))) + (f32)((f64)(s32)((v24 + 24))));
          disp_sprite2(v54, v37, P(v36), 0xFFFFu, 18, 4);
        }
        ++v35;
        ++v29;
        ++v30;
        ++v31;
        ++v32;
        ++v33;
        ++v34;
        v27 += 4;
        ++v28;
      }
      while ( v35 < 7 );
      return result;
    }
    if ( a4 == 8 )
    {
      if ( a1[54] == 4 )
        { disp_sprite2( at<u16>(a1, 368), at<u16>(a1, 370) + (s8)a1[376] * v6, P((gc<u8>(0x80311EA8))), at<s16>(a1, 36) | 0xFF000000, 18, 4); return 0; }
      else
        { disp_sprite2( at<u16>(a1, 368), at<u16>(a1, 370) + (s8)a1[376] * v6, P((gc<u8>(0x80311E68))), at<s16>(a1, 36) | 0xFF000000, 18, 4); return 0; }
    }
    result = mem<s16>(gc<u8>(0x80311F74) + 2 * (6 * a4));
    if ( at<s16>(a1, 28) != result )
      return result;
    if ( a4 == 11 )
      { disp_sprite( at<u16>(a1, 368), at<u16>(a1, 370) + (s8)a1[376] * v6 + 8, v9, at<s16>(a1, 36) | 0xFF000000, 18, 4, nullptr); return 0; }
    if ( a4 == 12 )
      v39 = (s8)a1[49];
    else
      v39 = (s8)a1[376];
    result = (s8)v20;
    if ( !(u8)v20 )
    {
      if ( a4 == 12 && a1[54] == 99 )
        disp_sprite(mem<u8>(gc<u8>(0x80311F60)), mem<u8>(gc<u8>(0x80311F62)) + v39 * v6, v9, 0xFFFFu, 18, 4, nullptr);
      else
        disp_sprite( mem<s16>(gc<u8>(0x80311EE8) + 2 * (5 * a4)), mem<s16>(gc<u8>(0x80311EE8) + 2 * (5 * a4 + 1)) + v39 * v6, v9, at<s16>(a1, 36) | 0xFF000000, 18, 4, nullptr);
      goto LABEL_124;
    }
    v20 = (s8)v20;
    if ( (s8)v20 == 1 )
    {
      if ( a4 == 3 )
        disp_sprite(at<u16>(a1, 368), at<u16>(a1, 370) + v39 * v6, 589, 0xFFFFu, 18, 4, nullptr);
      else
        disp_sprite(at<u16>(a1, 368), at<u16>(a1, 370) + v39 * v6, v9, 0xFFFFu, 18, 4, nullptr);
      v40 = (s8)a1[52];
      if ( v40 == 6 )
      {
        if ( a1[4] )
        {
          disp_sprite( at<u16>(a1, 372), at<u16>(a1, 374) + v10 + (s8)a1[377] * (v7 + v11), 653, 0xFFFFu, 18, 4, nullptr);
          disp_sprite( at<u16>(a1, 372), at<u16>(a1, 374) + v10 + (s8)a1[378] * (v7 + v11), 653, at<s16>(a1, 36) | 0xFF000000, 18, 4, nullptr);
          goto LABEL_124;
        }
LABEL_114:
        disp_sprite( at<u16>(a1, 372), at<u16>(a1, 374) + v10 + (s8)a1[377] * (v7 + v11), 653, at<s16>(a1, 36) | 0xFF000000, 18, 4, nullptr);
        goto LABEL_124;
      }
      if ( v40 == 12 )
        goto LABEL_114;
      if ( (s8)a1[49] + (s8)a1[50] < 2 )
        v9 = 653;
      disp_sprite( at<u16>(a1, 372), at<u16>(a1, 374) + v10 + (s8)a1[377] * (v7 + v11), v9, at<s16>(a1, 36) | 0xFF000000, 18, 4, nullptr);
    }
    else if ( v20 == 2 )
    {
      disp_sprite( at<u16>(a1, 368), at<u16>(a1, 370) + v39 * v6, v9, 0xFFFFu, 18, 4, nullptr);
      v41 = 0;
      v42 = v7 + v11;
      v43 = 0;
      while ( v41 < mem<u8>(gc<u8>(0x804A3294)) )
      {
        disp_sprite( at<u16>(a1, 372), at<u16>(a1, 374) + v10 + v43, 653, at<s16>(a1, 36) | 0xFF000000, 18, 4, nullptr);
        v43 += v42;
        ++v41;
      }
    }
LABEL_124:
    if ( a4 != 1 )
      return result;
    { disp_sprite(44 * (s8)a1[382] + 66, 53, 590, 0xFFFFFFFF, 18, 4, nullptr); return 0; }
  }
  switch ( a4 )
  {
    case 1:
      if ( (s8)v20 == 4 )
        v12 = mem<s16>(gc<u8>(0x80311EE8) + 2 * (5));
      else
        v12 = 461;
      v14 = 28;
      v13 = mem<s16>(gc<u8>(0x80311EE8) + 2 * (6));
      break;
    case 2:
      if ( (s8)v20 == 4 )
        v12 = mem<s16>(gc<u8>(0x80311EE8) + 2 * (12));
      else
        v12 = 30;
      v14 = 27;
      v13 = mem<s16>(gc<u8>(0x80311EE8) + 2 * (13));
      break;
    case 3:
      if ( (s8)v20 == 4 )
        v12 = mem<s16>(gc<u8>(0x80311EE8) + 2 * (17));
      else
        v12 = 30;
      v14 = 27;
      v13 = mem<s16>(gc<u8>(0x80311EE8) + 2 * (18));
      break;
  }
  if ( (s8)v20 == 3 )
  {
    disp_sprite( v12, 28 * (s8)a1[71] + 76, 628, at<s16>(a1, 36) | 0xFF000000, 18, 2, nullptr);
  }
  else
  {
    if ( a4 == 1 )
      disp_sprite(461, 76, 628, 0xFFFFu, 18, 2, nullptr);
    else
      disp_sprite(30, 76, 628, 0xFFFFu, 18, 2, nullptr);
    v22 = (s8)a1[72];
    if ( v22 <= -1 )
      disp_sprite( v12, v13 + (s8)a1[71] * v14, 630, at<s16>(a1, 36) | 0xFF000000, 18, 2, nullptr);
    else
      disp_sprite( v12, v13 + v22 * v14, 630, at<s16>(a1, 36) | 0xFF000000, 18, 2, nullptr);
  }
  if ( a4 == 1 )
    { disp_sprite(44 * (s8)a1[382] + 66, 53, 590, 0xFFFFFFFF, 18, 4, nullptr); return 0; }
  return result;
}

// 800A1C40 disp_sw_keyitem__FP12COCKPIT_WORK
s32 disp_sw_keyitem(u8* a1) {
    alignas(8) u8 frame_[1960] = {};  // original stack layout
    char& saved_lr = *reinterpret_cast<char*>(frame_ + 4);
    char& v33 = *reinterpret_cast<char*>(frame_ + 8);
    char (&v34)[400] = *reinterpret_cast<char (*)[400]>(frame_ + 356);
    u8 (&v35)[604] = *reinterpret_cast<u8 (*)[604]>(frame_ + 756);
    s64& v36 = *reinterpret_cast<s64*>(frame_ + 1360);
    f64& v37 = *reinterpret_cast<f64*>(frame_ + 1368);
    s32& v39 = *reinterpret_cast<s32*>(frame_ + 1380);
    s32& v41 = *reinterpret_cast<s32*>(frame_ + 1388);
    s32 v2 = 0;
    s32 v3 = 0;
    s32* p_saved_lr = nullptr;
    s32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    u32* v13 = nullptr;
    s32 v14 = 0;
    s32* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s16 v19 = 0;
    s32 v20 = 0;
    s32 result = 0;
    s32 v22 = 0;
    s16 v23 = 0;
    s16 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32* v28 = nullptr;
    s32 v29 = 0;
    u64 v30 = 0;
    u64 v31 = 0;

  v2 = 0;
  v3 = 0;
  gc_memset(P((s32)v35), -1, 600);
  gc_memset(P((s32)v34), 0, 400);
  p_saved_lr = P((s32*)&saved_lr);
  v5 = P((gc<u8>(0x80269758)));
  v6 = 43;
  do
  {
    v7 = mem<s32>(v5 + (1));
    v5 += 2;
    v8 = mem<s32>(v5);
    mem<s32>(p_saved_lr + (1)) = P(v7);
    p_saved_lr += 2;
    mem<s32>(p_saved_lr) = P(v8);
    --v6;
  }
  while ( v6 );
  v9 = P((s32*)&v33);
  v10 = 0;
  mem<s32>(p_saved_lr + (1)) = P(mem<s32>(v5 + (1)));
  do
  {
    v11 = mem<s32>(v9);
    if ( mem<s32>(v9) == -1 )
      break;
    if ( v11 == 1926 )
    {
      if ( g_word21BC )
      {
        v12 = mem<s32>(v9 + (1));
        v13 = P(&v35[v3]);
        v14 = mem<s32>(v9 + (2));
        mem<u32>(v13) = 1926;
        ++v2;
        v3 += 12;
        mem<u32>(v13 + (1)) = P(v12);
        mem<u32>(v13 + (2)) = P(v14);
      }
    }
    else if ( check_flag(v11) )
    {
      v15 = P((s32*)&v35[v3]);
      v16 = mem<s32>(v9 + (1));
      mem<s32>(v15) = P(mem<s32>(v9));
      ++v2;
      v17 = mem<s32>(v9 + (2));
      v3 += 12;
      mem<s32>(v15 + (1)) = P(v16);
      mem<s32>(v15 + (2)) = P(v17);
    }
    ++v10;
    v9 += 3;
  }
  while ( v10 < 50 );
  if ( v2 <= 24 )
  {
    if ( v2 <= 16 )
    {
      if ( v2 <= 8 )
        v18 = v2 > 0;
      else
        v18 = 2;
    }
    else
    {
      v18 = 3;
    }
  }
  else
  {
    v18 = 4;
  }
  v19 = at<u16>(a1, 28);
  v20 = (s8)a1[379];
  v37 = v20 ^ 0x80000000;
  v36 = v20 ^ 0x80000000 | 0x4330000000000000LL;
  v39 = (s32)(f32)((f32)((f32)((f64)(s32)(v20)) * 0.25f) + (f32)((f32)((f32)((f64)(s32)(v20)) * 6.125f) + 121.0f));
  v41 = (s32)(f32)(49.0f + (f32)((f32)((f32)((f64)(s32)(v20)) * 0.25f) + (f32)((f32)((f32)((f64)(s32)(v20)) * 6.125f) + 121.0f)));
  disp_panel(v19 + 283, v39, v19 + 290, v41, 0xC1C1C1FF, 18, 3);
  v22 = 0;
  v23 = 170;
  v24 = 121;
  while ( v22 < v18 )
  {
    disp_panel(at<u16>(a1, 28) + 283, v24, at<u16>(a1, 28) + 290, v23, 0xC94A00FF, 18, 4);
    v23 += 51;
    v24 += 51;
    ++v22;
  }
  v25 = 0;
  v26 = 0;
  v27 = (s8)a1[379];
  v28 = P((s32*)&v35[12 * v27]);
  while ( v27 < 50 )
  {
    v29 = mem<s32>(v28);
    if ( mem<s32>(v28) )
    {
      if ( v29 == -1 )
        return result;
      if ( v29 == 1926 )
      {
        if ( g_word21BC )
        {
          disp_dic(at<u16>(a1, 28) + 8, v26 + 118, 2, mem<s32>(v28 + (1)), 0, 255, 4);
          result = (s8)a1[376];
          if ( v27 == result + (s8)a1[379] )
          {
            v30 = name2id("caption");
            disp_mes(20, 380, v30, mem<s32>(v28 + (2)), 0, 255, 4);
          }
          ++v25;
          v26 += 28;
          if ( v25 > 7 )
            return result;
        }
      }
      else
      {
        result = check_flag(v29);
        if ( result == 1 )
        {
          disp_dic(at<u16>(a1, 28) + 8, v26 + 118, 2, mem<s32>(v28 + (1)), 0, 255, 4);
          result = (s8)a1[376];
          if ( v27 == result + (s8)a1[379] )
          {
            v31 = name2id("caption");
            disp_mes(20, 380, v31, mem<s32>(v28 + (2)), 0, 255, 4);
          }
          ++v25;
          v26 += 28;
          if ( v25 > 7 )
            return result;
        }
      }
    }
    v28 += 3;
    ++v27;
  }
  return result;
}

// 800A2008 sw_set_menu__FP12COCKPIT_WORK
s32 sw_set_menu(u8* a1) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    u32 (&v8)[14] = *reinterpret_cast<u32 (*)[14]>(frame_ + 8);
    s32* v2 = nullptr;
    s32 i = 0;
    s32 v4 = 0;
    s32 result = 0;
    s32 v6 = 0;
    s32 v7 = 0;

  v2 = P(v8);
  for ( i = 0; i < 11; ++i )
  {
    v4 = 0;
    switch ( i )
    {
      case 3:
        v4 = check_flag(22) == 0;
        break;
      case 4:
        v4 = check_flag(1352) == 0;
        break;
      case 9:
        v4 = check_flag(1353) == 0;
        break;
      case 10:
        v4 = check_flag(1921) == 0;
        break;
    }
    if ( !v4 )
      mem<s32>(v2++) = P(i);
  }
  result = (s32)v8;
  v6 = v8[(s8)a1[49] + (s8)a1[50]];
  if ( v6 == 6 )
  {
    result = (s32)&g_frameCount;
    if ( mem<u8>(gc<u8>(0x804A3294)) > 1 )
    {
      a1[381] = 1;
      a1[52] = 6;
      a1[4] = 0;
      a1[377] = 0;
      a1[378] = 0;
      v7 = (s8)a1[52];
      if ( !a1[381] )
      {
        a1[376] = 0;
        a1[377] = 0;
        a1[378] = 0;
        a1[379] = 0;
      }
      *a1 = 0;
      result = (s32)(gc<u8>(0x80311EE8) + 2 * (5 * v7));
      at<u16>(a1, 368) = P(mem<u16>(result));
      at<u16>(a1, 370) = P(mem<u16>(result + 2));
      at<u16>(a1, 372) = P(mem<u16>(result + 4));
      at<u16>(a1, 374) = P(mem<u16>(result + 6));
    }
  }
  else
  {
    a1[52] = v6;
  }
  return result;
}

// 800A21B0 sw_leftwin_move__FP12COCKPIT_WORKiii
s32 sw_leftwin_move(u8* a1, s32 a2, s32 a3, s32 a4) {
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;

  v4 = P(a1);
  v5 = (s8)a1[55];
  if ( v5 == 1 )
  {
    a1[382] = 0;
    a1 = P((u8*)(gc<u8>(0x80311F74)));
    at<u16>(v4, 28) += 30;
    v6 = mem<s16>(gc<u8>(0x80311F74) + 2 * (6 * a2));
    if ( at<s16>(v4, 28) > v6 )
    {
      at<u16>(v4, 28) = P(v6);
      v4[55] = 0;
    }
  }
  else if ( v5 == -1 )
  {
    at<u16>(a1, 28) -= 30;
    v7 = at<s16>(a1, 28);
    a1 = P((u8*)mem<s16>(gc<u8>(0x80311F74) + 2 * (6 * a2 + 1)));
    if ( v7 < (s32)a1 )
    {
      at<u16>(v4, 28) = P((u16)a1);
      if ( a3 >= 0 && !a4 )
      {
        v4[2] = 0;
        v4[55] = 1;
        v4[52] = a3;
        v8 = (s8)v4[52];
        if ( !v4[381] )
        {
          v4[376] = 0;
          v4[377] = 0;
          v4[378] = 0;
          v4[379] = 0;
        }
        *v4 = 0;
        a1 = P((u8*)(gc<u8>(0x80311EE8) + 2 * (5 * v8)));
        at<u16>(v4, 368) = P(mem<u16>(a1));
        at<u16>(v4, 370) = P(at<u16>(a1, 2));
        at<u16>(v4, 372) = P(at<u16>(a1, 4));
        at<u16>(v4, 374) = P(at<u16>(a1, 6));
        v4[382] = 0;
      }
      if ( a4 == -1 )
        v4[55] = 0;
      if ( a2 == 12 )
      {
        if ( (s8)v4[1] < 100 )
          sw_set_menu(P(v4));
        else
          v4[55] = 0;
        v9 = (s8)v4[52];
        if ( !v4[381] )
        {
          v4[376] = 0;
          v4[377] = 0;
          v4[378] = 0;
          v4[379] = 0;
        }
        *v4 = 0;
        a1 = P((u8*)(gc<u8>(0x80311EE8) + 2 * (5 * v9)));
        at<u16>(v4, 368) = P(mem<u16>(a1));
        at<u16>(v4, 370) = P(at<u16>(a1, 2));
        at<u16>(v4, 372) = P(at<u16>(a1, 4));
        at<u16>(v4, 374) = P(at<u16>(a1, 6));
      }
      else if ( a2 == 11 )
      {
        v4[56] = 1;
        at<u16>(v4, 26) = 640;
        return 1;
      }
    }
  }
  return (s32)a1;
}

// 800A2398 sw_sortwin_move__FP12COCKPIT_WORKi
s32 sw_sortwin_move(u8* a1, s32 a2) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    u32 (&v29)[2] = *reinterpret_cast<u32 (*)[2]>(frame_ + 16);
    u32 (&v30)[3] = *reinterpret_cast<u32 (*)[3]>(frame_ + 24);
    u32 (&v31)[5] = *reinterpret_cast<u32 (*)[5]>(frame_ + 36);
    s32 v4 = 0;
    s32 v5 = 0;
    s32 result = 0;
    s16* v7 = nullptr;
    s32 v8 = 0;
    s16 v9 = 0;
    u64 v10 = 0;
    u64 v11 = 0;
    s32 i = 0;
    s16* v13 = nullptr;
    s32 v14 = 0;
    s16 v15 = 0;
    u64 v16 = 0;
    s16* v17 = nullptr;
    s32 v18 = 0;
    s16 v19 = 0;
    u64 v20 = 0;
    s16* v21 = nullptr;
    s32 v22 = 0;
    s16 v23 = 0;
    u64 v24 = 0;
    s16* v25 = nullptr;
    s32 v26 = 0;
    s16 v27 = 0;
    u64 v28 = 0;

  if ( a1[52] == 1 )
  {
    v4 = (s8)a1[57];
    if ( v4 == 1 )
    {
      at<u16>(a1, 42) = -1;
      mem<u16>(a1 + 71) = 255;
      at<u16>(a1, 32) -= 30;
      if ( at<s16>(a1, 32) < 450 )
      {
        at<u16>(a1, 32) = 450;
        a1[57] = 0;
      }
    }
    else if ( v4 == -1 )
    {
      at<u16>(a1, 32) += 30;
      if ( at<s16>(a1, 32) > 640 )
      {
        at<u16>(a1, 32) = 640;
        a1[57] = 0;
      }
    }
  }
  else
  {
    v5 = (s8)a1[57];
    if ( v5 == 1 )
    {
      at<u16>(a1, 42) = -1;
      mem<u16>(a1 + 71) = 255;
      at<u16>(a1, 32) += 30;
      if ( at<s16>(a1, 32) > 24 )
      {
        at<u16>(a1, 32) = 24;
        a1[57] = 0;
      }
    }
    else if ( v5 == -1 )
    {
      at<u16>(a1, 32) -= 30;
      if ( at<s16>(a1, 32) < -260 )
      {
        at<u16>(a1, 32) = -260;
        a1[57] = 0;
      }
    }
  }
  disp_sprite(at<u16>(a1, 32), 64, 619, 0xFFFFFFFF, 18, 3, nullptr);
  result = mem<s32>(gc<u8>(0x80269754));
  v29[0] = mem<u8>(gc<u8>(0x805B0FCC));
  v29[1] = mem<u8>(gc<u8>(0x805B0FD0));
  v31[0] = mem<s32>(gc<u8>(0x80269744));
  v31[1] = mem<s32>(gc<u8>(0x80269748));
  v31[2] = mem<s32>(gc<u8>(0x8026974C));
  v30[0] = mem<s32>(gc<u8>(0x80269750));
  v30[1] = mem<s32>(gc<u8>(0x80269754));
  v30[2] = mem<s32>(gc<u8>(0x80269758));
  if ( a2 == 2 )
  {
    if ( a1[376] )
    {
      v21 = P((s16*)v31);
      v22 = 0;
      v23 = 78;
      do
      {
        v24 = name2id("subgamen");
        print_mes2(at<u16>(a1, 32) + 13, v23, 24, -1, -1, v24, mem<s16>(v21), 2);
        ++v22;
        v23 += 28;
        ++v21;
      }
      while ( v22 < 6 );
    }
  }
  else if ( a2 >= 2 )
  {
    if ( a2 < 4 )
    {
      v25 = P((s16*)v30);
      v26 = 0;
      v27 = 78;
      do
      {
        v28 = name2id("subgamen");
        print_mes2(at<u16>(a1, 32) + 13, v27, 24, -1, -1, v28, mem<s16>(v25), 2);
        ++v26;
        v27 += 28;
        ++v25;
      }
      while ( v26 < 6 );
    }
  }
  else if ( a2 >= 1 )
  {
    result = a1[382];
    if ( (u8)result )
    {
      switch ( (s8)result )
      {
        case 1:
          v11 = name2id("subgamen");
          print_mes2(at<u16>(a1, 32) + 13, 78, 24, -1, -1, v11, 326, 2);
          for ( i = 0; i < (s8)a1[76]; ++i )
            disp_dic(at<u16>(a1, 32) + 13, 28 * (i + 1) + 78, 0, i, 0, 255, 2);
          break;
        case 2:
          v13 = P((s16*)v31);
          v14 = 0;
          v15 = 78;
          do
          {
            v16 = name2id("subgamen");
            print_mes2(at<u16>(a1, 32) + 13, v15, 24, -1, -1, v16, mem<s16>(v13), 2);
            ++v14;
            v15 += 28;
            ++v13;
          }
          while ( v14 < 6 );
          break;
        case 3:
          v17 = P((s16*)v30);
          v18 = 0;
          v19 = 78;
          do
          {
            v20 = name2id("subgamen");
            print_mes2(at<u16>(a1, 32) + 13, v19, 24, -1, -1, v20, mem<s16>(v17), 2);
            ++v18;
            v19 += 28;
            ++v17;
          }
          while ( v18 < 6 );
          break;
      }
    }
    else
    {
      v7 = P((s16*)v29);
      v8 = 0;
      v9 = 78;
      do
      {
        v10 = name2id("subgamen");
        print_mes2(at<u16>(a1, 32) + 13, v9, 24, -1, -1, v10, mem<s16>(v7), 2);
        ++v8;
        v9 += 28;
        ++v7;
      }
      while ( v8 < 4 );
    }
  }
  return result;
}

// 800A2810 disp_basic_status__FP12COCKPIT_WORKii
s32 disp_basic_status(u8* a1, s32 a2, s32 a3) {
    alignas(8) u8 frame_[784] = {};  // original stack layout
    u32 (&v49)[4] = *reinterpret_cast<u32 (*)[4]>(frame_ + 16);
    s32& v50 = *reinterpret_cast<s32*>(frame_ + 32);
    s32& v51 = *reinterpret_cast<s32*>(frame_ + 36);
    s32& v52 = *reinterpret_cast<s32*>(frame_ + 40);
    s32& v53 = *reinterpret_cast<s32*>(frame_ + 44);
    s32& v54 = *reinterpret_cast<s32*>(frame_ + 48);
    s32& v55 = *reinterpret_cast<s32*>(frame_ + 52);
    s32& v56 = *reinterpret_cast<s32*>(frame_ + 56);
    s32& v57 = *reinterpret_cast<s32*>(frame_ + 60);
    s32& v58 = *reinterpret_cast<s32*>(frame_ + 64);
    s32& v59 = *reinterpret_cast<s32*>(frame_ + 68);
    s32& v60 = *reinterpret_cast<s32*>(frame_ + 72);
    s32& v61 = *reinterpret_cast<s32*>(frame_ + 76);
    s32& v62 = *reinterpret_cast<s32*>(frame_ + 80);
    s32& v63 = *reinterpret_cast<s32*>(frame_ + 84);
    s32& v64 = *reinterpret_cast<s32*>(frame_ + 88);
    s32& v65 = *reinterpret_cast<s32*>(frame_ + 92);
    s32& v66 = *reinterpret_cast<s32*>(frame_ + 96);
    s32& v67 = *reinterpret_cast<s32*>(frame_ + 100);
    s32& v68 = *reinterpret_cast<s32*>(frame_ + 104);
    s32& v69 = *reinterpret_cast<s32*>(frame_ + 108);
    s32& v70 = *reinterpret_cast<s32*>(frame_ + 112);
    s32& v71 = *reinterpret_cast<s32*>(frame_ + 116);
    s32& v72 = *reinterpret_cast<s32*>(frame_ + 120);
    s32& v73 = *reinterpret_cast<s32*>(frame_ + 124);
    s32& v74 = *reinterpret_cast<s32*>(frame_ + 128);
    s32& v75 = *reinterpret_cast<s32*>(frame_ + 132);
    s32& v76 = *reinterpret_cast<s32*>(frame_ + 136);
    s32& v77 = *reinterpret_cast<s32*>(frame_ + 140);
    s32& v78 = *reinterpret_cast<s32*>(frame_ + 144);
    s32& v79 = *reinterpret_cast<s32*>(frame_ + 148);
    s32& v80 = *reinterpret_cast<s32*>(frame_ + 152);
    s32& v81 = *reinterpret_cast<s32*>(frame_ + 156);
    s32& v82 = *reinterpret_cast<s32*>(frame_ + 160);
    s32& v83 = *reinterpret_cast<s32*>(frame_ + 164);
    s32& v84 = *reinterpret_cast<s32*>(frame_ + 168);
    s32& v85 = *reinterpret_cast<s32*>(frame_ + 172);
    s32& v86 = *reinterpret_cast<s32*>(frame_ + 176);
    s32& v87 = *reinterpret_cast<s32*>(frame_ + 180);
    s32& v88 = *reinterpret_cast<s32*>(frame_ + 184);
    s32& v89 = *reinterpret_cast<s32*>(frame_ + 188);
    u16 (&v90)[240] = *reinterpret_cast<u16 (*)[240]>(frame_ + 192);
    s64& v91 = *reinterpret_cast<s64*>(frame_ + 672);
    f64& v92 = *reinterpret_cast<f64*>(frame_ + 680);
    s64& v93 = *reinterpret_cast<s64*>(frame_ + 688);
    s32& v95 = *reinterpret_cast<s32*>(frame_ + 700);
    s32& v96 = *reinterpret_cast<s32*>(frame_ + 704);
    u32*& v97 = *reinterpret_cast<u32**>(frame_ + 708);
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v9 = 0;
    char v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u32 v15 = 0;
    u16* v16 = nullptr;
    u16* v17 = nullptr;
    u16* v18 = nullptr;
    s32 v19 = 0;
    s32 v20 = 0;
    s32* v21 = nullptr;
    char v22 = 0;
    char v23 = 0;
    u16* v24 = nullptr;
    u32 v25 = 0;
    s32 i = 0;
    f64 v27 = 0;
    s64 v28 = 0;
    f64 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32* v34 = nullptr;
    s32 v35 = 0;
    s32 v36 = 0;
    u32* v37 = nullptr;
    s16* v38 = nullptr;
    s32 v39 = 0;
    u64 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 result = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    u32 v46 = 0;
    s16 v47 = 0;
    s16 v48 = 0;

  v9 = 0;
  gc_memset(P((s32)&v50), 0, 80);
  if ( !a1[1] && !a1[381] )
  {
    if ( (g_pad[0].repeat & 0x40) == 0 || a1[55] )
    {
      if ( (g_pad[0].repeat & 0x20) != 0 && !a1[55] )
      {
        if ( (s8)++a1[58] > mem<u8>(gc<u8>(0x804A3294)) - 1 )
          a1[58] = 0;
        if ( mem<u8>(gc<u8>(0x804A3294)) != 1 )
        {
          a1[376] = 0;
          a1[377] = 0;
          a1[379] = 0;
        }
        a1[381] = 0;
      }
    }
    else
    {
      if ( (--a1[58] & 0x80u) != 0 )
        a1[58] = mem<u8>(gc<u8>(0x804A3294)) - 1;
      if ( mem<u8>(gc<u8>(0x804A3294)) != 1 )
      {
        a1[376] = 0;
        a1[377] = 0;
        a1[379] = 0;
      }
      a1[381] = 0;
    }
  }
  v10 = mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58]));
  v97 = P((gc<u8>(0x804A2CAC)));
  b_get_status(P((u8*)&v70), P(mem<u32>((gc<u8>(0x804A2CAC)) + 4 * (53 * v10))));
  v50 = v70;
  v51 = v71;
  v52 = v72;
  v53 = v73;
  v54 = v74;
  v55 = v75;
  v56 = v76;
  v57 = v77;
  v58 = v78;
  v59 = v79;
  v60 = v80;
  v61 = v81;
  v62 = v82;
  v63 = v83;
  v64 = v84;
  v65 = v85;
  v66 = v86;
  v67 = v87;
  v68 = v88;
  v69 = v89;
  v11 = (s8)a1[52];
  if ( v11 == 3 )
  {
    v12 = a1[381];
    if ( v12 )
    {
      if ( v12 == 1 )
      {
        v13 = (s8)a1[377];
      }
      else if ( v12 == 4 && (s8)a1[72] == -1 )
      {
        v13 = (s8)a1[71];
      }
      else if ( v12 != 4 || (s8)a1[72] == -1 )
      {
        v13 = 0;
      }
      else
      {
        v13 = (s8)a1[72];
      }
    }
    else
    {
      v13 = (s8)a1[376];
    }
    v14 = 2 * (v13 + (s8)a1[379]);
    v15 = mem<s16>(gc<u8>(0x804A3328) + 2 * (v14));
    if ( mem<s16>(gc<u8>(0x804A3328) + 2 * (v14)) && v15 < 0x5D )
      b_get_status_fm_change( P((u8*)&v50), P(mem<u32>(v97 + (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58]))))), (s8)a1[376], v15);
    v16 = P((gc<u8>(0x804A3328) + 2 * (2 * v13 + 2 * (s8)a1[379])));
    if ( mem<u8>(reinterpret_cast<u8*>(v16) + 2) + mem<u8>(reinterpret_cast<u8*>(v16) + 3) < 1 || !a1[381] )
    {
LABEL_52:
      v50 = v70;
      v51 = v71;
      v52 = v72;
      v53 = v73;
      v54 = v74;
      v55 = v75;
      v56 = v76;
      v57 = v77;
      v58 = v78;
      v59 = v79;
      v60 = v80;
      v61 = v81;
      v62 = v82;
      v63 = v83;
      v64 = v84;
      v65 = v85;
      v66 = v86;
      v67 = v87;
      v68 = v88;
      v69 = v89;
    }
  }
  else if ( v11 == 2 )
  {
    v17 = P(v90);
    v18 = P(v90);
    v19 = 15;
    do
    {
      v20 = 0;
      mem<u8>(reinterpret_cast<u8*>(v18) + 3) = 0;
      mem<u8>(reinterpret_cast<u8*>(v18) + 2) = 0;
      mem<u16>(v18) = 0;
      mem<u8>(reinterpret_cast<u8*>(v18) + 7) = 0;
      mem<u8>(reinterpret_cast<u8*>(v18) + 6) = 0;
      mem<u16>(v18 + (2)) = 0;
      mem<u8>(reinterpret_cast<u8*>(v18) + 11) = 0;
      mem<u8>(reinterpret_cast<u8*>(v18) + 10) = 0;
      mem<u16>(v18 + (4)) = 0;
      mem<u8>(reinterpret_cast<u8*>(v18) + 15) = 0;
      mem<u8>(reinterpret_cast<u8*>(v18) + 14) = 0;
      mem<u16>(v18 + (6)) = 0;
      mem<u8>(reinterpret_cast<u8*>(v18) + 19) = 0;
      mem<u8>(reinterpret_cast<u8*>(v18) + 18) = 0;
      mem<u16>(v18 + (8)) = 0;
      mem<u8>(reinterpret_cast<u8*>(v18) + 23) = 0;
      mem<u8>(reinterpret_cast<u8*>(v18) + 22) = 0;
      mem<u16>(v18 + (10)) = 0;
      mem<u8>(reinterpret_cast<u8*>(v18) + 27) = 0;
      mem<u8>(reinterpret_cast<u8*>(v18) + 26) = 0;
      mem<u16>(v18 + (12)) = 0;
      mem<u8>(reinterpret_cast<u8*>(v18) + 31) = 0;
      mem<u8>(reinterpret_cast<u8*>(v18) + 30) = 0;
      mem<u16>(v18 + (14)) = 0;
      v18 += 16;
      --v19;
    }
    while ( v19 );
    v21 = P(&g_frameCount);
    do
    {
      if ( b_wep_equip_check( mem<u16>(reinterpret_cast<u8*>(v21) + 5208), mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[58] + 1) + 787))) == 1 && mem<u8>(reinterpret_cast<u8*>(v21) + 5210) + mem<u8>(reinterpret_cast<u8*>(v21) + 5211) > 0 )
      {
        v22 = mem<u8>(reinterpret_cast<u8*>(v21) + 5210);
        mem<u16>(v17) = P(mem<u16>(reinterpret_cast<u8*>(v21) + 5208));
        v23 = mem<u8>(reinterpret_cast<u8*>(v21) + 5211);
        mem<u8>(reinterpret_cast<u8*>(v17) + 2) = P(v22);
        mem<u8>(reinterpret_cast<u8*>(v17) + 3) = P(v23);
        v17 += 2;
      }
      ++v20;
      ++v21;
    }
    while ( v20 < 120 );
    if ( !a1[376] )
    {
      v24 = P(v90);
      v25 = v90[2 * (s8)a1[379] + 2 * (s8)a1[377]];
      if ( v25 >= 0x19 && v90[2 * (s8)a1[379] + 2 * (s8)a1[377]] < 0xC8u )
      {
        b_get_status_wep_change( P((u8*)&v50), P(mem<u32>(v97 + (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58]))))), v25);
        for ( i = 0; i < 120; ++i )
        {
          v9 += b_wep_equip_check( mem<u16>(v24), mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[58] + 1) + 787)));
          v24 += 2;
        }
      }
    }
    if ( (s8)a1[377] + (s8)a1[379] > v9 - 1 || a1[376] )
    {
      v50 = v70;
      v51 = v71;
      v52 = v72;
      v53 = v73;
      v54 = v74;
      v55 = v75;
      v56 = v76;
      v57 = v77;
      v58 = v78;
      v59 = v79;
      v60 = v80;
      v61 = v81;
      v62 = v82;
      v63 = v83;
      v64 = v84;
      v65 = v85;
      v66 = v86;
      v67 = v87;
      v68 = v88;
      v69 = v89;
    }
    if ( !a1[381] )
      goto LABEL_52;
  }
  disp_sprite2(at<u16>(a1, 28) + a2, a3 + 64, P((gc<u8>(0x80311C98))), 0xFFFFFFFF, 18, 5);
  disp_sprite( at<u16>(a1, 28) + a2 + 8, a3 + 71, hiword(mem<u32>(v97 + (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58]))))) + 542, 0xFFFFFFFF, 17, 4, nullptr);
  sw_disp_spkazu( P(a1), mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])) + 786)), at<s16>(a1, 28) + a2 + 114, a3 + 71, 2, -100);
  if ( a1[52] == 3 )
  {
    if ( v71 <= v51 )
    {
      if ( v71 >= v51 )
      {
        if ( v71 == v51 )
          v3 = 0;
      }
      else
      {
        v3 = -4;
      }
    }
    else
    {
      v3 = -2;
    }
  }
  else
  {
    v3 = (s8)a1[58] + 100;
  }
  v27 = 0.0f;
  v28 = (u32)v71 | 0x4330000000000000LL;
  while ( 0.0f == v27 )
  {
    v91 = v28 ^ 0x80000000LL;
    v92 = (s32)(f32)((f32)((f32)(s32)(v28)) / 10.0f);
    v28 = ((s32)(f32)((f32)((f32)(s32)(v28)) / 10.0f));
    v93 = v28 ^ 0x80000000LL;
    if ( (f32)((f32)(s32)(v28)) < (f64)1.0f )
      v27 = 1.0f;
  }
  sw_disp_spkazu( P(a1), mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])) + 789)), at<s16>(a1, 28) + a2 + 124, a3 + 96, 4, v3);
  if ( a1[52] == 3 )
  {
    if ( v72 <= v52 )
    {
      if ( v72 >= v52 )
      {
        if ( v72 == v52 )
          v3 = 0;
      }
      else
      {
        v3 = -4;
      }
    }
    else
    {
      v3 = -2;
    }
  }
  else
  {
    v3 = (s8)a1[58] + 100;
  }
  v29 = 0.0f;
  v30 = 0;
  v31 = v52;
  while ( 0.0f == v29 )
  {
    ++v30;
    v93 = v31 ^ 0x80000000;
    v92 = (s32)(f32)((f32)((f64)(s32)(v31)) / 10.0f);
    v31 = ((s32)(f32)((f32)((f64)(s32)(v31)) / 10.0f));
    v91 = ((s32)(f32)((f32)((f64)(s32)(v31)) / 10.0f)) ^ 0x80000000;
    if ( (f32)((f64)(s32)(((s32)(f32)((f32)((f32)mem<f64>(&v93) - (f32)4503601774854144.0) / 10.0f)))) < (f64)1.0f )
      v29 = 1.0f;
  }
  v32 = at<s16>(a1, 28) + 202;
  v92 = v32 ^ 0x80000000;
  v91 = (-13 * (4 - v30)) ^ 0x80000000;
  v93 = a2 ^ 0x80000000;
  v95 = (s32)(f32)((f32)((f64)(s32)(a2)) + (f32)((f32)((f64)(s32)(v32)) + (f32)((f64)(s32)((-13 * (4 - v30))))));
  sw_disp_spkazu(P(a1), v52, v95, a3 + 96, 4, v3);
  v33 = 0;
  v34 = P(&(&g_frameCount)[53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58]))]);
  v35 = mem<s16>(reinterpret_cast<u8*>(v34) + 3352);
  if ( v35 == mem<s16>(reinterpret_cast<u8*>(v34) + 3354) )
    v36 = -4;
  else
    v36 = -100;
  if ( v35 < 10 )
    v33 = -6;
  sw_disp_spkazu(P(a1), v35, at<s16>(a1, 28) + a2 + v33 + 207, a3 + 71, 4, v36);
  v37 = P(v49);
  v38 = P((s16*)(gc<u8>(0x803120E8)));
  v39 = 0;
  v49[0] = mem<s32>(gc<u8>(0x80269724));
  v49[1] = mem<s32>(gc<u8>(0x80269728));
  v49[2] = mem<s32>(gc<u8>(0x8026972C));
  v49[3] = mem<s32>(gc<u8>(0x80269730));
  do
  {
    v40 = name2id("subgamen");
    disp_mes2(at<u16>(a1, 28) + mem<s16>(v38) + a2 + 5, a3 + mem<s16>(v38 + (1)), v40, P(mem<u32>(v37)), 0, 255, 4, 16, 16);
    if ( v39 )
    {
      switch ( v39 )
      {
        case 1:
          v4 = v78;
          v5 = v58;
          break;
        case 2:
          v4 = v76;
          v5 = v56;
          break;
        case 3:
          v4 = v77;
          v5 = v57;
          break;
      }
    }
    else
    {
      v4 = v75;
      v5 = v55;
    }
    v41 = a1[52];
    if ( v41 == 3 || v41 == 2 )
    {
      if ( v4 <= v5 )
      {
        if ( v4 >= v5 )
        {
          if ( v4 == v5 )
            v36 = 0;
        }
        else
        {
          v36 = -4;
        }
      }
      else
      {
        v36 = -2;
      }
      v42 = v5;
    }
    else
    {
      v36 = 0;
      v42 = v4;
    }
    if ( v41 == 3 && a1[381] == 1 && !b_fm_equip_check( hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * ((s8)a1[379] + 1202 + (s8)a1[377]))), mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[58] + 1) + 787))) )
    {
      sw_disp_spkazu(P(a1), v4, at<s16>(a1, 28) + mem<s16>(v38) + 78 + a2, a3 + mem<s16>(v38 + (1)), 3, 0);
    }
    else
    {
      sw_disp_spkazu(P(a1), v42, at<s16>(a1, 28) + mem<s16>(v38) + 78 + a2, a3 + mem<s16>(v38 + (1)), 3, v36);
    }
    ++v39;
    v38 += 17;
    ++v37;
  }
  while ( v39 < 4 );
  result = a1[381];
  if ( (u8)result )
    v44 = v53;
  else
    v44 = v73;
  if ( (u8)result )
    v45 = v54;
  else
    v45 = v74;
  if ( v44 )
  {
    v46 = 533412607;
    v96 = 160 * v44 / 100;
    if ( v44 < 50 )
      v46 = -438693121;
    disp_panel( at<u16>(a1, 28) + 113 + a2, a3 + 127, at<u16>(a1, 28) + 113 + hiword(v96) + a2, a3 + 131, v46, 17, 4);
  }
  if ( v44 != 100 )
  {
    v47 = at<u16>(a1, 28) + 113;
    v48 = v47 + v96;
    v96 = 160 * v45 / 100;
    if ( v44 + v45 > 99 )
    {
      v48 = v47;
      v96 = 160;
    }
    { disp_panel(v48 + v96 + a2 - 2, a3 + 127, v48 + v96 + a2 + 2, a3 + 131, 0xFF0000FF, 17, 4); return 0; }
  }
  return result;
}

// 800A3610 subwin_help_menu__FP7task_st
void subwin_help_menu(task_st* t) {
    alignas(8) u8 frame_[480] = {};  // original stack layout
    s32& v57 = *reinterpret_cast<s32*>(frame_ + 8);
    s32& v58 = *reinterpret_cast<s32*>(frame_ + 12);
    u16& v59 = *reinterpret_cast<u16*>(frame_ + 16);
    u32 (&v60)[4] = *reinterpret_cast<u32 (*)[4]>(frame_ + 20);
    u32 (&v61)[5] = *reinterpret_cast<u32 (*)[5]>(frame_ + 36);
    s16& v62 = *reinterpret_cast<s16*>(frame_ + 56);
    u32 (&v63)[5] = *reinterpret_cast<u32 (*)[5]>(frame_ + 60);
    u32 (&v64)[5] = *reinterpret_cast<u32 (*)[5]>(frame_ + 80);
    u32 (&v65)[5] = *reinterpret_cast<u32 (*)[5]>(frame_ + 100);
    u32 (&v66)[5] = *reinterpret_cast<u32 (*)[5]>(frame_ + 120);
    u32 (&v67)[5] = *reinterpret_cast<u32 (*)[5]>(frame_ + 140);
    u32 (&v68)[5] = *reinterpret_cast<u32 (*)[5]>(frame_ + 160);
    u32 (&v69)[9] = *reinterpret_cast<u32 (*)[9]>(frame_ + 180);
    u8 (&v70)[76] = *reinterpret_cast<u8 (*)[76]>(frame_ + 216);
    s32& v71 = *reinterpret_cast<s32*>(frame_ + 292);
    s32& v72 = *reinterpret_cast<s32*>(frame_ + 296);
    s32& v73 = *reinterpret_cast<s32*>(frame_ + 300);
    s32& v74 = *reinterpret_cast<s32*>(frame_ + 304);
    s32& v75 = *reinterpret_cast<s32*>(frame_ + 308);
    s32& v76 = *reinterpret_cast<s32*>(frame_ + 312);
    s32& v77 = *reinterpret_cast<s32*>(frame_ + 316);
    s32& v78 = *reinterpret_cast<s32*>(frame_ + 320);
    s32& v79 = *reinterpret_cast<s32*>(frame_ + 324);
    s32& v80 = *reinterpret_cast<s32*>(frame_ + 328);
    s32& v81 = *reinterpret_cast<s32*>(frame_ + 332);
    s32& v82 = *reinterpret_cast<s32*>(frame_ + 336);
    s32& v83 = *reinterpret_cast<s32*>(frame_ + 340);
    s32& v84 = *reinterpret_cast<s32*>(frame_ + 344);
    s32& v85 = *reinterpret_cast<s32*>(frame_ + 348);
    s32& v86 = *reinterpret_cast<s32*>(frame_ + 352);
    s32& v87 = *reinterpret_cast<s32*>(frame_ + 356);
    s32& v88 = *reinterpret_cast<s32*>(frame_ + 360);
    s32& v89 = *reinterpret_cast<s32*>(frame_ + 364);
    s32& v90 = *reinterpret_cast<s32*>(frame_ + 368);
    s32& v91 = *reinterpret_cast<s32*>(frame_ + 372);
    s32& v92 = *reinterpret_cast<s32*>(frame_ + 376);
    s32& v93 = *reinterpret_cast<s32*>(frame_ + 380);
    s32& v94 = *reinterpret_cast<s32*>(frame_ + 384);
    s32& v95 = *reinterpret_cast<s32*>(frame_ + 388);
    s32& v96 = *reinterpret_cast<s32*>(frame_ + 392);
    u32* v1 = nullptr;
    s32 v3 = 0;
    u8* v4 = nullptr;
    s32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s16* v14 = nullptr;
    s32 v15 = 0;
    s16 v16 = 0;
    u64 v17 = 0;
    u64 v18 = 0;
    u64 v19 = 0;
    s32 i = 0;
    s32 j = 0;
    s32 v22 = 0;
    s16 v23 = 0;
    u16* v24 = nullptr;
    char v25 = 0;
    s8 v26 = 0;
    u32* v27 = nullptr;
    s32 v28 = 0;
    s16 v29 = 0;
    u64 v30 = 0;
    s32 v31 = 0;
    s32 k = 0;
    u64 v33 = 0;
    s32 v34 = 0;
    char v35 = 0;
    s8 v36 = 0;
    u32* v37 = nullptr;
    s32 v38 = 0;
    s16 v39 = 0;
    u64 v40 = 0;
    s32 v41 = 0;
    u64 v42 = 0;
    char v43 = 0;
    s8 v44 = 0;
    s32* v45 = nullptr;
    s32 v46 = 0;
    s16 v47 = 0;
    s32 v48 = 0;
    s16 dic2__Fss = 0;
    u64 v50 = 0;
    u64 v51 = 0;
    s16 v52 = 0;
    u64 v53 = 0;
    char v54 = 0;
    s8 v55 = 0;
    s32 result = 0;

  v1 = P(v70);
  v3 = 0;
  v4 = P(&t->at<u8>(24));
  v5 = P((s32*)(gc<u8>(0x80269638)));
  v6 = 9;
  do
  {
    v7 = mem<s32>(v5 + (1));
    v5 += 2;
    v8 = mem<s32>(v5);
    mem<u32>(v1 + (1)) = P(v7);
    v1 += 2;
    mem<u32>(v1) = P(v8);
    --v6;
  }
  while ( v6 );
  gc_memset(P((s32)v69), 0, 4);
  v96 = mem<s32>(gc<u8>(0x802696C4));
  v71 = mem<s32>(gc<u8>(0x802696C8));
  v66[0] = mem<s32>(gc<u8>(0x802696BC));
  v72 = mem<s32>(gc<u8>(0x802696CC));
  v66[2] = mem<s32>(gc<u8>(0x802696C4));
  v73 = mem<s32>(gc<u8>(0x802696D0));
  v66[3] = mem<s32>(gc<u8>(0x802696C8));
  v74 = mem<s32>(gc<u8>(0x802696D4));
  v66[4] = mem<s32>(gc<u8>(0x802696CC));
  v75 = mem<s32>(gc<u8>(0x802696D8));
  v65[0] = mem<s32>(gc<u8>(0x802696D0));
  v76 = mem<s32>(gc<u8>(0x802696DC));
  v65[1] = mem<s32>(gc<u8>(0x802696D4));
  v77 = mem<s32>(gc<u8>(0x802696E0));
  v65[2] = mem<s32>(gc<u8>(0x802696D8));
  v78 = mem<s32>(gc<u8>(0x802696E4));
  v65[3] = mem<s32>(gc<u8>(0x802696DC));
  v79 = mem<s32>(gc<u8>(0x802696E8));
  v65[4] = mem<s32>(gc<u8>(0x802696E0));
  v80 = mem<s32>(gc<u8>(0x802696EC));
  v64[0] = mem<s32>(gc<u8>(0x802696E4));
  v81 = mem<s32>(gc<u8>(0x802696F0));
  v64[1] = mem<s32>(gc<u8>(0x802696E8));
  v82 = mem<s32>(gc<u8>(0x802696F4));
  v64[2] = mem<s32>(gc<u8>(0x802696EC));
  v83 = mem<s32>(gc<u8>(0x802696F8));
  v64[3] = mem<s32>(gc<u8>(0x802696F0));
  v84 = mem<s32>(gc<u8>(0x802696FC));
  v64[4] = mem<s32>(gc<u8>(0x802696F4));
  v85 = mem<s32>(gc<u8>(0x80269700));
  v63[0] = mem<s32>(gc<u8>(0x802696F8));
  v86 = mem<s32>(gc<u8>(0x80269704));
  v63[1] = mem<s32>(gc<u8>(0x802696FC));
  v87 = mem<s32>(gc<u8>(0x80269708));
  v63[2] = mem<s32>(gc<u8>(0x80269700));
  v88 = mem<s32>(gc<u8>(0x8026970C));
  v63[3] = mem<s32>(gc<u8>(0x80269704));
  v89 = mem<s32>(gc<u8>(0x80269710));
  v63[4] = mem<s32>(gc<u8>(0x80269708));
  v90 = mem<s32>(gc<u8>(0x80269714));
  v61[0] = mem<s32>(gc<u8>(0x8026970C));
  v91 = mem<s32>(gc<u8>(0x80269718));
  v61[1] = mem<s32>(gc<u8>(0x80269710));
  v92 = mem<s32>(gc<u8>(0x8026971C));
  v61[2] = mem<s32>(gc<u8>(0x80269714));
  v93 = (u16)mem<s16>(gc<u8>(0x80269720));
  v61[3] = mem<s32>(gc<u8>(0x80269718));
  v61[4] = mem<s32>(gc<u8>(0x8026971C));
  v94 = mem<u8>(gc<u8>(0x805B0FC4));
  v62 = mem<s16>(gc<u8>(0x80269720));
  v58 = mem<u8>(gc<u8>(0x805B0FC4));
  v95 = mem<s16>(gc<u8>(0x805B0FC8) + 2 * (0));
  v57 = mem<u8>(gc<u8>(0x805B0FC0));
  v68[0] = mem<s32>(gc<u8>(0x80269684));
  v68[1] = mem<s32>(gc<u8>(0x80269688));
  v68[2] = mem<s32>(gc<u8>(0x8026968C));
  v68[3] = mem<s32>(gc<u8>(0x80269690));
  v68[4] = mem<s32>(gc<u8>(0x80269694));
  v67[0] = mem<s32>(gc<u8>(0x80269698));
  v67[1] = mem<s32>(gc<u8>(0x8026969C));
  v67[2] = mem<s32>(gc<u8>(0x802696A0));
  v67[3] = mem<s32>(gc<u8>(0x802696A4));
  v67[4] = mem<s32>(gc<u8>(0x802696A8));
  v60[0] = mem<s32>(gc<u8>(0x802696AC));
  v60[1] = mem<s32>(gc<u8>(0x802696B0));
  v60[2] = mem<s32>(gc<u8>(0x802696B4));
  v60[3] = mem<s32>(gc<u8>(0x802696B8));
  v66[1] = mem<s32>(gc<u8>(0x802696C0));
  v59 = mem<s16>(gc<u8>(0x805B0FC8) + 2 * (0));
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, -1, nullptr);
  if ( (s8)v4[5] == -1 )
  {
    v9 = P(v69);
    v10 = 0;
    v11 = 0;
    do
    {
      v12 = mem<s16>(&v70[24 * (s8)v4[54] - 44 + v11]);
      if ( v12 == 1 )
        v13 = 1;
      else
        v13 = check_flag(v12);
      if ( v13 == 1 )
      {
        mem<s32>(v9++) = P(v10);
        ++v3;
      }
      ++v10;
      v11 += 2;
    }
    while ( v10 < 10 );
  }
  sw_leftwin_move(P(v4), 8, 12, 0);
  if ( (s8)v4[5] == -1 )
    sw_disp_cursor(P(v4), 30, 0, 8, 630);
  switch ( v4[54] )
  {
    case 0u:
      v4[5] = -1;
      v4[379] = 0;
      ++v4[54];
      goto LABEL_15;
    case 1u:
LABEL_15:
      v14 = P((s16*)&v57);
      v15 = 0;
      v16 = 60;
      do
      {
        v17 = name2id("subgamen");
        disp_mes(48, v16, v17, mem<s16>(v14), 0, 255, 4);
        ++v15;
        v16 += 30;
        ++v14;
      }
      while ( v15 < 2 );
      if ( v4[376] )
      {
        v19 = name2id("subgamen");
        disp_mes(24, 20, v19, 362, 0, 255, 4);
      }
      else
      {
        v18 = name2id("subgamen");
        disp_mes(24, 20, v18, 361, 0, 255, 4);
      }
      for ( i = 0; i < 11; ++i )
      {
        if ( one_check_help_flag(mem<u16>((u32)(v61) + 2 * (i))) )
        {
          disp_sprite(20, 60, 587, 0xFFFFFFFF, 18, 4, nullptr);
          i = 20;
        }
      }
      for ( j = 0; j < 3; ++j )
      {
        if ( one_check_help_flag(mem<u16>((u32)(&v58) + 2 * (j))) )
        {
          disp_sprite(20, 90, 587, 0xFFFFFFFF, 18, 4, nullptr);
          j = 20;
        }
      }
      if ( !v4[1] )
      {
        if ( (g_pad[0].trig & 0x800) != 0 )
        {
          v4[1] = 100;
        }
        else if ( (g_pad[0].trig & 0x100) != 0 )
        {
          if ( v4[376] )
            v4[54] = 3;
          else
            v4[54] = 2;
          v4[376] = 0;
          at<u16>(v4, 40) = 1;
        }
        else if ( (g_pad[0].trig & 0x200) != 0 )
        {
          v4[52] = 12;
          at<u16>(v4, 28) = -290;
          v4[55] = 1;
          v4[7] = 0;
          v4[5] = 0;
          v4[54] = 0;
          v22 = (s8)v4[52];
          if ( !v4[381] )
          {
            v4[376] = 0;
            v4[377] = 0;
            v4[378] = 0;
            v4[379] = 0;
          }
          *v4 = 0;
          v23 = mem<s16>(gc<u8>(0x80311EE8) + 2 * (5 * v22));
          v24 = P((gc<u8>(0x80311EE8) + 2 * (5 * v22)));
          at<u16>(v4, 368) = P(v23);
          at<u16>(v4, 370) = P(mem<u16>(v24 + (1)));
          at<u16>(v4, 372) = P(mem<u16>(v24 + (2)));
          at<u16>(v4, 374) = P(mem<u16>(v24 + (3)));
          at<u32>(v4, 8) = 0;
          at<u16>(v4, 40) = 2;
        }
        else if ( (g_pad[0].repeat & 8) != 0 )
        {
          v25 = v4[376] - 1;
          v4[376] = v25;
          if ( v25 < 0 )
            v4[376] = 1;
          at<u16>(v4, 40) = 0;
        }
        else if ( (g_pad[0].repeat & 4) != 0 )
        {
          v26 = v4[376] + 1;
          v4[376] = v26;
          if ( v26 > 1 )
            v4[376] = 0;
          at<u16>(v4, 40) = 0;
        }
      }
      goto LABEL_153;
    case 2u:
      v27 = P(v69);
      v28 = 0;
      v29 = 60;
      while ( 2 )
      {
        if ( v28 >= v3 )
        {
          v33 = name2id("subgamen");
          disp_mes(24, 20, v33, mem<u16>((u32)(v65) + 2 * (v69[(s8)v4[376]])), 0, 255, 4);
          if ( !v4[1] )
          {
            if ( (g_pad[0].trig & 0x800) != 0 )
            {
              v4[1] = 100;
              at<u16>(v4, 40) = 2;
            }
            else if ( (g_pad[0].trig & 0x100) != 0 )
            {
              v34 = (s8)v4[376];
              if ( v34 == 3 )
              {
                v4[5] = -1;
                v4[54] = 4;
                v4[376] = 0;
              }
              else
              {
                v4[5] = v69[v34];
                v4[4] = v4[54];
                v4[54] = 5;
              }
              at<u16>(v4, 40) = 1;
            }
            else if ( (g_pad[0].trig & 0x200) != 0 )
            {
              v4[376] = 0;
              v4[54] = 1;
              at<u16>(v4, 40) = 2;
            }
            else if ( (g_pad[0].repeat & 8) != 0 )
            {
              v35 = v4[376] - 1;
              v4[376] = v35;
              if ( v35 < 0 )
                v4[376] = v3 - 1;
              at<u16>(v4, 40) = 0;
            }
            else if ( (g_pad[0].repeat & 4) != 0 )
            {
              v36 = v4[376] + 1;
              v4[376] = v36;
              if ( v36 > v3 - 1 )
                v4[376] = 0;
              at<u16>(v4, 40) = 0;
            }
          }
          goto LABEL_153;
        }
        v30 = name2id("subgamen");
        disp_mes(48, v29, v30, mem<u16>((u32)(v68) + 2 * (mem<u32>(v27))), 0, 255, 4);
        v31 = mem<s16>((u32)(v68) + 2 * (mem<u32>(v27)));
        if ( v31 == 370 )
        {
          if ( one_check_help_flag(1) )
            goto LABEL_69;
        }
        else
        {
          if ( v31 >= 370 )
          {
            if ( v31 != 372 || !one_check_help_flag(2) )
              goto LABEL_70;
            goto LABEL_69;
          }
          if ( v31 == 368 )
          {
            for ( k = 6; k < 14; ++k )
            {
              if ( one_check_help_flag(k) )
              {
                disp_sprite(20, v29, 587, 0xFFFFFFFF, 18, 4, nullptr);
                k = 13;
              }
            }
            goto LABEL_70;
          }
          if ( v31 >= 368 && one_check_help_flag(0) )
LABEL_69:
            disp_sprite(20, v29, 587, 0xFFFFFFFF, 18, 4, nullptr);
        }
LABEL_70:
        ++v27;
        v29 += 30;
        ++v28;
        continue;
      }
    case 3u:
      v37 = P(v69);
      v38 = 0;
      v39 = 60;
      while ( 2 )
      {
        if ( v38 < v3 )
        {
          v40 = name2id("subgamen");
          disp_mes(48, v39, v40, mem<u16>((u32)(v67) + 2 * (mem<u32>(v37))), 0, 255, 4);
          v41 = mem<s16>((u32)(v67) + 2 * (mem<u32>(v37)));
          if ( v41 != 393 )
          {
            if ( v41 >= 393 )
            {
              if ( v41 >= 395 || !one_check_help_flag(5) )
                goto LABEL_104;
              goto LABEL_103;
            }
            if ( v41 != 391 )
            {
              if ( v41 < 391 || !one_check_help_flag(4) )
                goto LABEL_104;
              goto LABEL_103;
            }
            if ( one_check_help_flag(3) )
LABEL_103:
              disp_sprite(20, v39, 587, 0xFFFFFFFF, 18, 4, nullptr);
          }
LABEL_104:
          ++v37;
          v39 += 30;
          ++v38;
          continue;
        }
        break;
      }
      v42 = name2id("subgamen");
      disp_mes(24, 20, v42, mem<u16>((u32)(v64) + 2 * (v69[(s8)v4[376]])), 0, 255, 4);
      if ( !v4[1] )
      {
        if ( (g_pad[0].trig & 0x800) != 0 )
        {
          v4[1] = 100;
          at<u16>(v4, 40) = 2;
        }
        else if ( (g_pad[0].trig & 0x100) != 0 )
        {
          v4[5] = v69[(s8)v4[376]] + 10;
          v4[4] = v4[54];
          at<u16>(v4, 40) = 1;
          v4[54] = 5;
        }
        else if ( (g_pad[0].trig & 0x200) != 0 )
        {
          v4[376] = 1;
          at<u16>(v4, 40) = 2;
          v4[54] = 1;
        }
        else if ( (g_pad[0].repeat & 8) != 0 )
        {
          v43 = v4[376] - 1;
          v4[376] = v43;
          if ( v43 < 0 )
            v4[376] = v3 - 1;
          at<u16>(v4, 40) = 0;
        }
        else if ( (g_pad[0].repeat & 4) != 0 )
        {
          v44 = v4[376] + 1;
          v4[376] = v44;
          if ( v44 > v3 - 1 )
            v4[376] = 0;
          at<u16>(v4, 40) = 0;
        }
      }
LABEL_153:
      result = at<u32>(v4, 8);
      if ( result > 0 )
        at<u32>(v4, 8) = P(result - 1);
      return;
    case 4u:
      v45 = P(v69);
      v46 = 0;
      v47 = 60;
      while ( v46 < v3 )
      {
        if ( v46 )
        {
          v48 = mem<s32>(v45);
          if ( mem<s32>(v45) >= 7 )
          {
            if ( one_check_help_flag(v48 + 4) && mem<u16>((u32)(v66) + 2 * (mem<s32>(v45))) != 83 )
              disp_sprite(20, v47, 587, 0xFFFFFFFF, 18, 4, nullptr);
            v52 = 0;
          }
          else
          {
            dic2__Fss = get_dic2(0, mem<u16>((u32)(v60) + 2 * (v48)));
            disp_dic(48, v47, 0, mem<s16>((u32)(v60) + 2 * (mem<s32>(v45))), 0, 255, 4);
            if ( one_check_help_flag(v46 + 5) )
              disp_sprite(20, v47, 587, 0xFFFFFFFF, 18, 4, nullptr);
            v50 = name2id("subgamen");
            disp_mes(dic2__Fss + 53, v47, v50, 405, 0, 255, 4);
            v51 = name2id("subgamen");
            disp_mes(24, 20, v51, mem<u16>((u32)(v63) + 2 * (v69[(s8)v4[376]])), 0, 255, 4);
            v52 = dic2__Fss + 22;
          }
          disp_dic(v52 + 48, v47, 6, mem<s16>((u32)(v66) + 2 * (mem<s32>(v45))), 0, 255, 4);
        }
        else
        {
          disp_dic(48, v47, 0, 0, 0, 255, 4);
        }
        v47 += 30;
        ++v45;
        ++v46;
      }
      v53 = name2id("subgamen");
      disp_mes(24, 20, v53, mem<u16>((u32)(v63) + 2 * (v69[(s8)v4[376]])), 0, 255, 4);
      if ( !v4[1] )
      {
        if ( (g_pad[0].trig & 0x800) != 0 )
        {
          v4[1] = 100;
          at<u16>(v4, 40) = 2;
        }
        else if ( (g_pad[0].trig & 0x100) != 0 )
        {
          v4[5] = v69[(s8)v4[376]] + 20;
          v4[4] = v4[54];
          at<u16>(v4, 40) = 1;
          v4[54] = 5;
        }
        else if ( (g_pad[0].repeat & 0x200) != 0 )
        {
          v4[54] = 2;
          v4[376] = 3;
          at<u16>(v4, 40) = 2;
        }
        else if ( (g_pad[0].repeat & 8) != 0 )
        {
          v54 = v4[376] - 1;
          v4[376] = v54;
          if ( v54 < 0 )
            v4[376] = v3 - 1;
          at<u16>(v4, 40) = 0;
        }
        else if ( (g_pad[0].repeat & 4) != 0 )
        {
          v55 = v4[376] + 1;
          v4[376] = v55;
          if ( v55 > v3 - 1 )
            v4[376] = 0;
          at<u16>(v4, 40) = 0;
        }
      }
      goto LABEL_153;
    case 5u:
      t->child_done = 1;
      make_help(P(t), (s8)v4[5], 0);
      ++v4[54];
      goto LABEL_153;
    case 6u:
      if ( t->child_done != 1 )
      {
        t->child_done = 0;
        v4[54] = v4[4];
        v4[5] = -1;
      }
      goto LABEL_153;
    default:
      goto LABEL_153;
  }
}

// 800A4544 subwin_config_menu__FP7task_st
void subwin_config_menu(task_st* t) {
    alignas(8) u8 frame_[320] = {};  // original stack layout
    u32 (&v135)[3] = *reinterpret_cast<u32 (*)[3]>(frame_ + 8);
    u32 (&v136)[6] = *reinterpret_cast<u32 (*)[6]>(frame_ + 20);
    u32 (&v137)[6] = *reinterpret_cast<u32 (*)[6]>(frame_ + 44);
    u32 (&v138)[6] = *reinterpret_cast<u32 (*)[6]>(frame_ + 68);
    u32 (&v139)[6] = *reinterpret_cast<u32 (*)[6]>(frame_ + 92);
    u32 (&v140)[6] = *reinterpret_cast<u32 (*)[6]>(frame_ + 116);
    s32& v141 = *reinterpret_cast<s32*>(frame_ + 140);
    u32 (&v142)[18] = *reinterpret_cast<u32 (*)[18]>(frame_ + 144);
    s64& v143 = *reinterpret_cast<s64*>(frame_ + 216);
    s64& v144 = *reinterpret_cast<s64*>(frame_ + 224);
    u8* v3 = nullptr;
    s32* v4 = nullptr;
    s32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s8 v18 = 0;
    u8* v19 = nullptr;
    s32 v20 = 0;
    s8 v21 = 0;
    s32 v22 = 0;
    u8* v23 = nullptr;
    s32 v24 = 0;
    s32 v25 = 0;
    f64 v26 = 0;
    s32 v27 = 0;
    s32 j = 0;
    u32* v30 = nullptr;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s8 v34 = 0;
    u32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    u8* v39 = nullptr;
    u32 v40 = 0;
    s32 v41 = 0;
    u8* v42 = nullptr;
    f64 v43 = 0;
    s32 v44 = 0;
    s32 i = 0;
    u32* v47 = nullptr;
    s32 v48 = 0;
    s32 v49 = 0;
    s32 v50 = 0;
    s32 v51 = 0;
    u64 v52 = 0;
    u64 v53 = 0;
    u64 v54 = 0;
    u64 v55 = 0;
    u64 v56 = 0;
    u64 v57 = 0;
    u64 v58 = 0;
    u64 v59 = 0;
    u64 v60 = 0;
    u64 v61 = 0;
    u64 v62 = 0;
    u64 v63 = 0;
    u64 v64 = 0;
    u64 v65 = 0;
    u64 v66 = 0;
    u64 v67 = 0;
    u64 v68 = 0;
    u64 v69 = 0;
    u64 v70 = 0;
    u64 v71 = 0;
    u64 v72 = 0;
    u64 v73 = 0;
    u64 v74 = 0;
    u64 v75 = 0;
    u64 v76 = 0;
    u64 v77 = 0;
    u64 v78 = 0;
    u64 v79 = 0;
    u64 v80 = 0;
    u64 v81 = 0;
    u64 v82 = 0;
    u64 v83 = 0;
    u64 v84 = 0;
    u64 v85 = 0;
    u64 v86 = 0;
    u64 v87 = 0;
    u64 v88 = 0;
    u64 v89 = 0;
    u64 v90 = 0;
    u64 v91 = 0;
    u64 v92 = 0;
    u64 v93 = 0;
    u64 v94 = 0;
    u64 v95 = 0;
    u64 v96 = 0;
    u64 v97 = 0;
    u64 v98 = 0;
    u64 v99 = 0;
    u64 v100 = 0;
    u64 v101 = 0;
    u64 v102 = 0;
    u64 v103 = 0;
    u64 v104 = 0;
    u64 v105 = 0;
    u64 v106 = 0;
    u64 v107 = 0;
    u64 v108 = 0;
    u64 v109 = 0;
    u64 v110 = 0;
    u64 v111 = 0;
    u64 v112 = 0;
    s32 v113 = 0;
    s8 v114 = 0;
    s32 v115 = 0;
    s16 v116 = 0;
    s16 v117 = 0;
    u64 v118 = 0;
    f64 v119 = 0;
    s32 v120 = 0;
    u64 v121 = 0;
    s32 v123 = 0;
    s16 v124 = 0;
    f64 v125 = 0;
    s16 v126 = 0;
    u32* v128 = nullptr;
    s32 v129 = 0;
    s16 v130 = 0;
    f64 v131 = 0;
    s16 v132 = 0;

  v3 = P(&t->at<u8>(24));
  v4 = P(&v141);
  v5 = P((gc<u8>(0x80269514)));
  v6 = 0;
  v140[0] = mem<s32>(gc<u8>(0x802694FC));
  v140[1] = mem<s32>(gc<u8>(0x80269500));
  v140[2] = mem<s32>(gc<u8>(0x80269504));
  v140[3] = mem<s32>(gc<u8>(0x80269508));
  v140[4] = mem<s32>(gc<u8>(0x8026950C));
  v140[5] = mem<s32>(gc<u8>(0x80269510));
  v141 = mem<s32>(gc<u8>(0x80269514));
  v7 = 8;
  do
  {
    v8 = mem<s32>(v5 + (1));
    v5 += 2;
    v9 = mem<s32>(v5);
    mem<s32>(v4 + (1)) = P(v8);
    v4 += 2;
    mem<s32>(v4) = P(v9);
    --v7;
  }
  while ( v7 );
  mem<s32>(v4 + (1)) = P(mem<s32>(v5 + (1)));
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, -1, nullptr);
  v10 = 0;
  v11 = P(&g_frameCount);
  do
  {
    ++v10;
    v6 += pl_fm_equip_check(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v11) + 4661) + 787)), 79);
    v11 = P((s32*)((char*)v11 + 1));
  }
  while ( v10 < 3 );
  v12 = (s8)v3[7];
  if ( v12 == 3 )
  {
    sw_kaiwawin_mini(P(v3), 446, 60);
    v13 = (s8)v3[75];
    if ( v13 == 2 )
    {
      v3[7] = 1;
      sw_set_config(P(v3), 0);
      sw_set_config(P(v3), 1);
    }
    else if ( v13 == 3 )
    {
      v3[7] = 1;
      goto LABEL_124;
    }
  }
  else if ( v12 >= 3 )
  {
    if ( v12 == 10 )
    {
      v14 = at<u32>(v3, 12);
      at<u32>(v3, 12) = P(v14 - 1);
      if ( v14 - 1 < 0 )
      {
        at<u32>(v3, 12) = 0;
        v3[7] = 1;
        v15 = at<s16>(v3, 42);
        if ( v15 != -1 )
          Stream_Start(v15);
      }
    }
  }
  else
  {
    if ( v12 != 1 )
    {
      if ( v12 >= 1 )
      {
        t->child_done = 0;
        v3[75] = 0;
        v3[377] = 0;
        sw_kaiwawin_mini(P(v3), 446, 60);
        ++v3[7];
        goto LABEL_26;
      }
      if ( v12 < 0 )
        goto LABEL_26;
      at<u16>(v3, 42) = P(Check_Stream_Status(2));
      ++v3[7];
    }
    if ( (g_pad[0].trig & 0x800) != 0 && !v3[1] && !at<u16>(v3, 16) )
    {
      v3[1] = 100;
      at<u16>(v3, 40) = 2;
      at<u16>(v3, 42) = -1;
      sw_set_config(P(v3), 2);
    }
  }
LABEL_26:
  if ( v3[1] || v3[7] != 1 )
    goto LABEL_120;
  if ( (g_pad[0].trig & 0x100) == 0 || v3[55] )
  {
    if ( (g_pad[0].trig & 0x200) == 0 || v3[55] || at<u16>(v3, 16) )
    {
      if ( (g_pad[0].trig & 0x10) != 0 && !v3[55] )
      {
        v3[7] = 2;
        at<u16>(v3, 40) = 1;
      }
    }
    else
    {
      v3[52] = 12;
      at<u16>(v3, 28) = -290;
      v3[55] = 1;
      v16 = (s8)v3[52];
      if ( !v3[381] )
      {
        v3[376] = 0;
        v3[377] = 0;
        v3[378] = 0;
        v3[379] = 0;
      }
      v17 = 5 * v16;
      *v3 = 0;
      at<u16>(v3, 368) = P(mem<s16>(gc<u8>(0x80311EE8) + 2 * (v17)));
      at<u16>(v3, 370) = P(mem<s16>(gc<u8>(0x80311EE8) + 2 * (v17 + 1)));
      at<u16>(v3, 372) = P(mem<s16>(gc<u8>(0x80311EE8) + 2 * (v17 + 2)));
      at<u16>(v3, 374) = P(mem<s16>(gc<u8>(0x80311EE8) + 2 * (v17 + 3)));
      at<u32>(v3, 8) = 0;
      v3[7] = 0;
      t->child_done = 0;
      vibration_stop();
      sw_set_config(P(v3), 2);
      at<u16>(v3, 40) = 2;
      v3[54] = 0;
      at<u16>(v3, 42) = -1;
      Stream_Vol_All((s16)(2 * (g_bgmVolume / 3)));
    }
  }
  if ( (g_pad[0].repeat & 8) != 0 && !v3[55] )
  {
    if ( (--v3[379] & 0x80u) != 0 )
      v3[379] = 6;
    at<u16>(v3, 40) = 0;
    goto LABEL_120;
  }
  if ( (g_pad[0].repeat & 4) != 0 && !v3[55] )
  {
    if ( (s8)++v3[379] > 6 )
      v3[379] = 0;
    at<u16>(v3, 40) = 0;
    goto LABEL_120;
  }
  if ( (g_pad[0].repeat & 1) == 0 || v3[55] )
  {
    if ( (g_pad[0].repeat & 2) == 0 || v3[55] )
      goto LABEL_120;
    at<u16>(v3, 40) = 0;
    v34 = v3[379];
    if ( v34 != 3 && v34 != 4 )
    {
      mem<f32>(&v3[4 * v34 + 128]) = mem<f32>(&v3[4 * v34 + 128]) + 1.0f;
      v35 = v3[379];
      if ( v35 <= 1 || (v36 = (s8)v35, (s8)v35 == 5) )
      {
        v37 = (s8)v35;
        v38 = v140[v37];
        v39 = P(&v3[v37 * 4]);
        v40 = v38 ^ 0x80000000;
        v143 = v40 | 0x4330000000000000LL;
        if ( at<f32>(v39, 128) > (f64)(f32)((f64)(s32)((v40) ^ 0x80000000)) )
        {
          v143 = v40 | 0x4330000000000000LL;
          at<f32>(v39, 128) = (f64)(s32)((v40) ^ 0x80000000);
        }
      }
      else
      {
        v41 = v140[(s8)v35];
        v42 = P(&v3[4 * v36]);
        v143 = v41 ^ 0x80000000;
        if ( at<f32>(v42, 128) > (f64)(f32)((f64)(s32)(v41)) )
          at<f32>(v42, 128) = 0.0f;
      }
      if ( v3[379] != 2 )
        goto LABEL_120;
      v143 = (s32)at<f32>(v3, 136);
      if ( (u32)v143 == 1 )
      {
        OSSetSoundMode(1u);
        Sound_OutputMode(2);
        goto LABEL_73;
      }
      if ( (s32)v143 < 1 )
      {
        if ( (s32)v143 < 0 )
          goto LABEL_73;
LABEL_71:
        OSSetSoundMode(1u);
        Sound_OutputMode(1);
        goto LABEL_73;
      }
      if ( (s32)v143 >= 3 )
        goto LABEL_73;
      goto LABEL_70;
    }
    if ( v34 == 3 )
    {
      v43 = 127.0f;
      at<f32>(v3, 140) = at<f32>(v3, 140) + 8.0f;
      v44 = 4 * (s8)v3[379];
      if ( mem<f32>(&v3[v44 + 128]) > v43 )
      {
        mem<f32>(&v3[v44 + 128]) = v43;
        at<u16>(v3, 40) = -1;
      }
      goto LABEL_77;
    }
    if ( v34 != 4 )
      goto LABEL_120;
    if ( 100.0f == at<f32>(v3, 144) )
    {
      at<u16>(v3, 40) = -1;
    }
    else
    {
      for ( i = 0; i < 17; ++i )
      {
        v47 = P(&v142[i]);
        v48 = (s8)v3[379];
        v143 = mem<u32>(v47) ^ 0x80000000;
        v49 = 4 * v48 + 128;
        if ( mem<f32>(&v3[v49]) == (f32)((f64)(s32)(mem<u32>(v47))) )
        {
          v50 = mem<u32>(v47 + (1));
          i = 20;
          v143 = v50 ^ 0x80000000;
          mem<f32>(&v3[v49]) = (f64)(s32)(v50);
        }
      }
    }
LABEL_119:
    v143 = (s32)mem<f32>(&v3[4 * (s8)v3[379] + 128]);
    Stream_Vol_All(v143);
    sw_set_config(P(v3), 2);
    goto LABEL_120;
  }
  at<u16>(v3, 40) = 0;
  v18 = v3[379];
  if ( v18 == 3 || v18 == 4 )
  {
    if ( v18 == 3 )
    {
      v26 = 0.0f;
      at<f32>(v3, 140) = at<f32>(v3, 140) - 8.0f;
      v27 = 4 * (s8)v3[379];
      if ( mem<f32>(&v3[v27 + 128]) < v26 )
        mem<f32>(&v3[v27 + 128]) = v26;
LABEL_77:
      v143 = (s32)mem<f32>(&v3[4 * (s8)v3[379] + 128]);
      Se_Master_Vol(v143);
      sw_set_config(P(v3), 2);
      goto LABEL_120;
    }
    if ( v18 != 4 )
      goto LABEL_120;
    if ( 0.0f == at<f32>(v3, 144) )
    {
      at<u16>(v3, 40) = -1;
    }
    else
    {
      for ( j = 0; j < 17; ++j )
      {
        v30 = P(&v142[j]);
        v31 = (s8)v3[379];
        v143 = mem<u32>(v30) ^ 0x80000000;
        v32 = 4 * v31 + 128;
        if ( mem<f32>(&v3[v32]) == (f32)((f64)(s32)(mem<u32>(v30))) )
        {
          v33 = mem<u32>(v30 - (1));
          j = 20;
          v143 = v33 ^ 0x80000000;
          mem<f32>(&v3[v32]) = (f64)(s32)(v33);
        }
      }
    }
    goto LABEL_119;
  }
  v19 = P(&v3[4 * v18]);
  v20 = (s32)at<f32>(v19, 128);
  at<f32>(v19, 128) = at<f32>(v19, 128) - 1.0f;
  v21 = v3[379];
  v143 = v20;
  if ( !v21 || v21 == 1 || v21 == 5 )
  {
    v22 = 4 * v21;
    if ( mem<f32>(&v3[v22 + 128]) < (f64)0.0f )
      mem<f32>(&v3[v22 + 128]) = 0.0f;
  }
  else
  {
    v23 = P(&v3[4 * v21]);
    if ( at<f32>(v23, 128) < (f64)0.0f )
    {
      v24 = v140[v21];
      v143 = v24 ^ 0x80000000;
      at<f32>(v23, 128) = (f64)(s32)(v24);
    }
  }
  v25 = v3[379];
  if ( v25 != 1 || 0.0f != at<f32>(v3, 132) || v20 != 1 )
  {
    if ( v25 != 2 )
      goto LABEL_120;
    v143 = (s32)at<f32>(v3, 136);
    if ( (u32)v143 == 1 )
    {
      OSSetSoundMode(1u);
      Sound_OutputMode(2);
      goto LABEL_73;
    }
    if ( (s32)v143 < 1 )
    {
      if ( (s32)v143 < 0 )
        goto LABEL_73;
      goto LABEL_71;
    }
    if ( (s32)v143 >= 3 )
    {
LABEL_73:
      at<u32>(v3, 12) = 30;
      v3[7] = 10;
      Stream_Stop_All();
      sw_set_config(P(v3), 2);
      goto LABEL_120;
    }
LABEL_70:
    OSSetSoundMode(0);
    Sound_OutputMode(0);
    goto LABEL_73;
  }
  sw_set_config(P(v3), 2);
  vibration_start(1);
  at<u32>(v3, 8) = 1;
LABEL_120:
  v51 = at<u32>(v3, 8);
  if ( v51 > 0 )
    at<u32>(v3, 8) = P(v51 + 1);
  if ( at<s32>(v3, 8) > 20 )
  {
    at<u32>(v3, 8) = 0;
    vibration_stop();
  }
LABEL_124:
  sw_disp_cursor(P(v3), 30, 27, 7, 475);
  sw_leftwin_move(P(v3), 7, 12, 0);
  if ( g_language )
  {
    if ( g_language == 1 )
    {
      v73 = name2id("subgamen");
      disp_mes(81, 71, v73, 29, 0, 255, 4);
      v74 = name2id("subgamen");
      disp_mes(208, 71, v74, 48, 0, 255, 4);
      v75 = name2id("subgamen");
      disp_mes(257, 71, v75, 30, 0, 255, 4);
      v76 = name2id("subgamen");
      disp_mes(367, 71, v76, 31, 0, 255, 4);
      v77 = name2id("subgamen");
      disp_mes(487, 71, v77, 32, 0, 255, 4);
      v78 = name2id("subgamen");
      disp_mes(84, 107, v78, 33, 0, 255, 4);
      v79 = name2id("subgamen");
      disp_mes(208, 107, v79, 48, 0, 255, 4);
      v80 = name2id("subgamen");
      disp_mes(284, 107, v80, 34, 0, 255, 4);
      v81 = name2id("subgamen");
      disp_mes(425, 107, v81, 35, 0, 255, 4);
      v82 = name2id("subgamen");
      disp_mes(111, 144, v82, 36, 0, 255, 4);
      v83 = name2id("subgamen");
      disp_mes(208, 144, v83, 48, 0, 255, 4);
      v84 = name2id("subgamen");
      disp_mes(92, 184, v84, 40, 0, 255, 4);
      v85 = name2id("subgamen");
      disp_mes(208, 184, v85, 48, 0, 255, 4);
      v86 = name2id("subgamen");
      disp_mes(270, 184, v86, 41, 0, 255, 4);
      v87 = name2id("subgamen");
      disp_mes(253, 208, v87, 42, 0, 255, 4);
      v88 = name2id("subgamen");
      disp_mes(69, 250, v88, 45, 0, 255, 4);
      v89 = name2id("subgamen");
      disp_mes(208, 250, v89, 48, 0, 255, 4);
      v90 = name2id("subgamen");
      disp_mes(284, 250, v90, 34, 0, 255, 4);
      v91 = name2id("subgamen");
      disp_mes(425, 250, v91, 35, 0, 255, 4);
    }
    else
    {
      v94 = name2id("subgamen");
      disp_mes(71, 71, v94, 29, 0, 255, 4);
      v95 = name2id("subgamen");
      disp_mes(208, 71, v95, 48, 0, 255, 4);
      v96 = name2id("subgamen");
      disp_mes(257, 71, v96, 30, 0, 255, 4);
      v97 = name2id("subgamen");
      disp_mes(367, 71, v97, 31, 0, 255, 4);
      v98 = name2id("subgamen");
      disp_mes(467, 71, v98, 32, 0, 255, 4);
      v99 = name2id("subgamen");
      disp_mes(84, 107, v99, 33, 0, 255, 4);
      v100 = name2id("subgamen");
      disp_mes(208, 107, v100, 48, 0, 255, 4);
      v101 = name2id("subgamen");
      disp_mes(339, 107, v101, 34, 0, 255, 4);
      v102 = name2id("subgamen");
      disp_mes(455, 107, v102, 35, 0, 255, 4);
      v103 = name2id("subgamen");
      disp_mes(96, 144, v103, 36, 0, 255, 4);
      v104 = name2id("subgamen");
      disp_mes(208, 144, v104, 48, 0, 255, 4);
      v105 = name2id("subgamen");
      disp_mes(72, 184, v105, 40, 0, 255, 4);
      v106 = name2id("subgamen");
      disp_mes(208, 184, v106, 48, 0, 255, 4);
      v107 = name2id("subgamen");
      disp_mes(246, 184, v107, 41, 0, 255, 4);
      v108 = name2id("subgamen");
      disp_mes(263, 208, v108, 42, 0, 255, 4);
      v109 = name2id("subgamen");
      disp_mes(79, 250, v109, 45, 0, 255, 4);
      v110 = name2id("subgamen");
      disp_mes(208, 250, v110, 48, 0, 255, 4);
      v111 = name2id("subgamen");
      disp_mes(339, 250, v111, 34, 0, 255, 4);
      v112 = name2id("subgamen");
      disp_mes(455, 250, v112, 35, 0, 255, 4);
    }
    v92 = name2id("subgamen");
    disp_mes(50, 285, v92, 43, 0, 255, 4);
    v93 = name2id("subgamen");
    disp_mes(208, 285, v93, 48, 0, 255, 4);
  }
  else
  {
    v52 = name2id("subgamen");
    disp_mes(81, 71, v52, 29, 0, 255, 4);
    v53 = name2id("subgamen");
    disp_mes(208, 71, v53, 48, 0, 255, 4);
    v54 = name2id("subgamen");
    disp_mes(267, 71, v54, 30, 0, 255, 4);
    v55 = name2id("subgamen");
    disp_mes(367, 71, v55, 31, 0, 255, 4);
    v56 = name2id("subgamen");
    disp_mes(487, 71, v56, 32, 0, 255, 4);
    v57 = name2id("subgamen");
    disp_mes(94, 107, v57, 33, 0, 255, 4);
    v58 = name2id("subgamen");
    disp_mes(208, 107, v58, 48, 0, 255, 4);
    v59 = name2id("subgamen");
    disp_mes(339, 107, v59, 34, 0, 255, 4);
    v60 = name2id("subgamen");
    disp_mes(455, 107, v60, 35, 0, 255, 4);
    v61 = name2id("subgamen");
    disp_mes(96, 144, v61, 36, 0, 255, 4);
    v62 = name2id("subgamen");
    disp_mes(208, 144, v62, 48, 0, 255, 4);
    v63 = name2id("subgamen");
    disp_mes(92, 184, v63, 40, 0, 255, 4);
    v64 = name2id("subgamen");
    disp_mes(208, 184, v64, 48, 0, 255, 4);
    v65 = name2id("subgamen");
    disp_mes(246, 184, v65, 41, 0, 255, 4);
    v66 = name2id("subgamen");
    disp_mes(253, 208, v66, 42, 0, 255, 4);
    v67 = name2id("subgamen");
    disp_mes(79, 250, v67, 45, 0, 255, 4);
    v68 = name2id("subgamen");
    disp_mes(208, 250, v68, 48, 0, 255, 4);
    v69 = name2id("subgamen");
    disp_mes(339, 250, v69, 34, 0, 255, 4);
    v70 = name2id("subgamen");
    disp_mes(455, 250, v70, 35, 0, 255, 4);
    v71 = name2id("subgamen");
    disp_mes(50, 285, v71, 43, 0, 255, 4);
    v72 = name2id("subgamen");
    disp_mes(208, 285, v72, 48, 0, 255, 4);
  }
  v113 = (s8)v3[379];
  if ( v113 == 6 || v113 == 2 )
  {
    v114 = v3[73] + 1;
    v3[73] = v114;
    if ( v114 > 30 )
      v3[73] = 0;
  }
  else
  {
    v3[73] = 0;
  }
  v115 = (s8)v3[379];
  if ( v115 == 2 )
  {
    v116 = 0;
    v117 = (s8)v3[73] / 3;
  }
  else
  {
    v117 = 0;
    if ( v115 == 6 )
      v116 = (s8)v3[73] / 3;
    else
      v116 = 0;
  }
  disp_sprite(241 - v117, 147, 626, 0xFFFFFFFF, 18, 5, nullptr);
  disp_sprite(v117 + 553, 147, 627, 0xFFFFFFFF, 18, 5, nullptr);
  v135[0] = mem<s32>(gc<u8>(0x8026955C));
  v135[1] = mem<s32>(gc<u8>(0x80269560));
  v135[2] = mem<s32>(gc<u8>(0x80269564));
  v118 = name2id("subgamen");
  v119 = (f32)(37.0f + at<f32>(v3, 136));
  v143 = (s32)at<f32>(v3, 136);
  v144 = (s32)v119;
  disp_mes(hiword(v135[(s16)v143]) + 283, 144, v118, (s32)v119, 0, 255, 4);
  disp_sprite(241 - v116, 290, 626, 0xFFFFFFFF, 18, 5, nullptr);
  disp_sprite(v116 + 553, 290, 627, 0xFFFFFFFF, 18, 5, nullptr);
  v120 = set_loword(v120, 0);
  v139[0] = mem<s32>(gc<u8>(0x80269568));
  v139[1] = mem<s32>(gc<u8>(0x8026956C));
  v139[2] = mem<s32>(gc<u8>(0x80269570));
  v139[3] = mem<s32>(gc<u8>(0x80269574));
  v139[4] = mem<s32>(gc<u8>(0x80269578));
  v139[5] = mem<s32>(gc<u8>(0x8026957C));
  v138[0] = mem<s32>(gc<u8>(0x80269580));
  v138[1] = mem<s32>(gc<u8>(0x80269584));
  v138[2] = mem<s32>(gc<u8>(0x80269588));
  v138[3] = mem<s32>(gc<u8>(0x8026958C));
  v138[4] = mem<s32>(gc<u8>(0x80269590));
  v138[5] = mem<s32>(gc<u8>(0x80269594));
  v137[0] = mem<s32>(gc<u8>(0x80269598));
  v137[1] = mem<s32>(gc<u8>(0x8026959C));
  v137[2] = mem<s32>(gc<u8>(0x802695A0));
  v137[3] = mem<s32>(gc<u8>(0x802695A4));
  v137[4] = mem<s32>(gc<u8>(0x802695A8));
  v137[5] = mem<s32>(gc<u8>(0x802695AC));
  v136[0] = mem<s32>(gc<u8>(0x802695B0));
  v136[1] = mem<s32>(gc<u8>(0x802695B4));
  v136[2] = mem<s32>(gc<u8>(0x802695B8));
  v136[3] = mem<s32>(gc<u8>(0x802695BC));
  v136[4] = mem<s32>(gc<u8>(0x802695C0));
  v136[5] = mem<s32>(gc<u8>(0x802695C4));
  if ( g_language )
  {
    if ( g_language == 1 )
    {
      v144 = (s32)at<f32>(v3, 152);
      v120 = v138[(s16)v144];
    }
    else if ( g_language == 2 )
    {
      v144 = (s32)at<f32>(v3, 152);
      v120 = v137[(s16)v144];
    }
  }
  else
  {
    v144 = (s32)at<f32>(v3, 152);
    v120 = v139[(s16)v144];
  }
  v121 = name2id("subgamen");
  v144 = (s32)at<f32>(v3, 152);
  disp_mes(v120 + 283, 285, v121, v136[(s16)v144], 0, 255, 4);
  v123 = 0;
  v124 = 362;
  do
  {
    v125 = at<f32>(v3, 140);
    v144 = (8 * (v123 + 1) - 1) ^ 0x80000000;
    if ( v125 < (f32)((f64)(s32)((8 * (v123 + 1) - 1))) )
      v126 = 625;
    else
      v126 = 624;
    disp_sprite(v124, 185, v126, 0xFFFFFFFF, 18, 5, nullptr);
    ++v123;
    v124 += 12;
  }
  while ( v123 < 16 );
  v128 = P(v142);
  v129 = 0;
  v130 = 362;
  do
  {
    v131 = at<f32>(v3, 144);
    v144 = mem<u32>(v128 + (1)) ^ 0x80000000 | 0x4330000000000000LL;
    if ( v131 < (f32)((f64)(s32)(mem<u32>(v128 + (1)))) )
      v132 = 625;
    else
      v132 = 624;
    disp_sprite(v130, 210, v132, 0xFFFFFFFF, 18, 5, nullptr);
    ++v129;
    v130 += 12;
    ++v128;
  }
  while ( v129 < 16 );
  disp_sprite(23, 65, 622, 0xFFFFFFFF, 18, 5, nullptr);
  disp_sprite(23, 102, 622, 0xFFFFFFFF, 18, 5, nullptr);
  disp_sprite(23, 139, 622, 0xFFFFFFFF, 18, 5, nullptr);
  disp_sprite(23, 243, 622, 0xFFFFFFFF, 18, 5, nullptr);
  disp_sprite(23, 280, 622, 0xFFFFFFFF, 18, 5, nullptr);
  disp_sprite(23, 175, 623, 0xFFFFFFFF, 18, 5, nullptr);
  return;
}

// 800A6038 subwin_status2_menu__FP12COCKPIT_WORK
s32 subwin_status2_menu(u8* a1) {
    alignas(8) u8 frame_[528] = {};  // original stack layout
    u32 (&v41)[3] = *reinterpret_cast<u32 (*)[3]>(frame_ + 16);
    s16& v42 = *reinterpret_cast<s16*>(frame_ + 28);
    u32 (&v43)[7] = *reinterpret_cast<u32 (*)[7]>(frame_ + 32);
    u32 (&v44)[7] = *reinterpret_cast<u32 (*)[7]>(frame_ + 60);
    u32 (&v45)[5] = *reinterpret_cast<u32 (*)[5]>(frame_ + 88);
    u16 (&v46)[78] = *reinterpret_cast<u16 (*)[78]>(frame_ + 108);
    u8 (&v47)[160] = *reinterpret_cast<u8 (*)[160]>(frame_ + 264);
    f64& v48 = *reinterpret_cast<f64*>(frame_ + 424);
    s32& v49 = *reinterpret_cast<s32*>(frame_ + 432);
    s32 v3 = 0;
    u32* v4 = nullptr;
    s16* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s16 v9 = 0;
    u32* v10 = nullptr;
    u32* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u16* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s16 v19 = 0;
    s32 v20 = 0;
    s16* v21 = nullptr;
    s16* v22 = nullptr;
    s16 v23 = 0;
    s32 v24 = 0;
    s16 v25 = 0;
    u64 v26 = 0;
    u64 v27 = 0;
    s32 result = 0;
    s32 v29 = 0;
    u64 v30 = 0;
    s32 v31 = 0;
    u32 v32 = 0;
    s8 v33 = 0;
    s32 v34 = 0;
    s8 v35 = 0;
    f64 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    f64 v39 = 0;

  if ( !G<u8>(0x805ABD8C) )
  {
    G<s32>(0x805ABD88) = 0;
    G<u8>(0x805ABD8C) = 1;
  }
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, -1, nullptr);
  v3 = (s8)a1[52];
  if ( v3 == 5 || v3 == 9 )
    disp_sprite(0, 378, 541, 0xFFFFFFFF, 18, 6, nullptr);
  else
    disp_sprite(0, 368, 541, 0xFFFFFFFF, 18, 6, nullptr);
  v4 = P(v47);
  v5 = P((gc<u8>(0x80269334)));
  v45[0] = mem<s32>(gc<u8>(0x80269310));
  v45[1] = mem<s32>(gc<u8>(0x80269314));
  v45[2] = mem<s32>(gc<u8>(0x80269318));
  v45[3] = mem<s32>(gc<u8>(0x8026931C));
  v45[4] = mem<s32>(gc<u8>(0x80269320));
  v46[0] = mem<s16>(gc<u8>(0x80269324));
  v41[0] = mem<s32>(gc<u8>(0x80269328));
  v41[1] = mem<s32>(gc<u8>(0x8026932C));
  v41[2] = mem<s32>(gc<u8>(0x80269330));
  v42 = mem<s16>(gc<u8>(0x80269334));
  v6 = 19;
  do
  {
    v7 = mem<u32>(reinterpret_cast<u8*>(v5) + 4);
    v5 += 4;
    v8 = mem<u32>(v5);
    mem<u32>(v4 + (1)) = P(v7);
    v4 += 2;
    mem<u32>(v4) = P(v8);
    --v6;
  }
  while ( v6 );
  v9 = mem<s16>(v5 + (2));
  v10 = P(v46);
  v11 = P((gc<u8>(0x802693D0)));
  mem<u16>(reinterpret_cast<u8*>(v4) + 4) = P(v9);
  v12 = 19;
  do
  {
    v13 = mem<u32>(v11 + (1));
    v11 += 2;
    v14 = mem<u32>(v11);
    mem<u32>(v10 + (1)) = P(v13);
    v10 += 2;
    mem<u32>(v10) = P(v14);
    --v12;
  }
  while ( v12 );
  mem<u16>(reinterpret_cast<u8*>(v10) + 4) = P(mem<u16>(reinterpret_cast<u8*>(v11) + 4));
  v15 = P(v45);
  v16 = 1;
  v17 = 0;
  v18 = 0;
  v19 = 84;
  v20 = mem<u32>((u32)((gc<u8>(0x804A2CAC))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58]))));
  v49 = mem<s32>(gc<u8>(0x802694F8));
  v21 = P((gc<u8>(0x804A3274) + 2 * (v20)));
  v22 = P((s16*)&v47[22 * v20 + 4]);
  v43[4] = mem<s32>(gc<u8>(0x802694F0));
  v44[0] = mem<s32>(gc<u8>(0x80269470));
  v23 = at<u16>(a1, 28);
  v24 = mem<s16>((u32)(v41) + 2 * (v20));
  v44[1] = mem<s32>(gc<u8>(0x80269474));
  v25 = v23 + 10;
  v44[2] = mem<s32>(gc<u8>(0x80269478));
  v44[3] = mem<s32>(gc<u8>(0x8026947C));
  v44[4] = mem<s32>(gc<u8>(0x80269480));
  v44[5] = mem<s32>(gc<u8>(0x80269484));
  v44[6] = mem<s32>(gc<u8>(0x80269488));
  v43[0] = mem<s32>(gc<u8>(0x802694E0));
  v43[1] = mem<s32>(gc<u8>(0x802694E4));
  v43[2] = mem<s32>(gc<u8>(0x802694E8));
  v43[3] = mem<s32>(gc<u8>(0x802694EC));
  v43[5] = mem<s32>(gc<u8>(0x802694F4));
  v43[6] = mem<s32>(gc<u8>(0x802694F8));
  while ( v18 < v24 )
  {
    if ( v20 == 4 )
    {
      if ( v18 > 3 )
        v16 = ((u16)mem<s16>(v21) & (1 << (v18 - 3))) != 0;
    }
    else if ( v20 >= 4 )
    {
      if ( v20 == 6 && v18 > 3 )
        v16 = ((u16)mem<s16>(v21) & (1 << (v18 - 1))) != 0;
    }
    else if ( v20 == 1 )
    {
      if ( v18 == 6 )
      {
        v16 = check_flag(1919) == 1;
      }
      else if ( v18 > 3 )
      {
        v16 = ((u16)mem<s16>(v21) & (1 << (v18 - 1))) != 0;
      }
    }
    else if ( !v20 && v18 == 2 )
    {
      v16 = check_flag(1918) == 1;
    }
    if ( v16 )
    {
      if ( !v20 || !v18 || v20 == 1 && v18 == 6 )
        disp_sprite(v25, v19, 621, 0xFFFFFFFF, 18, 5, nullptr);
      disp_dic(v25, v19, 6, mem<s16>(v22), 0, 255, 4);
      mem<u16>(v15) = P(v18);
      v19 += 27;
      ++v15;
      ++v17;
    }
    ++v22;
    ++v18;
  }
  sw_leftwin_move(P(a1), 11, 12, 0);
  disp_sprite(at<u16>(a1, 28) + 20, 60, 586, 0xFFFFFFFF, 18, 5, nullptr);
  disp_sprite(at<u16>(a1, 28), 71, 620, 0xFFFFFFFF, 18, 5, nullptr);
  sw_disp_cursor(P(a1), 27, 0, 11, 630);
  b_set_waza_caption_string(mem<s16>(&v47[22 * v20 + 4 + 2 * mem<s16>((u32)(v45) + 2 * ((s8)a1[376]))]));
  v26 = name2id("caption");
  print_mes2(24, 384, 24, -1, -1, v26, v46[11 * v20 + 2 + mem<s16>((u32)(v45) + 2 * ((s8)a1[376]))], 4);
  v27 = name2id("subgamen");
  disp_mes(375, 344, v27, 531, 0, 255, 4);
  v29 = mem<u32>((u32)((gc<u8>(0x804A2CAC))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58]))));
  if ( v29 != 2 && v29 != 6 )
  {
    v30 = name2id("subgamen");
    disp_mes(447, 315, v30, 532, 0, 255, 4);
  }
  v31 = (s8)a1[2];
  if ( v31 == 5 )
  {
    if ( at<u32>(a1, 80) == 3 )
    {
      result = 1;
      at<u32>(a1, 80) = 1;
      a1[2] = 0;
    }
  }
  else
  {
    if ( v31 < 5 )
    {
      if ( v31 != 1 )
      {
        if ( !a1[2] && !a1[55] )
        {
          at<u32>(a1, 80) = 1;
          b_make_player_viewer( P(a1 + 168), mem<u32>((u32)((gc<u8>(0x804A2CAC))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])))), g_word21CE, P((s32*)a1 + 20), (s8)a1[77]);
          unit_matrix(P(a1 + 216));
          set_win_camera(P(a1 + 216), 512.0f);
          at<u16>(a1, 18) = P(v43[mem<u32>((u32)((gc<u8>(0x804A2CAC))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58]))))]);
          ++a1[2];
        }
        goto LABEL_115;
      }
      if ( a1[1] )
        goto LABEL_115;
      if ( (g_pad[0].trig & 0x800) != 0 )
      {
        result = 102;
        a1[1] = 102;
        at<u16>(a1, 40) = 2;
        at<u32>(a1, 80) = 2;
        goto LABEL_115;
      }
      if ( (g_pad[0].trig & 0x200) != 0 )
      {
        at<u16>(a1, 40) = 2;
        at<u32>(a1, 80) = 2;
        a1[2] = 100;
        a1[54] = 0;
      }
      else if ( (g_pad[0].trig & 0x100) != 0 )
      {
        at<u16>(a1, 40) = 1;
        at<u32>(a1, 80) = 2;
        a1[2] = 50;
      }
      else
      {
        if ( (g_pad[0].repeat & 8) != 0 )
        {
          if ( (--a1[376] & 0x80u) != 0 )
            a1[376] = v17 - 1;
          at<u16>(a1, 40) = 0;
          goto LABEL_96;
        }
        if ( (g_pad[0].repeat & 4) != 0 )
        {
          if ( (s8)++a1[376] > v17 - 1 )
            a1[376] = 0;
          at<u16>(a1, 40) = 0;
          goto LABEL_96;
        }
        if ( (g_pad[0].trig & 0x10) != 0 )
        {
          v32 = mem<u32>((u32)((gc<u8>(0x804A2CAC))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58]))));
          if ( v32 > 1 )
          {
            if ( v32 != 2 && v32 != 6 )
            {
              v35 = a1[77] + 1;
              a1[77] = v35;
              if ( v35 > 1 )
                a1[77] = 0;
              at<u32>(a1, 80) = 2;
              a1[2] = 5;
              at<u32>(a1, 8) = 10;
              at<u16>(a1, 40) = 1;
            }
          }
          else
          {
            v33 = a1[77] + 1;
            a1[77] = v33;
            if ( v33 > 2 )
              a1[77] = 0;
            if ( a1[77] == 2 )
            {
              v34 = mem<u32>((u32)((gc<u8>(0x804A2CAC))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58]))));
              if ( v34 == 1 )
              {
                if ( !check_flag(1919) )
                  a1[77] = 0;
              }
              else if ( !v34 && !check_flag(1918) )
              {
                a1[77] = 0;
              }
            }
            at<u32>(a1, 80) = 2;
            a1[2] = 5;
            at<u16>(a1, 40) = 1;
          }
          goto LABEL_96;
        }
        if ( mem<u8>(gc<u8>(0x804A3294)) > 1 )
        {
          if ( (g_pad[0].repeat & 0x40) != 0 )
          {
            at<u16>(a1, 20) = 0;
            at<u16>(a1, 18) = 0;
            if ( (--a1[58] & 0x80u) != 0 )
              a1[58] = mem<u8>(gc<u8>(0x804A3294)) - 1;
            if ( mem<u8>(gc<u8>(0x804A3294)) != 1 )
              a1[376] = 0;
          }
          else
          {
            if ( (g_pad[0].repeat & 0x20) == 0 )
              goto LABEL_96;
            at<u16>(a1, 20) = 0;
            at<u16>(a1, 18) = 0;
            if ( (s8)++a1[58] > mem<u8>(gc<u8>(0x804A3294)) - 1 )
              a1[58] = 0;
            if ( mem<u8>(gc<u8>(0x804A3294)) != 1 )
              a1[376] = 0;
          }
          a1[381] = 0;
          v36 = 1.5f;
          at<u16>(a1, 40) = 0;
          a1[2] = 5;
          at<f32>(a1, 160) = v36;
          at<u32>(a1, 80) = 2;
          a1[77] = 0;
        }
      }
LABEL_96:
      if ( (&G<s16>(0x8047858C))[0] )
      {
        v37 = (u16)(g_pad[0].cstickAngle + 0x2000) >> 14;
        if ( v37 == 3 )
        {
          at<u16>(a1, 18) += 364;
        }
        else if ( v37 == 1 )
        {
          at<u16>(a1, 18) -= 364;
        }
      }
      v38 = mem<u32>((u32)((gc<u8>(0x804A2CAC))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58]))));
      if ( v38 || a1[77] != 2 )
      {
        if ( v38 == 1 && a1[77] == 2 )
          G<s32>(0x805ABD88) = 330;
        else
          G<s32>(0x805ABD88) = 0;
      }
      else
      {
        G<s32>(0x805ABD88) = 360;
      }
      v39 = mem<f32>(&v44[mem<u32>((u32)((gc<u8>(0x804A2CAC))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58]))))]);
      unit_matrix(P(a1 + 168));
      scale_matrix(v39, v39, v39, P(a1 + 168));
      trans_matrix(0.0f, 1500.0f, 0.0f, P(a1 + 168));
      rot_y_matrix(at<u16>(a1, 18), P(a1 + 168));
      trans_matrix(0.0f, -1500.0f, 0.0f, P(a1 + 168));
      v48 = (G<s32>(0x805ABD88) + 1000) ^ 0x80000000;
      trans_matrix( 1500.0f, (f32)((f64)(s32)((G<s32>(0x805ABD88) + 1000))), 5000.0f, P(a1 + 168));
      goto LABEL_115;
    }
    if ( v31 == 100 )
    {
      if ( at<u32>(a1, 80) == 3 )
      {
        result = -1;
        at<u16>(a1, 20) = 0;
        at<u16>(a1, 18) = 0;
        a1[55] = -1;
        at<u32>(a1, 80) = 1;
        a1[77] = 0;
        a1[2] = 0;
      }
    }
    else if ( v31 == 50 && at<u32>(a1, 80) == 3 )
    {
      a1[52] = 5;
      result = 0;
      at<u16>(a1, 20) = 0;
      at<u16>(a1, 18) = 0;
      a1[5] = 0;
      at<u32>(a1, 80) = 1;
      a1[77] = 0;
      a1[2] = 0;
    }
  }
LABEL_115:
  return result;
}

// 800A6BCC subwin_status_menu__FP12COCKPIT_WORK
s32 subwin_status_menu(u8* a1) {
    alignas(8) u8 frame_[160] = {};  // original stack layout
    s32 (&v63)[36] = *reinterpret_cast<s32 (*)[36]>(frame_ + 16);
    s32& v64 = *reinterpret_cast<s32*>(frame_ + 52);
    s32& v65 = *reinterpret_cast<s32*>(frame_ + 56);
    s16 v1 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u16* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u64 v10 = 0;
    u64 v11 = 0;
    u64 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s16 v15 = 0;
    s32 v16 = 0;
    s16 v17 = 0;
    s16 v18 = 0;
    s32* v19 = nullptr;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 fm_sin__Fi = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    u32 v29 = 0;
    u32* v30 = nullptr;
    char v31 = 0;
    s32 v32 = 0;
    s32* v33 = nullptr;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    u8* v39 = nullptr;
    s32 v40 = 0;
    s16 v41 = 0;
    s32 v42 = 0;
    u64 v43 = 0;
    u64 v44 = 0;
    u64 v45 = 0;
    u64 v46 = 0;
    u64 v47 = 0;
    u64 v48 = 0;
    u64 v49 = 0;
    u64 v50 = 0;
    u64 v51 = 0;
    u64 v52 = 0;
    u64 v53 = 0;
    u64 v54 = 0;
    u64 v55 = 0;
    u64 v56 = 0;
    u64 v57 = 0;
    u64 v58 = 0;
    u64 v59 = 0;
    u64 v60 = 0;
    s32 result = 0;
    u64 v62 = 0;

  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, -1, nullptr);
  v3 = (s8)a1[52];
  if ( v3 == 5 || v3 == 9 )
    disp_sprite(0, 378, 541, 0xFFFFFFFF, 18, 6, nullptr);
  else
    disp_sprite(0, 368, 541, 0xFFFFFFFF, 18, 6, nullptr);
  v4 = a1[54];
  if ( v4 == 1 )
  {
    if ( !a1[1] )
    {
      if ( (g_pad[0].trig & 0x800) != 0 )
      {
        a1[1] = 100;
        at<u16>(a1, 40) = 2;
      }
      else if ( (g_pad[0].trig & 0x100) != 0 )
      {
        a1[52] = 11;
        at<u32>(a1, 80) = 1;
        v5 = (s8)a1[52];
        if ( !a1[381] )
        {
          a1[376] = 0;
          a1[377] = 0;
          a1[378] = 0;
          a1[379] = 0;
        }
        *a1 = 0;
        v6 = P((gc<u8>(0x80311EE8) + 2 * (5 * v5)));
        at<u16>(a1, 368) = P(mem<u16>(v6));
        at<u16>(a1, 370) = P(mem<u16>(v6 + (1)));
        at<u16>(a1, 372) = P(mem<u16>(v6 + (2)));
        at<u16>(a1, 374) = P(mem<u16>(v6 + (3)));
        at<u16>(a1, 40) = 1;
      }
      else if ( (g_pad[0].trig & 0x200) != 0 )
      {
        a1[55] = -1;
        a1[56] = -1;
        at<u16>(a1, 40) = 2;
        a1[54] = 0;
      }
    }
  }
  else if ( !v4 && !a1[55] )
  {
    a1[54] = 1;
  }
  v7 = (s8)a1[56];
  if ( v7 == 1 )
  {
    at<u16>(a1, 26) -= 30;
    if ( at<s16>(a1, 26) < mem<s16>(gc<u8>(0x80311FB4)) )
    {
      at<u16>(a1, 26) = P(mem<s16>(gc<u8>(0x80311FB4)));
      a1[56] = 0;
    }
  }
  else if ( v7 == -1 )
  {
    at<u16>(a1, 26) += 30;
    if ( at<s16>(a1, 26) > mem<s16>(gc<u8>(0x80311FB6)) )
    {
      at<u16>(a1, 26) = P(mem<s16>(gc<u8>(0x80311FB6)));
      a1[56] = 1;
      if ( (s8)a1[1] >= 100 )
        a1[56] = 0;
      a1[7] = 0;
    }
  }
  sw_leftwin_move(P(a1), 5, 12, 0);
  disp_basic_status(P(a1), 0, -8);
  b_get_status(P(v63), mem<u32>((u32)((gc<u8>(0x804A2CAC))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])))));
  disp_sprite(at<u16>(a1, 28) + 19, 314, 581, 0xFFFFFFFF, 18, 5, nullptr);
  disp_sprite(at<u16>(a1, 28), 205, 618, 0xFFFFFFFF, 18, 5, nullptr);
  disp_dic( at<u16>(a1, 26) + 20, 79, 4, shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])) + 832))), 0, 255, 4);
  disp_dic( at<u16>(a1, 26) + 20, 125, 11, (s16)(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])) + 832))), 0, 255, 4);
  disp_dic( at<u16>(a1, 26) + 20, 171, 11, shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])) + 833))), 0, 255, 4);
  disp_sprite2(at<u16>(a1, 26) + 5, 55, P((gc<u8>(0x80311D70))), 0xFFFFFFFF, 18, 5);
  disp_sprite2(at<u16>(a1, 26) + 5, 203, P((gc<u8>(0x80311DD8))), 0xFFFFFFFF, 18, 5);
  v8 = mem<u32>((u32)((gc<u8>(0x804A2D70))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58]))));
  if ( v8 == v65 )
  {
    v1 = 20;
  }
  else if ( v8 <= v65 )
  {
    if ( v8 < v65 )
      v1 = 19;
  }
  else
  {
    v1 = 18;
  }
  if ( v64 == 1 )
  {
    v9 = 1;
  }
  else if ( v64 == 2 )
  {
    v9 = 2;
  }
  else
  {
    v9 = 0;
  }
  v10 = name2id("subgamen");
  disp_mes(at<u16>(a1, 26) + 219, 342, v10, v1, v9, 255, 4);
  sw_disp_spkazu( P(a1), mem<u32>((u32)((gc<u8>(0x804A2D70))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])))), at<s16>(a1, 26) + 189, 347, 2, -v9);
  sw_disp_spkazu(P(a1), v65, at<s16>(a1, 26) + 232, 347, 3, -v9);
  v11 = name2id("subgamen");
  disp_mes2(at<u16>(a1, 26) + 197, 207, v11, 21, v9, 255, 4, 24, 24);
  v12 = name2id("subgamen");
  disp_mes2(at<u16>(a1, 26) + 16, 342, v12, 22, v9, 255, 4, 24, 24);
  if ( v64 == 1 )
  {
    disp_sprite(at<u16>(a1, 26) + 116, 329, 562, 0xFFFFFFFF, 18, 4, nullptr);
  }
  else if ( v64 == 2 )
  {
    disp_sprite(at<u16>(a1, 26) + 116, 329, 561, 0xFFFFFFFF, 18, 4, nullptr);
  }
  v13 = 0;
  v14 = 0;
  v15 = 233;
  v16 = 237;
  v17 = 240;
  v18 = 232;
  do
  {
    v19 = P(&(&g_frameCount)[53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[58] + 1)]);
    v20 = mem<s16>((char*)v19 + v14 + 3336);
    if ( (s16)v20 <= 0 )
    {
      if ( v13 >= mem<s16>(reinterpret_cast<u8*>(v19) + 3334) )
        disp_sprite(at<u16>(a1, 26) + 13, v18, 616, 0xFFFFFFFF, 18, 4, nullptr);
    }
    else
    {
      disp_dic(at<u16>(a1, 26) + 16, v15, 5, v20, v9, 255, 4);
      v21 = mem<s16>((char*)&(&g_frameCount)[53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[58] + 1) + 834] + v14);
      if ( v21 == 67 )
      {
        sw_disp_spkazu(P(a1), 10, at<s16>(a1, 26) + 248, v16, 2, -v9);
        disp_sprite(at<u16>(a1, 26) + 238, v17, 107, 0xFFFFFFFF, 18, 4, nullptr);
      }
      else if ( v21 == 68 )
      {
        sw_disp_spkazu(P(a1), 20, at<s16>(a1, 26) + 248, v16, 2, -v9);
        disp_sprite(at<u16>(a1, 26) + 238, v17, 107, 0xFFFFFFFF, 18, 4, nullptr);
      }
      else if ( (u16)(v21 - 84) <= 1u || v21 == 86 )
      {
        disp_sprite(at<u16>(a1, 26) + 248, v17, 107, 0xFFFFFFFF, 18, 4, nullptr);
        disp_sprite(at<u16>(a1, 26) + 261, v17, 107, 0xFFFFFFFF, 18, 4, nullptr);
      }
      else if ( (s16)v21 > 0 )
      {
        fm_sin__Fi = b_get_fm_sin(v21);
        sw_disp_spkazu(P(a1), fm_sin__Fi, at<s16>(a1, 26) + 235, v16, 3, -v9);
      }
    }
    ++v13;
    v15 += 27;
    v16 += 27;
    v17 += 27;
    v18 += 27;
    v14 += 2;
  }
  while ( v13 < 4 );
  v23 = 0;
  v24 = (s8)a1[58];
  v25 = 0;
  v26 = 53 * mem<u8>(gc<u8>(0x804A3295) + 1 * (v24));
  v27 = mem<s32>(gc<u8>(0x804A2060) + 4 * (v26 + 786));
  if ( v27 > 0 )
  {
    if ( v27 > 8 )
    {
      v28 = 0;
      v29 = (u32)(v27 - 8 + 7) >> 3;
      do
      {
        v25 += 8;
        v30 = P((gc<u8>(0x803282D8) + 4 * (495 * mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *((char*)&(&g_frameCount)[1165] + v24 + 1) + 787)) + v28)));
        v28 += 40;
        v23 += mem<u32>(v30) + mem<u32>(v30 + (5)) + mem<u32>(v30 + (10)) + mem<u32>(v30 + (15)) + mem<u32>(v30 + (20)) + mem<u32>(v30 + (25)) + mem<u32>(v30 + (30)) + mem<u32>(v30 + (35));
        --v29;
      }
      while ( v29 );
    }
    v31 = *((u8*)&(&g_frameCount)[1165] + v24 + 1);
    v32 = 5 * v25;
    v33 = P(&(&g_frameCount)[53 * v31]);
    v34 = mem<s32>(v33 + (786));
    v35 = v34 - v25;
    if ( v25 < v34 )
    {
      do
      {
        v36 = mem<s32>(gc<u8>(0x803282D8) + 4 * (495 * mem<s32>(v33 + (787)) + v32));
        v32 += 5;
        v23 += v36;
        --v35;
      }
      while ( v35 );
    }
  }
  v37 = mem<s32>(gc<u8>(0x803282D8) + 4 * (495 * mem<u32>((char*)(gc<u8>(0x804A2CAC)) + v26 * 4) + 5 * v27)) - (mem<s32>(gc<u8>(0x804A2CB0) + 4 * (v26)) - v23);
  if ( v27 == 99 )
    v37 = 0;
  sw_disp_spkazu(P(a1), v37, at<s16>(a1, 28) + 204, 329, 5, -100);
  v38 = mem<s32>(gc<u8>(0x804A2CB0) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58]))));
  if ( v38 > 9999999 )
    v38 = 9999999;
  sw_disp_spkazu(P(a1), v38, at<s16>(a1, 28) + 178, 352, 7, -100);
  v39 = P(v63);
  v40 = 0;
  v41 = 216;
  do
  {
    v42 = at<u32>(v39, 44);
    if ( v42 )
    {
      switch ( v42 )
      {
        case 1:
          v46 = name2id("subgamen");
          print_mes2(at<u16>(a1, 28) + 100, v41, 24, -1, -1, v46, 180, 4);
          v47 = name2id("subgamen");
          print_mes2(at<u16>(a1, 28) + 110, v41, 24, -1, -1, v47, 182, 4);
          v48 = name2id("subgamen");
          print_mes2(at<u16>(a1, 28) + 125, v41, 24, -1, -1, v48, 179, 4);
          break;
        case 2:
          v49 = name2id("subgamen");
          print_mes2(at<u16>(a1, 28) + 100, v41, 24, -1, -1, v49, 180, 4);
          v50 = name2id("subgamen");
          print_mes2(at<u16>(a1, 28) + 111, v41, 24, -1, -1, v50, 179, 4);
          v51 = name2id("subgamen");
          print_mes2(at<u16>(a1, 28) + 126, v41, 24, -1, -1, v51, 179, 4);
          break;
        case 3:
          v52 = name2id("subgamen");
          print_mes2(at<u16>(a1, 28) + 110, v41, 24, -1, -1, v52, 183, 4);
          v53 = name2id("subgamen");
          print_mes2(at<u16>(a1, 28) + 125, v41, 24, -1, -1, v53, 182, 4);
          break;
        case 4:
          v54 = name2id("subgamen");
          print_mes2(at<u16>(a1, 28) + 110, v41, 24, -1, -1, v54, 182, 4);
          v55 = name2id("subgamen");
          print_mes2(at<u16>(a1, 28) + 125, v41, 24, -1, -1, v55, 179, 4);
          break;
        case 5:
          v56 = name2id("subgamen");
          print_mes2(at<u16>(a1, 28) + 110, v41, 24, -1, -1, v56, 181, 4);
          v57 = name2id("subgamen");
          print_mes2(at<u16>(a1, 28) + 125, v41, 24, -1, -1, v57, 182, 4);
          break;
        case 6:
          v58 = name2id("subgamen");
          print_mes2(at<u16>(a1, 28) + 100, v41, 24, -1, -1, v58, 184, 4);
          break;
        case 7:
          v59 = name2id("subgamen");
          print_mes2(at<u16>(a1, 28) + 100, v41, 24, -1, -1, v59, 185, 4);
          break;
      }
    }
    else
    {
      v43 = name2id("subgamen");
      print_mes2(at<u16>(a1, 28) + 100, v41, 24, -1, -1, v43, 181, 4);
      v44 = name2id("subgamen");
      print_mes2(at<u16>(a1, 28) + 110, v41, 24, -1, -1, v44, 179, 4);
      v45 = name2id("subgamen");
      print_mes2(at<u16>(a1, 28) + 125, v41, 24, -1, -1, v45, 179, 4);
    }
    v60 = name2id("subgamen");
    print_mes2(at<u16>(a1, 28) + 10, v41, 24, -1, -1, v60, v40 + 175, 4);
    if ( at<s32>(v39, 44) < 6 )
    {
      v62 = name2id("subgamen");
      print_mes2(at<u16>(a1, 28) + 142, v41, 24, -1, -1, v62, 178, 4);
    }
    ++v40;
    v41 += 29;
    v39 += 4;
  }
  while ( v40 < 3 );
  return result;
}

// 800A7B6C subwin_fmg_menu__FP7task_st
void subwin_fmg_menu(task_st* t) {
    alignas(8) u8 frame_[256] = {};  // original stack layout
    s16& v88 = *reinterpret_cast<s16*>(frame_ + 32);
    s32& v89 = *reinterpret_cast<s32*>(frame_ + 36);
    u32 (&v90)[10] = *reinterpret_cast<u32 (*)[10]>(frame_ + 40);
    s32& v91 = *reinterpret_cast<s32*>(frame_ + 80);
    s32& v92 = *reinterpret_cast<s32*>(frame_ + 84);
    s32& v93 = *reinterpret_cast<s32*>(frame_ + 88);
    s32& v94 = *reinterpret_cast<s32*>(frame_ + 92);
    u32& v95 = *reinterpret_cast<u32*>(frame_ + 96);
    u32& v96 = *reinterpret_cast<u32*>(frame_ + 100);
    f64& v97 = *reinterpret_cast<f64*>(frame_ + 152);
    f64& v98 = *reinterpret_cast<f64*>(frame_ + 160);
    s32& v100 = *reinterpret_cast<s32*>(frame_ + 172);
    s32& v102 = *reinterpret_cast<s32*>(frame_ + 180);
    u8* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    f64 v8 = 0;
    u64 v9 = 0;
    s32 v10 = 0;
    s32* v11 = nullptr;
    s32 i = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    f64 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    u32* v20 = nullptr;
    s32 v21 = 0;
    s32 j = 0;
    u64 v23 = 0;
    s32 v24 = 0;
    s32* v25 = nullptr;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    u32 v29 = 0;
    s16 v30 = 0;
    s32 v31 = 0;
    char* v32 = nullptr;
    u32 v33 = 0;
    s16 v34 = 0;
    s32 v35 = 0;
    char* v36 = nullptr;
    u32 v37 = 0;
    s16 v38 = 0;
    s32 v39 = 0;
    char* str__FPce = nullptr;
    u32 v41 = 0;
    s16 v42 = 0;
    s32 v43 = 0;
    char* v44 = nullptr;
    s32 v45 = 0;
    s32 v46 = 0;
    s16 v47 = 0;
    char* v48 = nullptr;
    s32 v49 = 0;
    s16 v50 = 0;
    s32 v51 = 0;
    char* v52 = nullptr;
    s32 v53 = 0;
    s16 v54 = 0;
    s32 a7 = 0;
    u64 v56 = 0;
    u64 v57 = 0;
    u64 v58 = 0;
    u64 v59 = 0;
    u64 v60 = 0;
    s32 fm_caption__Fi = 0;
    u64 v62 = 0;
    s32 v63 = 0;
    s32 v64 = 0;
    s16 v65 = 0;
    s16 k = 0;
    s32 v67 = 0;
    s32 v68 = 0;
    s32 v69 = 0;
    s16 v70 = 0;
    char* v71 = nullptr;
    s32 v72 = 0;
    s16 m = 0;
    s32 v74 = 0;
    s16 v75 = 0;
    f64 v76 = 0;
    s32 v77 = 0;
    f64 v78 = 0;
    f64 v79 = 0;
    f64 v80 = 0;
    bool v81 = 0;
    u64 v82 = 0;
    u64 v83 = 0;
    s32 v84 = 0;
    s32 v85 = 0;
    s32 result = 0;

  v3 = P(&t->at<u8>(24));
  v89 = 0;
  v4 = t->at<u8>(400);
  v5 = t->at<u8>(403);
  v90[0] = mem<s32>(gc<u8>(0x802692DC));
  v90[1] = mem<s32>(gc<u8>(0x802692E0));
  v90[2] = mem<s32>(gc<u8>(0x802692E4));
  v90[3] = mem<s32>(gc<u8>(0x802692E8));
  v90[4] = mem<s32>(gc<u8>(0x802692EC));
  v90[5] = mem<s32>(gc<u8>(0x802692F0));
  v90[6] = mem<s32>(gc<u8>(0x802692F4));
  v90[7] = mem<s32>(gc<u8>(0x802692F8));
  v90[8] = mem<s32>(gc<u8>(0x802692FC));
  v90[9] = mem<s32>(gc<u8>(0x80269300));
  v91 = mem<s32>(gc<u8>(0x80269304));
  v92 = mem<s32>(gc<u8>(0x80269308));
  v93 = mem<s32>(gc<u8>(0x8026930C));
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, -1, nullptr);
  v6 = (s8)v3[52];
  if ( v6 == 5 || v6 == 9 )
    disp_sprite(0, 378, 541, 0xFFFFFFFF, 18, 6, nullptr);
  else
    disp_sprite(0, 368, 541, 0xFFFFFFFF, 18, 6, nullptr);
  v7 = v3[7];
  switch ( v7 )
  {
    case 0u:
      make_arc_tbl(0, g_word21CE, "data/subwin/fmg_f06.arc");
      make_arc_tbl(1, 99, nullptr);
      load_arc(0);
      v3[3] = 0;
      ++v3[7];
      break;
    case 1u:
      if ( !arc_sync(0) )
      {
        unit_matrix(P(v3 + 216));
        v8 = get_tan(910);
        set_win_camera(P(v3 + 216), (f32)(448.0f / (f32)(2.0f * (f32)v8)));
        v9 = name2id("fmg");
        at<u32>(v3, 360) = P(alloc_chr_info(v9));
        mem<u16>(at<u32>(v3, 360) + 8) = 0;
        mem<u16>(at<u32>(v3, 360) + 12) = 0;
        mem<u16>(at<u32>(v3, 360) + 14) = 1;
        set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v3) + 360)));
        ++v3[7];
      }
      break;
    case 2u:
      if ( !v3[1] && (g_pad[0].trig & 0x800) != 0 )
      {
        v3[1] = 100;
        at<u16>(v3, 40) = 2;
      }
      break;
    case 0xAu:
      if ( !v3[55] )
      {
        v3[7] = v7 + 1;
        t->child_done = 0;
        v3[377] = 0;
        at<u32>(v3, 12) = 0;
        v3[75] = 0;
      }
      break;
    case 0xBu:
      sw_kaiwawin_mini(P(v3), 446, 60);
      v10 = (s8)v3[75];
      if ( v10 == 2 )
      {
        v3[3] = 0;
        dv_flag_on(P((u32*)&G<s32>(0x804A2BEC)), (s8)v3[376] + (s8)v3[379], 1000);
        recipe_open();
        b_get_fm_recipe(P((u8*)&v94), (s8)v3[376] + (s8)v3[379] + 1);
        v11 = P(&v94);
        for ( i = 0; i < v94; ++i )
        {
          v13 = mem<s32>(v11 + (3));
          if ( v13 == 2 )
          {
            sw_item_operation(P(v3), 3, mem<s32>(v11 + (4)), mem<s32>(v11 + (5)) + 3);
          }
          else if ( v13 >= 2 )
          {
            if ( v13 < 4 )
              sw_item_operation(P(v3), 2, mem<s32>(v11 + (4)), mem<s32>(v11 + (5)) + 3);
          }
          else if ( v13 )
          {
            if ( v13 >= 0 )
              sw_item_operation(P(v3), 1, mem<s32>(v11 + (4)), mem<s32>(v11 + (5)) + 3);
          }
          else
          {
            sw_item_operation(P(v3), 0, mem<s32>(v11 + (4)), mem<s32>(v11 + (5)) + 3);
          }
          v11 += 3;
        }
        at<u16>(v3, 22) = P((s16)v95 / 30);
        mem<s32>(gc<u8>(0x804A2C98)) -= v95;
        G<s32>(0x804A2AA8) += v95;
        check_target_data(35);
        item_add(((s8)v3[376] + (s8)v3[379] + 1) | 0x20000);
        v3[7] = 12;
        mem<u16>(at<u32>(v3, 360) + 8) = 1;
        mem<u16>(at<u32>(v3, 360) + 12) = 0;
        mem<u16>(at<u32>(v3, 360) + 14) = 0;
        set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v3) + 360)));
      }
      else if ( v10 == 3 )
      {
        v3[55] = 1;
        v3[381] = 0;
        v3[7] = 2;
      }
      break;
    case 0xCu:
      v14 = at<u32>(v3, 12);
      at<u32>(v3, 12) = P(v14 + 1);
      if ( v14 == 75 )
      {
        at<u32>(v3, 12) = 0;
        ++v3[7];
        mem<u16>(at<u32>(v3, 360) + 8) = 2;
        mem<u16>(at<u32>(v3, 360) + 12) = 0;
        mem<u16>(at<u32>(v3, 360) + 14) = 1;
        set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v3) + 360)));
        Stream_Start(429);
        v15 = 0.0f;
        at<u32>(v3, 120) = 1;
        make_efc(546, P(v3 + 312), P(v3 + 120), 0, 0, v15, -110.0f, v15, 0.2f);
      }
      break;
    case 0xDu:
      if ( (g_pad[0].trig & 0x100) != 0 )
      {
        v3[7] = v7 + 1;
        mem<u16>(at<u32>(v3, 360) + 8) = 3;
        mem<u16>(at<u32>(v3, 360) + 12) = 0;
        mem<u16>(at<u32>(v3, 360) + 14) = 1;
        set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v3) + 360)));
      }
      break;
    case 0xEu:
      v16 = at<u32>(v3, 12) + 1;
      at<u32>(v3, 12) = P(v16);
      if ( v16 > 60 )
      {
        ++v3[7];
        at<u32>(v3, 120) = 2;
      }
      break;
    case 0xFu:
      mem<u16>(at<u32>(v3, 360) + 8) = 0;
      mem<u16>(at<u32>(v3, 360) + 12) = 0;
      mem<u16>(at<u32>(v3, 360) + 14) = 1;
      set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v3) + 360)));
      v3[55] = 1;
      v3[381] = 0;
      v3[7] = 2;
      at<u16>(v3, 40) = 1;
      break;
    default:
      break;
  }
  if ( !v3[1] )
  {
    v17 = (s8)v3[7];
    if ( v17 > 1 && v17 < 10 )
    {
      v89 = 0;
      v18 = sw_recipe_cheak(P(v3), (s8)v3[376] + (s8)v3[379] + 1, P(&v89), 0);
      v19 = -1;
      if ( (&G<s16>(0x8047858C))[0] && !at<u32>(v3, 8) && !v3[381] )
        v19 = (u16)(g_pad[0].cstickAngle + 0x2000) >> 14;
      if ( (g_pad[0].repeat & 8) == 0 || v3[55] )
      {
        if ( (g_pad[0].repeat & 4) == 0 || v3[55] )
        {
          if ( (g_pad[0].trig & 0x100) == 0 || v3[55] )
          {
            if ( (g_pad[0].trig & 0x200) == 0 || v3[55] )
            {
              if ( v19 == 2 || (g_pad[0].repeat & 2) != 0 && !v3[381] )
              {
                v3[379] += 10;
                if ( (s8)v3[379] <= 90 )
                {
                  at<u16>(v3, 40) = 0;
                }
                else
                {
                  v3[379] = 90;
                  v3[376] = 9;
                }
                at<u32>(v3, 8) = 10;
              }
              else if ( !v19 || (g_pad[0].repeat & 1) != 0 && !v3[381] )
              {
                v3[379] -= 10;
                if ( (v3[379] & 0x80u) == 0 )
                {
                  at<u16>(v3, 40) = 0;
                }
                else
                {
                  v3[379] = 0;
                  v3[376] = 0;
                }
                at<u32>(v3, 8) = 10;
              }
            }
            else
            {
              if ( v3[381] )
              {
                v3[381] = 0;
                v3[55] = 1;
                v3[7] = 2;
              }
              else if ( !v3[3] )
              {
                v3[55] = -1;
                v3[56] = -1;
                at<u32>(v3, 8) = 0;
                t->child_done = 0;
                v20 = P(mem<u32>(reinterpret_cast<u8*>(v3) + 360));
                mem<u32>(v20 + (1)) = 0;
                mem<u32>(v20) = 0;
              }
              at<u16>(v3, 40) = 2;
            }
          }
          else if ( v3[381] || v18 )
          {
            at<u16>(v3, 40) = 3;
          }
          else
          {
            v3[381] = 1;
            v3[55] = -1;
            v3[7] = 3;
            v3[7] = 10;
            at<u16>(v3, 40) = 1;
          }
        }
        else
        {
          if ( !v3[381] && (s8)++v3[376] > 9 )
          {
            if ( (s8)++v3[379] <= 90 )
            {
              v3[376] = 9;
            }
            else
            {
              v3[379] = 0;
              v3[376] = 0;
            }
          }
          if ( v4 != v3[376] )
            at<u16>(v3, 40) = 0;
          if ( v5 != v3[379] )
            at<u16>(v3, 40) = 0;
        }
      }
      else
      {
        if ( !v3[381] && (--v3[376] & 0x80u) != 0 )
        {
          if ( (--v3[379] & 0x80u) == 0 )
          {
            v3[376] = 0;
          }
          else
          {
            v3[379] = 90;
            v3[376] = 9;
          }
        }
        if ( v4 != v3[376] )
          at<u16>(v3, 40) = 0;
        if ( v5 != v3[379] )
          at<u16>(v3, 40) = 0;
      }
      if ( v4 != v3[376] )
        at<u16>(v3, 40) = 0;
      if ( v5 != v3[379] )
        at<u16>(v3, 40) = 0;
    }
  }
  v21 = at<u32>(v3, 8);
  if ( v21 > 0 )
    at<u32>(v3, 8) = P(v21 - 1);
  v89 = 0;
  sw_recipe_cheak(P(v3), (s8)v3[376] + (s8)v3[379] + 1, P(&v89), 0);
  if ( v3[7] == 2 )
    sw_disp_cursor(P(v3), 27, 28, 4, 630);
  disp_sprite2(at<u16>(v3, 28), 64, P((gc<u8>(0x80311DF0))), 0xFFFFFFFF, 18, 5);
  disp_sprite(at<u16>(v3, 26) - 3, 100, 654, 0xFFFFFFFF, 18, 6, nullptr);
  for ( j = 0; j < 3; ++j )
  {
    v23 = name2id("subgamen");
    disp_mes(at<u16>(v3, 26) + 8, 28 * (j + 1) + 96, v23, j + 87, 0, 255, 4);
  }
  if ( v89 || (v24 = (s8)v3[376] + (s8)v3[379], v24 >= 92) )
  {
    a7 = b_get_fm_recipe_caption((s8)v3[376] + (s8)v3[379] + 1);
    if ( (s8)v3[376] + (s8)v3[379] < 92 )
    {
      if ( a7 <= 0 )
      {
        if ( !a7 )
        {
          if ( g_language )
          {
            if ( g_language == 1 )
            {
              v59 = name2id("subgamen");
              print_mes2(at<u16>(v3, 26) + 56, 248, 24, -1, -1, v59, 91, 4);
            }
            else if ( g_language == 2 )
            {
              v60 = name2id("subgamen");
              print_mes2(at<u16>(v3, 26) + 51, 248, 24, -1, -1, v60, 91, 4);
            }
          }
          else
          {
            v58 = name2id("subgamen");
            print_mes2(at<u16>(v3, 26) + 92, 248, 24, -1, -1, v58, 91, 4);
          }
          if ( shop_search_num((s8)v3[376] + (s8)v3[379] + 1, 3, 2) > 0 )
          {
            b_set_fm_caption_string((s8)v3[376] + (s8)v3[379] + 1);
            fm_caption__Fi = b_get_fm_caption((s8)v3[376] + (s8)v3[379] + 1);
            v54 = fm_caption__Fi;
            if ( fm_caption__Fi > 0 )
              goto LABEL_139;
          }
        }
      }
      else
      {
        v56 = name2id("subgamen");
        disp_mes(at<u16>(v3, 26) + 56, 248, v56, 90, 0, 255, 4);
        v57 = name2id("caption");
        print_mes2(24, 380, 24, -1, -1, v57, a7, 4);
      }
    }
  }
  else
  {
    b_get_fm_recipe(P((u8*)&v94), v24 + 1);
    v25 = P(&v94);
    v26 = 0;
    v27 = 0;
    while ( v26 < v94 )
    {
      v28 = mem<s32>(v25 + (3));
      if ( v28 == 2 )
      {
        v37 = shop_search_num(mem<s32>(v25 + (4)), 3, 0);
        v38 = 28 * (v27 + 1);
        v39 = ((((u64)((u32)mem<s32>(v25 + (5)) >> 31) << 32 | (u32)(v37)) - ((u64)(v37 >> 31) << 32 | (u32)(mem<s32>(v25 + (5))))) >> 32) & 7;
        disp_dic(at<u16>(v3, 26) + 8, v38 + 180, 5, mem<s32>(v25 + (4)), v39, 255, 4);
        str__FPce = P((char*)make_str("%d", mem<s32>(v25 + (5))));
        print_number_font(at<u16>(v3, 26) + 255, v38 + 182, P(str__FPce), v39, 4);
        ++v27;
      }
      else if ( v28 >= 2 )
      {
        if ( v28 < 4 )
        {
          v41 = shop_search_num(mem<s32>(v25 + (4)), 2, 0);
          v42 = 28 * (v27 + 1);
          v43 = ((((u64)((u32)mem<s32>(v25 + (5)) >> 31) << 32 | (u32)(v41)) - ((u64)(v41 >> 31) << 32 | (u32)(mem<s32>(v25 + (5))))) >> 32) & 7;
          disp_dic(at<u16>(v3, 26) + 8, v42 + 180, 11, mem<s32>(v25 + (4)), v43, 255, 4);
          v44 = P((char*)make_str("%d", mem<s32>(v25 + (5))));
          print_number_font(at<u16>(v3, 26) + 255, v42 + 182, P(v44), v43, 4);
          ++v27;
        }
      }
      else if ( v28 )
      {
        if ( v28 >= 0 )
        {
          v33 = shop_search_num(mem<s32>(v25 + (4)), 1, 0);
          v34 = 28 * (v27 + 1);
          v35 = ((((u64)((u32)mem<s32>(v25 + (5)) >> 31) << 32 | (u32)(v33)) - ((u64)(v33 >> 31) << 32 | (u32)(mem<s32>(v25 + (5))))) >> 32) & 7;
          disp_dic(at<u16>(v3, 26) + 8, v34 + 180, 4, mem<s32>(v25 + (4)), v35, 255, 4);
          v36 = P((char*)make_str("%d", mem<s32>(v25 + (5))));
          print_number_font(at<u16>(v3, 26) + 255, v34 + 182, P(v36), v35, 4);
          ++v27;
        }
      }
      else
      {
        v29 = shop_search_num(mem<s32>(v25 + (4)), 0, 0);
        v30 = 28 * (v27 + 1);
        v31 = ((((u64)((u32)mem<s32>(v25 + (5)) >> 31) << 32 | (u32)(v29)) - ((u64)(v29 >> 31) << 32 | (u32)(mem<s32>(v25 + (5))))) >> 32) & 7;
        disp_dic(at<u16>(v3, 26) + 8, v30 + 180, 3, mem<s32>(v25 + (4)), v31, 255, 4);
        v32 = P((char*)make_str("%d", mem<s32>(v25 + (5))));
        print_number_font(at<u16>(v3, 26) + 255, v30 + 182, P(v32), v31, 4);
        ++v27;
      }
      v25 += 3;
      ++v26;
    }
    v45 = v96;
    v46 = ((((u64)(v96 >> 31) << 32 | (u32)(mem<s32>(gc<u8>(0x804A30CC)))) - ((u64)((u32)mem<s32>(gc<u8>(0x804A30CC)) >> 31) << 32 | (u32)(v96))) >> 32) & 7;
    v47 = 0;
    while ( v45 >= 1 )
    {
      v48 = P((char*)make_str("%2d", v45 % 10));
      v45 /= 10;
      print_number_font(at<u16>(v3, 26) + 230 - v47, 124, P(v48), v46, 4);
      v47 += 16;
    }
    v49 = v95;
    v50 = 0;
    v51 = ((((u64)(v95 >> 31) << 32 | (u32)(mem<s32>(gc<u8>(0x804A2C98)))) - ((u64)((u32)mem<s32>(gc<u8>(0x804A2C98)) >> 31) << 32 | (u32)(v95))) >> 32) & 7;
    while ( v49 >= 1 )
    {
      v52 = P((char*)make_str("%2d", v49 % 10));
      v49 /= 10;
      print_number_font(at<u16>(v3, 26) + 230 - v50, 152, P(v52), v51, 4);
      v50 += 16;
    }
    b_set_fm_caption_string((s8)v3[376] + (s8)v3[379] + 1);
    v53 = b_get_fm_caption((s8)v3[376] + (s8)v3[379] + 1);
    v54 = v53;
    if ( v53 > 0 )
    {
LABEL_139:
      v62 = name2id("caption");
      print_mes2(24, 380, 24, -1, -1, v62, v54, 4);
    }
  }
  disp_sprite(at<u16>(v3, 26) + 165, 334, 564, 0xFFFFFFFF, 18, 5, nullptr);
  sw_disp_spkazu(P(v3), at<u32>(v3, 84), at<s16>(v3, 26) + 70, 329, 7, -100);
  v63 = v91;
  v64 = (s8)v3[379];
  v65 = 78;
  for ( k = 76; ; k += 27 )
  {
    v74 = (s8)v3[379];
    if ( v64 >= v74 + 10 )
      break;
    if ( v64 <= 91 )
    {
      v67 = -1;
      if ( dv_check_flag(P((u32*)&G<s32>(0x804A2BEC)), v64 + 1, 500) )
        v67 = v64 + 1;
      v68 = sw_recipe_cheak(P(v3), v64 + 1, P(&v89), 0);
      if ( v67 == -1 && !v89 )
        disp_sprite(at<u16>(v3, 28) + 248, v65, 587, 0xFFFFFFFF, 18, 4, nullptr);
      if ( v67 < 0 && v68 )
      {
        v72 = 7;
        if ( !v89 )
          v72 = 4;
        if ( v68 == -1 )
          v72 = 7;
        get_dic(5, v64 + 1, P(&v88));
        for ( m = 0; m < 10; ++m )
        {
          if ( v88 < 10 )
          {
            if ( (u32)(v64 - 83) <= 1 || v64 == 85 )
            {
              m = 10;
            }
            else
            {
              disp_dic(at<u16>(v3, 28) + 120 * m + 8, k, 10, v90[v88], v72, 255, 4);
              m = 10;
            }
          }
          else
          {
            v88 -= 10;
            disp_dic(at<u16>(v3, 28) + 120 * m + 8, k, 10, v63, v72, 255, 4);
            if ( v88 <= 0 )
              m = 10;
          }
        }
      }
      else
      {
        if ( v67 < 0 || v68 )
        {
          if ( v67 >= 0 || v68 )
            v69 = 7;
          else
            v69 = 3;
        }
        else
        {
          v69 = 0;
        }
        v70 = shop_search_num(v64 + 1, 3, 2);
        v71 = P((char*)make_str("%2d", v70));
        print_number_font(at<u16>(v3, 28) + 231, v65, P(v71), v69, 4);
        disp_dic(at<u16>(v3, 28) + 8, v65, 5, v64 + 1, v69, 255, 4);
      }
    }
    ++v64;
    v65 += 27;
  }
  v97 = v74 ^ 0x80000000;
  v75 = at<u16>(v3, 28);
  v98 = v74 ^ 0x80000000;
  v100 = (s32)(f32)((f32)((f32)((f64)(s32)(v74)) / 5.0f) + (f32)((f32)((f32)((f64)(s32)(v74)) * 2.27f) + 80.0f));
  v102 = (s32)(f32)(22.7f + (f32)((f32)((f32)((f64)(s32)(v74)) / 5.0f) + (f32)((f32)((f32)((f64)(s32)(v74)) * 2.27f) + 80.0f)));
  disp_panel(v75 + 280, v100, v75 + 287, v102, 0xC1C1C1FF, 18, 3);
  v76 = 1.0f;
  v77 = (s8)v3[7];
  if ( (v77 == 3 || v77 >= 10) && !v3[55] )
  {
    do_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v3) + 360)));
    unit_matrix(P(v3 + 168));
    scale_matrix(1.0f, 1.0f, 1.0f, P(v3 + 168));
    rot_x_matrix(-546, P(v3 + 168));
    trans_matrix(-275.0f, 1050.0f, 5000.0f, P(v3 + 168));
    disp_selecteob( P(v3 + 168), P((u8*)(at<u32>(v3, 360) + 792)), P((u8*)(at<u32>(v3, 360) + 3864)), *(u64*)at<u32>(v3, 360), 0xFFFFFFFF, -19, 13);
    v78 = at<f32>(v3, 164);
    if ( v78 <= 0.0f )
    {
      if ( v78 >= 0.0f )
      {
        if ( !(rand() % 60) )
          at<f32>(v3, 164) = 12.0f;
      }
      else
      {
        at<f32>(v3, 164) = at<f32>(v3, 164) + 1.0f;
      }
    }
    else
    {
      if ( v78 <= 6.0f )
        v79 = (f32)(6.0f - at<f32>(v3, 164));
      else
        v79 = (f32)(at<f32>(v3, 164) - 6.0f);
      v76 = (f32)(0.16666667f * (f32)v79);
      v80 = 1.0f;
      v81 = 0.0f == (f32)(at<f32>(v3, 164) - 1.0f);
      at<f32>(v3, 164) = at<f32>(v3, 164) - 1.0f;
      if ( v81 )
      {
        v76 = v80;
        at<f32>(v3, 164) = -10.0f;
      }
    }
    mul_matrix(P(v3 + 168), P((u8*)(at<u32>(v3, 360) + 1032)), P(v3 + 264));
    v82 = name2id("d06_02");
    disp_obj2(P(v3 + 264), v82, 0, 0, 0, 1, 0, 0, v76, 1.0f, 0xFFFFFFFF, -19, 13);
    if ( v3[7] == 13 )
    {
      unit_matrix(P(v3 + 312));
      rot_x_matrix(-16384, P(v3 + 312));
      trans_matrix(-300.0f, 85.0f, 4600.0f, P(v3 + 312));
      v83 = name2id("fm");
      disp_eob(P(v3 + 312), P((u8*)(at<u32>(v3, 360) + 3864)), v83, 0xFFFFFFFF, -19, 13);
    }
  }
  v84 = (s8)v3[56];
  if ( v84 == 1 )
  {
    at<u16>(v3, 26) -= 30;
    if ( at<s16>(v3, 26) < mem<s16>(gc<u8>(0x80311FA8)) )
    {
      at<u16>(v3, 26) = P(mem<s16>(gc<u8>(0x80311FA8)));
      v3[56] = 0;
    }
  }
  else if ( v84 == -1 )
  {
    at<u16>(v3, 26) += 30;
    if ( at<s16>(v3, 26) > mem<s16>(gc<u8>(0x80311FAA)) )
    {
      at<u16>(v3, 26) = P(mem<s16>(gc<u8>(0x80311FAA)));
      v3[56] = 1;
      v3[55] = 1;
      if ( (s8)v3[1] >= 100 )
        v3[56] = 0;
      v3[7] = 0;
    }
  }
  v85 = (s8)v3[7];
  if ( v85 == 3 || v85 >= 10 )
    result = sw_leftwin_move(P(v3), 4, 4, -1);
  else
    result = sw_leftwin_move(P(v3), 4, 12, 0);
  return;
}

// 800A9318 subwin_fm_menu__FP12COCKPIT_WORK
s32 subwin_fm_menu(u8* a1) {
    alignas(8) u8 frame_[272] = {};  // original stack layout
    u32 (&v58)[9] = *reinterpret_cast<u32 (*)[9]>(frame_ + 16);
    s32& v59 = *reinterpret_cast<s32*>(frame_ + 52);
    s32& v60 = *reinterpret_cast<s32*>(frame_ + 56);
    s32& v61 = *reinterpret_cast<s32*>(frame_ + 60);
    s32& v62 = *reinterpret_cast<s32*>(frame_ + 64);
    s32& v63 = *reinterpret_cast<s32*>(frame_ + 68);
    s32& v64 = *reinterpret_cast<s32*>(frame_ + 72);
    s32& v65 = *reinterpret_cast<s32*>(frame_ + 76);
    s32& v66 = *reinterpret_cast<s32*>(frame_ + 80);
    s32& v67 = *reinterpret_cast<s32*>(frame_ + 84);
    s32& v68 = *reinterpret_cast<s32*>(frame_ + 88);
    s32& v69 = *reinterpret_cast<s32*>(frame_ + 92);
    s32& v70 = *reinterpret_cast<s32*>(frame_ + 96);
    s32& v71 = *reinterpret_cast<s32*>(frame_ + 100);
    s32& v72 = *reinterpret_cast<s32*>(frame_ + 104);
    s32& v73 = *reinterpret_cast<s32*>(frame_ + 108);
    s32& v74 = *reinterpret_cast<s32*>(frame_ + 112);
    s32& v75 = *reinterpret_cast<s32*>(frame_ + 116);
    s32& v76 = *reinterpret_cast<s32*>(frame_ + 120);
    s32& v77 = *reinterpret_cast<s32*>(frame_ + 124);
    s32& v78 = *reinterpret_cast<s32*>(frame_ + 128);
    s32& v79 = *reinterpret_cast<s32*>(frame_ + 132);
    s32& v80 = *reinterpret_cast<s32*>(frame_ + 136);
    s32& v81 = *reinterpret_cast<s32*>(frame_ + 140);
    s32& v82 = *reinterpret_cast<s32*>(frame_ + 144);
    s32& v83 = *reinterpret_cast<s32*>(frame_ + 148);
    s32& v84 = *reinterpret_cast<s32*>(frame_ + 152);
    s32& v85 = *reinterpret_cast<s32*>(frame_ + 156);
    s32& v86 = *reinterpret_cast<s32*>(frame_ + 160);
    s32& v87 = *reinterpret_cast<s32*>(frame_ + 164);
    s32& v88 = *reinterpret_cast<s32*>(frame_ + 168);
    s32& v89 = *reinterpret_cast<s32*>(frame_ + 172);
    f64& v90 = *reinterpret_cast<f64*>(frame_ + 176);
    f64& v91 = *reinterpret_cast<f64*>(frame_ + 184);
    s32& v93 = *reinterpret_cast<s32*>(frame_ + 196);
    f64& v94 = *reinterpret_cast<f64*>(frame_ + 200);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u16* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s16 v19 = 0;
    u32 v20 = 0;
    s16 i = 0;
    u16* v22 = nullptr;
    s32 v23 = 0;
    s32 v24 = 0;
    char* str__FPce = nullptr;
    s32 v26 = 0;
    s16 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    u16* v33 = nullptr;
    s32 v34 = 0;
    s32 v35 = 0;
    s16 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    s16 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s16 v42 = 0;
    s16 v43 = 0;
    s32* v44 = nullptr;
    s32 v45 = 0;
    s32 v46 = 0;
    s32 fm_sin__Fi = 0;
    u64 v48 = 0;
    u64 v49 = 0;
    s16 v50 = 0;
    s32 v51 = 0;
    s32 v52 = 0;
    u64 v53 = 0;
    s32 result = 0;
    s32 v55 = 0;
    u64 v56 = 0;
    s32 v57 = 0;

  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, -1, nullptr);
  v2 = (s8)a1[52];
  if ( v2 == 5 || v2 == 9 )
    disp_sprite(0, 378, 541, 0xFFFFFFFF, 18, 6, nullptr);
  else
    disp_sprite(0, 368, 541, 0xFFFFFFFF, 18, 6, nullptr);
  disp_basic_status(P(a1), 0, -10);
  v3 = (s8)a1[377];
  v4 = (s8)a1[379];
  b_get_status( P((u8*)&v70), mem<u32>((u32)((gc<u8>(0x804A2CAC))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])))));
  v58[0] = v70;
  v58[1] = v71;
  v58[2] = v72;
  v58[3] = v73;
  v58[4] = v74;
  v58[5] = v75;
  v58[6] = v76;
  v58[7] = v77;
  v58[8] = v78;
  v59 = v79;
  v60 = v80;
  v61 = v81;
  v62 = v82;
  v63 = v83;
  v64 = v84;
  v65 = v85;
  v66 = v86;
  v67 = v87;
  v68 = v88;
  v69 = v89;
  v5 = a1[54];
  if ( v5 != 1 )
  {
    if ( !v5 && !a1[55] )
      a1[54] = 1;
LABEL_86:
    v15 = at<u32>(a1, 8);
    if ( v15 > 0 )
      at<u32>(a1, 8) = P(v15 - 1);
    goto LABEL_88;
  }
  if ( !a1[1] )
  {
    if ( (g_pad[0].trig & 0x800) != 0 )
    {
      a1[1] = 100;
      at<u16>(a1, 40) = 2;
    }
    else
    {
      if ( a1[381] == 1 )
      {
        if ( (g_pad[0].trig & 0x100) != 0 )
        {
          at<u16>(a1, 40) = 4;
          v9 = P((gc<u8>(0x804A3328) + 2 * (2 * (s8)a1[377] + 2 * (s8)a1[379])));
          if ( mem<u8>(reinterpret_cast<u8*>(v9) + 2) + mem<u8>(reinterpret_cast<u8*>(v9) + 3) >= 1 )
            sw_equip(P(a1), 2);
          else
            sw_equip_remove(P(a1), 2);
          b_get_status( P((u8*)&v70), mem<u32>((u32)((gc<u8>(0x804A2CAC))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])))));
          v10 = v72;
          mem<u32>((u32)((gc<u8>(0x804A2CB4))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])))) = v71;
          mem<u32>((u32)((gc<u8>(0x804A2CBC))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])))) = v10;
          v11 = 212 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58]));
          v12 = mem<u32>((char*)(gc<u8>(0x804A2CBC)) + v11);
          if ( mem<u32>((char*)(gc<u8>(0x804A2CB4)) + v11) > v12 )
            mem<u32>((u32)((gc<u8>(0x804A2CB4))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])))) = v12;
        }
        else if ( (g_pad[0].trig & 0x200) != 0 )
        {
          a1[381] = 0;
          at<u16>(a1, 40) = 2;
        }
        else if ( (g_pad[0].trig & 0x400) == 0 )
        {
          if ( (g_pad[0].trig & 0x10) != 0 )
          {
            a1[381] = 3;
            a1[57] = 1;
            a1[71] = 0;
            at<u16>(a1, 32) = -260;
            at<u16>(a1, 40) = 1;
          }
          else if ( (g_pad[0].repeat & 8) != 0 )
          {
            if ( (--a1[377] & 0x80u) != 0 )
            {
              a1[377] = 0;
              if ( (--a1[379] & 0x80u) == 0 )
              {
                a1[377] = 0;
              }
              else
              {
                a1[379] = 90;
                a1[377] = 9;
              }
            }
            if ( v3 != (s8)a1[377] )
              at<u16>(a1, 40) = 0;
            if ( v4 != (s8)a1[379] )
              at<u16>(a1, 40) = 0;
          }
          else if ( (g_pad[0].repeat & 4) != 0 )
          {
            if ( (s8)++a1[377] > 9 )
            {
              a1[377] = 9;
              if ( (s8)++a1[379] <= 90 )
              {
                a1[377] = 9;
              }
              else
              {
                a1[379] = 0;
                a1[377] = 0;
              }
            }
            if ( v3 != (s8)a1[377] )
              at<u16>(a1, 40) = 0;
            if ( v4 != (s8)a1[379] )
              at<u16>(a1, 40) = 0;
          }
          else if ( (&G<s16>(0x8047858C))[0] && !at<u32>(a1, 8) )
          {
            if ( (u16)(g_pad[0].cstickAngle + 0x2000) >> 14 == 2 )
            {
              a1[379] += 10;
              if ( (s8)a1[379] > 90 )
              {
                a1[379] = 90;
                a1[377] = 9;
              }
            }
            else if ( !((u16)(g_pad[0].cstickAngle + 0x2000) >> 14) )
            {
              a1[379] -= 10;
              if ( (a1[379] & 0x80u) != 0 )
              {
                a1[379] = 0;
                a1[377] = 0;
              }
            }
            at<u32>(a1, 8) = 10;
          }
        }
        if ( v3 != (s8)a1[377] )
          at<u16>(a1, 40) = 0;
        if ( v4 != (s8)a1[379] )
          at<u16>(a1, 40) = 0;
      }
      else if ( a1[381] )
      {
        sw_sort_control(P(a1), (s8)a1[52], 90);
      }
      else if ( (g_pad[0].trig & 0x100) != 0 )
      {
        a1[381] = 1;
        at<u16>(a1, 40) = 1;
      }
      else if ( (g_pad[0].trig & 0x200) != 0 )
      {
        a1[55] = -1;
        a1[56] = -1;
        at<u32>(a1, 8) = 0;
        at<u16>(a1, 40) = 2;
        a1[54] = 0;
      }
      else if ( (g_pad[0].trig & 0x400) != 0 )
      {
        at<u16>(a1, 40) = 5;
        sw_equip_remove(P(a1), 2);
        b_get_status( P((u8*)&v70), mem<u32>((u32)((gc<u8>(0x804A2CAC))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])))));
        v6 = v72;
        mem<u32>((u32)((gc<u8>(0x804A2CB4))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])))) = v71;
        mem<u32>((u32)((gc<u8>(0x804A2CBC))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])))) = v6;
        v7 = 212 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58]));
        v8 = mem<u32>((char*)(gc<u8>(0x804A2CBC)) + v7);
        if ( mem<u32>((char*)(gc<u8>(0x804A2CB4)) + v7) > v8 )
          mem<u32>((u32)((gc<u8>(0x804A2CB4))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])))) = v8;
      }
      else if ( (g_pad[0].repeat & 8) != 0 )
      {
        if ( (--a1[376] & 0x80u) != 0 )
          a1[376] = loword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])) + 833))) - 1;
        at<u16>(a1, 40) = 0;
      }
      else if ( (g_pad[0].repeat & 4) != 0 )
      {
        if ( (s8)++a1[376] > (s16)(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])) + 833))) - 1 )
          a1[376] = 0;
        at<u16>(a1, 40) = 0;
      }
      if ( (g_pad[0].repeat & 1) != 0 && ((v13 = (s8)a1[381], v13 == 1) || v13 == 4) )
      {
        a1[379] -= 10;
        if ( (a1[379] & 0x80u) != 0 )
        {
          a1[379] = 0;
          a1[377] = 0;
        }
      }
      else if ( (g_pad[0].repeat & 2) != 0 )
      {
        v14 = (s8)a1[381];
        if ( v14 == 1 || v14 == 4 )
        {
          a1[379] += 10;
          if ( (s8)a1[379] > 90 )
          {
            a1[379] = 90;
            a1[377] = 9;
          }
        }
      }
      if ( v3 != (s8)a1[377] )
        at<u16>(a1, 40) = 0;
      if ( v4 != (s8)a1[379] )
        at<u16>(a1, 40) = 0;
    }
    goto LABEL_86;
  }
LABEL_88:
  if ( a1[381] )
    sw_disp_cursor(P(a1), 27, 27, 3, 630);
  else
    sw_disp_cursor(P(a1), 27, 27, 3, 589);
  v16 = (s8)a1[56];
  if ( v16 == 1 )
  {
    at<u16>(a1, 26) -= 30;
    if ( at<s16>(a1, 26) < mem<s16>(gc<u8>(0x80311F9C)) )
    {
      at<u16>(a1, 26) = P(mem<s16>(gc<u8>(0x80311F9C)));
      a1[56] = 0;
    }
  }
  else if ( v16 == -1 )
  {
    at<u16>(a1, 26) += 30;
    if ( at<s16>(a1, 26) > mem<s16>(gc<u8>(0x80311F9E)) )
    {
      at<u16>(a1, 26) = P(mem<s16>(gc<u8>(0x80311F9E)));
      a1[56] = 1;
      if ( (s8)a1[1] >= 100 )
        a1[56] = 0;
      a1[7] = 0;
    }
  }
  sw_leftwin_move(P(a1), 3, 12, 0);
  sw_sortwin_move(P(a1), 3);
  disp_sprite2(at<u16>(a1, 28), 194, P((gc<u8>(0x80311DD8))), 0xFFFFFFFF, 18, 5);
  disp_sprite2(at<u16>(a1, 26), 66, P((gc<u8>(0x80311DF0))), 0xFFFFFFFF, 18, 5);
  v17 = (s8)a1[379];
  v18 = 2 * v17;
  v19 = 79;
  v20 = (~(((s8)a1[381] - 1) | (1 - (s8)a1[381])) >> 31) & 0xFFFFFFFC;
  for ( i = 80; ; i += 27 )
  {
    v26 = (s8)a1[379];
    if ( v17 >= v26 + 10 )
      break;
    v22 = P((gc<u8>(0x804A3328) + 2 * (v18)));
    v23 = b_fm_equip_check( mem<s16>(gc<u8>(0x804A3328) + 2 * (v18)), mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[58] + 1) + 787)));
    if ( hibyte(mem<s16>(gc<u8>(0x804A3328) + 2 * (v18 + 1))) && v23 )
      v24 = 0;
    else
      v24 = 7;
    if ( hibyte(mem<s16>(gc<u8>(0x804A3328) + 2 * (v18 + 1))) + mem<u8>(reinterpret_cast<u8*>(v22) + 3) > 0 )
    {
      disp_dic(at<u16>(a1, 26) + 8, v19, 5, mem<u16>(v22), v24, 255, 4);
      str__FPce = P((char*)make_str("%2d", mem<u8>(reinterpret_cast<u8*>(v22) + 2)));
      print_number_font(at<u16>(a1, 26) + 232, i, P(str__FPce), v24, 4);
    }
    if ( v17 == at<s16>(a1, 42) + at<s16>(a1, 44) && (s8)a1[72] > -1 )
      disp_sprite(325, v19, 630, 0xFFFFu, 18, 2, nullptr);
    v18 += 2;
    ++v17;
    v19 += 27;
  }
  v90 = v26 ^ 0x80000000;
  v27 = at<u16>(a1, 26);
  v91 = v26 ^ 0x80000000;
  v93 = (s32)(f32)((f32)((f32)((f64)(s32)(v26)) / 5.0f) + (f32)((f32)((f32)((f64)(s32)(v26)) * 2.27f) + 80.0f));
  v94 = (s32)(f32)(22.7f + (f32)((f32)((f32)((f64)(s32)(v26)) / 5.0f) + (f32)((f32)((f32)((f64)(s32)(v26)) * 2.27f) + 80.0f)));
  disp_panel(v27 + 280, v93, v27 + 287, (s16)(v94), 0xC1C1C1FF, 18, 3);
  v28 = 0;
  v29 = 8;
  v30 = 0;
  v31 = 0;
  do
  {
    v32 = v30;
    v33 = P((gc<u8>(0x804A3328) + 2 * (v31)));
    v34 = v29 - v30;
    if ( v30 >= v29 )
    {
LABEL_116:
      v35 = 0;
    }
    else
    {
      while ( mem<u8>(reinterpret_cast<u8*>(v33) + 2) + mem<u8>(reinterpret_cast<u8*>(v33) + 3) <= 0 )
      {
        v33 += 2;
        ++v32;
        if ( !--v34 )
          goto LABEL_116;
      }
      v35 = 1;
    }
    if ( v35 == 1 )
    {
      v94 = v28 ^ 0x80000000;
      v36 = at<u16>(a1, 26);
      v93 = (s32)(f32)((f32)((f32)((f64)(s32)(v28)) * 24.7f) + 80.0f);
      v91 = (s32)(f32)(22.7f + (f32)((f32)((f32)((f64)(s32)(v28)) * 24.7f) + 80.0f));
      disp_panel(v36 + 280, v93, v36 + 287, (s16)(v91), 0xC94A00FF, 18, 4);
    }
    ++v28;
    v31 += 20;
    v29 += 10;
    v30 += 10;
  }
  while ( v28 < 10 );
  if ( v79 == 1 )
  {
    v37 = 1;
  }
  else if ( v79 == 2 )
  {
    v37 = 2;
  }
  else
  {
    v37 = 0;
  }
  v38 = 0;
  v39 = 224;
  v40 = 0;
  v41 = 229;
  v42 = 232;
  v43 = 231;
  do
  {
    v44 = P(&(&g_frameCount)[53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[58] + 1)]);
    v45 = mem<s16>((char*)v44 + v40 + 3336);
    if ( (s16)v45 <= 0 )
    {
      if ( v38 >= mem<s16>(reinterpret_cast<u8*>(v44) + 3334) )
        disp_sprite(at<u16>(a1, 28) + 8, v39, 616, 0xFFFFFFFF, 18, 4, nullptr);
    }
    else
    {
      disp_dic(at<u16>(a1, 28) + 12, v39, 5, v45, v37, 255, 4);
      v46 = mem<s16>((char*)&(&g_frameCount)[53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[58] + 1) + 834] + v40);
      if ( v46 == 67 )
      {
        sw_disp_spkazu(P(a1), 10, at<s16>(a1, 28) + 242, v41, 2, -v37);
        disp_sprite(at<u16>(a1, 28) + 232, v42, 107, 0xFFFFFFFF, 18, 4, nullptr);
      }
      else if ( v46 == 68 )
      {
        sw_disp_spkazu(P(a1), 20, at<s16>(a1, 28) + 242, v41, 2, -v37);
        disp_sprite(at<u16>(a1, 28) + 232, v42, 107, 0xFFFFFFFF, 18, 4, nullptr);
      }
      else if ( (u16)(v46 - 84) <= 1u || v46 == 86 )
      {
        disp_sprite(at<u16>(a1, 28) + 243, v43, 107, 0xFFFFFFFF, 18, 4, nullptr);
        disp_sprite(at<u16>(a1, 28) + 256, v43, 107, 0xFFFFFFFF, 18, 4, nullptr);
      }
      else
      {
        fm_sin__Fi = b_get_fm_sin(v46);
        sw_disp_spkazu(P(a1), fm_sin__Fi, at<s16>(a1, 28) + 242, v41, 2, -v37);
      }
    }
    ++v38;
    v39 += 27;
    v41 += 27;
    v42 += 27;
    v43 += 27;
    v40 += 2;
  }
  while ( v38 < 4 );
  v48 = name2id("subgamen");
  disp_mes2(at<u16>(a1, 28) + 192, 199, v48, 21, v37, 255, 4, 24, 24);
  v49 = name2id("subgamen");
  disp_mes2(at<u16>(a1, 28) + 12, 336, v49, 22, v37, 255, 4, 24, 24);
  v50 = 0;
  v51 = 1;
  if ( a1[52] == 3 && a1[381] == 1 )
    v51 = b_fm_equip_check( hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * ((s8)a1[379] + 1202 + (s8)a1[377]))), mem<u32>((u32)((gc<u8>(0x804A2CAC))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58]))))) == 0;
  if ( a1[381] && !v51 )
  {
    b_get_status_fm_change( P((u8*)v58), mem<u32>((u32)((gc<u8>(0x804A2CAC))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])))), (s8)a1[376], mem<s16>(gc<u8>(0x804A3328) + 2 * (2 * (s8)a1[377] + 2 * (s8)a1[379])));
    v55 = mem<u32>((u32)((gc<u8>(0x804A2D70))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58]))));
    if ( v55 == v60 )
    {
      v50 = 20;
    }
    else if ( v55 <= v60 )
    {
      if ( v55 < v60 )
        v50 = 19;
    }
    else
    {
      v50 = 18;
    }
    if ( v80 == v60 )
    {
      v20 = 0;
    }
    else if ( v80 <= v60 )
    {
      if ( v80 < v60 )
        v20 = -2;
    }
    else
    {
      v20 = -4;
    }
    v56 = name2id("subgamen");
    disp_mes(at<u16>(a1, 28) + 214, 335, v56, v50, v37, 255, 4);
    sw_disp_spkazu( P(a1), mem<u32>((u32)((gc<u8>(0x804A2D70))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])))), at<s16>(a1, 28) + 182, 339, 2, 0);
    result = sw_disp_spkazu(P(a1), v60, at<s16>(a1, 28) + 229, 339, 3, v20);
  }
  else
  {
    v52 = mem<u32>((u32)((gc<u8>(0x804A2D70))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58]))));
    if ( v52 == v80 )
    {
      v50 = 20;
    }
    else if ( v52 <= v80 )
    {
      if ( v52 < v80 )
        v50 = 19;
    }
    else
    {
      v50 = 18;
    }
    v53 = name2id("subgamen");
    disp_mes(at<u16>(a1, 28) + 214, 335, v53, v50, v37, 255, 4);
    sw_disp_spkazu( P(a1), mem<u32>((u32)((gc<u8>(0x804A2D70))) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])))), at<s16>(a1, 28) + 182, 339, 2, -v37);
    result = sw_disp_spkazu(P(a1), v80, at<s16>(a1, 28) + 229, 339, 3, -v37);
  }
  if ( a1[381] )
    v57 = v59;
  else
    v57 = v79;
  if ( v57 == 1 )
    { disp_sprite(at<u16>(a1, 28) + 107, 321, 562, 0xFFFFFFFF, 18, 4, nullptr); return 0; }
  if ( v57 == 2 )
    { disp_sprite(at<u16>(a1, 28) + 107, 321, 561, 0xFFFFFFFF, 18, 4, nullptr); return 0; }
  return result;
}

// 800AA520 subwin_weapon_menu__FP12COCKPIT_WORK
s32 subwin_weapon_menu(u8* a1) {
    alignas(8) u8 frame_[608] = {};  // original stack layout
    u32 (&v65)[120] = *reinterpret_cast<u32 (*)[120]>(frame_ + 8);
    f64& v66 = *reinterpret_cast<f64*>(frame_ + 488);
    f64& v67 = *reinterpret_cast<f64*>(frame_ + 496);
    s32& v69 = *reinterpret_cast<s32*>(frame_ + 508);
    f64& v70 = *reinterpret_cast<f64*>(frame_ + 512);
    u8* v1 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    u16* v11 = nullptr;
    u32* v12 = nullptr;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    u32* v16 = nullptr;
    s32* v17 = nullptr;
    char v18 = 0;
    char v19 = 0;
    s32 i = 0;
    s16 v21 = 0;
    s32 v22 = 0;
    char* v23 = nullptr;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s16 v29 = 0;
    s16 v30 = 0;
    s32 v31 = 0;
    u16* v32 = nullptr;
    s32 v33 = 0;
    s32 v34 = 0;
    char* str__FPce = nullptr;
    s32 v36 = 0;
    s16 v37 = 0;
    s32* v38 = nullptr;
    s16 j = 0;
    s32 v40 = 0;
    s16 v41 = 0;
    char* v42 = nullptr;
    s8 v43 = 0;
    f64 v44 = 0;
    s16 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    f64 v48 = 0;
    s16 v49 = 0;
    s32 v50 = 0;
    s32 v51 = 0;
    s32 v52 = 0;
    f64 v53 = 0;
    s32 v54 = 0;
    s32 v55 = 0;
    u8* v56 = nullptr;
    s32 v57 = 0;
    s32 v58 = 0;
    s16 v59 = 0;
    s32 v60 = 0;
    s32 result = 0;
    s32 v62 = 0;

  v5 = 0;
  v6 = a1[376];
  v7 = a1[377];
  v8 = a1[379];
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, -1, nullptr);
  v9 = (s8)a1[52];
  if ( v9 == 5 || v9 == 9 )
    disp_sprite(0, 378, 541, 0xFFFFFFFF, 18, 6, nullptr);
  else
    disp_sprite(0, 368, 541, 0xFFFFFFFF, 18, 6, nullptr);
  v10 = 40;
  if ( !a1[376] )
    v10 = 20;
  v11 = P((u16*)v65);
  v12 = P(v65);
  v13 = 0;
  v14 = 15;
  do
  {
    v15 = 0;
    mem<u8>(reinterpret_cast<u8*>(v12) + 3) = 0;
    mem<u8>(reinterpret_cast<u8*>(v12) + 2) = 0;
    mem<u16>(v12) = 0;
    mem<u8>(reinterpret_cast<u8*>(v12) + 7) = 0;
    mem<u8>(reinterpret_cast<u8*>(v12) + 6) = 0;
    mem<u16>(reinterpret_cast<u8*>(v12) + 4) = 0;
    mem<u8>(reinterpret_cast<u8*>(v12) + 11) = 0;
    mem<u8>(reinterpret_cast<u8*>(v12) + 10) = 0;
    mem<u16>(reinterpret_cast<u8*>(v12) + 8) = 0;
    mem<u8>(reinterpret_cast<u8*>(v12) + 15) = 0;
    mem<u8>(reinterpret_cast<u8*>(v12) + 14) = 0;
    mem<u16>(reinterpret_cast<u8*>(v12) + 12) = 0;
    mem<u8>(reinterpret_cast<u8*>(v12) + 19) = 0;
    mem<u8>(reinterpret_cast<u8*>(v12) + 18) = 0;
    mem<u16>(reinterpret_cast<u8*>(v12) + 16) = 0;
    mem<u8>(reinterpret_cast<u8*>(v12) + 23) = 0;
    mem<u8>(reinterpret_cast<u8*>(v12) + 22) = 0;
    mem<u16>(reinterpret_cast<u8*>(v12) + 20) = 0;
    mem<u8>(reinterpret_cast<u8*>(v12) + 27) = 0;
    mem<u8>(reinterpret_cast<u8*>(v12) + 26) = 0;
    mem<u16>(reinterpret_cast<u8*>(v12) + 24) = 0;
    mem<u8>(reinterpret_cast<u8*>(v12) + 31) = 0;
    mem<u8>(reinterpret_cast<u8*>(v12) + 30) = 0;
    mem<u16>(reinterpret_cast<u8*>(v12) + 28) = 0;
    v12 += 8;
    --v14;
  }
  while ( v14 );
  v16 = P(v65);
  v17 = P(&g_frameCount);
  do
  {
    if ( b_wep_equip_check( mem<u16>(reinterpret_cast<u8*>(v17) + 5208), mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[58] + 1) + 787))) == 1 && mem<u8>(reinterpret_cast<u8*>(v17) + 5210) + mem<u8>(reinterpret_cast<u8*>(v17) + 5211) > 0 )
    {
      ++v13;
      v18 = mem<u8>(reinterpret_cast<u8*>(v17) + 5210);
      mem<u16>(v16) = mem<u16>(reinterpret_cast<u8*>(v17) + 5208);
      v19 = mem<u8>(reinterpret_cast<u8*>(v17) + 5211);
      mem<u8>(reinterpret_cast<u8*>(v16) + 2) = P(v18);
      *((u8*)v16++ + 3) = v19;
    }
    ++v15;
    ++v17;
  }
  while ( v15 < 120 );
  for ( i = 0; i < v13; ++i )
  {
    if ( b_wep_equip_check(mem<u16>(v11), mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[58] + 1) + 787))) == 1 )
      ++v5;
    v11 += 2;
  }
  v21 = 50;
  if ( !a1[376] )
    v21 = 120;
  v22 = a1[54];
  if ( v22 == 1 )
  {
    if ( !a1[1] )
    {
      if ( (g_pad[0].trig & 0x800) != 0 )
      {
        a1[1] = 100;
        at<u16>(a1, 40) = 2;
      }
      if ( a1[381] == 1 )
      {
        if ( (g_pad[0].trig & 0x100) != 0 )
        {
          if ( a1[376] )
          {
            at<u16>(a1, 40) = 4;
            v23 = P((char*)(gc<u8>(0x804A3698)) + 4 * (s8)a1[377] + 4 * (s8)a1[379]);
            if ( (u8)v23[2] + (u8)v23[3] >= 1 )
              sw_equip(P(a1), 1);
            else
              sw_equip_remove(P(a1), 1);
          }
          else
          {
            at<u16>(a1, 40) = 4;
            sw_equip(P(a1), 0);
          }
        }
        else if ( (g_pad[0].trig & 0x200) != 0 )
        {
          a1[381] = 0;
          at<u16>(a1, 40) = 2;
        }
        else if ( (g_pad[0].trig & 0x10) != 0 )
        {
          if ( a1[376] )
          {
            a1[381] = 3;
            a1[57] = 1;
            a1[71] = 0;
            at<u16>(a1, 32) = -260;
            at<u16>(a1, 40) = 1;
          }
        }
        else if ( (g_pad[0].repeat & 8) != 0 )
        {
          if ( (--a1[377] & 0x80u) != 0 )
          {
            if ( (--a1[379] & 0x80u) == 0 )
            {
              a1[377] = 0;
            }
            else
            {
              a1[379] = v10;
              a1[377] = 9;
            }
          }
        }
        else if ( (g_pad[0].repeat & 4) != 0 && (s8)++a1[377] > 9 )
        {
          if ( (s8)++a1[379] <= v10 )
          {
            a1[377] = 9;
          }
          else
          {
            a1[379] = 0;
            a1[377] = 0;
          }
        }
        if ( v7 != a1[377] )
          at<u16>(a1, 40) = 0;
        if ( v8 != a1[379] )
          at<u16>(a1, 40) = 0;
      }
      else if ( a1[381] )
      {
        sw_sort_control(P(a1), (s8)a1[52], v21 - 10);
      }
      else if ( (g_pad[0].trig & 0x100) != 0 )
      {
        a1[381] = 1;
        at<u16>(a1, 40) = 1;
      }
      else if ( (g_pad[0].trig & 0x200) != 0 )
      {
        a1[55] = -1;
        a1[56] = -1;
        at<u32>(a1, 8) = 0;
        at<u16>(a1, 40) = 2;
        a1[54] = 0;
      }
      else if ( (g_pad[0].trig & 0x400) != 0 )
      {
        if ( (s8)a1[376] > 0 )
        {
          at<u16>(a1, 40) = 4;
          sw_equip_remove(P(a1), 1);
        }
      }
      else if ( (g_pad[0].repeat & 8) != 0 )
      {
        if ( (--a1[376] & 0x80u) != 0 )
        {
          a1[376] = 2;
          a1[377] = 0;
          a1[379] = 0;
        }
        if ( !a1[376] )
        {
          a1[377] = 0;
          a1[379] = 0;
        }
        if ( v6 != a1[376] )
          at<u16>(a1, 40) = 0;
      }
      else if ( (g_pad[0].repeat & 4) != 0 )
      {
        if ( ++a1[376] == 1 )
        {
          a1[377] = 0;
          a1[379] = 0;
        }
        if ( (s8)a1[376] > 2 )
        {
          a1[376] = 0;
          a1[377] = 0;
          a1[379] = 0;
        }
        at<u16>(a1, 40) = 0;
      }
      v24 = (s8)a1[381];
      if ( v24 < 3 && (&G<s16>(0x8047858C))[0] && !at<u32>(a1, 8) && v24 == 1 )
      {
        if ( (u16)(g_pad[0].cstickAngle + 0x2000) >> 14 == 2 )
        {
          a1[379] += 10;
          if ( (s8)a1[379] > v10 )
          {
            a1[379] = v10;
            a1[377] = 9;
            a1[72] = 9;
            a1[71] = 9;
          }
        }
        else if ( !((u16)(g_pad[0].cstickAngle + 0x2000) >> 14) )
        {
          a1[379] -= 10;
          if ( (a1[379] & 0x80u) != 0 )
          {
            a1[379] = 0;
            a1[377] = 0;
            a1[72] = 0;
            a1[71] = 0;
          }
        }
        at<u32>(a1, 8) = 10;
        if ( v7 != a1[377] )
          at<u16>(a1, 40) = 0;
        if ( v8 != a1[379] )
          at<u16>(a1, 40) = 0;
      }
      if ( (g_pad[0].repeat & 1) != 0 && ((v25 = (s8)a1[381], v25 == 1) || v25 == 4) )
      {
        a1[379] -= 10;
        if ( (a1[379] & 0x80u) != 0 )
        {
          a1[379] = 0;
          a1[377] = 0;
        }
      }
      else if ( (g_pad[0].repeat & 2) != 0 )
      {
        v26 = (s8)a1[381];
        if ( v26 == 1 || v26 == 4 )
        {
          a1[379] += 10;
          if ( (s8)a1[379] > v10 )
          {
            a1[379] = v10;
            a1[377] = 9;
          }
        }
      }
      if ( v7 != a1[377] )
        at<u16>(a1, 40) = 0;
      if ( v8 != a1[379] )
        at<u16>(a1, 40) = 0;
    }
  }
  else if ( !v22 && !a1[55] )
  {
    a1[54] = 1;
  }
  v27 = at<u32>(a1, 8);
  if ( v27 > 0 )
    at<u32>(a1, 8) = P(v27 - 1);
  sw_disp_cursor(P(a1), 47, 27, 2, 630);
  v28 = (s8)a1[56];
  if ( v28 == 1 )
  {
    at<u16>(a1, 26) -= 30;
    if ( at<s16>(a1, 26) < mem<s16>(gc<u8>(0x80311F90)) )
    {
      at<u16>(a1, 26) = P(mem<s16>(gc<u8>(0x80311F90)));
      a1[56] = 0;
    }
  }
  else if ( v28 == -1 )
  {
    at<u16>(a1, 26) += 30;
    if ( at<s16>(a1, 26) > mem<s16>(gc<u8>(0x80311F92)) )
    {
      at<u16>(a1, 26) = P(mem<s16>(gc<u8>(0x80311F92)));
      a1[56] = 1;
      if ( (s8)a1[1] >= 100 )
        a1[56] = 0;
      a1[7] = 0;
    }
  }
  sw_leftwin_move(P(a1), 2, 12, 0);
  sw_sortwin_move(P(a1), 2);
  disp_sprite2(at<u16>(a1, 28), 210, P((gc<u8>(0x80311D70))), 0xFFFFFFFF, 18, 5);
  disp_sprite(at<u16>(a1, 26), 66, 614, 0xFFFFFFFF, 18, 5, nullptr);
  disp_sprite(at<u16>(a1, 26) + 20, 56, 577 - (a1[376] == 0), 0xFFFFFFFF, 18, 4, nullptr);
  v29 = 78;
  v30 = 79;
  v31 = (s8)a1[379];
  v32 = P((u16*)&v65[v31]);
  while ( 1 )
  {
    v36 = (s8)a1[379];
    if ( v31 >= v36 + 10 )
      break;
    if ( v31 < v13 && !a1[376] )
    {
      v33 = mem<u8>(reinterpret_cast<u8*>(v32) + 2);
      v34 = ~((-v33 | v33) >> 31) & 7;
      if ( v33 + mem<u8>(reinterpret_cast<u8*>(v32) + 3) > 0 )
      {
        disp_dic(at<u16>(a1, 26) + 8, v29, 4, mem<u16>(v32), (s16)v34, 255, 4);
        str__FPce = P((char*)make_str("%2d", mem<u8>(reinterpret_cast<u8*>(v32) + 2)));
        print_number_font(at<u16>(a1, 26) + 233, v30, P(str__FPce), v34, 4);
      }
    }
    v32 += 2;
    ++v31;
    v29 += 27;
    v30 += 27;
  }
  v37 = 78;
  v38 = P(&(&g_frameCount)[v36]);
  for ( j = 79; ; j += 27 )
  {
    v43 = a1[379];
    if ( v36 >= v43 + 10 )
      break;
    if ( a1[376] )
    {
      v40 = b_sub_wep_equip_check( mem<u16>(reinterpret_cast<u8*>(v38) + 5688), mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[58] + 1) + 787)));
      if ( mem<u8>(reinterpret_cast<u8*>(v38) + 5690) && v40 )
        v41 = 0;
      else
        v41 = 7;
      if ( mem<u8>(reinterpret_cast<u8*>(v38) + 5690) + mem<u8>(reinterpret_cast<u8*>(v38) + 5691) > 0 )
      {
        disp_dic(at<u16>(a1, 26) + 8, v37, 11, mem<u16>(reinterpret_cast<u8*>(v38) + 5688), v41, 255, 4);
        v42 = P((char*)make_str("%2d", mem<u8>(reinterpret_cast<u8*>(v38) + 5690)));
        print_number_font(at<u16>(a1, 26) + 233, j, P(v42), v41, 4);
      }
    }
    if ( v36 == at<s16>(a1, 42) + at<s16>(a1, 44) && (s8)a1[72] > -1 )
      disp_sprite(325, v37, 630, 0xFFFFu, 18, 2, nullptr);
    ++v38;
    ++v36;
    v37 += 27;
  }
  v44 = 0.0f;
  if ( a1[376] )
  {
    if ( (u32)(s8)a1[376] <= 2 )
    {
      v44 = 47.4f;
      v1 = P((gc<u8>(0x804A3698)));
    }
  }
  else
  {
    v44 = 80.333336f;
    v1 = P((gc<u8>(0x804A34B8)));
  }
  v45 = at<u16>(a1, 26);
  v66 = v43 ^ 0x80000000;
  v67 = (v43 ^ 0x80000000);
  v69 = (s32)(f32)((f32)((f32)((f64)(s32)(v43)) / 5.0f) + (f32)((f32)((f32)((f64)(s32)(((v43 ^ 0x80000000)) ^ 0x80000000)) * (f32)((f32)v44 / 10.0f)) + 81.0f));
  v70 = (s32)(f32)((f32)v44 + (f32)((f32)((f32)((f64)(s32)(v43)) / 5.0f) + (f32)((f32)((f32)((f64)(s32)(((v43 ^ 0x80000000)) ^ 0x80000000)) * (f32)((f32)v44 / 10.0f)) + 81.0f)));
  disp_panel(v45 + 280, v69, v45 + 287, (s16)(v70), 0xC1C1C1FF, 18, 3);
  if ( a1[376] )
  {
    v50 = 0;
    v51 = 0;
    v52 = 8;
    v53 = (f32)(2.0f + (f32)v44);
    v54 = 0;
    do
    {
      v55 = v51;
      v56 = P(&v1[v54]);
      v57 = v52 - v51;
      if ( v51 >= v52 )
      {
LABEL_149:
        v58 = 0;
      }
      else
      {
        while ( (u8)v56[2] + (u8)v56[3] <= 0 )
        {
          v56 += 4;
          ++v55;
          if ( !--v57 )
            goto LABEL_149;
        }
        v58 = 1;
      }
      if ( v58 == 1 )
      {
        v70 = v50 ^ 0x80000000;
        v59 = at<u16>(a1, 26);
        v69 = (s32)(f32)((f32)((f32)((f64)(s32)(v50)) * (f32)v53) + 81.0f);
        v67 = (s32)(f32)((f32)v44 + (f32)((f32)((f32)((f64)(s32)(v50)) * (f32)v53) + 81.0f));
        disp_panel(v59 + 280, v69, v59 + 287, (s16)(v67), 0xC94A00FF, 18, 4);
      }
      ++v50;
      v54 += 40;
      v52 += 10;
      v51 += 10;
    }
    while ( v50 < 5 );
  }
  else
  {
    v46 = 0;
    v47 = 0;
    v48 = (f32)(2.0f + (f32)v44);
    do
    {
      if ( v5 > v47 )
      {
        v70 = v46 ^ 0x80000000;
        v49 = at<u16>(a1, 26);
        v69 = (s32)(f32)((f32)((f32)((f64)(s32)(v46)) * (f32)v48) + 81.0f);
        v67 = (s32)(f32)((f32)v44 + (f32)((f32)((f32)((f64)(s32)(v46)) * (f32)v48) + 81.0f));
        disp_panel(v49 + 280, v69, v49 + 287, (s16)(v67), 0xC94A00FF, 18, 4);
      }
      ++v46;
      v47 += 10;
    }
    while ( v46 < 3 );
  }
  disp_basic_status(P(a1), 0, 0);
  disp_dic( at<u16>(a1, 28) + 12, 233, 4, shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])) + 832))), 0, 255, 4);
  v60 = (s16)(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58])) + 832)));
  if ( (s16)v60 > 0 )
    disp_dic(at<u16>(a1, 28) + 12, 279, 11, v60, 0, 255, 4);
  result = (s32)&(&g_frameCount)[53 * mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[58]))];
  v62 = mem<s16>(result + 3332);
  if ( (s16)v62 > 0 )
    disp_dic(at<u16>(a1, 28) + 12, 326, 11, v62, 0, 255, 4);
  return result;
}

// 800AB3D0 subwin_subtank_menu__FP12COCKPIT_WORK
s32 subwin_subtank_menu(u8* a1) {
    alignas(8) u8 frame_[176] = {};  // original stack layout
    u32 (&v48)[6] = *reinterpret_cast<u32 (*)[6]>(frame_ + 8);
    s64& v49 = *reinterpret_cast<s64*>(frame_ + 32);
    s32& v51 = *reinterpret_cast<s32*>(frame_ + 44);
    s64& v52 = *reinterpret_cast<s64*>(frame_ + 48);
    s16 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s16 v11 = 0;
    u64 v12 = 0;
    f64 v13 = 0;
    s64 v14 = 0;
    f64 v15 = 0;
    s64 v16 = 0;
    s32 v17 = 0;
    s16 v18 = 0;
    u32 v19 = 0;
    f64 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    f64 v23 = 0;
    s16 v24 = 0;
    f64 v25 = 0;
    s16 v26 = 0;
    f64 v27 = 0;
    f64 v28 = 0;
    f64 v29 = 0;
    s16 v30 = 0;
    s16 v31 = 0;
    s16 v32 = 0;
    s16 v33 = 0;
    s32 v34 = 0;
    s16 v35 = 0;
    s32 v36 = 0;
    u32 v37 = 0;
    s32 v38 = 0;
    s32 result = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;

  v7 = (s8)a1[58];
  v8 = a1[376];
  v9 = a1[377];
  v48[0] = mem<s32>(gc<u8>(0x802692C4));
  v48[1] = mem<s32>(gc<u8>(0x802692C8));
  v48[2] = mem<s32>(gc<u8>(0x802692CC));
  v48[3] = mem<s32>(gc<u8>(0x802692D0));
  v48[4] = mem<s32>(gc<u8>(0x802692D4));
  v48[5] = mem<s32>(gc<u8>(0x802692D8));
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, -1, nullptr);
  v10 = (s8)a1[52];
  if ( v10 == 5 || v10 == 9 )
    disp_sprite(0, 378, 541, 0xFFFFFFFF, 18, 6, nullptr);
  else
    disp_sprite(0, 368, 541, 0xFFFFFFFF, 18, 6, nullptr);
  sw_disp_cursor(P(a1), 28, 44, 0, 630);
  sw_leftwin_move(P(a1), 0, 12, 0);
  disp_sprite2(at<u16>(a1, 28), 64, P((gc<u8>(0x80311DC0))), 0xFFFFFFFF, 18, 5);
  v11 = 0;
  if ( g_language )
  {
    if ( g_language == 1 )
    {
      v11 = -22;
    }
    else if ( g_language == 2 )
    {
      v11 = -34;
    }
  }
  else
  {
    v11 = 0;
  }
  v12 = name2id("subgamen");
  disp_mes(at<u16>(a1, 28) + v11 + 220, 68, v12, 151, 0, 255, 4);
  if ( v7 )
  {
    v15 = 0.0f;
    v16 = mem<s16>(gc<u8>(0x804A329E));
    while ( 0.0f == v15 )
    {
      v52 = v16 ^ 0x80000000LL;
      v51 = (s32)(f32)((f32)((f32)(s32)(v16)) / 10.0f);
      v16 = v51;
      v49 = v16 ^ 0x80000000LL;
      if ( (f32)((f32)(s32)(v16)) < (f64)1.0f )
        v15 = 1.0f;
    }
    disp_sprite2(at<u16>(a1, 28), 304, P((gc<u8>(0x80311C20))), 0xFFFFFFFF, 18, 5);
    sw_disp_spkazu(P(a1), at<s16>(a1, 38), at<s16>(a1, 28) + 109, 309, 4, -100);
  }
  else
  {
    v13 = 0.0f;
    v14 = mem<s16>(gc<u8>(0x804A329E));
    while ( 0.0f == v13 )
    {
      v49 = v14 ^ 0x80000000LL;
      v51 = (s32)(f32)((f32)((f32)(s32)(v14)) / 10.0f);
      v14 = v51;
      v52 = v14 ^ 0x80000000LL;
      if ( (f32)((f32)(s32)(v14)) < (f64)1.0f )
        v13 = 1.0f;
    }
    disp_sprite2(mem<s16>(gc<u8>(0x80311F74) + 2 * (0)), 304, P((gc<u8>(0x80311C20))), 0xFFFFFFFF, 18, 5);
    sw_disp_spkazu(P(a1), at<s16>(a1, 38), mem<s16>(gc<u8>(0x80311F74) + 2 * (0)) + 109, 309, 4, -100);
  }
  v17 = at<s16>(a1, 38);
  v18 = at<u16>(a1, 28);
  v19 = -32513;
  v52 = v17 ^ 0x80000000;
  v20 = (f32)((f64)(s32)(v17));
  if ( (u16)v17 )
  {
    v21 = v17 / 100;
    if ( v17 % 100 > 0 )
      ++v21;
  }
  else
  {
    v21 = 0;
  }
  v22 = 100 * mem<u8>(gc<u8>(0x804A329C));
  if ( v17 > v22 >> 2 )
  {
    if ( v17 <= v22 / 2 )
      v19 = -9558529;
  }
  else
  {
    v19 = -16776961;
  }
  v23 = 100.0f;
  v24 = v18 + 7;
  v25 = 0.0f;
  v26 = 0;
  v27 = 275.0f;
  v28 = 20.0f;
  while ( v26 < v21 )
  {
    if ( (f32)((f32)v20 - (f32)v23) < v25 )
    {
      v29 = (f32)(0.2f * (f32)v20);
      if ( v29 < v25 )
        v29 = v25;
    }
    else
    {
      v29 = 20.0f;
    }
    v52 = (s32)(f32)((f32)v27 + (f32)((f32)v28 - (f32)v29));
    v51 = (s32)(f32)((f32)v29 + (f32)((f32)v27 + (f32)((f32)v28 - (f32)v29)));
    disp_panel(v24 + 4, v52, v24 + 20, v51, v19, 17, 3);
    v20 = (f32)((f32)v20 - (f32)v23);
    v24 += 26;
    ++v26;
  }
  v30 = 0;
  v31 = 0;
  while ( v30 < mem<u8>(gc<u8>(0x804A329C)) )
  {
    disp_sprite(at<u16>(a1, 28) + v31 + 7, 272, 608, 0xFFFFFFFF, 18, 4, nullptr);
    v31 += 26;
    ++v30;
  }
  v32 = 611;
  if ( mem<u8>(gc<u8>(0x804A329D)) > 0 )
  {
    if ( mem<u8>(gc<u8>(0x804A329D)) == 2 )
    {
      v32 = 610;
    }
    else if ( mem<u8>(gc<u8>(0x804A329D)) >= 2 )
    {
      if ( mem<u8>(gc<u8>(0x804A329D)) < 4 )
        v32 = 609;
    }
    else if ( mem<u8>(gc<u8>(0x804A329D)) >= 1 )
    {
      v32 = 611;
    }
    disp_sprite(at<u16>(a1, 28) + 26 * v30 + 7, 272, v32, 0xFFFFFFFF, 18, 4, nullptr);
  }
  v33 = 0;
  v34 = 1;
  v35 = 95;
  v36 = 98;
  while ( v33 < 6 )
  {
    v37 = b_waza_cost_sub_tank(v34);
    disp_dic( at<u16>(a1, 28) + 10, v35, 6, v34, ((((u64)(v37 >> 31) << 32 | (u32)(mem<s16>(gc<u8>(0x804A329E)))) - ((u64)((u32)mem<s16>(gc<u8>(0x804A329E)) >> 31) << 32 | (u32)(v37))) >> 32) & 7, 255, 4);
    v38 = b_waza_cost_sub_tank(v34);
    sw_disp_spkazu(P(a1), v38, at<s16>(a1, 28) + 252, v36, 3, -100);
    v35 += 28;
    v36 += 28;
    ++v33;
    ++v34;
  }
  result = subwin_char_data(P(a1));
  if ( !a1[1] && !a1[55] )
  {
    result = (s32)g_pad[0].held;
    if ( (g_pad[0].trig & 0x800) != 0 )
    {
      result = 100;
      a1[1] = 100;
      at<u16>(a1, 40) = 2;
    }
    else if ( (g_pad[0].trig & 0x100) != 0 )
    {
      if ( a1[381] )
      {
        result = b_waza_cost_sub_tank((s8)a1[376] + 1);
        v42 = result;
        if ( mem<s16>(gc<u8>(0x804A329E)) - result >= 0 )
        {
          result = b_waza_sub_gamen( (s8)a1[376] + 1, mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[377] + 1) + 787)));
          if ( result == 1 )
          {
            mem<s16>(gc<u8>(0x804A329E)) -= v42;
            result = (u32)((u64)(2290649225LL * v42) >> 32) >> 31;
            at<u16>(a1, 22) = P((s16)v42 / 30);
            if ( at<s16>(a1, 22) < 1 )
              at<u16>(a1, 22) = 1;
            at<u16>(a1, 40) = 10;
          }
          if ( mem<s16>(gc<u8>(0x804A329E)) < v42 )
            a1[381] = 0;
        }
      }
      else
      {
        result = (s32)v48;
        v40 = (s8)a1[376];
        if ( mem<s16>(gc<u8>(0x804A329E)) < v48[v40] )
        {
          at<u16>(a1, 40) = 3;
        }
        else
        {
          if ( v40 >= 3 )
          {
            a1[381] = 2;
            v41 = (s8)a1[52];
            if ( !a1[381] )
            {
              a1[376] = 0;
              a1[377] = 0;
              a1[378] = 0;
              a1[379] = 0;
            }
          }
          else
          {
            a1[381] = 1;
            v41 = (s8)a1[52];
            if ( !a1[381] )
            {
              a1[376] = 0;
              a1[377] = 0;
              a1[378] = 0;
              a1[379] = 0;
            }
          }
          *a1 = 0;
          result = (s32)(gc<u8>(0x80311EE8) + 2 * (5 * v41));
          at<u16>(a1, 368) = P(mem<u16>(result));
          at<u16>(a1, 370) = P(mem<u16>(result + 2));
          at<u16>(a1, 372) = P(mem<u16>(result + 4));
          at<u16>(a1, 374) = P(mem<u16>(result + 6));
          at<u16>(a1, 40) = 1;
        }
      }
    }
    else if ( (g_pad[0].trig & 0x200) != 0 )
    {
      if ( a1[381] )
      {
        a1[381] = 0;
        a1[377] = 0;
        a1[54] = 0;
      }
      else
      {
        a1[55] = -1;
      }
      at<u16>(a1, 40) = 2;
    }
    else
    {
      result = (u16)g_pad[0].repeat;
      if ( (g_pad[0].repeat & 8) != 0 )
      {
        if ( a1[381] )
        {
          --a1[377];
          if ( (a1[377] & 0x80u) != 0 )
          {
            result = (u8)mem<u8>(gc<u8>(0x804A3294));
            a1[377] = mem<u8>(gc<u8>(0x804A3294)) - 1;
          }
          if ( v9 != a1[377] )
            at<u16>(a1, 40) = 0;
        }
        else
        {
          --a1[376];
          if ( (a1[376] & 0x80u) != 0 )
            a1[376] = 5;
          if ( v8 != a1[376] )
            at<u16>(a1, 40) = 0;
        }
      }
      else if ( (g_pad[0].repeat & 4) != 0 )
      {
        if ( a1[381] )
        {
          ++a1[377];
          result = mem<u8>(gc<u8>(0x804A3294));
          if ( (s8)a1[377] > mem<u8>(gc<u8>(0x804A3294)) - 1 )
            a1[377] = 0;
          if ( v9 != a1[377] )
            at<u16>(a1, 40) = 0;
        }
        else
        {
          ++a1[376];
          if ( (s8)a1[376] > 5 )
            a1[376] = 0;
          if ( v8 != a1[376] )
            at<u16>(a1, 40) = 0;
        }
      }
    }
  }
  return result;
}

// 800ABDD0 subwin_item_menu__FP12COCKPIT_WORK
s32 subwin_item_menu(u8* a1) {
    s32 v1 = 0;
    s16 v2 = 0;
    s16 v3 = 0;
    u16* v4 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s8 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s16 v19 = 0;
    u16* v20 = nullptr;
    s32 v21 = 0;
    u16* v22 = nullptr;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s8 v27 = 0;
    f64 v28 = 0;
    s32 v29 = 0;
    s32 v31 = 0;
    f64 v32 = 0;
    s32 v33 = 0;
    s32 i = 0;
    s32 v35 = 0;
    u16* v36 = nullptr;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s16 v43 = 0;
    s32 v44 = 0;
    u16* v45 = nullptr;
    s32 v46 = 0;
    char* v47 = nullptr;
    s32 v48 = 0;
    s16 v49 = 0;
    s32 v50 = 0;
    u16* v51 = nullptr;
    s32 v52 = 0;
    u16* v53 = nullptr;
    s32 v54 = 0;
    s32 v55 = 0;
    char* str__FPce = nullptr;
    s32 result = 0;
    f64 v62 = 0;
    f64 v63 = 0;
    f64 v64 = 0;
    f32 FP30 = 0;

  v10 = a1[376];
  v11 = a1[379];
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, -1, nullptr);
  v12 = (s8)a1[52];
  if ( v12 == 5 || v12 == 9 )
    disp_sprite(0, 378, 541, 0xFFFFFFFF, 18, 6, nullptr);
  else
    disp_sprite(0, 368, 541, 0xFFFFFFFF, 18, 6, nullptr);
  v13 = (s8)a1[382];
  if ( v13 == 2 )
  {
    v3 = 40;
  }
  else if ( v13 >= 2 )
  {
    if ( v13 == 4 )
    {
      v3 = 24;
    }
    else if ( v13 < 4 )
    {
      v3 = 88;
    }
  }
  else if ( a1[382] )
  {
    if ( v13 >= 0 )
      v3 = 112;
  }
  else
  {
    v3 = 24;
  }
  if ( !a1[1] && !G<s32>(0x805ABD78) )
  {
    if ( (g_pad[0].repeat & 0x40) == 0 || a1[55] || a1[381] )
    {
      if ( (g_pad[0].repeat & 0x20) != 0 && !a1[55] && !a1[381] )
      {
        if ( (s8)++a1[382] > 4 )
          a1[382] = 0;
        a1[376] = 0;
        a1[379] = 0;
        at<u16>(a1, 40) = 0;
      }
    }
    else
    {
      if ( (--a1[382] & 0x80u) != 0 )
        a1[382] = 4;
      a1[376] = 0;
      a1[379] = 0;
      at<u16>(a1, 40) = 0;
    }
  }
  v14 = (s8)a1[382];
  if ( v14 == 2 )
  {
    v1 = 11;
    v4 = P((u16*)(gc<u8>(0x804A3698)));
  }
  else if ( v14 >= 2 )
  {
    if ( v14 == 4 )
    {
      v1 = 2;
      v4 = P((u16*)(gc<u8>(0x804A32A8)));
    }
    else if ( v14 < 4 )
    {
      v1 = 5;
      v4 = P((gc<u8>(0x804A3328)));
    }
  }
  else if ( a1[382] )
  {
    if ( v14 >= 0 )
    {
      v1 = 4;
      v4 = P((u16*)(gc<u8>(0x804A34B8)));
    }
  }
  else
  {
    v1 = 3;
    v4 = P((u16*)(gc<u8>(0x804A32A8)));
  }
  sw_debug_cont(P(a1));
  v15 = a1[54];
  if ( v15 != 1 )
  {
    if ( !v15 && !a1[55] )
      a1[54] = 1;
    goto LABEL_127;
  }
  if ( a1[1] )
    goto LABEL_127;
  if ( (g_pad[0].trig & 0x800) != 0 )
  {
    a1[1] = 100;
    at<u16>(a1, 40) = 2;
  }
  v16 = a1[381];
  if ( v16 )
  {
    if ( (u32)v16 > 2 )
    {
      sw_sort_control(P(a1), (s8)a1[52], v3);
    }
    else
    {
      if ( (g_pad[0].trig & 0x100) != 0 )
      {
        if ( b_item_use_sub_gamen( mem<u16>(v4 + (2 * (s8)a1[376] + 2 * (s8)a1[379])), mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *((char*)&(&g_frameCount)[1165] + (s8)a1[377] + 1) + 787))) )
        {
          v21 = (s8)a1[376];
          if ( hibyte(mem<u16>(v4 + (2 * v21 + 1 + 2 * (s8)a1[379]))) )
          {
            v22 = P((v4 + (2 * v21 + 1 + 2 * (s8)a1[379])));
            --mem<u8>(v22);
          }
          if ( !hibyte(mem<u16>(v4 + (2 * (s8)a1[376] + 1 + 2 * (s8)a1[379]))) )
            a1[381] = 0;
          at<u16>(a1, 40) = 10;
        }
      }
      else if ( (g_pad[0].trig & 0x200) != 0 )
      {
        a1[381] = 0;
        a1[377] = 0;
        at<u16>(a1, 40) = 2;
      }
      else if ( (g_pad[0].repeat & 8) != 0 )
      {
        if ( (--a1[377] & 0x80u) != 0 )
          a1[377] = mem<u8>(gc<u8>(0x804A3294)) - 1;
        at<u16>(a1, 40) = 0;
      }
      else if ( (g_pad[0].repeat & 4) != 0 )
      {
        if ( (s8)++a1[377] > mem<u8>(gc<u8>(0x804A3294)) - 1 )
          a1[377] = 0;
        at<u16>(a1, 40) = 0;
      }
      if ( v10 != a1[376] )
        at<u16>(a1, 40) = 0;
      if ( v11 != a1[379] )
        at<u16>(a1, 40) = 0;
    }
    goto LABEL_113;
  }
  if ( (g_pad[0].trig & 0x100) == 0 )
  {
    if ( (g_pad[0].trig & 0x200) != 0 )
    {
      a1[55] = -1;
      at<u32>(a1, 8) = 0;
      at<u16>(a1, 40) = 2;
      a1[54] = 0;
    }
    else if ( (g_pad[0].trig & 0x10) != 0 )
    {
      if ( a1[382] != 4 )
      {
        a1[381] = 3;
        a1[57] = 1;
        a1[71] = 0;
        at<u16>(a1, 32) = 640;
        at<u16>(a1, 40) = 1;
      }
    }
    else if ( (g_pad[0].repeat & 8) != 0 )
    {
      if ( (--a1[376] & 0x80u) != 0 )
      {
        if ( (--a1[379] & 0x80u) == 0 )
        {
          a1[376] = 0;
        }
        else
        {
          a1[379] = v3;
          a1[376] = 7;
        }
      }
      at<u16>(a1, 40) = 0;
    }
    else if ( (g_pad[0].repeat & 4) != 0 )
    {
      if ( (s8)++a1[376] > 7 )
      {
        if ( (s8)++a1[379] <= v3 )
        {
          a1[376] = 7;
        }
        else
        {
          a1[379] = 0;
          a1[376] = 0;
        }
      }
      at<u16>(a1, 40) = 0;
    }
    else if ( (g_pad[0].repeat & 1) != 0 )
    {
      a1[379] -= 8;
      if ( (a1[379] & 0x80u) != 0 )
      {
        a1[379] = 0;
        a1[376] = 0;
      }
    }
    else if ( (g_pad[0].repeat & 2) != 0 )
    {
      a1[379] += 8;
      if ( (s8)a1[379] > v3 )
      {
        a1[379] = v3;
        a1[376] = 7;
      }
    }
    goto LABEL_87;
  }
  at<u16>(a1, 40) = 3;
  if ( a1[382] )
  {
LABEL_87:
    if ( v10 != a1[376] )
      at<u16>(a1, 40) = 0;
    if ( v11 != a1[379] )
      at<u16>(a1, 40) = 0;
    goto LABEL_113;
  }
  if ( b_item_sub_gamen_check(mem<u16>(v4 + (2 * (s8)a1[379] + 2 * (s8)a1[376]))) )
  {
    v17 = 2 * ((s8)a1[379] + (s8)a1[376]);
    if ( hibyte(mem<u16>(v4 + (v17 + 1))) )
    {
      if ( b_item_soro_check(mem<u16>(v4 + (v17))) )
      {
        a1[381] = 1;
        v18 = (s8)a1[52];
        if ( !a1[381] )
        {
          a1[376] = 0;
          a1[377] = 0;
          a1[378] = 0;
          a1[379] = 0;
        }
      }
      else
      {
        a1[381] = 2;
        v18 = (s8)a1[52];
        if ( !a1[381] )
        {
          a1[376] = 0;
          a1[377] = 0;
          a1[378] = 0;
          a1[379] = 0;
        }
      }
      *a1 = 0;
      v19 = mem<s16>(gc<u8>(0x80311EE8) + 2 * (5 * v18));
      v20 = P((gc<u8>(0x80311EE8) + 2 * (5 * v18)));
      at<u16>(a1, 368) = P(v19);
      at<u16>(a1, 370) = P(mem<u16>(v20 + (1)));
      at<u16>(a1, 372) = P(mem<u16>(v20 + (2)));
      at<u16>(a1, 374) = P(mem<u16>(v20 + (3)));
      at<u16>(a1, 40) = 1;
      goto LABEL_87;
    }
  }
LABEL_113:
  if ( (&G<s16>(0x8047858C))[0] )
  {
    if ( !at<u32>(a1, 8) )
    {
      v23 = a1[381];
      if ( !v23 || v23 == 4 )
      {
        v24 = (u16)(g_pad[0].cstickAngle + 0x2000) >> 14;
        if ( v24 == 2 )
        {
          a1[379] += 8;
          if ( (s8)a1[379] > v3 )
          {
            a1[379] = v3;
            a1[376] = 7;
          }
        }
        else if ( !(u16)v24 )
        {
          a1[379] -= 8;
          if ( (a1[379] & 0x80u) != 0 )
          {
            a1[379] = 0;
            a1[376] = 0;
          }
        }
        at<u32>(a1, 8) = 10;
        if ( v10 != a1[376] )
          at<u16>(a1, 40) = 0;
        if ( v11 != a1[379] )
          at<u16>(a1, 40) = 0;
      }
    }
  }
LABEL_127:
  v25 = at<u32>(a1, 8);
  if ( v25 > 0 )
    at<u32>(a1, 8) = P(v25 - 1);
  sw_disp_cursor(P(a1), 28, 44, 1, 630);
  sw_leftwin_move(P(a1), 1, 12, 0);
  sw_sortwin_move(P(a1), 1);
  v26 = a1[382];
  if ( v26 )
  {
    switch ( v26 )
    {
      case 1u:
        v2 = 576;
        break;
      case 2u:
        v2 = 577;
        break;
      case 3u:
        v2 = 578;
        break;
      case 4u:
        v2 = 588;
        break;
    }
  }
  else
  {
    v2 = 575;
  }
  disp_sprite(at<u16>(a1, 28) + 25, 94, v2, 0xFFFFFFFF, 18, 5, nullptr);
  disp_sprite(at<u16>(a1, 28), 56, 598, 0xFFFFFFFF, 18, 5, nullptr);
  v27 = a1[382];
  v28 = 0.0f;
  if ( v27 == 2 )
  {
    v28 = 32.0f;
    FP30 = 6.0f;
  }
  else if ( v27 >= 2 )
  {
    if ( v27 == 4 )
    {
      v28 = 66.0f;
      FP30 = 3.0f;
    }
    else if ( v27 < 4 )
    {
      v28 = 15.0f;
      FP30 = 12.0f;
    }
  }
  else if ( v27 )
  {
    if ( v27 >= 0 )
    {
      v28 = 11.6f;
      FP30 = 15.0f;
    }
  }
  else
  {
    v28 = 49.0f;
    FP30 = 4.0f;
  }
  if ( v27 != 4 )
  {
    v62 = (s8)a1[379] ^ 0x80000000;
    disp_panel( at<u16>(a1, 28) + 283, (s32)(f32)((f32)((f32)((f64)(s32)((((s8)a1[379] ^ 0x80000000)) ^ 0x80000000)) * 0.25f) + (f32)((f32)((f32)((f64)(s32)((s8)a1[379])) * (f32)((f32)v28 * 0.125f)) + 121.0f)), at<u16>(a1, 28) + 290, (s32)(f32)((f32)v28 + (f32)((f32)((f32)((f64)(s32)((((s8)a1[379] ^ 0x80000000)) ^ 0x80000000)) * 0.25f) + (f32)((f32)((f32)((f64)(s32)((s8)a1[379])) * (f32)((f32)v28 * 0.125f)) + 121.0f))), 0xC1C1C1FF, 18, 3);
    v29 = 0;
    v31 = 0;
    v32 = (f32)(2.0f + (f32)v28);
    v33 = 0;
    for ( i = 8; ; i += 8 )
    {
      v64 = v33 ^ 0x80000000;
      if ( (f32)((f64)(s32)(v33)) >= FP30 )
        break;
      v35 = v29;
      v36 = P((v4 + (v31)));
      v37 = i - v29;
      if ( v29 >= i )
      {
LABEL_157:
        v38 = 0;
      }
      else
      {
        while ( mem<u8>(reinterpret_cast<u8*>(v36) + 2) + mem<u8>(reinterpret_cast<u8*>(v36) + 3) <= 0 )
        {
          v36 += 2;
          ++v35;
          if ( !--v37 )
            goto LABEL_157;
        }
        v38 = 1;
      }
      if ( v38 == 1 )
      {
        v63 = v33 ^ 0x80000000;
        disp_panel( at<u16>(a1, 28) + 283, (s32)(f32)((f32)((f32)((f64)(s32)(v33)) * (f32)v32) + 121.0f), at<u16>(a1, 28) + 290, (s32)(f32)((f32)v28 + (f32)((f32)((f32)((f64)(s32)(v33)) * (f32)v32) + 121.0f)), 0xC94A00FF, 18, 4);
      }
      v29 += 8;
      v31 += 16;
      ++v33;
    }
  }
  v39 = a1[382];
  if ( v39 )
  {
    if ( v39 == 4 )
    {
      disp_sw_keyitem(P(a1));
    }
    else
    {
      v48 = v3 + 8;
      v49 = 116;
      v50 = (s8)a1[379];
      v51 = P((v4 + (2 * v50)));
      v52 = v50;
      v53 = P(v51);
      while ( v50 < (s8)a1[379] + 8 )
      {
        if ( v52 < v48 )
        {
          v54 = mem<u8>(reinterpret_cast<u8*>(v51) + 2);
          if ( v54 + mem<u8>(reinterpret_cast<u8*>(v51) + 3) > 0 )
          {
            v55 = ~((-v54 | v54) >> 31) & 7;
            disp_dic(at<u16>(a1, 28) + 8, v49, v1, mem<u16>(v51), v55, 255, 4);
            str__FPce = P((char*)make_str("%2d", mem<u8>(reinterpret_cast<u8*>(v53) + 2)));
            print_number_font(at<u16>(a1, 28) + 236, v49, P(str__FPce), v55, 4);
          }
        }
        if ( v50 == at<s16>(a1, 42) + at<s16>(a1, 44) && (s8)a1[72] > -1 )
          disp_sprite(29, v49, 630, 0xFFFFu, 18, 2, nullptr);
        v51 += 2;
        ++v50;
        v49 += 28;
        v53 += 2;
        ++v52;
      }
    }
  }
  else
  {
    v40 = v3 + 8;
    v41 = 0;
    v42 = (s8)a1[379];
    v43 = 116;
    v44 = v42;
    v45 = P((v4 + (2 * v42)));
    do
    {
      if ( v44 < v40 && mem<u8>(reinterpret_cast<u8*>(v45) + 2) )
      {
        v46 = b_item_sub_gamen_check(mem<u16>(v45));
        disp_dic(at<u16>(a1, 28) + 8, v43, v1, mem<u16>(v45), ~(~((v46 - 1) | (1 - v46)) >> 31) & 7, 255, 4);
        v47 = P((char*)make_str("%2d", mem<u8>(reinterpret_cast<u8*>(v45) + 2)));
        print_number_font(at<u16>(a1, 28) + 236, v43, P(v47), 0, 4);
      }
      if ( v42 == at<s16>(a1, 42) + at<s16>(a1, 44) && (s8)a1[72] > -1 )
        disp_sprite(29, v43, 630, 0xFFFFu, 18, 2, nullptr);
      ++v41;
      ++v42;
      ++v44;
      v43 += 28;
      v45 += 2;
    }
    while ( v41 < 8 );
  }
  result = subwin_char_data(P(a1));
  return result;
}

// 800ACC78 subwin_main_menu__FP12COCKPIT_WORK
s32 subwin_main_menu(u8* a1) {
    alignas(8) u8 frame_[144] = {};  // original stack layout
    u32 (&v55)[12] = *reinterpret_cast<u32 (*)[12]>(frame_ + 16);
    f64& v56 = *reinterpret_cast<f64*>(frame_ + 64);
    s32& v58 = *reinterpret_cast<s32*>(frame_ + 76);
    f64& v59 = *reinterpret_cast<f64*>(frame_ + 80);
    s32* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    u16* v14 = nullptr;
    s32 v15 = 0;
    s32* v16 = nullptr;
    char v17 = 0;
    u8* v18 = nullptr;
    s32 v19 = 0;
    char v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    u64 v27 = 0;
    u64 v28 = 0;
    u64 v29 = 0;
    u64 v30 = 0;
    u64 v31 = 0;
    u64 v32 = 0;
    u64 v33 = 0;
    u64 v34 = 0;
    s32 v35 = 0;
    s16 v36 = 0;
    s16 v37 = 0;
    f64 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s16 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32* v45 = nullptr;
    s16 v46 = 0;
    s16 i = 0;
    s32 v48 = 0;
    s16 v49 = 0;
    u64 v50 = 0;
    s32 j = 0;
    s32 k = 0;
    s32 v53 = 0;

  v2 = P(v55);
  v3 = 1;
  v4 = 0;
  v5 = a1[377];
  v6 = a1[378];
  v7 = (s8)a1[49];
  v8 = a1[50];
  do
  {
    v9 = 0;
    switch ( v4 )
    {
      case 3:
        v9 = check_flag(22) == 0;
        break;
      case 4:
        v9 = check_flag(1352) == 0;
        break;
      case 9:
        v9 = check_flag(1353) == 0;
        break;
      case 10:
        v9 = check_flag(1921) == 0;
        break;
    }
    if ( !v9 )
      mem<s32>(v2++) = P(v4);
    ++v4;
  }
  while ( v4 < 11 );
  if ( check_flag(22) )
    v3 = 2;
  if ( check_flag(1352) )
    ++v3;
  if ( check_flag(1353) )
    ++v3;
  if ( check_flag(1921) )
    ++v3;
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, -1, nullptr);
  v10 = (s8)a1[52];
  if ( v10 == 5 || v10 == 9 )
    disp_sprite(0, 378, 541, 0xFFFFFFFF, 18, 6, nullptr);
  else
    disp_sprite(0, 368, 541, 0xFFFFFFFF, 18, 6, nullptr);
  v11 = (s8)a1[54];
  if ( v11 == 50 )
  {
    if ( !a1[1] )
    {
      if ( (g_pad[0].trig & 0x800) != 0 )
      {
        a1[1] = 100;
        at<u16>(a1, 40) = 2;
      }
      if ( (g_pad[0].trig & 0x100) != 0 )
      {
        if ( a1[4] )
        {
          v15 = (s8)a1[377];
          v16 = P(&g_frameCount);
          v17 = mem<u8>(gc<u8>(0x804A3295) + 1 * (v15));
          v18 = P(a1);
          mem<u8>(gc<u8>(0x804A3295) + 1 * (v15)) = P(mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[378])));
          v19 = 0;
          mem<u8>(gc<u8>(0x804A3295) + 1 * ((s8)a1[378])) = P(v17);
          a1[377] = a1[378];
          while ( v19 < mem<u8>(gc<u8>(0x804A3294)) )
          {
            v20 = mem<u8>(reinterpret_cast<u8*>(v16) + 4661);
            v16 = P((s32*)((char*)v16 + 1));
            ++v19;
            at<u32>(v18, 88) = P(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * v20 + 789)));
            v18 += 4;
          }
          a1[4] = 0;
        }
        else
        {
          a1[4] = 1;
          a1[378] = a1[377] + 1;
          if ( (s8)a1[378] > mem<u8>(gc<u8>(0x804A3294)) - 1 )
            a1[378] = 0;
        }
        at<u16>(a1, 40) = 1;
      }
      else if ( (g_pad[0].trig & 0x200) != 0 )
      {
        if ( a1[4] == 1 )
        {
          a1[4] = 0;
        }
        else
        {
          a1[54] = 1;
          a1[381] = 0;
          a1[52] = 12;
        }
        at<u16>(a1, 40) = 2;
      }
      else if ( (g_pad[0].repeat & 8) != 0 )
      {
        if ( a1[4] )
        {
          v21 = --a1[378];
          if ( v21 == a1[377] )
            a1[378] = v21 - 1;
          if ( (a1[378] & 0x80u) != 0 )
            a1[378] = mem<u8>(gc<u8>(0x804A3294)) - 1;
          v22 = a1[378];
          if ( v22 == a1[377] )
            a1[378] = v22 - 1;
          if ( (a1[378] & 0x80u) != 0 )
            a1[378] = mem<u8>(gc<u8>(0x804A3294)) - 1;
          if ( v6 != a1[378] )
            at<u16>(a1, 40) = 0;
        }
        else
        {
          if ( (--a1[377] & 0x80u) != 0 )
            a1[377] = mem<u8>(gc<u8>(0x804A3294)) - 1;
          if ( v5 != a1[377] )
            at<u16>(a1, 40) = 0;
        }
        at<u16>(a1, 40) = 0;
      }
      else if ( (g_pad[0].repeat & 4) != 0 )
      {
        if ( a1[4] )
        {
          v23 = ++a1[378];
          if ( v23 == a1[377] )
            a1[378] = v23 + 1;
          if ( (s8)a1[378] > mem<u8>(gc<u8>(0x804A3294)) - 1 )
            a1[378] = 0;
          v24 = a1[378];
          if ( v24 == a1[377] )
            a1[378] = v24 + 1;
          if ( (a1[378] & 0x80u) != 0 )
            a1[378] = mem<u8>(gc<u8>(0x804A3294)) - 1;
          if ( v6 != a1[378] )
            at<u16>(a1, 40) = 0;
        }
        else
        {
          if ( (s8)++a1[377] > mem<u8>(gc<u8>(0x804A3294)) - 1 )
            a1[377] = 0;
          if ( v5 != a1[377] )
            at<u16>(a1, 40) = 0;
        }
        at<u16>(a1, 40) = 0;
      }
    }
  }
  else if ( v11 >= 50 )
  {
    if ( v11 == 100 )
    {
      v26 = (s8)a1[7];
      if ( v26 == 4 )
      {
        a1[7] = 0;
        a1[54] = 1;
      }
      else if ( v26 >= 4 )
      {
        if ( v26 == 6 )
        {
          v34 = name2id("subgamen");
          disp_mes2(24, 380, v34, 131, 0, 255, 4, 24, 24);
          if ( (g_pad[0].trig & 0x100) != 0 )
            a1[7] = 4;
        }
        else if ( v26 < 6 )
        {
          v33 = name2id("subgamen");
          disp_mes2(24, 380, v33, 124, 0, 255, 4, 24, 24);
          if ( (g_pad[0].trig & 0x100) != 0 )
            a1[7] = 4;
        }
      }
      else if ( v26 == 2 )
      {
        if ( G<s32>(0x804A3928) )
        {
          set_string_num(0, G<s32>(0x804A391C) + 1);
          if ( G<s32>(0x804A3918) == 1 )
          {
            G<s32>(0x805ABD84) = 1;
            v27 = name2id("subgamen");
            disp_mes2(24, 380, v27, 125, 0, 255, 4, 24, 24);
          }
          else
          {
            v28 = name2id("subgamen");
            disp_mes2(24, 380, v28, 127, 0, 255, 4, 24, 24);
          }
        }
        else
        {
          G<s32>(0x805ABD80) = 0;
          ++a1[7];
        }
      }
      else if ( v26 >= 2 )
      {
        set_string_num(0, G<s32>(0x804A391C) + 1);
        switch ( G<s32>(0x804A3918) )
        {
          case 3:
            v29 = name2id("subgamen");
            disp_mes2(24, 380, v29, 123, 0, 255, 4, 24, 24);
            G<s32>(0x805ABD80) = 1;
            if ( (g_pad[0].trig & 0x100) != 0 )
              ++a1[7];
            break;
          case 2:
            v30 = name2id("subgamen");
            disp_mes2(24, 380, v30, 126, 0, 255, 4, 24, 24);
            G<s32>(0x805ABD80) = 1;
            if ( (g_pad[0].trig & 0x100) != 0 )
              ++a1[7];
            break;
          case 0:
            if ( G<s32>(0x805ABD80) )
            {
              ++a1[7];
            }
            else if ( G<s32>(0x805ABD84) )
            {
              v32 = name2id("subgamen");
              disp_mes2(24, 380, v32, 130, 0, 255, 4, 24, 24);
              if ( (g_pad[0].trig & 0x100) != 0 )
                a1[7] = 6;
            }
            else
            {
              v31 = name2id("subgamen");
              disp_mes2(24, 380, v31, 130, 0, 255, 4, 24, 24);
              if ( (g_pad[0].trig & 0x100) != 0 )
                a1[7] = 5;
            }
            break;
        }
      }
      else if ( v26 >= 1 )
      {
        G<s32>(0x804A3928) = 1;
        G<s32>(0x805ABD84) = 0;
        ++a1[7];
      }
    }
    else if ( v11 == 99 )
    {
      sw_kaiwawin_mini(P(a1), 446, 60);
      v25 = (s8)a1[75];
      if ( v25 == 2 )
      {
        a1[7] = 1;
        a1[377] = 0;
        a1[75] = 0;
        ++a1[54];
      }
      else if ( v25 == 3 )
      {
        a1[377] = 0;
        a1[75] = 0;
        a1[54] = 1;
      }
    }
  }
  else
  {
    if ( v11 != 1 )
    {
      if ( v11 >= 1 )
      {
        if ( v11 == 10 && !a1[1] )
        {
          if ( (g_pad[0].trig & 0x800) != 0 )
          {
            a1[1] = 100;
            at<u16>(a1, 40) = 2;
          }
          if ( (g_pad[0].trig & 0x100) != 0 )
          {
            a1[58] = a1[377];
            a1[377] = 0;
            a1[55] = -1;
            if ( (s8)a1[49] + (s8)a1[50] > 1 )
              a1[56] = -1;
            a1[51] = 0;
            a1[53] = a1[49] + a1[50];
            a1[381] = 0;
            a1[54] = 0;
            at<u16>(a1, 40) = 1;
          }
          else if ( (g_pad[0].trig & 0x200) != 0 )
          {
            a1[54] = 1;
            a1[381] = 0;
            at<u16>(a1, 40) = 2;
          }
          else if ( (g_pad[0].repeat & 8) != 0 )
          {
            if ( (--a1[377] & 0x80u) != 0 )
              a1[377] = mem<u8>(gc<u8>(0x804A3294)) - 1;
            at<u16>(a1, 40) = 0;
          }
          else if ( (g_pad[0].repeat & 4) != 0 )
          {
            if ( (s8)++a1[377] > mem<u8>(gc<u8>(0x804A3294)) - 1 )
              a1[377] = 0;
            at<u16>(a1, 40) = 0;
          }
        }
      }
      else if ( v11 >= 0 && !a1[55] && !check_fade() )
      {
        ++a1[54];
        a1[75] = 0;
      }
      goto LABEL_189;
    }
    if ( a1[1] )
      goto LABEL_189;
    if ( (g_pad[0].trig & 0x800) != 0 )
    {
      a1[1] = 100;
      at<u32>(a1, 124) = 1;
      at<u16>(a1, 40) = 2;
    }
    if ( (g_pad[0].trig & 0x100) != 0 )
    {
      at<u16>(a1, 40) = 1;
      v12 = v55[(s8)a1[49] + (s8)a1[50]];
      if ( v12 == 10 )
      {
        a1[54] = 99;
        a1[377] = 0;
        a1[378] = 0;
        goto LABEL_189;
      }
      if ( v12 == 6 )
      {
        if ( mem<u8>(gc<u8>(0x804A3294)) > 1 )
        {
          a1[381] = 1;
          a1[52] = 6;
          a1[4] = 0;
          a1[377] = 0;
          a1[378] = 0;
          v13 = (s8)a1[52];
          if ( !a1[381] )
          {
            a1[376] = 0;
            a1[377] = 0;
            a1[378] = 0;
            a1[379] = 0;
          }
          *a1 = 0;
          v14 = P((gc<u8>(0x80311EE8) + 2 * (5 * v13)));
          at<u16>(a1, 368) = P(mem<u16>(v14));
          at<u16>(a1, 370) = P(mem<u16>(v14 + (1)));
          at<u16>(a1, 372) = P(mem<u16>(v14 + (2)));
          at<u16>(a1, 374) = P(mem<u16>(v14 + (3)));
          a1[54] = 50;
          goto LABEL_189;
        }
      }
      else if ( a1[52] == 12 )
      {
        if ( (u32)(v12 - 2) <= 1 || v12 == 5 )
        {
          a1[381] = 1;
          a1[377] = 0;
          a1[54] = 10;
          at<u16>(a1, 368) = P(mem<s16>(gc<u8>(0x80311F24)));
          at<u16>(a1, 370) = P(mem<s16>(gc<u8>(0x80311F26)));
          at<u16>(a1, 372) = P(mem<s16>(gc<u8>(0x80311F28)));
          at<u16>(a1, 374) = P(mem<s16>(gc<u8>(0x80311F2A)));
        }
        else
        {
          a1[55] = -1;
          if ( (s8)a1[49] + (s8)a1[50] > 1 )
            a1[56] = -1;
          a1[51] = 0;
          a1[53] = a1[49] + a1[50];
          a1[54] = 0;
        }
      }
      if ( v55[(s8)a1[49] + (s8)a1[50]] == 6 && mem<u8>(gc<u8>(0x804A3294)) == 1 )
        at<u16>(a1, 40) = 3;
    }
    else if ( (g_pad[0].trig & 0x10) != 0 )
    {
      if ( a1[51] )
        a1[51] = 0;
      else
        a1[51] = 1;
      at<u16>(a1, 40) = 1;
    }
    else if ( (g_pad[0].trig & 0x200) != 0 )
    {
      a1[1] = 100;
      a1[55] = -1;
      a1[56] = -1;
      a1[51] = 0;
      at<u16>(a1, 40) = 2;
    }
    else if ( (g_pad[0].repeat & 8) != 0 )
    {
      if ( (--a1[49] & 0x80u) != 0 )
      {
        a1[49] = 0;
        if ( (--a1[50] & 0x80u) != 0 )
        {
          a1[49] = 5;
          a1[50] = v3;
        }
      }
      if ( v7 != (s8)a1[49] )
        at<u16>(a1, 40) = 0;
      if ( v8 != a1[50] )
        at<u16>(a1, 40) = 0;
    }
    else if ( (g_pad[0].repeat & 4) != 0 )
    {
      if ( (s8)++a1[49] > 5 )
      {
        a1[49] = 5;
        if ( (s8)++a1[50] > v3 )
        {
          a1[49] = 0;
          a1[50] = 0;
        }
      }
      if ( v7 != (s8)a1[49] )
        at<u16>(a1, 40) = 0;
      if ( v8 != a1[50] )
        at<u16>(a1, 40) = 0;
    }
  }
LABEL_189:
  if ( !a1[55] )
    sw_disp_cursor(P(a1), 28, 44, 12, 652);
  sw_leftwin_move(P(a1), 12, 12, 0);
  v35 = (s8)a1[55];
  if ( v35 >= 2 || v35 <= -2 )
  {
    v36 = 24;
    v37 = at<u16>(a1, 28);
  }
  else
  {
    v36 = at<u16>(a1, 28);
    v37 = v36;
  }
  disp_sprite2(v36, 64, P((gc<u8>(0x80311BE0))), 0xFFFFFFFF, 18, 5);
  if ( check_flag(1352) )
  {
    disp_sprite2(v36, 272, P((gc<u8>(0x80311C00))), 0xFFFFFFFF, 18, 5);
    v38 = 0.0f;
    v39 = at<u32>(a1, 84);
    v40 = v39;
    while ( 0.0f == v38 )
    {
      v56 = v40 ^ 0x80000000;
      v58 = (s32)(f32)((f32)((f64)(s32)(v40)) / 10.0f);
      v40 = v58;
      v59 = v58 ^ 0x80000000;
      if ( (f32)((f64)(s32)(v58)) < (f64)1.0f )
        v38 = 1.0f;
    }
    sw_disp_spkazu(P(a1), v39, at<s16>(a1, 28) + 70, 277, 7, -100);
  }
  if ( a1[51] )
  {
    if ( (s8)a1[74] < 60 )
      disp_sprite(v37 + 118, 309, 571, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite2(v37, 304, P((gc<u8>(0x80311C60))), 0xFFFFFFFF, 18, 5);
    disp_sprite2(v37, 336, P((gc<u8>(0x80311C78))), 0xFFFFFFFF, 18, 5);
    v42 = (s32)(g_skipFrames / 0xE10u) / 60;
    v43 = (s32)(g_skipFrames / 0xE10u) % 60;
    if ( v42 < 10 )
      sw_disp_spkazu(P(a1), 0, v37 + 61, 310, 3, -100);
    if ( v43 < 10 )
      sw_disp_spkazu(P(a1), 0, v37 + 107, 310, 3, -100);
    sw_disp_spkazu(P(a1), v42, v37 + 74, 310, 3, -100);
    sw_disp_spkazu(P(a1), v43, v37 + 120, 310, 3, -100);
    sw_disp_spkazu(P(a1), mem<s32>(gc<u8>(0x804A2C9C)), v37 + 43, 341, 3, -100);
    sw_disp_spkazu(P(a1), mem<s32>(gc<u8>(0x804A2CA0)), v37 + 127, 341, 3, -100);
  }
  else
  {
    if ( a1[52] && a1[53] )
      v41 = v37;
    else
      v41 = 24;
    if ( (s8)a1[1] >= 100 )
      v41 = at<u16>(a1, 28);
    disp_sprite2(v41, 304, P((gc<u8>(0x80311C20))), 0xFFFFFFFF, 18, 5);
    sw_disp_spkazu(P(a1), at<s16>(a1, 38), v41 + 109, 309, 4, -100);
    disp_sprite2(v37, 336, P((gc<u8>(0x80311C40))), 0xFFFFFFFF, 18, 5);
    sw_disp_spkazu(P(a1), mem<s32>(gc<u8>(0x804A2C94)), v37 + 70, 341, 7, -100);
  }
  v44 = (s8)a1[50];
  v45 = P(&v55[v44]);
  v46 = v36 + 104;
  for ( i = 77; ; i += 28 )
  {
    v53 = (s8)a1[50];
    if ( v44 >= v53 + 6 )
      break;
    v48 = mem<s32>(v45);
    v49 = 0;
    if ( mem<s32>(v45) == 6 && mem<u8>(gc<u8>(0x804A3294)) == 1 )
      v49 = 7;
    v50 = name2id("subgamen");
    disp_mes2(v36 + 8, i, v50, v48 + 1, v49, 255, 4, 24, 24);
    if ( mem<s32>(v45) == 8 && see_check_help_flag() == 1 )
      disp_sprite(v46, i, 587, 0xFFFFFFFF, 18, 4, nullptr);
    if ( mem<s32>(v45) == 4 )
    {
      for ( j = 0; j < 92; ++j )
      {
        if ( check_flag(j + 1250) )
        {
          for ( k = 0; k < 92; ++k )
          {
            if ( !dv_check_flag(P((u32*)&G<s32>(0x804A2BEC)), hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (k + 1202))), 500) )
            {
              disp_sprite(v46, i, 587, 0xFFFFFFFF, 18, 4, nullptr);
              j = 100;
              k = 100;
            }
          }
        }
      }
    }
    ++v45;
    ++v44;
  }
  disp_panel( at<u16>(a1, 28) + 182, 8 * v53 + 80, at<u16>(a1, 28) + 189, 149 - 8 * v3 + 8 * v53 + 80, 0xC1C1C1FF, 18, 4);
  return subwin_char_data(P(a1));
}

// 800AE108 subwin_char_data__FP12COCKPIT_WORK
s32 subwin_char_data(u8* a1) {
    alignas(8) u8 frame_[240] = {};  // original stack layout
    s32 (&v72)[4] = *reinterpret_cast<s32 (*)[4]>(frame_ + 8);
    s32& v73 = *reinterpret_cast<s32*>(frame_ + 12);
    s32& v74 = *reinterpret_cast<s32*>(frame_ + 16);
    s32& v75 = *reinterpret_cast<s32*>(frame_ + 20);
    s32& v76 = *reinterpret_cast<s32*>(frame_ + 24);
    f64& v77 = *reinterpret_cast<f64*>(frame_ + 88);
    s32& v79 = *reinterpret_cast<s32*>(frame_ + 100);
    f64& v80 = *reinterpret_cast<f64*>(frame_ + 104);
    s8 v6 = 0;
    u8* v7 = nullptr;
    s32 v8 = 0;
    s32* v9 = nullptr;
    char v10 = 0;
    s16 v11 = 0;
    s16 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s16 v16 = 0;
    u8* v17 = nullptr;
    s32 result = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    s32* v22 = nullptr;
    f64 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    char v29 = 0;
    s16 v30 = 0;
    s16 v31 = 0;
    s32 v32 = 0;
    f64 v33 = 0;
    s16 v34 = 0;
    s32 v35 = 0;
    f64 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    u32 v41 = 0;
    s16 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32* v45 = nullptr;
    s32 v46 = 0;
    s32 v47 = 0;
    s32 v48 = 0;
    s32 v49 = 0;
    s32 v50 = 0;
    s32* v51 = nullptr;
    s32 v52 = 0;
    s32 v53 = 0;
    s32 v54 = 0;
    u32 v55 = 0;
    u32* v56 = nullptr;
    s32 v57 = 0;
    s32 v58 = 0;
    s32 v59 = 0;
    s32 v60 = 0;
    s32 v61 = 0;
    u32 v62 = 0;
    u32* v63 = nullptr;
    s32 v64 = 0;
    s32 v65 = 0;
    s32 v66 = 0;
    s32 v67 = 0;

  v6 = a1[56];
  if ( v6 == 1 )
  {
    at<u16>(a1, 26) -= 30;
    if ( at<s16>(a1, 26) < mem<s16>(gc<u8>(0x80312014)) )
    {
      at<u16>(a1, 26) = P(mem<s16>(gc<u8>(0x80312014)));
      a1[56] = 0;
    }
  }
  else if ( v6 == -1 )
  {
    at<u16>(a1, 26) += 30;
    if ( at<s16>(a1, 26) > mem<s16>(gc<u8>(0x80312016)) )
    {
      at<u16>(a1, 26) = P(mem<s16>(gc<u8>(0x80312016)));
      a1[56] = 1;
      if ( (s8)a1[1] >= 100 )
        a1[56] = 0;
      v7 = P(a1);
      v8 = 0;
      v9 = P(&g_frameCount);
      while ( v8 < mem<u8>(gc<u8>(0x804A3294)) )
      {
        v10 = mem<u8>(reinterpret_cast<u8*>(v9) + 4661);
        v9 = P((s32*)((char*)v9 + 1));
        ++v8;
        at<u32>(v7, 88) = P(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * v10 + 789)));
        v7 += 4;
      }
      a1[7] = 0;
    }
  }
  if ( mem<u8>(gc<u8>(0x804A3294)) == 7 )
  {
    v11 = 0;
    v12 = 44;
  }
  else
  {
    v11 = 7;
    v12 = 50;
  }
  v13 = v12;
  v14 = v11;
  v15 = 0;
  v16 = 0;
  while ( v15 < mem<u8>(gc<u8>(0x804A3294)) )
  {
    if ( v15 >= 3 )
    {
      if ( a1[51] )
        v17 = P((u8*)(gc<u8>(0x80311D48)));
      else
        v17 = P((u8*)(gc<u8>(0x80311D20)));
    }
    else if ( a1[51] )
    {
      v17 = P((u8*)(gc<u8>(0x80311CF8)));
    }
    else
    {
      v17 = P((u8*)(gc<u8>(0x80311CD0)));
    }
    disp_sprite2(at<u16>(a1, 26), mem<s16>(gc<u8>(0x8031201A)) + v16 + v14, P(v17), 0xFFFFFFFF, 18, 5);
    v16 += v13;
    ++v15;
  }
  result = (s32)&G<u8>(0x804A0000);
  v19 = 1.0f;
  v20 = 0.0f;
  v22 = P(&g_frameCount);
  v23 = 10.0f;
  v24 = 0;
  v25 = 0;
  while ( v24 < mem<u8>(gc<u8>(0x804A3294)) )
  {
    b_get_status(P(v72), mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v22) + 4661) + 787)));
    v26 = v24 + 59;
    ++a1[v24 + 59];
    if ( loword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v22) + 4661) + 837))) && (v27 = (s8)a1[v26], v27 > 30) )
    {
      if ( v27 > 60 )
        a1[v26] = 0;
      v28 = loword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v22) + 4661) + 837)));
      if ( v28 == 9 )
      {
        disp_sprite(at<u16>(a1, 26) + 15, v25 + v14 + 60, 569, 0xFFFFFFFF, 17, 3, nullptr);
        disp_sprite(at<u16>(a1, 26) + 45, v25 + v14 + 60, 570, 0xFFFFFFFF, 17, 3, nullptr);
      }
      else if ( (v28 & 1) != 0 )
      {
        disp_sprite(at<u16>(a1, 26) + 30, v25 + v14 + 60, 569, 0xFFFFFFFF, 17, 3, nullptr);
      }
      else if ( (v28 & 8) != 0 )
      {
        disp_sprite(at<u16>(a1, 26) + 30, v25 + v14 + 60, 570, 0xFFFFFFFF, 17, 3, nullptr);
      }
    }
    else
    {
      disp_sprite(at<u16>(a1, 26) + 15, v25 + v14 + 60, 549, 0xFFFFFFFF, 17, 3, nullptr);
      sw_disp_spkazu( P(a1), mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v22) + 4661) + 786)), at<s16>(a1, 26) + 43, v25 + v14 + 60, 2, -100);
    }
    v29 = mem<u8>(reinterpret_cast<u8*>(v22) + 4661);
    v30 = 0;
    v31 = 0;
    v32 = mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * v29 + 787));
    if ( v32 == 2 )
    {
      v30 = -2;
      v31 = 2;
    }
    else if ( v32 >= 2 )
    {
      if ( v32 == 5 )
        v30 = -2;
    }
    else if ( !v32 )
    {
      v30 = 2;
    }
    disp_sprite( at<u16>(a1, 26) + v30 + 7, v25 + v14 + v31 + 80, v29 + 88, 0xFFFFFFFF, 18, 3, nullptr);
    v33 = 0.0f;
    v34 = 0;
    v35 = v74;
    while ( v20 == v33 )
    {
      ++v34;
      v77 = v35 ^ 0x80000000;
      v79 = (s32)(f32)((f32)((f64)(s32)(v35)) / (f32)v23);
      v35 = v79;
      v80 = v79 ^ 0x80000000;
      if ( (f32)((f64)(s32)(v79)) < v19 )
        v33 = v19;
    }
    v36 = v20;
    v37 = v73;
    v38 = (s16)(-13 * (4 - v34));
    while ( v20 == v36 )
    {
      v80 = v37 ^ 0x80000000;
      v79 = (s32)(f32)((f32)((f64)(s32)(v37)) / (f32)v23);
      v37 = v79;
      v77 = v79 ^ 0x80000000;
      if ( (f32)((f64)(s32)(v79)) < v19 )
        v36 = v19;
    }
    sw_disp_spkazu( P(a1), mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v22) + 4661) + 789)), at<s16>(a1, 26) + 122, v25 + v14 + 60, 4, v24 + 100);
    result = sw_disp_spkazu( P(a1), v74, at<s16>(a1, 26) + v38 + 210, v25 + v14 + 59, 4, v24 + 100);
    v38 = set_loword(v38, 0);
    v39 = v75;
    v40 = v76;
    if ( a1[51] )
    {
      disp_sprite( at<u16>(a1, 26) - 92, mem<s16>(gc<u8>(0x8031201A)) + v25 + v14 + 20, 553, 0xFFFFFFFF, 18, 4, nullptr);
      v44 = 0;
      v45 = P(&(&g_frameCount)[53 * mem<s8>(reinterpret_cast<u8*>(v22) + 4661)]);
      v46 = mem<s16>(reinterpret_cast<u8*>(v45) + 3352);
      if ( v46 == mem<s16>(reinterpret_cast<u8*>(v45) + 3354) )
        v47 = -4;
      else
        v47 = -100;
      if ( v46 < 10 )
        v44 = -6;
      sw_disp_spkazu( P(a1), v46, at<s16>(a1, 26) + v44 - 37, mem<s16>(gc<u8>(0x8031201A)) + v25 + v14 + 20, 2, v47);
      v48 = 0;
      v49 = 0;
      v50 = 0;
      v51 = P(&(&g_frameCount)[53 * mem<s8>(reinterpret_cast<u8*>(v22) + 4661)]);
      v52 = mem<s32>(v51 + (786));
      v53 = v52 + 1;
      if ( v52 + 1 > 0 )
      {
        if ( v53 > 8 )
        {
          v54 = 0;
          v55 = (u32)v52 >> 3;
          if ( v52 - 7 > 0 )
          {
            do
            {
              v50 += 8;
              v56 = P((gc<u8>(0x803282D8) + 4 * (495 * mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v22) + 4661) + 787)) + v54)));
              v54 += 40;
              v48 += mem<u32>(v56) + mem<u32>(v56 + (5)) + mem<u32>(v56 + (10)) + mem<u32>(v56 + (15)) + mem<u32>(v56 + (20)) + mem<u32>(v56 + (25)) + mem<u32>(v56 + (30)) + mem<u32>(v56 + (35));
              --v55;
            }
            while ( v55 );
          }
        }
        v57 = 5 * v50;
        v58 = v53 - v50;
        if ( v50 < v53 )
        {
          do
          {
            ++v50;
            v59 = mem<s32>(gc<u8>(0x803282D8) + 4 * (495 * mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v22) + 4661) + 787)) + v57));
            v57 += 5;
            v48 += v59;
            --v58;
          }
          while ( v58 );
        }
      }
      v60 = 0;
      if ( v52 > 0 )
      {
        if ( v52 > 8 )
        {
          v61 = 0;
          v62 = (u32)(v52 - 8 + 7) >> 3;
          do
          {
            v60 += 8;
            v63 = P((gc<u8>(0x803282D8) + 4 * (495 * mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v22) + 4661) + 787)) + v61)));
            v61 += 40;
            v49 += mem<u32>(v63) + mem<u32>(v63 + (5)) + mem<u32>(v63 + (10)) + mem<u32>(v63 + (15)) + mem<u32>(v63 + (20)) + mem<u32>(v63 + (25)) + mem<u32>(v63 + (30)) + mem<u32>(v63 + (35));
            --v62;
          }
          while ( v62 );
        }
        v64 = 5 * v60;
        v65 = v52 - v60;
        if ( v60 < v52 )
        {
          do
          {
            ++v60;
            v66 = mem<s32>(gc<u8>(0x803282D8) + 4 * (495 * mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v22) + 4661) + 787)) + v64));
            v64 += 5;
            v49 += v66;
            --v65;
          }
          while ( v65 );
        }
      }
      if ( mem<s32>(v51 + (788)) == v49 )
        v67 = set_loword(v67, 0);
      else
        v67 = 160 * (mem<s32>(v51 + (788)) - v49) / mem<s32>(gc<u8>(0x803282D8) + 4 * (495 * mem<s32>(v51 + (787)) + 5 * v52));
      disp_panel( at<u16>(a1, 26) + 117, v25 + v14 + 84, at<u16>(a1, 26) + 117 + v67, v25 + v14 + 88, 0xFFFF00FF, 18, 4);
    }
    else
    {
      if ( v75 )
      {
        v41 = 533412607;
        v38 = 160 * v75 / 100;
        if ( v75 < 50 )
          v41 = -438693121;
        disp_panel( at<u16>(a1, 26) + 117, v25 + v14 + 84, at<u16>(a1, 26) + 117 + v38, v25 + v14 + 88, v41, 17, 4);
      }
      if ( v39 != 100 )
      {
        v42 = at<u16>(a1, 26) + 117 + v38;
        v43 = 160 * v40 / 100;
        if ( v39 + v40 > 99 )
        {
          v42 = at<u16>(a1, 26) + 117;
          v43 = set_loword(v43, 160);
        }
        disp_panel(v42 + v43 - 2, v25 + v14 + 84, v42 + v43 + 2, v25 + v14 + 88, 0xFF0000FF, 17, 4);
      }
    }
    v25 += v13;
    ++v24;
    v22 = P((s32*)((char*)v22 + 1));
  }
  return result;
}

// 800AEB28 cockpit__FP7task_st
void cockpit(task_st* t) {
    s32 v1 = 0;
    s32* v3 = nullptr;
    u8* v4 = nullptr;
    u8* v5 = nullptr;
    s32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s16 v11 = 0;
    u8* result = nullptr;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32* v16 = nullptr;
    s32 v17 = 0;
    s32* v18 = nullptr;
    s32 i = 0;
    s8 v20 = 0;
    s8 v21 = 0;
    s32 v22 = 0;
    u16* v23 = nullptr;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;

  v1 = 0;
  v3 = P(&g_frameCount);
  v4 = P(&t->at<u8>(24));
  v5 = P(&t->at<u8>(24));
  v6 = P(&g_frameCount);
  while ( v1 < mem<u8>(gc<u8>(0x804A3294)) )
  {
    v7 = at<u32>(v5, 88);
    if ( mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v6) + 4661) + 789)) != v7 )
    {
      at<u32>(v5, 88) = P(v7 + 9999);
      v8 = mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v6) + 4661) + 789));
      if ( at<u32>(v5, 88) > v8 )
        at<u32>(v5, 88) = P(v8);
    }
    v5 += 4;
    v6 = P((s32*)((char*)v6 + 1));
    ++v1;
  }
  v9 = at<s16>(v4, 38);
  if ( mem<s16>(gc<u8>(0x804A329E)) != v9 )
  {
    at<u16>(v4, 38) = P(v9 - at<u16>(v4, 22));
    if ( at<s16>(v4, 38) < mem<s16>(gc<u8>(0x804A329E)) )
      at<u16>(v4, 38) = P(mem<s16>(gc<u8>(0x804A329E)));
  }
  v10 = at<u32>(v4, 84);
  if ( mem<s32>(gc<u8>(0x804A2C98)) != v10 )
  {
    at<u32>(v4, 84) = P(v10 - at<s16>(v4, 22));
    if ( at<u32>(v4, 84) < mem<s32>(gc<u8>(0x804A2C98)) )
      at<u32>(v4, 84) = P(mem<s32>(gc<u8>(0x804A2C98)));
  }
  at<u16>(v4, 34) += 5;
  if ( at<s16>(v4, 34) > 155 )
    at<u16>(v4, 34) = -155;
  v11 = at<u16>(v4, 34);
  if ( v11 >= 0 )
    at<u16>(v4, 36) = P(v11);
  else
    at<u16>(v4, 36) = P(-v11);
  result = P(at<s16>(v4, 36));
  at<u16>(v4, 36) = P(result + 100);
  v13 = at<s16>(v4, 46);
  if ( v13 == 1 )
  {
    result = P(check_fade());
    if ( !result )
    {
      set_fade_in();
      v4[1] = 0;
      result = P(at<s16>(v4, 46));
      at<u16>(v4, 46) = P(result + 1);
    }
  }
  else if ( v13 >= 1 )
  {
    if ( v13 < 3 )
    {
      g_dispMode = 3;
      if ( v4[52] == 4 )
        G<f32>(0x804A4158) = 2035000.0f;
      else
        G<f32>(0x804A4158) = 465000.0f;
      v17 = 0;
      G<f32>(0x804A415C) = 350000.0f;
      v18 = P(&g_frameCount);
      G<f32>(0x804A4160) = 45000.0f;
      g_toonLightWorld = 0;
      do
      {
        if ( mem<u8>(reinterpret_cast<u8*>(v18) + 4810) + mem<u8>(reinterpret_cast<u8*>(v18) + 4811) > 0 )
          dv_flag_on(P((u32*)&G<s32>(0x804A2BEC)), mem<u16>(reinterpret_cast<u8*>(v18) + 4808), 500);
        ++v17;
        ++v18;
      }
      while ( v17 < 100 );
      for ( i = 0; i < 120; ++i )
      {
        if ( mem<u8>(reinterpret_cast<u8*>(v3) + 5210) + mem<u8>(reinterpret_cast<u8*>(v3) + 5211) > 0 )
          dv_flag_on(P((u32*)&G<s32>(0x804A2BEC)), mem<u16>(reinterpret_cast<u8*>(v3) + 5208), 800);
        ++v3;
      }
      if ( t->child_done == 2 && !v4[1] )
      {
        t->child_done = 0;
        v4[1] = 101;
      }
      Stream_Vol_All((s16)(2 * (g_bgmVolume / 3)));
      switch ( v4[52] )
      {
        case 0u:
          subwin_subtank_menu(P(v4));
          break;
        case 1u:
          subwin_item_menu(P(v4));
          break;
        case 2u:
          subwin_weapon_menu(P(v4));
          break;
        case 3u:
          subwin_fm_menu(P(v4));
          break;
        case 4u:
          subwin_fmg_menu(P(t));
          break;
        case 5u:
          subwin_status_menu(P(v4));
          break;
        case 6u:
        case 0xAu:
          goto LABEL_50;
        case 7u:
          Stream_Vol_All(g_bgmVolume);
          subwin_config_menu(P(t));
          break;
        case 8u:
          subwin_help_menu(P(t));
          break;
        case 9u:
          v21 = v4[55];
          if ( v21 == 1 )
          {
            v4[55] = 100;
            make_figure_memo(P(t), P((char*)v4 + 55));
          }
          else if ( v21 )
          {
            if ( v21 == -1 && (s8)v4[1] < 100 )
            {
              v4[1] = 100;
              at<u16>(v4, 40) = 2;
            }
          }
          else
          {
            v4[52] = 12;
            at<u16>(v4, 28) = -290;
            v4[55] = 1;
            v22 = (s8)v4[52];
            if ( !v4[381] )
            {
              v4[376] = 0;
              v4[377] = 0;
              v4[378] = 0;
              v4[379] = 0;
            }
            *v4 = 0;
            v23 = P((gc<u8>(0x80311EE8) + 2 * (5 * v22)));
            at<u16>(v4, 368) = P(mem<u16>(v23));
            at<u16>(v4, 370) = P(mem<u16>(v23 + (1)));
            at<u16>(v4, 372) = P(mem<u16>(v23 + (2)));
            at<u16>(v4, 374) = P(mem<u16>(v23 + (3)));
            at<u32>(v4, 8) = 0;
          }
          disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, -1, nullptr);
          v24 = (s8)v4[52];
          if ( v24 == 5 || v24 == 9 )
            disp_sprite(0, 378, 541, 0xFFFFFFFF, 18, 6, nullptr);
          else
            disp_sprite(0, 368, 541, 0xFFFFFFFF, 18, 6, nullptr);
          break;
        case 0xBu:
          subwin_status2_menu(P(v4));
          break;
        case 0xCu:
          v20 = v4[74] + 1;
          v4[74] = v20;
          if ( v20 > 90 )
            v4[74] = 0;
LABEL_50:
          subwin_main_menu(P(v4));
          break;
        default:
          break;
      }
      sw_disp_caption(P(v4));
      disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, -1, nullptr);
    }
  }
  else if ( v13 >= 0 )
  {
    set_fade_out();
    v14 = 0;
    ++at<u16>(v4, 46);
    do
    {
      v15 = 0;
      v16 = P(v3);
      do
      {
        if ( mem<s16>(reinterpret_cast<u8*>(v16) + 2636) > 0 )
          flag_on(1353);
        ++v15;
        v16 = P((s32*)((char*)v16 + 2));
      }
      while ( v15 < 6 );
      ++v14;
      v3 += 3;
    }
    while ( v14 < 25 );
    result = P((u8*)Stream_Vol_All((s16)(2 * (g_bgmVolume / 3))));
  }
  v25 = at<s16>(v4, 40);
  if ( v25 != -1 )
  {
    Se_On(0, v25, 0);
    at<u16>(v4, 40) = -1;
  }
  v26 = (s8)v4[1];
  if ( v26 == 101 )
  {
    result = P(check_fade());
    if ( !result )
    {
      Stream_Vol_All(g_bgmVolume);
      set_fade_in();
      g_pauseCount = 0;
      return kill_task(P(t));
    }
  }
  else if ( v26 >= 101 )
  {
    if ( v26 < 103 && at<u32>(v4, 80) == 3 )
      v4[1] = 100;
  }
  else if ( v26 >= 100 )
  {
    set_fade_out();
    ++v4[1];
  }
  return;
}

// 800AF1B0 config_option__FP7task_st
void config_option(task_st* t) {
    u8* v2 = nullptr;
    s16 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(a1 + 24);
  if ( mem<u16>(a1 + 70) == 1 )
  {
    mem<u16>(a1 + 58) += 5;
    if ( mem<s16>(a1 + 58) > 155 )
      mem<u16>(a1 + 58) = -155;
    v3 = mem<u16>(a1 + 58);
    if ( v3 >= 0 )
      at<u16>(v2, 36) = P(v3);
    else
      at<u16>(v2, 36) = P(-v3);
    at<u16>(v2, 36) += 100;
    if ( (g_pad[0].trig & 0x200) != 0 && (s8)v2[1] < 100 )
    {
      v4 = (s8)v2[7];
      if ( v4 != 10 )
      {
        if ( v4 == 1 )
          v2[1] = 100;
        else
          v2[7] = 1;
      }
    }
    subwin_config_menu(P(t));
    sw_disp_caption(P(v2));
    disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
    disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, -6, nullptr);
  }
  else if ( !mem<u16>(a1 + 70) )
  {
    a1 = P((u32)check_fade());
    if ( !a1 )
    {
      set_fade_in();
      v2[1] = 0;
      a1 = P((u32)at<s16>(v2, 46));
      at<u16>(v2, 46) = P((u16)a1 + 1);
    }
  }
  v5 = at<s16>(v2, 40);
  if ( v5 != -1 )
  {
    Se_On(0, v5, 0);
    at<u16>(v2, 40) = -1;
  }
  v6 = (s8)v2[1];
  if ( v6 == 101 )
  {
    a1 = P((u32)check_fade());
    if ( !a1 )
    {
      mem<u32>(t->at<u32>(12) + 16) = 1;
      return kill_task(P(t));
    }
  }
  else if ( v6 == 100 )
  {
    sw_set_config(P(v2), 2);
    set_fade_out();
    ++v2[1];
    return Se_On(0, 2, 0);
  }
  return;
}

// 800AF3A0 make_config__FP7task_st
void make_config(task_st* t) {
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    s32 v2 = 0;
    f64 v3 = 0;

  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task( config_option, P(t), P(t->at<u32>(20) + 1)));
  v2 = P(task__FPFP7task_st_vP7task_stUl + 24);
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 392) = 35;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 394) = 71;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 400) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 401) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 402) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 403) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 405) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 406) = 0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 32) = 0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 36) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 48) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 46) = 0;
  mem<u8>(v2 + 48) = P(check_flag(1352) == 1);
  mem<u8>(v2 + 52) = 12;
  mem<u8>(v2 + 53) = 12;
  v3 = 1.5f;
  mem<u8>(v2 + 376) = 0;
  mem<u8>(v2 + 49) = 0;
  mem<u8>(v2 + 50) = 0;
  mem<u16>(v2 + 32) = 640;
  mem<u16>(v2 + 28) = -220;
  mem<u16>(v2 + 28) = -220;
  mem<u16>(v2 + 26) = 650;
  mem<u8>(v2 + 55) = 0;
  mem<u8>(v2 + 56) = 0;
  mem<u16>(v2 + 40) = -1;
  mem<f32>(v2 + 160) = v3;
  mem<u8>(v2 + 73) = 0;
  mem<u16>(v2 + 34) = 255;
  mem<u16>(v2 + 36) = 255;
  mem<u16>(v2 + 46) = 0;
  mem<u8>(v2) = 0;
  mem<u8>(v2 + 1) = 0;
  mem<u8>(v2 + 2) = 0;
  mem<u8>(v2 + 4) = 0;
  mem<u8>(v2 + 3) = 0;
  mem<u8>(v2 + 5) = 0;
  mem<u8>(v2 + 7) = 0;
  mem<u16>(v2 + 16) = 1;
  mem<u8>(v2 + 52) = 7;
  { sw_set_config(P((u8*)v2), 1); return; }
}

// 800AF4DC make_cockpit__FP7task_st
void make_cockpit(task_st* t) {
    alignas(8) u8 frame_[128] = {};  // original stack layout
    char& saved_lr = *reinterpret_cast<char*>(frame_ + 4);
    char& v19 = *reinterpret_cast<char*>(frame_ + 8);
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    s32 v2 = 0;
    f64 v3 = 0;
    char* p_saved_lr = nullptr;
    f64 v5 = 0;
    char* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    char* v10 = nullptr;
    s32 v11 = 0;
    s32 i = 0;
    s32 result = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32* v16 = nullptr;
    char v17 = 0;

  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task(cockpit, P(t), 0x242A0000u));
  v2 = P(task__FPFP7task_st_vP7task_stUl + 24);
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 392) = 35;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 394) = 71;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 400) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 401) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 402) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 403) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 405) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 406) = 0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 32) = 0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 36) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 48) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 46) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 78) = 0;
  mem<u8>(v2 + 48) = P(check_flag(1352) == 1);
  mem<u8>(v2 + 52) = 12;
  mem<u8>(v2 + 53) = 12;
  mem<u8>(v2 + 376) = 0;
  mem<u8>(v2 + 49) = 0;
  v3 = 1.5f;
  mem<u8>(v2 + 50) = 0;
  p_saved_lr = P(&saved_lr);
  v5 = 1.0f;
  v6 = P((gc<u8>(0x80269254) + 16));
  mem<u16>(v2 + 18) = 0;
  mem<u16>(v2 + 20) = 0;
  mem<u16>(v2 + 32) = 640;
  mem<u16>(v2 + 28) = -220;
  mem<u16>(v2 + 28) = -220;
  mem<u16>(v2 + 26) = 650;
  mem<u16>(v2 + 42) = -1;
  mem<u16>(v2 + 44) = -1;
  mem<u8>(v2 + 57) = 0;
  mem<u16>(v2 + 71) = 255;
  mem<u8>(v2 + 55) = 1;
  mem<u8>(v2 + 56) = 1;
  mem<u8>(v2 + 58) = 0;
  mem<u8>(v2 + 66) = 0;
  mem<u16>(v2 + 34) = 255;
  mem<u8>(v2 + 51) = 0;
  mem<u32>(v2 + 84) = P(mem<s32>(gc<u8>(0x804A2C98)));
  mem<u16>(v2 + 38) = P(mem<s16>(gc<u8>(0x804A329E)));
  mem<u16>(v2 + 40) = -1;
  mem<f32>(v2 + 160) = v3;
  mem<u8>(v2 + 73) = 0;
  mem<u32>(v2 + 80) = 1;
  mem<u8>(v2 + 77) = 0;
  mem<f32>(v2 + 164) = v5;
  mem<u8>(v2 + 74) = 0;
  mem<u32>(v2 + 120) = 0;
  mem<u32>(v2 + 124) = 0;
  mem<u16>(v2 + 46) = 0;
  mem<u8>(v2) = 0;
  mem<u8>(v2 + 1) = 0;
  mem<u8>(v2 + 2) = 0;
  mem<u8>(v2 + 4) = 0;
  mem<u8>(v2 + 3) = 0;
  mem<u8>(v2 + 5) = 0;
  mem<u8>(v2 + 7) = 0;
  mem<u16>(v2 + 16) = 0;
  v7 = 11;
  do
  {
    v8 = mem<u32>(reinterpret_cast<u8*>(v6) + 4);
    v6 += 8;
    v9 = mem<u32>(v6);
    mem<u32>(reinterpret_cast<u8*>(p_saved_lr) + 4) = P(v8);
    p_saved_lr += 8;
    mem<u32>(p_saved_lr) = v9;
    --v7;
  }
  while ( v7 );
  v10 = P(&v19);
  v11 = 0;
  mem<u32>(reinterpret_cast<u8*>(p_saved_lr) + 4) = P(mem<u32>(reinterpret_cast<u8*>(v6) + 4));
  do
  {
    flag_on(mem<u32>(v10));
    ++v11;
    v10 += 4;
  }
  while ( v11 < 23 );
  mem<u8>(v2 + 76) = 1;
  if ( check_flag(23) )
    ++mem<u8>(v2 + 76);
  if ( check_flag(348) )
    ++mem<u8>(v2 + 76);
  if ( check_flag(801) )
    ++mem<u8>(v2 + 76);
  if ( check_flag(908) )
    ++mem<u8>(v2 + 76);
  if ( check_flag(909) )
    ++mem<u8>(v2 + 76);
  if ( check_flag(932) )
    ++mem<u8>(v2 + 76);
  mem<u8>(v2 + 67) = -1;
  mem<u8>(v2 + 68) = -1;
  mem<u8>(v2 + 69) = -1;
  sw_set_config(P((u8*)v2), 1);
  recipe_open();
  if ( (g_pad[1].held & 0x100) != 0 )
  {
    mem<s32>(gc<u8>(0x804A2C9C)) = 100;
    mem<s32>(gc<u8>(0x804A2CA0)) = 100;
    mem<s32>(gc<u8>(0x804A2C98)) = 10000;
  }
  if ( (g_pad[1].held & 0x200) != 0 )
  {
    for ( i = 0; i < 94; ++i )
      flag_on(i + 1249);
  }
  else if ( (g_pad[1].held & 0x20) != 0 )
  {
    flag_on(1352);
  }
  else if ( (g_pad[1].held & 0x40) != 0 )
  {
    item_add(458782);
    item_add(458789);
    item_add(458790);
  }
  result = (s32)&G<u8>(0x804A0000);
  v14 = v2;
  v15 = 0;
  v16 = P(&g_frameCount);
  while ( v15 < mem<u8>(gc<u8>(0x804A3294)) )
  {
    mem<u8>(v2 + v15 + 59) = 0;
    ++v15;
    v17 = mem<u8>(reinterpret_cast<u8*>(v16) + 4661);
    v16 = P((s32*)((char*)v16 + 1));
    result = (s32)&(&g_frameCount)[53 * v17];
    mem<u32>(v14 + 88) = P(mem<u32>(result + 3156));
    v14 += 4;
  }
  return;
}
