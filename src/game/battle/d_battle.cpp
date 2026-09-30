// d_battle.o: draft translation, see work/tools/dec2cpp.py.
#include "game/battle/battle.h"
#include "game/battle/battle.h"
#include "game/efc/efc.h"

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

// 8012704C d_b_menu_wait_000__FP7task_st
void d_b_menu_wait_000(task_st* t) {
    s32 result = 0;
    u8* v3 = nullptr;
    s32 i = 0;
    u8* v5 = nullptr;
    s32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;

  v3 = P(&t->at<u8>(24));
  result = (s32)&g_frameCount;
  if ( !g_word2090 )
  {
    Stream_Stop_All();
    while ( G<s32>(0x805ABE10) != (s16)Serch_PushARAM() )
      Se_Pop();
    mem<u32>(t) = reinterpret_cast<u32>(&d_b_menu);
    *v3 = 0;
    set_fade_in();
    v5 = P(v3);
    v6 = P(&g_frameCount);
    v7 = 0;
    result = -1;
    v8 = (&g_frameCount)[53 * (&G<u8>(0x804A3295))[0] + 786];
    at<u32>(v3, 76) = P(v8);
    at<u32>(v3, 72) = P(v8);
    v9 = 7;
    do
    {
      if ( G<u8>(0x804A3294) <= v7 )
        at<u16>(v5, 94) = -1;
      else
        at<u16>(v5, 94) = P(mem<s8>(reinterpret_cast<u8*>(v6) + 4661));
      v6 = P((s32*)((char*)v6 + 1));
      v5 += 2;
      ++v7;
      --v9;
    }
    while ( v9 );
    at<u16>(v3, 92) = P(G<u8>(0x804A3294));
  }
  return;
}

// 80127148 d_b_menu_wait__FP7task_st
void d_b_menu_wait(task_st* t) {
    s32 result = 0;

  result = (s32)&g_frameCount;
  if ( g_word2090 == 1 )
    g_word2090 = 2;
  if ( t->child_done )
  {
    ex_kill_task(0x24200001u, 0x242F0000u);
    if ( t->at<u32>(52) )
    {
      t->child_done = 0;
      make_result(P(t));
    }
    else
    {
      Stream_Stop_All();
    }
    mem<u32>(t) = reinterpret_cast<u32>(&d_b_menu_wait_000);
    return;
  }
  return;
}

// 801271D8 d_b_menu_battle__FP7task_st
void d_b_menu_battle(task_st* t) {
    alignas(8) u8 frame_[120] = {};  // original stack layout
    u64& v170 = *reinterpret_cast<u64*>(frame_ + 8);
    s32& v171 = *reinterpret_cast<s32*>(frame_ + 16);
    u32 (&v172)[7] = *reinterpret_cast<u32 (*)[7]>(frame_ + 24);
    u8 (&v173)[28] = *reinterpret_cast<u8 (*)[28]>(frame_ + 52);
    u32 (&v174)[10] = *reinterpret_cast<u32 (*)[10]>(frame_ + 80);
    u8* v1 = nullptr;
    s32 battle_back__FUx = 0;
    u8* v4 = nullptr;
    u8* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u8* v9 = nullptr;
    u32* v10 = nullptr;
    s32 i = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32* v14 = nullptr;
    s32 v15 = 0;
    s32 v16 = 0;
    u8* v17 = nullptr;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32* v22 = nullptr;
    s32 j = 0;
    u8* v24 = nullptr;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32* v30 = nullptr;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32* v34 = nullptr;
    s32 v35 = 0;
    s32* v36 = nullptr;
    s32 v37 = 0;
    s32 v38 = 0;
    u8* v39 = nullptr;
    s32 v40 = 0;
    u32* v41 = nullptr;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    u8* v46 = nullptr;
    s32* v47 = nullptr;
    s32 k = 0;
    s16 v49 = 0;
    s32* v50 = nullptr;
    s32 n = 0;
    s32 v52 = 0;
    s32* v53 = nullptr;
    s32* v54 = nullptr;
    s32 v55 = 0;
    s32 v56 = 0;
    s32 v57 = 0;
    s32 v58 = 0;
    s32 v59 = 0;
    s32 v60 = 0;
    s32 v61 = 0;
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
    s32 v74 = 0;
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
    s32 v85 = 0;
    s32 v86 = 0;
    s32 v87 = 0;
    s32 v88 = 0;
    s32 v89 = 0;
    s32 v90 = 0;
    s32 v91 = 0;
    s32 v92 = 0;
    s32 v93 = 0;
    s32 v94 = 0;
    s32 v95 = 0;
    s32 v96 = 0;
    s32 v97 = 0;
    s32 v98 = 0;
    s32 v99 = 0;
    s32 v100 = 0;
    s32 v101 = 0;
    u32* v102 = nullptr;
    u32 v103 = 0;
    s32 v104 = 0;
    s32 v105 = 0;
    u32* v106 = nullptr;
    s32 v107 = 0;
    s32 m = 0;
    s32 v109 = 0;
    s32 v110 = 0;
    u32* v111 = nullptr;
    s32* v112 = nullptr;
    s32* v113 = nullptr;
    s32 v114 = 0;
    s32* v115 = nullptr;
    s32 v116 = 0;
    s32 v117 = 0;
    s32 v118 = 0;
    s32 v119 = 0;
    s32 v120 = 0;
    s32 v121 = 0;
    s32 v122 = 0;
    s32 v123 = 0;
    s32 v124 = 0;
    s32 v125 = 0;
    s32 v126 = 0;
    s32 v127 = 0;
    s32 v128 = 0;
    s32 v129 = 0;
    s32 v130 = 0;
    s32 v131 = 0;
    s32 v132 = 0;
    s32 v133 = 0;
    s32 v134 = 0;
    s32 v135 = 0;
    s32 v136 = 0;
    s32 v137 = 0;
    s32 v138 = 0;
    s32 v139 = 0;
    s32 v140 = 0;
    s32 v141 = 0;
    s32 v142 = 0;
    s32 v143 = 0;
    s32 v144 = 0;
    s32 v145 = 0;
    s32 v146 = 0;
    s32 v147 = 0;
    s32 v148 = 0;
    s32 v149 = 0;
    s32 v150 = 0;
    s32 v151 = 0;
    s32 v152 = 0;
    s32 v153 = 0;
    s32 v154 = 0;
    s32 v155 = 0;
    s32 v156 = 0;
    s32 v157 = 0;
    s32 v158 = 0;
    s32 v159 = 0;
    s32 v160 = 0;
    s32 v161 = 0;
    u32* v162 = nullptr;
    u32 v163 = 0;
    s32 v164 = 0;
    s32 v165 = 0;
    u32* v166 = nullptr;
    s32 v167 = 0;
    s32 v168 = 0;

  v4 = P(&t->at<u8>(24));
  if ( check_fade() )
    { disp_d_battle(P(v4)); return; }
  v5 = P(v4);
  at<u16>(v4, 92) = 0;
  v6 = 7;
  do
  {
    v7 = at<s16>(v5, 94);
    if ( v7 != -1 )
    {
      v8 = at<s16>(v4, 92);
      at<u16>(v4, 92) = P(v8 + 1);
      v174[v8] = v7;
    }
    at<u16>(v5, 94) = -1;
    v5 += 2;
    --v6;
  }
  while ( v6 );
  if ( !at<u16>(v4, 92) )
  {
    at<u16>(v4, 92) = 1;
    v174[0] = 0;
  }
  v9 = P(v4);
  v10 = P(v174);
  for ( i = 0; i < at<s16>(v4, 92); ++i )
  {
    at<u16>(v9, 94) = P(mem<u32>(v10++));
    v9 += 2;
  }
  v12 = 0;
  v13 = 0;
  v14 = P(&g_frameCount);
  v15 = 0;
  v16 = G<u8>(0x804A3294);
  while ( v12 < v16 )
  {
    v17 = P(v4);
    v18 = at<s16>(v4, 92);
    v19 = 0;
    v20 = mem<s8>(reinterpret_cast<u8*>(v14) + 4661);
    v21 = v18;
    if ( v18 > 0 )
    {
      do
      {
        if ( at<s16>(v17, 94) == v20 )
          break;
        v17 += 2;
        ++v19;
        --v21;
      }
      while ( v21 );
    }
    if ( v19 == v18 )
    {
      mem<u32>(&v173[v13]) = v20;
      ++v15;
      v13 += 4;
    }
    v14 = P((s32*)((char*)v14 + 1));
    ++v12;
  }
  v22 = P((s32*)v173);
  for ( j = 0; j < v15; ++j )
    pl_del(mem<s32>(v22++));
  v24 = P(v4);
  v25 = at<s16>(v4, 92);
  v26 = G<u8>(0x804A3294);
  v27 = 0;
  v28 = 0;
  v29 = 0;
  while ( v27 < v25 )
  {
    v30 = P(&g_frameCount);
    v31 = at<s16>(v24, 94);
    v32 = 0;
    v33 = v26;
    if ( v26 > 0 )
    {
      do
      {
        if ( mem<s8>(reinterpret_cast<u8*>(v30) + 4661) == v31 )
          break;
        v30 = P((s32*)((char*)v30 + 1));
        ++v32;
        --v33;
      }
      while ( v33 );
    }
    if ( v32 == v26 )
    {
      v172[v29] = v31;
      ++v28;
      ++v29;
    }
    v24 += 2;
    ++v27;
  }
  v34 = P(v172);
  v35 = 0;
  v36 = P(v172);
  while ( v35 < v28 )
  {
    if ( mem<s32>(v36) == 1 )
    {
      at<u32>(v4, 88) = P(at<u32>(v4, 84));
      v37 = at<u32>(v4, 84);
      if ( v37 )
      {
        if ( v37 == 1 )
          pl_add(17);
        else
          pl_add(33);
      }
      else
      {
        pl_add(1);
      }
    }
    else
    {
      pl_add(mem<s32>(v36));
    }
    ++v36;
    ++v35;
  }
  v38 = at<s16>(v4, 92);
  v39 = P(v4);
  v40 = 0;
  while ( (u16)v38 && at<u16>(v39, 94) != 1 )
  {
    v39 += 2;
    ++v40;
  }
  if ( v40 != v38 )
  {
    v41 = P(v172);
    v42 = 0;
    v43 = v28;
    if ( v28 > 0 )
    {
      do
      {
        if ( mem<u32>(v41) == 1 )
          break;
        ++v41;
        ++v42;
        --v43;
      }
      while ( v43 );
    }
    if ( v42 == v28 )
    {
      v44 = at<u32>(v4, 84);
      if ( v44 != at<u32>(v4, 88) )
      {
        at<u32>(v4, 88) = P(v44);
        pl_del(1);
        v45 = at<u32>(v4, 84);
        if ( v45 )
        {
          if ( v45 == 1 )
            pl_add(17);
          else
            pl_add(33);
        }
        else
        {
          pl_add(1);
        }
        v172[v28++] = 1;
      }
    }
  }
  v46 = P(v4);
  v47 = P(&g_frameCount);
  for ( k = 0; k < at<s16>(v4, 92); ++k )
  {
    v49 = at<u16>(v46, 94);
    v46 += 2;
    mem<u8>(reinterpret_cast<u8*>(v47) + 4661) = P(v49);
    v47 = P((s32*)((char*)v47 + 1));
  }
  if ( at<u32>(v4, 72) == at<u32>(v4, 76) )
  {
    for ( m = 0; m < v28; ++m )
    {
      v109 = mem<s32>(v34);
      v110 = 53 * mem<s32>(v34);
      v111 = P((gc<u8>(0x80327C38) + 4 * (v110)));
      v112 = P(&(&g_frameCount)[v110]);
      v113 = P(&(&G<s32>(0x804A2CA8))[v110]);
      v114 = mem<s32>(gc<u8>(0x80327C38) + 4 * (v110 + 1));
      mem<s32>(v112 + (786)) = P(mem<s32>(gc<u8>(0x80327C38) + 4 * (v110)));
      v115 = P(&(&G<s32>(0x804A2CB0))[v110]);
      v116 = mem<s32>(gc<u8>(0x80327C38) + 4 * (v110 + 2));
      mem<s32>(v112 + (787)) = P(v114);
      v117 = mem<u32>(v111 + (3));
      mem<s32>(v112 + (788)) = P(v116);
      v118 = mem<u32>(v111 + (4));
      mem<s32>(v112 + (789)) = P(v117);
      v119 = mem<u32>(v111 + (5));
      mem<s32>(v112 + (790)) = P(v118);
      v120 = mem<u32>(v111 + (6));
      mem<s32>(v112 + (791)) = P(v119);
      v121 = mem<u32>(v111 + (7));
      mem<s32>(v112 + (792)) = P(v120);
      v122 = mem<u32>(v111 + (8));
      mem<s32>(v112 + (793)) = P(v121);
      v123 = mem<u32>(v111 + (9));
      mem<s32>(v112 + (794)) = P(v122);
      v124 = mem<u32>(v111 + (10));
      mem<s32>(v112 + (795)) = P(v123);
      v125 = mem<u32>(v111 + (11));
      mem<s32>(v112 + (796)) = P(v124);
      v126 = mem<u32>(v111 + (12));
      mem<s32>(v112 + (797)) = P(v125);
      v127 = mem<u32>(v111 + (13));
      mem<s32>(v112 + (798)) = P(v126);
      v128 = mem<u32>(v111 + (14));
      mem<s32>(v112 + (799)) = P(v127);
      v129 = mem<u32>(v111 + (15));
      mem<s32>(v112 + (800)) = P(v128);
      v130 = mem<u32>(v111 + (16));
      mem<s32>(v112 + (801)) = P(v129);
      v131 = mem<u32>(v111 + (17));
      mem<s32>(v112 + (802)) = P(v130);
      v132 = mem<u32>(v111 + (18));
      mem<s32>(v112 + (803)) = P(v131);
      v133 = mem<u32>(v111 + (19));
      mem<s32>(v112 + (804)) = P(v132);
      v134 = mem<u32>(v111 + (20));
      mem<s32>(v112 + (805)) = P(v133);
      v135 = mem<u32>(v111 + (21));
      mem<s32>(v112 + (806)) = P(v134);
      v136 = mem<u32>(v111 + (22));
      mem<s32>(v112 + (807)) = P(v135);
      v137 = mem<u32>(v111 + (23));
      mem<s32>(v112 + (808)) = P(v136);
      v138 = mem<u32>(v111 + (24));
      mem<s32>(v112 + (809)) = P(v137);
      v139 = mem<u32>(v111 + (25));
      mem<s32>(v112 + (810)) = P(v138);
      v140 = mem<u32>(v111 + (26));
      mem<s32>(v112 + (811)) = P(v139);
      v141 = mem<u32>(v111 + (27));
      mem<s32>(v112 + (812)) = P(v140);
      v142 = mem<u32>(v111 + (28));
      mem<s32>(v112 + (813)) = P(v141);
      v143 = mem<u32>(v111 + (29));
      mem<s32>(v112 + (814)) = P(v142);
      v144 = mem<u32>(v111 + (30));
      mem<s32>(v112 + (815)) = P(v143);
      v145 = mem<u32>(v111 + (31));
      mem<s32>(v112 + (816)) = P(v144);
      v146 = mem<u32>(v111 + (32));
      mem<s32>(v112 + (817)) = P(v145);
      v147 = mem<u32>(v111 + (33));
      mem<s32>(v112 + (818)) = P(v146);
      v148 = mem<u32>(v111 + (34));
      mem<s32>(v112 + (819)) = P(v147);
      v149 = mem<u32>(v111 + (35));
      mem<s32>(v112 + (820)) = P(v148);
      v150 = mem<u32>(v111 + (36));
      mem<s32>(v112 + (821)) = P(v149);
      v151 = mem<u32>(v111 + (37));
      mem<s32>(v112 + (822)) = P(v150);
      v152 = mem<u32>(v111 + (38));
      mem<s32>(v112 + (823)) = P(v151);
      v153 = mem<u32>(v111 + (39));
      mem<s32>(v112 + (824)) = P(v152);
      v154 = mem<u32>(v111 + (40));
      mem<s32>(v112 + (825)) = P(v153);
      v155 = mem<u32>(v111 + (41));
      mem<s32>(v112 + (826)) = P(v154);
      v156 = mem<u32>(v111 + (42));
      mem<s32>(v112 + (827)) = P(v155);
      v157 = mem<u32>(v111 + (43));
      mem<s32>(v112 + (828)) = P(v156);
      v158 = mem<u32>(v111 + (44));
      mem<s32>(v112 + (829)) = P(v157);
      mem<s32>(v112 + (830)) = P(v158);
      v159 = 0;
      v160 = 0;
      mem<s32>(v112 + (831)) = P(mem<u32>(v111 + (45)));
      v161 = at<u32>(v4, 76);
      if ( v161 > 0 )
      {
        if ( v161 > 8 )
        {
          v162 = P((gc<u8>(0x803282D8) + 4 * (495 * v109)));
          v163 = (u32)(v161 - 8 + 7) >> 3;
          do
          {
            v160 += 8;
            v164 = mem<u32>(v162 + (35));
            v165 = v159 + mem<u32>(v162) + mem<u32>(v162 + (5)) + mem<u32>(v162 + (10)) + mem<u32>(v162 + (15)) + mem<u32>(v162 + (20)) + mem<u32>(v162 + (25)) + mem<u32>(v162 + (30));
            v162 += 40;
            v159 = v165 + v164;
            --v163;
          }
          while ( v163 );
        }
        v166 = P((gc<u8>(0x803282D8) + 4 * (495 * v109 + 5 * v160)));
        v167 = v161 - v160;
        if ( v160 < v161 )
        {
          do
          {
            ++v160;
            v159 += mem<u32>(v166);
            v166 += 5;
            --v167;
          }
          while ( v167 );
        }
      }
      mem<s32>(v115) = P(v159);
      mem<s32>(v113) = 1;
      pl_status_set(v109);
      ++v34;
    }
  }
  else
  {
    v50 = P(&g_frameCount);
    for ( n = 0; n < G<u8>(0x804A3294); ++n )
    {
      v52 = mem<s8>(reinterpret_cast<u8*>(v50) + 4661);
      v53 = P((gc<u8>(0x80327C38) + 4 * (53 * v52)));
      v54 = P(&(&g_frameCount)[53 * v52]);
      v55 = mem<s32>(v53 + (1));
      mem<s32>(v54 + (786)) = P(mem<s32>(v53));
      v56 = mem<s32>(v53 + (2));
      mem<s32>(v54 + (787)) = P(v55);
      v57 = mem<s32>(v53 + (3));
      mem<s32>(v54 + (788)) = P(v56);
      v58 = mem<s32>(v53 + (4));
      mem<s32>(v54 + (789)) = P(v57);
      v59 = mem<s32>(v53 + (5));
      mem<s32>(v54 + (790)) = P(v58);
      v60 = mem<s32>(v53 + (6));
      mem<s32>(v54 + (791)) = P(v59);
      v61 = mem<s32>(v53 + (7));
      mem<s32>(v54 + (792)) = P(v60);
      v62 = mem<s32>(v53 + (8));
      mem<s32>(v54 + (793)) = P(v61);
      v63 = mem<s32>(v53 + (9));
      mem<s32>(v54 + (794)) = P(v62);
      v64 = mem<s32>(v53 + (10));
      mem<s32>(v54 + (795)) = P(v63);
      v65 = mem<s32>(v53 + (11));
      mem<s32>(v54 + (796)) = P(v64);
      v66 = mem<s32>(v53 + (12));
      mem<s32>(v54 + (797)) = P(v65);
      v67 = mem<s32>(v53 + (13));
      mem<s32>(v54 + (798)) = P(v66);
      v68 = mem<s32>(v53 + (14));
      mem<s32>(v54 + (799)) = P(v67);
      v69 = mem<s32>(v53 + (15));
      mem<s32>(v54 + (800)) = P(v68);
      v70 = mem<s32>(v53 + (16));
      mem<s32>(v54 + (801)) = P(v69);
      v71 = mem<s32>(v53 + (17));
      mem<s32>(v54 + (802)) = P(v70);
      v72 = mem<s32>(v53 + (18));
      mem<s32>(v54 + (803)) = P(v71);
      v73 = mem<s32>(v53 + (19));
      mem<s32>(v54 + (804)) = P(v72);
      v74 = mem<s32>(v53 + (20));
      mem<s32>(v54 + (805)) = P(v73);
      v75 = mem<s32>(v53 + (21));
      mem<s32>(v54 + (806)) = P(v74);
      v76 = mem<s32>(v53 + (22));
      mem<s32>(v54 + (807)) = P(v75);
      v77 = mem<s32>(v53 + (23));
      mem<s32>(v54 + (808)) = P(v76);
      v78 = mem<s32>(v53 + (24));
      mem<s32>(v54 + (809)) = P(v77);
      v79 = mem<s32>(v53 + (25));
      mem<s32>(v54 + (810)) = P(v78);
      v80 = mem<s32>(v53 + (26));
      mem<s32>(v54 + (811)) = P(v79);
      v81 = mem<s32>(v53 + (27));
      mem<s32>(v54 + (812)) = P(v80);
      v82 = mem<s32>(v53 + (28));
      mem<s32>(v54 + (813)) = P(v81);
      v83 = mem<s32>(v53 + (29));
      mem<s32>(v54 + (814)) = P(v82);
      v84 = mem<s32>(v53 + (30));
      mem<s32>(v54 + (815)) = P(v83);
      v85 = mem<s32>(v53 + (31));
      mem<s32>(v54 + (816)) = P(v84);
      v86 = mem<s32>(v53 + (32));
      mem<s32>(v54 + (817)) = P(v85);
      v87 = mem<s32>(v53 + (33));
      mem<s32>(v54 + (818)) = P(v86);
      v88 = mem<s32>(v53 + (34));
      mem<s32>(v54 + (819)) = P(v87);
      v89 = mem<s32>(v53 + (35));
      mem<s32>(v54 + (820)) = P(v88);
      v90 = mem<s32>(v53 + (36));
      mem<s32>(v54 + (821)) = P(v89);
      v91 = mem<s32>(v53 + (37));
      mem<s32>(v54 + (822)) = P(v90);
      v92 = mem<s32>(v53 + (38));
      mem<s32>(v54 + (823)) = P(v91);
      v93 = mem<s32>(v53 + (39));
      mem<s32>(v54 + (824)) = P(v92);
      v94 = mem<s32>(v53 + (40));
      mem<s32>(v54 + (825)) = P(v93);
      v95 = mem<s32>(v53 + (41));
      mem<s32>(v54 + (826)) = P(v94);
      v96 = mem<s32>(v53 + (42));
      mem<s32>(v54 + (827)) = P(v95);
      v97 = mem<s32>(v53 + (43));
      mem<s32>(v54 + (828)) = P(v96);
      v98 = mem<s32>(v53 + (44));
      mem<s32>(v54 + (829)) = P(v97);
      mem<s32>(v54 + (830)) = P(v98);
      v99 = 0;
      v100 = 0;
      mem<s32>(v54 + (831)) = P(mem<s32>(v53 + (45)));
      v101 = at<u32>(v4, 76);
      if ( v101 > 0 )
      {
        if ( v101 > 8 )
        {
          v102 = P((gc<u8>(0x803282D8) + 4 * (495 * v52)));
          v103 = (u32)(v101 - 8 + 7) >> 3;
          do
          {
            v100 += 8;
            v104 = mem<u32>(v102 + (35));
            v105 = v99 + mem<u32>(v102) + mem<u32>(v102 + (5)) + mem<u32>(v102 + (10)) + mem<u32>(v102 + (15)) + mem<u32>(v102 + (20)) + mem<u32>(v102 + (25)) + mem<u32>(v102 + (30));
            v102 += 40;
            v99 = v105 + v104;
            --v103;
          }
          while ( v103 );
        }
        v106 = P((gc<u8>(0x803282D8) + 4 * (495 * v52 + 5 * v100)));
        v107 = v101 - v100;
        if ( v100 < v101 )
        {
          do
          {
            ++v100;
            v99 += mem<u32>(v106);
            v106 += 5;
            --v107;
          }
          while ( v107 );
        }
      }
      (&G<s32>(0x804A2CB0))[53 * v52] = P(v99);
      pl_status_set(v52);
      v50 = P((s32*)((char*)v50 + 1));
    }
  }
  v168 = at<u32>(v4, 64);
  if ( at<u32>(v4, 56) == 2 )
  {
    v168 = 0;
    mem<s32>(0x80563578) = P(mem<s32>(gc<u8>(0x80348FE4)));
    mem<s32>(0x8056357C) = P(mem<s32>(gc<u8>(0x80348FE8)));
    mem<s32>(0x80563580) = P(mem<s32>(gc<u8>(0x80348FEC)));
    mem<s32>(0x80563584) = P(mem<s32>(gc<u8>(0x80348FF0)));
    if ( shiword(mem<s32>(gc<u8>(0x80348FE8))) != -1 )
      mem<s32>(0x8056357C) = P(set_hiword(P(mem<s32>(0x8056357C)), mem<s16>(gc<u8>(0x80348F08) + 2 * (shiword(mem<s32>(gc<u8>(0x80348FE8)))))));
    if ( (s16)mem<s32>(0x8056357C) != -1 )
      mem<s32>(0x8056357C) = P(set_loword(P(mem<s32>(0x8056357C)), mem<s16>(gc<u8>(0x80348F08) + 2 * ((s16)mem<s32>(0x8056357C)))));
    if ( (s16)((u32)(mem<s32>(0x80563580)) >> 16) != -1 )
      mem<s32>(0x80563580) = P(set_hiword(P(mem<s32>(0x80563580)), mem<s16>(gc<u8>(0x80348F08) + 2 * ((s16)((u32)(mem<s32>(0x80563580)) >> 16)))));
    if ( (s16)mem<s32>(0x80563580) != -1 )
      mem<s32>(0x80563580) = P(set_loword(P(mem<s32>(0x80563580)), mem<s16>(gc<u8>(0x80348F08) + 2 * ((s16)mem<s32>(0x80563580)))));
    battle_back__FUx = mem<s32>(gc<u8>(0x80348FF4) + 4 * (2 * at<u32>(v4, 80)));
    v1 = P((u8*)0x80563578u);
  }
  else if ( (at<u32>(v4, 64) & 0x10000000) == 0 )
  {
    get_enc_info(at<u32>(v4, 36), P((u8*)&v170));
    v1 = P((u8*)(v171 + 16 * at<u32>(v4, 68)));
    battle_back__FUx = get_battle_back(v170);
  }
  t->child_done = 0;
  make_battle_core(P(t), v168, P(v1), battle_back__FUx);
  mem<u32>(t) = reinterpret_cast<u32>(&d_b_menu_wait);
  *v4 = 0;
  return;
}

// 80127BC0 d_b_menu_fin__FP7task_st
void d_b_menu_fin(task_st* t) {
    u8* v2 = nullptr;

  v2 = P(&t->at<u8>(24));
  if ( check_fade() )
    { disp_d_battle(P(v2)); return; }
  mem<u32>(t->at<u32>(12) + 16) = 1;
  return kill_task(P(t));
}

// 80127C20 disp_d_battle__FP18BATTLE_D_MENU_WORK
s32 disp_d_battle(u8* a1) {
    alignas(8) u8 frame_[1632] = {};  // original stack layout
    s32 (&v42)[8] = *reinterpret_cast<s32 (*)[8]>(frame_ + 8);
    u8*& v43 = *reinterpret_cast<u8**>(frame_ + 16);
    u64& v44 = *reinterpret_cast<u64*>(frame_ + 24);
    s32& v45 = *reinterpret_cast<s32*>(frame_ + 32);
    s32& v46 = *reinterpret_cast<s32*>(frame_ + 40);
    s32& v47 = *reinterpret_cast<s32*>(frame_ + 44);
    s32 (&v48)[8] = *reinterpret_cast<s32 (*)[8]>(frame_ + 56);
    s32& v49 = *reinterpret_cast<s32*>(frame_ + 64);
    s16 (&v50)[10] = *reinterpret_cast<s16 (*)[10]>(frame_ + 72);
    char& v51 = *reinterpret_cast<char*>(frame_ + 92);
    char& v52 = *reinterpret_cast<char*>(frame_ + 93);
    char& v53 = *reinterpret_cast<char*>(frame_ + 94);
    char& v54 = *reinterpret_cast<char*>(frame_ + 95);
    char& v55 = *reinterpret_cast<char*>(frame_ + 348);
    char& v56 = *reinterpret_cast<char*>(frame_ + 349);
    char& v57 = *reinterpret_cast<char*>(frame_ + 350);
    char& v58 = *reinterpret_cast<char*>(frame_ + 351);
    s16 (&v59)[256] = *reinterpret_cast<s16 (*)[256]>(frame_ + 604);
    s16 (&v60)[258] = *reinterpret_cast<s16 (*)[258]>(frame_ + 1116);
    char* str__FPce = nullptr;
    u8* v3 = nullptr;
    s32 v4 = 0;
    s16 v5 = 0;
    char* v6 = nullptr;
    char* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s16 v14 = 0;
    char v15 = 0;
    char* v16 = nullptr;
    s32 v17 = 0;
    char* v18 = nullptr;
    s32 v19 = 0;
    s32* v20 = nullptr;
    s16* v21 = nullptr;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32* v25 = nullptr;
    s32 i = 0;
    s32 v27 = 0;
    s16 v28 = 0;
    char v29 = 0;
    s16 v30 = 0;
    char* v31 = nullptr;
    s32 v32 = 0;
    char* v33 = nullptr;
    char* v34 = nullptr;
    char* v35 = nullptr;
    u8* v36 = nullptr;
    s32 v37 = 0;
    char* v38 = nullptr;
    char* v39 = nullptr;
    char* v40 = nullptr;

  print_font(40, 16, P((gc<u8>(0x8026F410))), 0, 2);
  str__FPce = P((char*)make_str("%2d", P(mem<u32>(a1 + 76))));
  print_number_font3(272, 16, P(str__FPce), 5, 255, 2, 24, 24);
  v3 = P(a1);
  v4 = 0;
  v5 = 40;
  do
  {
    if ( at<s16>(v3, 94) == -1 )
    {
      v6 = P((char*)make_str("%1d", v4 + 1));
      print_number_font(40, v5, P(v6), 7, 2);
      print_font(64, v5, P((gc<u8>(0x8026F424))), 7, 2);
      print_font(272, v5, P((gc<u8>(0x8026F434))), 5, 2);
    }
    else
    {
      v7 = P((char*)make_str("%1d", v4 + 1));
      print_number_font(40, v5, P(v7), 0, 2);
      if ( v4 < 3 )
        print_font(64, v5, P((gc<u8>(0x8026F424))), 0, 2);
      else
        print_font(64, v5, P((gc<u8>(0x8026F424))), 7, 2);
      disp_dic(272, v5, 0, mem<s16>(gc<u8>(0x80348EF8) + 2 * (at<s16>(v3, 94))), 5, 255, 2);
      if ( at<u16>(v3, 94) == 1 )
        print_font(344, v5, P((char*)mem<u32>(gc<u8>(0x8034A7A4) + 4 * (mem<u32>(a1 + 84)))), 5, 2);
    }
    ++v4;
    v5 += 24;
    v3 += 2;
  }
  while ( v4 < 7 );
  print_font(40, 208, P((gc<u8>(0x8026F440))), 0, 2);
  v8 = mem<u32>(a1 + 56);
  if ( v8 )
  {
    switch ( v8 )
    {
      case 1:
        v19 = 0;
        if ( get_enc_info(P(mem<u32>(a1 + 36)), P(v48)) )
        {
          v20 = P(&v46);
          v21 = P((s16*)(v49 + 16 * mem<u32>(a1 + 68)));
          if ( mem<s16>(v21 + (2)) >= 0 )
          {
            v46 = mem<s16>(v21 + (2));
            v19 = 1;
            v20 = P(&v47);
          }
          v22 = mem<s16>(v21 + (3));
          if ( (v22 & 0x8000u) == 0 )
          {
            mem<s32>(v20++) = P(v22);
            ++v19;
          }
          v23 = mem<s16>(v21 + (4));
          if ( (v23 & 0x8000u) == 0 )
          {
            mem<s32>(v20++) = P(v23);
            ++v19;
          }
          v24 = mem<s16>(v21 + (5));
          if ( (v24 & 0x8000u) == 0 )
          {
            mem<s32>(v20) = P(v24);
            ++v19;
          }
        }
        print_font(184, 328, P((gc<u8>(0x8026F454))), 0, 2);
        if ( v19 <= 0 )
        {
          print_font(168, 352, P((gc<u8>(0x8026F434))), 3, 2);
        }
        else
        {
          v25 = P(&v46);
          for ( i = 0; i < v19; ++i )
          {
            v27 = mem<s32>(v25);
            v52 = mem<s32>(v25) / 16;
            v51 = 69;
            v28 = 24 * (i + 13) + 40;
            if ( v52 < 10 )
              v52 += 48;
            else
              v52 += 55;
            v29 = v27 & 0xF;
            v53 = v27 & 0xF;
            if ( (v27 & 0xFu) < 0xA )
              v53 = v29 + 48;
            else
              v53 = v29 + 55;
            v54 = 0;
            b_asc_to_sjis(P(v59), P(&v51));
            v59[3] = -32442;
            v59[4] = 0;
            print_font(168, v28, P((char*)v59), 5, 2);
            disp_dic(264, v28, 1, v27, 5, 255, 2);
            ++v25;
          }
        }
        if ( get_enc_info(P(mem<u32>(a1 + 36)), P((u8*)&v44)) )
        {
          v30 = 0;
          v31 = P((char*)id2name(v44));
          b_asc_to_sjis(P(v50), P(v31));
          print_font(352, 232, P((gc<u8>(0x8026F4AC))), 0, 2);
          print_font(472, 232, P((char*)v50), 0, 2);
          v32 = v45 + 16 * mem<u32>(a1 + 68);
          print_font(352, 280, P((gc<u8>(0x8026F4B8))), 0, 2);
          v33 = P((char*)make_str("%3d", mem<s16>(v32 + 2)));
          print_number_font(520, 280, P(v33), 0, 2);
        }
        else
        {
          v30 = 7;
        }
        print_font(272, 208, P((gc<u8>(0x8026F4C8))), 5, 2);
        print_font(40, 232, P((gc<u8>(0x8026F4E0))), v30, 2);
        v34 = P((char*)make_str("%2d", P(mem<u32>(a1 + 36))));
        print_number_font(272, 232, P(v34), 5, 2);
        print_font(40, 256, P((gc<u8>(0x8026F4F0))), v30, 2);
        v35 = P((char*)make_str("%2d", P(mem<u32>(a1 + 68) + 1)));
        print_number_font(272, 256, P(v35), 5, 2);
        if ( get_enc_info(P(mem<u32>(a1 + 36)), P(v42)) )
        {
          v36 = P(v43);
          v37 = 1;
          while ( *v36 != 255 )
          {
            ++v37;
            v36 += 16;
          }
        }
        else
        {
          v37 = 0;
        }
        print_font(320, 256, P((gc<u8>(0x805B3370))), 3, 2);
        v38 = P((char*)make_str("%d", v37));
        print_number_font(344, 256, P(v38), 3, 2);
        print_font(40, 280, P((gc<u8>(0x8026F504))), v30, 2);
        v39 = P((char*)make_str("%2d", P(mem<u32>(a1 + 40) + 1)));
        print_number_font(272, 280, P(v39), 5, 2);
        print_font(40, 304, P((gc<u8>(0x8026F510))), v30, 2);
        v40 = P((char*)make_str("%2d", P(mem<u32>(a1 + 44))));
        print_number_font(272, 304, P(v40), 5, 2);
        break;
      case 2:
        disp_d_battle2(P(a1));
        break;
      case 3:
        disp_d_battle3(P(a1));
        break;
    }
  }
  else
  {
    print_font(184, 304, P((gc<u8>(0x8026F454))), 0, 2);
    v9 = mem<u32>(a1 + 52);
    if ( v9 >= 0 )
    {
      v10 = 0;
      v11 = (s32)mem<u32>(gc<u8>(0x803242E8) + 4 * ((v9 & 0xEFFFFFFF)));
      v12 = v11;
      while ( v10 < mem<s8>(v11 + 16) )
      {
        v13 = mem<s16>(v12 + 20);
        if ( (v13 & 0x8000u) == 0 )
        {
          v56 = v13 / 16;
          v55 = 69;
          v14 = 24 * (v10 + 12) + 40;
          if ( v56 < 10 )
            v56 += 48;
          else
            v56 += 55;
          v15 = v13 & 0xF;
          v57 = v13 & 0xF;
          if ( (v13 & 0xFu) < 0xA )
            v57 = v15 + 48;
          else
            v57 = v15 + 55;
          v58 = 0;
          b_asc_to_sjis(P(v60), P(&v55));
          v60[3] = -32442;
          v60[4] = 0;
          print_font(168, v14, P((char*)v60), 5, 2);
          disp_dic(264, v14, 1, v13, 5, 255, 2);
          if ( mem<u16>(v12 + 28) )
            print_font(88, v14, P((gc<u8>(0x805B3360))), 3, 2);
          if ( v10 == mem<s8>(v11 + 17) )
            print_font(40, v14, P((gc<u8>(0x805B3360) + 1 * (8))), 5, 2);
        }
        v12 += 2;
        ++v10;
      }
    }
    print_font(272, 208, P((gc<u8>(0x8026F470))), 5, 2);
    print_font(40, 232, P((gc<u8>(0x8026F48C))), 0, 2);
    v16 = P((char*)make_str("%2d", P(mem<u32>(a1 + 32))));
    print_number_font(272, 232, P(v16), 5, 2);
    print_font(40, 256, P((gc<u8>(0x8026F4A0))), 0, 2);
    v17 = (s32)mem<u32>(gc<u8>(0x8034A774) + 4 * (mem<u32>(a1 + 32)));
    if ( mem<s32>(a1 + 52) < 0 )
    {
      print_font(272, 256, P((gc<u8>(0x8026F434))), 5, 2);
    }
    else
    {
      print_font(272, 256, P(mem<u32>(v17 + 16 * mem<u32>(a1 + 48) + 4)), 5, 2);
      v18 = P(mem<u32>(v17 + 16 * mem<u32>(a1 + 48) + 8));
      if ( v18 )
        print_font(40, 282, P(v18), 3, 2);
    }
  }
  print_font(8, 24 * mem<u16>(a1 + 60) + 16, P((gc<u8>(0x805B3378))), 0, 2);
  { disp_panel(0, 0, 639, 447, 0x202040FFu, 17, -1); return 0; }
}

// 801284F8 disp_d_battle3__FP18BATTLE_D_MENU_WORK
s32 disp_d_battle3(u8* a1) {
    s32 v1 = 0;
    char* str__FPce = nullptr;
    s32 v3 = 0;
    s16 v4 = 0;
    s32 v5 = 0;
    char* v6 = nullptr;
    s32 v7 = 0;
    s16 v8 = 0;
    s32 v9 = 0;
    char* v10 = nullptr;
    s32 v11 = 0;
    s16 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    char* v15 = nullptr;
    s32 v16 = 0;
    s16 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    char* v20 = nullptr;
    s32 v21 = 0;
    s16 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    char* v25 = nullptr;
    s32 result = 0;
    s32 v27 = 0;
    s16 v28 = 0;

  print_font(272, 208, P((gc<u8>(0x8026F51C))), 5, 2);
  print_font(40, 232, P((gc<u8>(0x8026F53C))), 0, 2);
  print_font(40, 256, P((gc<u8>(0x8026F548))), 0, 2);
  print_font(40, 280, P((gc<u8>(0x8026F554))), 0, 2);
  print_font(40, 304, P((gc<u8>(0x8026F560))), 0, 2);
  print_font(40, 328, P((gc<u8>(0x8026F56C))), 0, 2);
  print_font(40, 352, P((gc<u8>(0x8026F578))), 0, 2);
  v1 = (s32)mem<f32>(gc<u8>(0x805AB8A0));
  str__FPce = P((char*)make_str(P((gc<u8>(0x805B3378) + 1 * (4))), abs32(v1)));
  print_number_font(272, 232, P(str__FPce), 5, 2);
  if ( v1 < 0 )
  {
    v3 = abs32(v1);
    if ( v3 >= 10 )
    {
      if ( v3 >= 100 )
      {
        if ( v3 >= 1000 )
        {
          if ( v3 >= 10000 )
          {
            if ( v3 >= 100000 )
            {
              if ( v3 >= 1000000 )
                v4 = 8;
              else
                v4 = 6;
            }
            else
            {
              v4 = 5;
            }
          }
          else
          {
            v4 = 4;
          }
        }
        else
        {
          v4 = 3;
        }
      }
      else
      {
        v4 = 2;
      }
    }
    else
    {
      v4 = 1;
    }
    print_font(24 * (6 - v4) + 272, 232, P((gc<u8>(0x805B3378) + 1 * (8))), 5, 2);
  }
  v5 = (s32)mem<f32>(gc<u8>(0x805AB8A4));
  v6 = P((char*)make_str(P((gc<u8>(0x805B3378) + 1 * (4))), abs32(v5)));
  print_number_font(272, 256, P(v6), 5, 2);
  if ( v5 < 0 )
  {
    v7 = abs32(v5);
    if ( v7 >= 10 )
    {
      if ( v7 >= 100 )
      {
        if ( v7 >= 1000 )
        {
          if ( v7 >= 10000 )
          {
            if ( v7 >= 100000 )
            {
              if ( v7 >= 1000000 )
                v8 = 8;
              else
                v8 = 6;
            }
            else
            {
              v8 = 5;
            }
          }
          else
          {
            v8 = 4;
          }
        }
        else
        {
          v8 = 3;
        }
      }
      else
      {
        v8 = 2;
      }
    }
    else
    {
      v8 = 1;
    }
    print_font(24 * (6 - v8) + 272, 256, P((gc<u8>(0x805B3378) + 1 * (8))), 5, 2);
  }
  v9 = (s32)mem<f32>(gc<u8>(0x805AB8A8));
  v10 = P((char*)make_str(P((gc<u8>(0x805B3378) + 1 * (4))), abs32(v9)));
  print_number_font(272, 280, P(v10), 5, 2);
  if ( v9 < 0 )
  {
    v11 = abs32(v9);
    if ( v11 >= 10 )
    {
      if ( v11 >= 100 )
      {
        if ( v11 >= 1000 )
        {
          if ( v11 >= 10000 )
          {
            if ( v11 >= 100000 )
            {
              if ( v11 >= 1000000 )
                v12 = 8;
              else
                v12 = 6;
            }
            else
            {
              v12 = 5;
            }
          }
          else
          {
            v12 = 4;
          }
        }
        else
        {
          v12 = 3;
        }
      }
      else
      {
        v12 = 2;
      }
    }
    else
    {
      v12 = 1;
    }
    print_font(24 * (6 - v12) + 272, 280, P((gc<u8>(0x805B3378) + 1 * (8))), 5, 2);
  }
  v13 = mem<s16>(gc<u8>(0x805AB8AC));
  v14 = -mem<s16>(gc<u8>(0x805AB8AC));
  if ( mem<s16>(gc<u8>(0x805AB8AC)) >= 0 )
    v14 = mem<s16>(gc<u8>(0x805AB8AC));
  v15 = P((char*)make_str(P((gc<u8>(0x805B3378) + 1 * (4))), v14));
  print_number_font(272, 304, P(v15), 5, 2);
  if ( (v13 & 0x8000u) != 0 )
  {
    v16 = -v13;
    if ( (v13 & 0x8000u) == 0 )
      v16 = v13;
    if ( v16 >= 10 )
    {
      if ( v16 >= 100 )
      {
        if ( v16 >= 1000 )
        {
          if ( v16 >= 10000 )
          {
            if ( v16 >= 100000 )
            {
              if ( v16 >= 1000000 )
                v17 = 8;
              else
                v17 = 6;
            }
            else
            {
              v17 = 5;
            }
          }
          else
          {
            v17 = 4;
          }
        }
        else
        {
          v17 = 3;
        }
      }
      else
      {
        v17 = 2;
      }
    }
    else
    {
      v17 = 1;
    }
    print_font(24 * (6 - v17) + 272, 304, P((gc<u8>(0x805B3378) + 1 * (8))), 5, 2);
  }
  v18 = mem<s16>(gc<u8>(0x805AB8AE));
  v19 = -mem<s16>(gc<u8>(0x805AB8AE));
  if ( mem<s16>(gc<u8>(0x805AB8AE)) >= 0 )
    v19 = mem<s16>(gc<u8>(0x805AB8AE));
  v20 = P((char*)make_str(P((gc<u8>(0x805B3378) + 1 * (4))), v19));
  print_number_font(272, 328, P(v20), 5, 2);
  if ( (v18 & 0x8000u) != 0 )
  {
    v21 = -v18;
    if ( (v18 & 0x8000u) == 0 )
      v21 = v18;
    if ( v21 >= 10 )
    {
      if ( v21 >= 100 )
      {
        if ( v21 >= 1000 )
        {
          if ( v21 >= 10000 )
          {
            if ( v21 >= 100000 )
            {
              if ( v21 >= 1000000 )
                v22 = 8;
              else
                v22 = 6;
            }
            else
            {
              v22 = 5;
            }
          }
          else
          {
            v22 = 4;
          }
        }
        else
        {
          v22 = 3;
        }
      }
      else
      {
        v22 = 2;
      }
    }
    else
    {
      v22 = 1;
    }
    print_font(24 * (6 - v22) + 272, 328, P((gc<u8>(0x805B3378) + 1 * (8))), 5, 2);
  }
  v23 = (s16)mem<s32>(gc<u8>(0x805AB8B0));
  v24 = -(s16)mem<s32>(gc<u8>(0x805AB8B0));
  if ( (mem<s32>(gc<u8>(0x805AB8B0)) & 0x8000u) == 0 )
    v24 = (s16)mem<s32>(gc<u8>(0x805AB8B0));
  v25 = P((char*)make_str(P((gc<u8>(0x805B3378) + 1 * (4))), v24));
  print_number_font(272, 352, P(v25), 5, 2);
  if ( (v23 & 0x8000u) != 0 )
  {
    v27 = -v23;
    if ( (v23 & 0x8000u) == 0 )
      v27 = v23;
    if ( v27 >= 10 )
    {
      if ( v27 >= 100 )
      {
        if ( v27 >= 1000 )
        {
          if ( v27 >= 10000 )
          {
            if ( v27 >= 100000 )
            {
              if ( v27 >= 1000000 )
                v28 = 8;
              else
                v28 = 6;
            }
            else
            {
              v28 = 5;
            }
          }
          else
          {
            v28 = 4;
          }
        }
        else
        {
          v28 = 3;
        }
      }
      else
      {
        v28 = 2;
      }
    }
    else
    {
      v28 = 1;
    }
    { print_font(24 * (6 - v28) + 272, 352, P((gc<u8>(0x805B3378) + 1 * (8))), 5, 2); return 0; }
  }
  return result;
}

// 80128B90 disp_d_battle2__FP18BATTLE_D_MENU_WORK
s32 disp_d_battle2(u8* a1) {
    alignas(8) u8 frame_[808] = {};  // original stack layout
    s16 (&v25)[10] = *reinterpret_cast<s16 (*)[10]>(frame_ + 8);
    char& v26 = *reinterpret_cast<char*>(frame_ + 28);
    char& v27 = *reinterpret_cast<char*>(frame_ + 29);
    char& v28 = *reinterpret_cast<char*>(frame_ + 30);
    char& v29 = *reinterpret_cast<char*>(frame_ + 31);
    s16 (&v30)[262] = *reinterpret_cast<s16 (*)[262]>(frame_ + 284);
    char* str__FPce = nullptr;
    s32 v3 = 0;
    s32* v4 = nullptr;
    s16 v5 = 0;
    s16 v6 = 0;
    char* v7 = nullptr;
    s16 v8 = 0;
    s32 v9 = 0;
    char* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    char v13 = 0;
    char v14 = 0;
    s32 result = 0;
    s16* v16 = nullptr;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;

  print_font(272, 208, P((gc<u8>(0x8026F584))), 5, 2);
  print_font(40, 232, P((gc<u8>(0x8026F59C))), 0, 2);
  b_asc_to_sjis(P(v25), P((char*)mem<s32>(gc<u8>(0x80348FF4) + 4 * (2 * mem<u32>(a1 + 80) + 1))));
  print_font(272, 232, P((char*)v25), 5, 2);
  print_font(40, 256, P((gc<u8>(0x8026F424))), 0, 2);
  print_font(296, 256, P((gc<u8>(0x8026F454))), 0, 2);
  str__FPce = P((char*)make_str("%1d", sbyte1(mem<s32>(gc<u8>(0x80348FE4)))));
  print_number_font(272, 256, P(str__FPce), 5, 2);
  v3 = 0;
  v4 = P((gc<u8>(0x80348FE4)));
  v5 = 280;
  do
  {
    if ( mem<s16>(reinterpret_cast<u8*>(v4) + 4) == -1 )
    {
      v6 = 5;
      if ( sbyte1(mem<s32>(gc<u8>(0x80348FE4))) < v3 + 1 )
        v6 = 7;
      v7 = P((char*)make_str("%1d", v3 + 1));
      print_number_font(40, v5, P(v7), 7, 2);
      print_font(64, v5, P((gc<u8>(0x805B3378) + 1 * (12))), 7, 2);
      print_font(272, v5, P((gc<u8>(0x8026F434))), v6, 2);
    }
    else
    {
      v8 = 0;
      v9 = 5;
      if ( sbyte1(mem<s32>(gc<u8>(0x80348FE4))) < v3 + 1 )
      {
        v8 = 7;
        v9 = 7;
      }
      v10 = P((char*)make_str("%1d", v3 + 1));
      print_number_font(40, v5, P(v10), v8, 2);
      print_font(64, v5, P((gc<u8>(0x805B3378) + 1 * (12))), v8, 2);
      v11 = mem<s16>(reinterpret_cast<u8*>(v4) + 4);
      v26 = 69;
      v12 = mem<s16>(gc<u8>(0x80348F08) + 2 * (v11));
      v13 = v12 / 16;
      v27 = v13;
      if ( v13 < 10 )
        v27 = v13 + 48;
      else
        v27 = v13 + 55;
      v14 = v12 & 0xF;
      v28 = v12 & 0xF;
      if ( (v12 & 0xFu) < 0xA )
        v28 = v14 + 48;
      else
        v28 = v14 + 55;
      v29 = 0;
      b_asc_to_sjis(P(v30), P(&v26));
      v30[3] = -32442;
      v30[4] = 0;
      print_font(272, v5, P((char*)v30), v9, 2);
      disp_dic(368, v5, 1, v12, v9, 255, 2);
    }
    ++v3;
    v5 += 24;
    v4 = P((s32*)((char*)v4 + 2));
  }
  while ( v3 < 4 );
  result = free_battle_layout_check(P(a1));
  if ( !result )
  {
    v16 = P((s16*)(gc<u8>(0x8034A7B0)));
    result = (s32)(gc<u8>(0x80348F08));
    v17 = -1;
    v18 = 0;
    v19 = 10;
    do
    {
      v20 = shiword(mem<s32>(gc<u8>(0x80348FE8)));
      if ( mem<s32>(gc<u8>(0x80348FE8)) >= 0 )
        v20 = mem<s16>(gc<u8>(0x80348F08) + 2 * (shiword(mem<s32>(gc<u8>(0x80348FE8)))));
      if ( v20 == mem<s16>(v16) )
      {
        v17 = v18;
      }
      else
      {
        v21 = (s16)mem<s32>(gc<u8>(0x80348FE8));
        if ( (mem<s32>(gc<u8>(0x80348FE8)) & 0x8000u) == 0 )
          v21 = mem<s16>(gc<u8>(0x80348F08) + 2 * ((s16)mem<s32>(gc<u8>(0x80348FE8))));
        if ( v21 == mem<s16>(v16) )
        {
          v17 = v18;
        }
        else
        {
          v22 = shiword(mem<s32>(gc<u8>(0x80348FEC)));
          if ( mem<s32>(gc<u8>(0x80348FEC)) >= 0 )
            v22 = mem<s16>(gc<u8>(0x80348F08) + 2 * (shiword(mem<s32>(gc<u8>(0x80348FEC)))));
          if ( v22 == mem<s16>(v16) )
          {
            v17 = v18;
          }
          else
          {
            v23 = (s16)mem<s32>(gc<u8>(0x80348FEC));
            if ( (mem<s32>(gc<u8>(0x80348FEC)) & 0x8000u) == 0 )
              v23 = mem<s16>(gc<u8>(0x80348F08) + 2 * ((s16)mem<s32>(gc<u8>(0x80348FEC))));
            if ( v23 == mem<s16>(v16) )
              v17 = v18;
          }
        }
      }
      ++v16;
      ++v18;
      --v19;
    }
    while ( v19 );
    if ( v17 >= 0 )
    {
      v24 = 8 * v17;
      print_font(24, 388, P((char*)mem<u32>(gc<u8>(0x8034A7C4) + 4 * (2 * v17))), 3, 2);
      { print_font(24, 412, P(mem<u32>((char*)(gc<u8>(0x8034A7C4)) + v24 + 4)), 3, 2); return 0; }
    }
  }
  return result;
}

// 80128F88 free_battle_layout_check__FP18BATTLE_D_MENU_WORK
s32 free_battle_layout_check(u8* a1) {
    s32 v1 = 0;
    s16* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32* v10 = nullptr;
    char* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;

  v1 = -1;
  v2 = P((s16*)(gc<u8>(0x8034A7B0)));
  v3 = 0;
  v4 = 10;
  do
  {
    v5 = shiword(mem<s32>(gc<u8>(0x80348FE8)));
    if ( mem<s32>(gc<u8>(0x80348FE8)) >= 0 )
      v5 = mem<s16>(gc<u8>(0x80348F08) + 2 * (shiword(mem<s32>(gc<u8>(0x80348FE8)))));
    if ( v5 == mem<s16>(v2) )
    {
      v1 = v3;
    }
    else
    {
      v6 = (s16)mem<s32>(gc<u8>(0x80348FE8));
      if ( (mem<s32>(gc<u8>(0x80348FE8)) & 0x8000u) == 0 )
        v6 = mem<s16>(gc<u8>(0x80348F08) + 2 * ((s16)mem<s32>(gc<u8>(0x80348FE8))));
      if ( v6 == mem<s16>(v2) )
      {
        v1 = v3;
      }
      else
      {
        v7 = shiword(mem<s32>(gc<u8>(0x80348FEC)));
        if ( mem<s32>(gc<u8>(0x80348FEC)) >= 0 )
          v7 = mem<s16>(gc<u8>(0x80348F08) + 2 * (shiword(mem<s32>(gc<u8>(0x80348FEC)))));
        if ( v7 == mem<s16>(v2) )
        {
          v1 = v3;
        }
        else
        {
          v8 = (s16)mem<s32>(gc<u8>(0x80348FEC));
          if ( (mem<s32>(gc<u8>(0x80348FEC)) & 0x8000u) == 0 )
            v8 = mem<s16>(gc<u8>(0x80348F08) + 2 * ((s16)mem<s32>(gc<u8>(0x80348FEC))));
          if ( v8 == mem<s16>(v2) )
            v1 = v3;
        }
      }
    }
    ++v2;
    ++v3;
    --v4;
  }
  while ( v4 );
  if ( v1 == -1 )
    return 1;
  v10 = P((gc<u8>(0x80348FE4)));
  v11 = P((char*)(gc<u8>(0x8034A814)) + 12 * v1);
  v12 = mem<u32>(v11);
  if ( sbyte1(mem<s32>(gc<u8>(0x80348FE4))) != mem<u32>(v11) )
    return 0;
  v13 = 0;
  v14 = mem<u32>(v11);
  if ( v12 > 0 )
  {
    do
    {
      v15 = mem<s16>(reinterpret_cast<u8*>(v10) + 4);
      if ( v15 >= 0 )
        v15 = mem<s16>(gc<u8>(0x80348F08) + 2 * (v15));
      if ( v15 != mem<s16>(reinterpret_cast<u8*>(v11) + 4) )
        break;
      v10 = P((s32*)((char*)v10 + 2));
      v11 += 2;
      ++v13;
      --v14;
    }
    while ( v14 );
  }
  return v13 == v12;
}

// 801290F4 d_b_menu__FP7task_st
void d_b_menu(task_st* t) {
    alignas(8) u8 frame_[72] = {};  // original stack layout
    s32 (&v9)[16] = *reinterpret_cast<s32 (*)[16]>(frame_ + 8);
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;

  v2 = P(&t->at<u8>(24));
  d_b_cursor(P(&t->at<u8>(24)));
  if ( (g_pad[0].trig & 0x100) != 0 )
  {
    v3 = at<u32>(v2, 56);
    if ( !v3 )
    {
      if ( at<s32>(v2, 52) >= 0 && mem<u32>((u32)(mem<u32>(gc<u8>(0x8034A774) + 4 * (at<u32>(v2, 32)))) + 4 * (4 * at<u32>(v2, 48) + 3)) == 1 )
      {
        Se_On(0, 1, 0);
        at<u32>(v2, 64) = P(at<u32>(v2, 52));
        mem<u32>(t) = reinterpret_cast<u32>(&d_b_menu_battle);
        set_fade_out();
        goto LABEL_35;
      }
LABEL_32:
      Se_On(0, 3, 0);
      goto LABEL_35;
    }
    if ( v3 != 1 )
    {
      if ( v3 != 2 )
        goto LABEL_35;
      v4 = free_battle_layout_check(P(v2));
      v5 = P((gc<u8>(0x80348FE4)));
      if ( shiword(mem<s32>(gc<u8>(0x80348FE8))) != -1 && sbyte1(mem<s32>(gc<u8>(0x80348FE4))) < 1 )
        v4 = 0;
      if ( (s16)mem<s32>(gc<u8>(0x80348FE8)) != -1 && sbyte1(mem<s32>(gc<u8>(0x80348FE4))) < 2 )
        v4 = 0;
      if ( shiword(mem<s32>(gc<u8>(0x80348FEC))) != -1 && sbyte1(mem<s32>(gc<u8>(0x80348FE4))) < 3 )
        v4 = 0;
      if ( (s16)mem<s32>(gc<u8>(0x80348FEC)) != -1 && sbyte1(mem<s32>(gc<u8>(0x80348FE4))) < 4 )
        v4 = 0;
      v6 = 0;
      v7 = sbyte1(mem<s32>(gc<u8>(0x80348FE4)));
      if ( sbyte1(mem<s32>(gc<u8>(0x80348FE4))) > 0 )
      {
        do
        {
          if ( mem<s16>(reinterpret_cast<u8*>(v5) + 4) != -1 )
            ++v6;
          v5 = P((s32*)((char*)v5 + 2));
          --v7;
        }
        while ( v7 );
      }
      if ( !v6 )
        v4 = 0;
      if ( v4 == 1 )
      {
        Se_On(0, 1, 0);
        mem<u32>(t) = reinterpret_cast<u32>(&d_b_menu_battle);
        set_fade_out();
        goto LABEL_35;
      }
      goto LABEL_32;
    }
    if ( get_enc_info(at<u32>(v2, 36), P(v9)) )
    {
      Se_On(0, 1, 0);
      at<u32>(v2, 64) = P((at<u32>(v2, 40) + 1) << 16);
      at<u32>(v2, 64) |= at<u32>(v2, 44) << 8;
      at<u32>(v2, 64) |= at<u32>(v2, 36);
      mem<u32>(t) = reinterpret_cast<u32>(&d_b_menu_battle);
      set_fade_out();
    }
    else
    {
      Se_On(0, 3, 0);
    }
  }
  else if ( g_resetRequest )
  {
    set_fade_out();
    mem<u32>(t) = reinterpret_cast<u32>(&d_b_menu_fin);
  }
LABEL_35:
  disp_d_battle(P(v2));
  { rand(); return; }
}

// 80129388 d_b_cursor__FP18BATTLE_D_MENU_WORK
s32 d_b_cursor(u8* a1) {
    alignas(8) u8 frame_[40] = {};  // original stack layout
    s32 (&v16)[8] = *reinterpret_cast<s32 (*)[8]>(frame_ + 8);
    u8*& v17 = *reinterpret_cast<u8**>(frame_ + 16);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32* v5 = nullptr;
    u8* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32* i = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 result = 0;

  v2 = mem<u32>(a1 + 56);
  v3 = mem<u32>(a1 + 60);
  if ( (g_pad[0].repeat & 1) != 0 )
  {
    if ( v3 > 8 )
    {
      if ( v2 )
      {
        switch ( v2 )
        {
          case 1:
            if ( v3 == 11 )
            {
              --mem<u32>(a1 + 40);
            }
            else if ( v3 >= 11 )
            {
              if ( v3 < 13 )
                --mem<u32>(a1 + 44);
            }
            else if ( v3 == 9 )
            {
              --mem<u32>(a1 + 36);
            }
            else
            {
              --mem<u32>(a1 + 68);
            }
            break;
          case 2:
            if ( v3 == 10 )
            {
              mem<s32>(gc<u8>(0x80348FE4)) = P(set_byte1(P(mem<s32>(gc<u8>(0x80348FE4))), byte1(P(mem<s32>(gc<u8>(0x80348FE4)))) - 1));
            }
            else if ( v3 >= 10 )
            {
              if ( v3 < 15 )
                --mem<u16>((gc<u8>(0x80348FE4)) + 2 * (v3 - 9));
            }
            else
            {
              --mem<u32>(a1 + 80);
            }
            break;
          case 3:
            if ( v3 == 12 )
            {
              --mem<s16>(gc<u8>(0x805AB8AC));
            }
            else if ( v3 >= 12 )
            {
              if ( v3 == 14 )
              {
                --mem<s32>(gc<u8>(0x805AB8B0));
              }
              else if ( v3 < 14 )
              {
                --mem<s16>(gc<u8>(0x805AB8AE));
              }
            }
            else if ( v3 == 10 )
            {
              mem<f32>(gc<u8>(0x805AB8A4)) = mem<f32>(gc<u8>(0x805AB8A4)) - mem<f32>(gc<u8>(0x805B3378) + 1 * (20));
            }
            else if ( v3 >= 10 )
            {
              mem<f32>(gc<u8>(0x805AB8A8)) = mem<f32>(gc<u8>(0x805AB8A8)) - mem<f32>(gc<u8>(0x805B3378) + 1 * (20));
            }
            else
            {
              mem<f32>(gc<u8>(0x805AB8A0)) = mem<f32>(gc<u8>(0x805AB8A0)) - mem<f32>(gc<u8>(0x805B3378) + 1 * (20));
            }
            break;
        }
      }
      else if ( v3 == 10 )
      {
        --mem<u32>(a1 + 48);
      }
      else if ( v3 < 10 )
      {
        --mem<u32>(a1 + 32);
      }
    }
    else if ( v3 == 8 )
    {
      mem<u32>(a1 + 56) = P(v2 - 1);
    }
    else if ( v3 )
    {
      if ( v3 >= 0 )
        --mem<u16>(&a1[2 * v3 + 92]);
    }
    else
    {
      --mem<u32>(a1 + 76);
    }
  }
  else if ( (g_pad[0].repeat & 2) != 0 )
  {
    if ( v3 > 8 )
    {
      if ( v2 )
      {
        switch ( v2 )
        {
          case 1:
            if ( v3 == 11 )
            {
              ++mem<u32>(a1 + 40);
            }
            else if ( v3 >= 11 )
            {
              if ( v3 < 13 )
                ++mem<u32>(a1 + 44);
            }
            else if ( v3 == 9 )
            {
              ++mem<u32>(a1 + 36);
            }
            else
            {
              ++mem<u32>(a1 + 68);
            }
            break;
          case 2:
            if ( v3 == 10 )
            {
              mem<s32>(gc<u8>(0x80348FE4)) = P(set_byte1(P(mem<s32>(gc<u8>(0x80348FE4))), byte1(P(mem<s32>(gc<u8>(0x80348FE4)))) + 1));
            }
            else if ( v3 >= 10 )
            {
              if ( v3 < 15 )
                ++mem<u16>((gc<u8>(0x80348FE4)) + 2 * (v3 - 9));
            }
            else
            {
              ++mem<u32>(a1 + 80);
            }
            break;
          case 3:
            if ( v3 == 12 )
            {
              ++mem<s16>(gc<u8>(0x805AB8AC));
            }
            else if ( v3 >= 12 )
            {
              if ( v3 == 14 )
              {
                ++mem<s32>(gc<u8>(0x805AB8B0));
              }
              else if ( v3 < 14 )
              {
                ++mem<s16>(gc<u8>(0x805AB8AE));
              }
            }
            else if ( v3 == 10 )
            {
              mem<f32>(gc<u8>(0x805AB8A4)) = mem<f32>(gc<u8>(0x805AB8A4)) + mem<f32>(gc<u8>(0x805B3378) + 1 * (20));
            }
            else if ( v3 >= 10 )
            {
              mem<f32>(gc<u8>(0x805AB8A8)) = mem<f32>(gc<u8>(0x805AB8A8)) + mem<f32>(gc<u8>(0x805B3378) + 1 * (20));
            }
            else
            {
              mem<f32>(gc<u8>(0x805AB8A0)) = mem<f32>(gc<u8>(0x805AB8A0)) + mem<f32>(gc<u8>(0x805B3378) + 1 * (20));
            }
            break;
        }
      }
      else if ( v3 == 10 )
      {
        ++mem<u32>(a1 + 48);
      }
      else if ( v3 < 10 )
      {
        ++mem<u32>(a1 + 32);
      }
    }
    else if ( v3 == 8 )
    {
      mem<u32>(a1 + 56) = P(v2 + 1);
    }
    else if ( v3 )
    {
      if ( v3 >= 0 )
        ++mem<u16>(&a1[2 * v3 + 92]);
    }
    else
    {
      ++mem<u32>(a1 + 76);
    }
  }
  if ( mem<u32>(a1 + 56) == 3 )
    d_b_cursor3(P(a1));
  d_b_cursor_common_check(P(a1));
  v4 = mem<u32>(a1 + 56);
  if ( v4 )
  {
    switch ( v4 )
    {
      case 1:
        if ( mem<u32>(a1 + 36) >= get_enc_cnt() )
          mem<u32>(a1 + 36) = 0;
        if ( mem<s32>(a1 + 36) < 0 )
          mem<u32>(a1 + 36) = P(get_enc_cnt() - 1);
        if ( get_enc_info(P(mem<u32>(a1 + 36)), P(v16)) )
        {
          v6 = P(v17);
          v7 = 1;
          while ( *v6 != 255 )
          {
            ++v7;
            v6 += 16;
          }
        }
        else
        {
          v7 = 0;
        }
        if ( mem<u32>(a1 + 68) >= v7 )
          mem<u32>(a1 + 68) = 0;
        if ( mem<s32>(a1 + 68) < 0 )
          mem<u32>(a1 + 68) = P(v7 - 1);
        if ( mem<s32>(a1 + 68) < 0 )
          mem<u32>(a1 + 68) = 0;
        if ( mem<s32>(a1 + 40) >= 10 )
          mem<u32>(a1 + 40) = 0;
        if ( mem<s32>(a1 + 40) < 0 )
          mem<u32>(a1 + 40) = 9;
        if ( mem<s32>(a1 + 44) >= 32 )
          mem<u32>(a1 + 44) = 0;
        if ( mem<s32>(a1 + 44) < 0 )
          mem<u32>(a1 + 44) = 31;
        break;
      case 2:
        v8 = mem<u32>(a1 + 60);
        if ( v8 >= 11 && v8 <= 14 )
        {
          if ( (g_pad[0].trig & 0x400) != 0 )
          {
            mem<u16>((gc<u8>(0x80348FE4)) + 2 * (v8 - 9)) = -1;
          }
          else if ( (g_pad[0].trig & 0x800) != 0 )
          {
            mem<u16>((gc<u8>(0x80348FE4)) + 2 * (v8 - 9)) += 8;
          }
          else if ( (g_pad[0].trig & 0x200) != 0 )
          {
            mem<u16>((gc<u8>(0x80348FE4)) + 2 * (v8 - 9)) -= 8;
          }
        }
        if ( shiword(mem<s32>(gc<u8>(0x80348FE8))) < -1 )
          mem<s32>(gc<u8>(0x80348FE8)) = P(set_hiword(P(mem<s32>(gc<u8>(0x80348FE8))), 109));
        if ( shiword(mem<s32>(gc<u8>(0x80348FE8))) >= 110 )
          mem<s32>(gc<u8>(0x80348FE8)) = P(set_hiword(P(mem<s32>(gc<u8>(0x80348FE8))), -1));
        if ( (s16)mem<s32>(gc<u8>(0x80348FE8)) < -1 )
          mem<s32>(gc<u8>(0x80348FE8)) = P(set_loword(P(mem<s32>(gc<u8>(0x80348FE8))), 109));
        if ( (s16)mem<s32>(gc<u8>(0x80348FE8)) >= 110 )
          mem<s32>(gc<u8>(0x80348FE8)) = P(set_loword(P(mem<s32>(gc<u8>(0x80348FE8))), -1));
        if ( shiword(mem<s32>(gc<u8>(0x80348FEC))) < -1 )
          mem<s32>(gc<u8>(0x80348FEC)) = P(set_hiword(P(mem<s32>(gc<u8>(0x80348FEC))), 109));
        if ( shiword(mem<s32>(gc<u8>(0x80348FEC))) >= 110 )
          mem<s32>(gc<u8>(0x80348FEC)) = P(set_hiword(P(mem<s32>(gc<u8>(0x80348FEC))), -1));
        if ( (s16)mem<s32>(gc<u8>(0x80348FEC)) < -1 )
          mem<s32>(gc<u8>(0x80348FEC)) = P(set_loword(P(mem<s32>(gc<u8>(0x80348FEC))), 109));
        if ( (s16)mem<s32>(gc<u8>(0x80348FEC)) >= 110 )
          mem<s32>(gc<u8>(0x80348FEC)) = P(set_loword(P(mem<s32>(gc<u8>(0x80348FEC))), -1));
        v9 = mem<u32>(a1 + 80);
        if ( v9 >= 0 )
        {
          if ( (s32)mem<s32>(gc<u8>(0x80348FF4) + 4 * (2 * v9)) < 0 )
            mem<u32>(a1 + 80) = 0;
        }
        else
        {
          v10 = 0;
          for ( i = P((gc<u8>(0x80348FF4))); mem<s32>(i) >= 0; i += 2 )
            ++v10;
          mem<u32>(a1 + 80) = P(v10 - 1);
        }
        break;
      case 3:
        if ( (g_pad[0].trig & 0x400) != 0 )
        {
          v12 = mem<u32>(a1 + 60);
          if ( v12 == 11 )
          {
            mem<f32>(gc<u8>(0x805AB8A8)) = mem<f32>(gc<u8>(0x805B3378) + 1 * (24));
          }
          else if ( v12 >= 11 )
          {
            if ( v12 == 13 )
            {
              mem<s16>(gc<u8>(0x805AB8AE)) = 0;
            }
            else if ( v12 < 13 )
            {
              mem<s16>(gc<u8>(0x805AB8AC)) = 0;
            }
          }
          else if ( v12 == 9 )
          {
            mem<f32>(gc<u8>(0x805AB8A0)) = mem<f32>(gc<u8>(0x805B3378) + 1 * (24));
          }
          else if ( v12 >= 9 )
          {
            mem<f32>(gc<u8>(0x805AB8A4)) = mem<f32>(gc<u8>(0x805B3378) + 1 * (24));
          }
        }
        if ( mem<s32>(gc<u8>(0x805AB8B0)) < 15 )
          mem<s32>(gc<u8>(0x805AB8B0)) = 15;
        if ( mem<s32>(gc<u8>(0x805AB8B0)) > 170 )
          mem<s32>(gc<u8>(0x805AB8B0)) = 170;
        if ( mem<s16>(gc<u8>(0x805AB8AC)) < -16384 )
          mem<s16>(gc<u8>(0x805AB8AC)) = -16384;
        if ( mem<s16>(gc<u8>(0x805AB8AC)) > 0x2000 )
          mem<s16>(gc<u8>(0x805AB8AC)) = 0x2000;
        break;
    }
  }
  else
  {
    v5 = P((s32*)mem<u32>(gc<u8>(0x8034A774) + 4 * (mem<u32>(a1 + 32))));
    if ( mem<s32>(v5) <= 0 )
    {
      mem<u32>(a1 + 52) = -1;
    }
    else
    {
      if ( mem<s32>(a1 + 48) < 0 )
        mem<u32>(a1 + 48) = P(mem<s32>(v5) - 1);
      if ( mem<u32>(a1 + 48) >= mem<s32>(v5) )
        mem<u32>(a1 + 48) = 0;
      mem<u32>(a1 + 52) = P(mem<s32>(v5 + (4 * mem<u32>(a1 + 48) + 4)));
    }
  }
  v13 = mem<u32>(a1 + 56);
  if ( v13 )
  {
    if ( v13 == 1 )
      v14 = 13;
    else
      v14 = 15;
  }
  else
  {
    v14 = 11;
  }
  result = (u16)g_pad[0].repeat;
  if ( (g_pad[0].repeat & 4) != 0 )
  {
    result = mem<u32>(a1 + 60);
    mem<u32>(a1 + 60) = P(result + 1);
    if ( result + 1 >= v14 )
      mem<u32>(a1 + 60) = 0;
  }
  else if ( (g_pad[0].repeat & 8) != 0 )
  {
    result = mem<u32>(a1 + 60);
    mem<u32>(a1 + 60) = P(result - 1);
    if ( result - 1 < 0 )
      mem<u32>(a1 + 60) = P(v14 - 1);
  }
  if ( mem<u32>(a1 + 60) != v3 && mem<u32>(a1 + 56) == v2 )
    return Se_On(0, 0, 0);
  return result;
}

// 80129C9C d_b_cursor_common_check__FP18BATTLE_D_MENU_WORK
s32 d_b_cursor_common_check(u8* a1) {
    s32 v1 = 0;

  if ( mem<s32>(a1 + 56) < 0 )
    mem<u32>(a1 + 56) = 3;
  if ( mem<s32>(a1 + 56) > 3 )
    mem<u32>(a1 + 56) = 0;
  if ( mem<s32>(a1 + 32) < 0 )
    mem<u32>(a1 + 32) = 11;
  if ( mem<s32>(a1 + 32) >= 12 )
    mem<u32>(a1 + 32) = 0;
  if ( sbyte1(mem<s32>(gc<u8>(0x80348FE4))) <= 0 )
    mem<s32>(gc<u8>(0x80348FE4)) = P(set_byte1(P(mem<s32>(gc<u8>(0x80348FE4))), 4));
  if ( sbyte1(mem<s32>(gc<u8>(0x80348FE4))) > 4 )
    mem<s32>(gc<u8>(0x80348FE4)) = P(set_byte1(P(mem<s32>(gc<u8>(0x80348FE4))), 1));
  if ( !mem<u32>(a1 + 60) )
  {
    if ( (g_pad[0].trig & 0x800) != 0 )
      mem<u32>(a1 + 76) += 10;
    if ( (g_pad[0].trig & 0x200) != 0 )
      mem<u32>(a1 + 76) -= 10;
    if ( mem<s32>(a1 + 76) <= 0 )
      mem<u32>(a1 + 76) = 1;
    if ( mem<s32>(a1 + 76) > 99 )
      mem<u32>(a1 + 76) = 99;
  }
  v1 = mem<u32>(a1 + 60);
  if ( v1 >= 1 && v1 <= 7 )
  {
    if ( (g_pad[0].trig & 0x400) != 0 )
      mem<u16>(&a1[2 * v1 + 92]) = -1;
    if ( (g_pad[0].trig & 0x800) != 0 )
      ++mem<u32>(a1 + 84);
    if ( (g_pad[0].trig & 0x200) != 0 )
      --mem<u32>(a1 + 84);
    if ( mem<s32>(a1 + 84) < 0 )
      mem<u32>(a1 + 84) = 1;
    if ( mem<s32>(a1 + 84) > 1 )
      mem<u32>(a1 + 84) = 0;
  }
  if ( mem<s16>(a1 + 94) == -2 )
    mem<u16>(a1 + 94) = 6;
  if ( mem<s16>(a1 + 94) >= 7 )
    mem<u16>(a1 + 94) = -1;
  if ( mem<s16>(a1 + 96) == -2 )
    mem<u16>(a1 + 96) = 6;
  if ( mem<s16>(a1 + 96) >= 7 )
    mem<u16>(a1 + 96) = -1;
  if ( mem<s16>(a1 + 98) == -2 )
    mem<u16>(a1 + 98) = 6;
  if ( mem<s16>(a1 + 98) >= 7 )
    mem<u16>(a1 + 98) = -1;
  if ( mem<s16>(a1 + 100) == -2 )
    mem<u16>(a1 + 100) = 6;
  if ( mem<s16>(a1 + 100) >= 7 )
    mem<u16>(a1 + 100) = -1;
  if ( mem<s16>(a1 + 102) == -2 )
    mem<u16>(a1 + 102) = 6;
  if ( mem<s16>(a1 + 102) >= 7 )
    mem<u16>(a1 + 102) = -1;
  if ( mem<s16>(a1 + 104) == -2 )
    mem<u16>(a1 + 104) = 6;
  if ( mem<s16>(a1 + 104) >= 7 )
    mem<u16>(a1 + 104) = -1;
  if ( mem<s16>(a1 + 106) == -2 )
    mem<u16>(a1 + 106) = 6;
  if ( mem<s16>(a1 + 106) >= 7 )
    mem<u16>(a1 + 106) = -1;
  mem<u16>(a1 + 92) = 0;
  if ( mem<s16>(a1 + 94) != -1 )
    ++mem<u16>(a1 + 92);
  if ( mem<s16>(a1 + 96) != -1 )
    ++mem<u16>(a1 + 92);
  if ( mem<s16>(a1 + 98) != -1 )
    ++mem<u16>(a1 + 92);
  if ( mem<s16>(a1 + 100) != -1 )
    ++mem<u16>(a1 + 92);
  if ( mem<s16>(a1 + 102) != -1 )
    ++mem<u16>(a1 + 92);
  if ( mem<s16>(a1 + 104) != -1 )
    ++mem<u16>(a1 + 92);
  if ( mem<s16>(a1 + 106) != -1 )
    ++mem<u16>(a1 + 92);
  return (s32)a1;
}

// 80129FC0 d_b_cursor3__FP18BATTLE_D_MENU_WORK
f32 d_b_cursor3(u8* a1) {
    s32 v1 = 0;
    s16 v2 = 0;
    s32 v3 = 0;
    f32 result = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;

  if ( (g_pad[0].trig & 0x200) != 0 )
    mem<u32>(a1 + 56) = 2;
  if ( (g_pad[0].held & 0x800) != 0 )
  {
    v1 = 15;
    v2 = 22;
  }
  else
  {
    v1 = 30;
    v2 = 91;
  }
  v3 = mem<u32>(a1 + 60);
  if ( v3 == 11 )
  {
    if ( (g_pad[0].held & 0x40) != 0 )
    {
      v9 = v1 ^ 0x80000000;
      result = mem<f32>(gc<u8>(0x805B3378) + 1 * (36));
      mem<f32>(gc<u8>(0x805AB8A8)) = mem<f32>(gc<u8>(0x805AB8A8)) - (f32)((f32)v9 - (f32)mem<f64>(gc<u8>(0x805B3378) + 1 * (32)));
    }
    if ( (g_pad[0].held & 0x20) != 0 )
    {
      v10 = v1 ^ 0x80000000;
      mem<f32>(gc<u8>(0x805AB8A8)) = mem<f32>(gc<u8>(0x805AB8A8)) + (f32)((f32)v10 - (f32)mem<f64>(gc<u8>(0x805B3378) + 1 * (32)));
      return mem<f32>(gc<u8>(0x805B3378) + 1 * (36));
    }
  }
  else if ( v3 >= 11 )
  {
    if ( v3 == 13 )
    {
      if ( (g_pad[0].held & 0x40) != 0 )
        mem<s16>(gc<u8>(0x805AB8AE)) -= v2;
      if ( (g_pad[0].held & 0x20) != 0 )
        mem<s16>(gc<u8>(0x805AB8AE)) += v2;
    }
    else if ( v3 < 13 )
    {
      if ( (g_pad[0].held & 0x40) != 0 )
        mem<s16>(gc<u8>(0x805AB8AC)) -= v2;
      if ( (g_pad[0].held & 0x20) != 0 )
        mem<s16>(gc<u8>(0x805AB8AC)) += v2;
    }
  }
  else if ( v3 == 9 )
  {
    if ( (g_pad[0].held & 0x40) != 0 )
    {
      v5 = v1 ^ 0x80000000;
      result = mem<f32>(gc<u8>(0x805B3378) + 1 * (36));
      mem<f32>(gc<u8>(0x805AB8A0)) = mem<f32>(gc<u8>(0x805AB8A0)) - (f32)((f32)v5 - (f32)mem<f64>(gc<u8>(0x805B3378) + 1 * (32)));
    }
    if ( (g_pad[0].held & 0x20) != 0 )
    {
      v6 = v1 ^ 0x80000000;
      mem<f32>(gc<u8>(0x805AB8A0)) = mem<f32>(gc<u8>(0x805AB8A0)) + (f32)((f32)v6 - (f32)mem<f64>(gc<u8>(0x805B3378) + 1 * (32)));
      return mem<f32>(gc<u8>(0x805B3378) + 1 * (36));
    }
  }
  else if ( v3 >= 9 )
  {
    if ( (g_pad[0].held & 0x40) != 0 )
    {
      v7 = v1 ^ 0x80000000;
      result = mem<f32>(gc<u8>(0x805B3378) + 1 * (36));
      mem<f32>(gc<u8>(0x805AB8A4)) = mem<f32>(gc<u8>(0x805AB8A4)) - (f32)((f32)v7 - (f32)mem<f64>(gc<u8>(0x805B3378) + 1 * (32)));
    }
    if ( (g_pad[0].held & 0x20) != 0 )
    {
      v8 = v1 ^ 0x80000000;
      mem<f32>(gc<u8>(0x805AB8A4)) = mem<f32>(gc<u8>(0x805AB8A4)) + (f32)((f32)v8 - (f32)mem<f64>(gc<u8>(0x805B3378) + 1 * (32)));
      return mem<f32>(gc<u8>(0x805B3378) + 1 * (36));
    }
  }
  return result;
}

// 8012A1C0 d_b_menu_load_wait__FP7task_st
void d_b_menu_load_wait(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;
    s32* v5 = nullptr;
    u64 v6 = 0;
    s32 battle_back__FUx = 0;
    char* v8 = nullptr;

  result = arc_sync(0);
  if ( !result )
  {
    v3 = P((gc<u8>(0x80348228)));
    v4 = 0;
    v5 = P((gc<u8>(0x80348FF4)));
    while ( mem<u32>(v3) )
    {
      v6 = name2id(P(mem<u32>(v3)));
      battle_back__FUx = get_battle_back(v6);
      v8 = P(mem<u32>(v3));
      v3 += 21;
      mem<s32>(v5) = P(battle_back__FUx);
      ++v4;
      mem<s32>(v5 + (1)) = P((s32)v8);
      v5 += 2;
    }
    mem<s32>(gc<u8>(0x80348FF4) + 4 * (2 * v4)) = -1;
    mem<s32>(gc<u8>(0x80348FF4) + 4 * (2 * v4 + 1)) = 0;
    mem<u32>(t) = reinterpret_cast<u32>(&d_b_menu);
    return;
  }
  return;
}

// 8012A284 b_d_menu_init__FP7task_st
void b_d_menu_init(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    u64 v4 = 0;
    s32 battle_back__FUx = 0;
    u8* v6 = nullptr;
    s32* v7 = nullptr;
    s32 i = 0;
    char v9 = 0;
    u8* v10 = nullptr;
    s32 result = 0;
    u32 v12 = 0;
    s32 v13 = 0;

  v2 = P(&t->at<u8>(24));
  heya_status_init();
  g_pauseCount = 0;
  mem<u32>(t) = reinterpret_cast<u32>(&d_b_menu_load_wait);
  at<u32>(v2, 32) = 0;
  at<u32>(v2, 48) = 0;
  at<u32>(v2, 36) = 0;
  at<u32>(v2, 40) = 0;
  at<u32>(v2, 44) = 1;
  at<u32>(v2, 56) = 2;
  v3 = (&G<s32>(0x804A2CA8))[0];
  at<u32>(v2, 76) = P((&G<s32>(0x804A2CA8))[0]);
  at<u32>(v2, 72) = P(v3);
  at<u32>(v2, 68) = 0;
  at<u32>(v2, 60) = 0;
  *v2 = 0;
  v4 = name2id(P((gc<u8>(0x805B3378) + 1 * (40))));
  battle_back__FUx = get_battle_back(v4);
  at<u32>(v2, 80) = P(battle_back__FUx);
  G<s32>(0x805ABE10) = P((s16)Serch_PushARAM());
  v6 = P(v2);
  at<u32>(v2, 84) = 0;
  v7 = P(&g_frameCount);
  for ( i = 0; i < G<u8>(0x804A3294); ++i )
  {
    v9 = mem<u8>(reinterpret_cast<u8*>(v7) + 4661);
    v7 = P((s32*)((char*)v7 + 1));
    at<u16>(v6, 94) = P(v9);
    v6 += 2;
  }
  v10 = P(&v2[2 * i]);
  result = 7 - i;
  if ( i < 7 )
  {
    v12 = (u32)result >> 3;
    if ( !((u32)result >> 3) )
      goto LABEL_8;
    do
    {
      at<u16>(v10, 94) = -1;
      at<u16>(v10, 96) = -1;
      at<u16>(v10, 98) = -1;
      at<u16>(v10, 100) = -1;
      at<u16>(v10, 102) = -1;
      at<u16>(v10, 104) = -1;
      at<u16>(v10, 106) = -1;
      at<u16>(v10, 108) = -1;
      v10 += 16;
      --v12;
    }
    while ( v12 );
    result &= 7u;
    if ( result )
    {
LABEL_8:
      v13 = result;
      do
      {
        at<u16>(v10, 94) = -1;
        v10 += 2;
        --v13;
      }
      while ( v13 );
    }
  }
  at<u16>(v2, 92) = P(G<u8>(0x804A3294));
  return;
}
