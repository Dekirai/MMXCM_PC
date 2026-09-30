// script.o: event script dispatch and the per-area NPC flag setup of stage 2.
#include "game/script.h"

#include "game/field.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/subsystems.h"

namespace {
// 80038594 flag_set_dummy__Fv
s32 flag_set_dummy() {
  if ( g_scenario != 2 && (u32)(g_scenario - 3) > 1 )
  {
    if ( g_scenario == 5 )
    {
      check_flag(932);
    }
    else if ( g_scenario == 6 )
    {
      check_flag(965);
    }
    else if ( (u32)(g_scenario - 7) > 1 && g_scenario == 9 )
    {
      check_flag(1146);
    }
  }
  return 0;
}

// 80038618 flag_set_s0219s0223__Fv
s32 flag_set_s0219s0223() {
    s32 v0 = 0;
    s16 v1 = 0;

  v0 = 0;
  flag_on(331);
  flag_on(332);
  flag_on(333);
  if ( g_scenario == 3 )
  {
    flag_off(331);
    flag_off(333);
    v0 = 1;
    v1 = g_word21CE++;
    make_arc_tbl(0, v1, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
  }
  else if ( g_scenario >= 4 )
  {
    flag_off(331);
    flag_off(332);
  }
  if ( v0 > 0 )
  {
    make_arc_tbl(v0, 99, nullptr);
    load_arc(0);
  }
  return (s16)v0;
}

// 800386E8 flag_set_s0221__Fv
s32 flag_set_s0221() {
    s32 v0 = 0;
    s16 v1 = 0;
    s16 v2 = 0;
    s16 v3 = 0;

  v0 = 0;
  flag_on(337);
  flag_on(338);
  flag_on(339);
  flag_on(340);
  switch ( g_scenario )
  {
    case 3:
    case 4:
    case 5:
      goto LABEL_5;
    case 6:
      if ( !check_flag(965) )
      {
LABEL_5:
        flag_off(337);
        flag_off(338);
        v1 = g_word21CE++;
        make_arc_tbl(0, v1, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
        v2 = g_word21CE++;
        v0 = 2;
        make_arc_tbl(1, v2, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
        break;
      }
      goto LABEL_12;
    case 7:
    case 8:
    case 9:
LABEL_12:
      flag_off(339);
      v0 = 1;
      v3 = g_word21CE++;
      make_arc_tbl(0, v3, P(rd32(gc<u8>(0x802C1D88) + 4 * (0))));
      break;
  }
  if ( v0 > 0 )
  {
    make_arc_tbl(v0, 99, nullptr);
    load_arc(0);
  }
  return (s16)v0;
}

// 80038A04 flag_set_s0220__Fv
s32 flag_set_s0220() {
    s32 v0 = 0;
    s16 v1 = 0;

  v0 = 0;
  flag_on(336);
  if ( g_scenario == 10 )
  {
    flag_off(336);
    v0 = 1;
    v1 = g_word21CE++;
    make_arc_tbl(0, v1, P(rd32(gc<u8>(0x802C1D88) + 4 * (0))));
  }
  if ( v0 > 0 )
  {
    make_arc_tbl(v0, 99, nullptr);
    load_arc(0);
  }
  return (s16)v0;
}

// 80038AA0 flag_set_s0218__Fv
s32 flag_set_s0218() {
    s16 v0 = 0;
    s16 v1 = 0;
    s16 v2 = 0;
    s16 v3 = 0;
    s16 v4 = 0;
    s16 v5 = 0;
    s16 v6 = 0;
    s16 v7 = 0;
    s16 v8 = 0;
    s16 v9 = 0;
    s16 v10 = 0;
    s16 v11 = 0;
    s16 v12 = 0;

  flag_on(319);
  flag_on(320);
  flag_on(321);
  flag_on(322);
  flag_on(323);
  flag_on(324);
  flag_on(325);
  flag_on(326);
  flag_on(327);
  v0 = 1;
  v1 = g_word21CE++;
  make_arc_tbl(0, v1, P(rd32(gc<u8>(0x802C1D34) + 4 * (0))));
  switch ( g_scenario )
  {
    case 3:
      if ( check_flag(801) )
        flag_off(320);
      else
        flag_off(319);
      flag_off(327);
      v2 = g_word21CE++;
      make_arc_tbl(1, v2, P(rd32(gc<u8>(0x802C1D80) + 4 * (0))));
      v3 = g_word21CE;
      v0 = 3;
      ++g_word21CE;
      make_arc_tbl(2, v3, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      break;
    case 4:
      flag_off(320);
      flag_off(327);
      v4 = g_word21CE++;
      make_arc_tbl(1, v4, P(rd32(gc<u8>(0x802C1D80) + 4 * (0))));
      v5 = g_word21CE;
      v0 = 3;
      ++g_word21CE;
      make_arc_tbl(2, v5, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      break;
    case 5:
      flag_off(320);
      flag_off(321);
      v6 = g_word21CE++;
      make_arc_tbl(1, v6, P(rd32(gc<u8>(0x802C1D80) + 4 * (0))));
      v7 = g_word21CE++;
      make_arc_tbl(2, v7, P(rd32(gc<u8>(0x802C1D74) + 4 * (0))));
      if ( check_flag(932) )
        flag_off(323);
      else
        flag_off(322);
LABEL_12:
      v8 = g_word21CE;
      v0 = 4;
      ++g_word21CE;
      make_arc_tbl(3, v8, P(rd32(gc<u8>(0x802C1D84) + 4 * (0))));
      break;
    case 6:
      flag_off(320);
      flag_off(327);
      v9 = g_word21CE++;
      make_arc_tbl(1, v9, P(rd32(gc<u8>(0x802C1D80) + 4 * (0))));
      v10 = g_word21CE++;
      make_arc_tbl(2, v10, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      if ( check_flag(965) )
        flag_off(325);
      else
        flag_off(324);
      goto LABEL_12;
    case 7:
    case 8:
    case 9:
    case 10:
      flag_off(321);
      flag_off(326);
      v11 = g_word21CE++;
      make_arc_tbl(1, v11, P(rd32(gc<u8>(0x802C1D74) + 4 * (0))));
      v12 = g_word21CE;
      v0 = 3;
      ++g_word21CE;
      make_arc_tbl(2, v12, P(rd32(gc<u8>(0x802C1D84) + 4 * (0))));
      break;
  }
  make_arc_tbl(v0, 99, nullptr);
  load_arc(0);
  return v0;
}

// 80038F10 flag_set_s0217__Fv
s32 flag_set_s0217() {
    s16 v0 = 0;
    s16 v1 = 0;
    s16 v2 = 0;
    s16 v3 = 0;
    s16 v4 = 0;
    s16 v5 = 0;
    s16 v6 = 0;

  flag_on(314);
  flag_on(315);
  flag_on(316);
  flag_on(317);
  flag_on(318);
  v0 = 1;
  v1 = g_word21CE++;
  make_arc_tbl(0, v1, P(rd32(gc<u8>(0x802C1D8C) + 4 * (0))));
  if ( g_scenario != 3 )
  {
    switch ( g_scenario )
    {
      case 4:
        if ( !check_flag(908) )
        {
          flag_off(314);
          break;
        }
LABEL_8:
        flag_off(314);
        flag_off(316);
        v2 = g_word21CE;
        v0 = 2;
        ++g_word21CE;
        make_arc_tbl(1, v2, P(rd32(gc<u8>(0x802C1D78) + 4 * (0))));
        break;
      case 5:
        if ( check_flag(932) )
        {
          flag_off(314);
          flag_off(316);
          flag_off(317);
          v3 = g_word21CE++;
          make_arc_tbl(1, v3, P(rd32(gc<u8>(0x802C1D78) + 4 * (0))));
          v4 = g_word21CE;
          v0 = 3;
          ++g_word21CE;
          make_arc_tbl(2, v4, P(rd32(gc<u8>(0x802C1D7C) + 4 * (0))));
          break;
        }
        goto LABEL_8;
      case 6:
      case 7:
      case 8:
      case 9:
      case 10:
        flag_off(315);
        flag_off(316);
        flag_off(318);
        v5 = g_word21CE++;
        make_arc_tbl(1, v5, P(rd32(gc<u8>(0x802C1D78) + 4 * (0))));
        v6 = g_word21CE;
        v0 = 3;
        ++g_word21CE;
        make_arc_tbl(2, v6, P(rd32(gc<u8>(0x802C1D7C) + 4 * (0))));
        break;
    }
  }
  make_arc_tbl(v0, 99, nullptr);
  load_arc(0);
  return v0;
}

// 800392D8 flag_set_s0216__Fv
s32 flag_set_s0216() {
    s32 v0 = 0;
    s16 v1 = 0;
    s16 v2 = 0;
    s16 v3 = 0;
    s16 v4 = 0;
    s16 v5 = 0;
    s16 v6 = 0;
    s16 v7 = 0;
    s16 v8 = 0;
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
    s16 v20 = 0;
    s16 v21 = 0;
    s16 v22 = 0;
    s16 v23 = 0;
    s16 v24 = 0;
    s16 v25 = 0;
    s16 v26 = 0;

  v0 = 0;
  flag_on(291);
  flag_on(292);
  flag_on(293);
  flag_on(294);
  flag_on(295);
  flag_on(296);
  flag_on(297);
  flag_on(298);
  flag_on(299);
  flag_on(300);
  flag_on(301);
  flag_on(302);
  flag_on(303);
  flag_on(304);
  flag_on(305);
  flag_on(306);
  flag_on(307);
  flag_on(308);
  flag_on(309);
  flag_on(310);
  flag_on(311);
  flag_on(312);
  switch ( g_scenario )
  {
    case 3:
      goto LABEL_15;
    case 4:
      flag_off(310);
      flag_off(298);
      flag_off(292);
      flag_off(306);
      v1 = g_word21CE++;
      make_arc_tbl(0, v1, P(rd32(gc<u8>(0x802C1D44) + 4 * (0))));
      v2 = g_word21CE++;
      make_arc_tbl(1, v2, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      v3 = g_word21CE++;
      make_arc_tbl(2, v3, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      v4 = g_word21CE++;
      v0 = 4;
      make_arc_tbl(3, v4, P(rd32(gc<u8>(0x802C1D40) + 4 * (0))));
      break;
    case 5:
      flag_off(302);
      flag_off(293);
      flag_off(311);
      flag_off(307);
      v5 = g_word21CE++;
      make_arc_tbl(0, v5, P(rd32(gc<u8>(0x802C1D28) + 4 * (0))));
      v6 = g_word21CE++;
      make_arc_tbl(1, v6, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      v7 = g_word21CE++;
      make_arc_tbl(2, v7, P(rd32(gc<u8>(0x802C1D44) + 4 * (0))));
      v8 = g_word21CE++;
      v0 = 4;
      make_arc_tbl(3, v8, P(rd32(gc<u8>(0x802C1D40) + 4 * (0))));
      break;
    case 6:
      flag_off(294);
      flag_off(303);
      flag_off(299);
      flag_off(308);
      v9 = g_word21CE++;
      make_arc_tbl(0, v9, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      v10 = g_word21CE++;
      make_arc_tbl(1, v10, P(rd32(gc<u8>(0x802C1D28) + 4 * (0))));
      v11 = g_word21CE++;
      make_arc_tbl(2, v11, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      v12 = g_word21CE++;
      v0 = 4;
      make_arc_tbl(3, v12, P(rd32(gc<u8>(0x802C1D40) + 4 * (0))));
      break;
    case 7:
      flag_off(295);
      flag_off(304);
      flag_off(300);
      flag_off(312);
      v13 = g_word21CE++;
      make_arc_tbl(0, v13, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      v14 = g_word21CE++;
      make_arc_tbl(1, v14, P(rd32(gc<u8>(0x802C1D28) + 4 * (0))));
      v15 = g_word21CE++;
      make_arc_tbl(2, v15, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      v16 = g_word21CE++;
      v0 = 4;
      make_arc_tbl(3, v16, P(rd32(gc<u8>(0x802C1D44) + 4 * (0))));
      break;
    case 8:
      flag_off(291);
      flag_off(297);
      flag_off(301);
      flag_off(305);
      v17 = g_word21CE++;
      make_arc_tbl(0, v17, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      v18 = g_word21CE++;
      make_arc_tbl(1, v18, P(rd32(gc<u8>(0x802C1D28) + 4 * (0))));
      v19 = g_word21CE++;
      make_arc_tbl(2, v19, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      v20 = g_word21CE++;
      v0 = 4;
      make_arc_tbl(3, v20, P(rd32(gc<u8>(0x802C1D40) + 4 * (0))));
      break;
    case 9:
      flag_off(296);
      flag_off(309);
      v21 = g_word21CE++;
      make_arc_tbl(0, v21, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      v22 = g_word21CE++;
      v0 = 2;
      make_arc_tbl(1, v22, P(rd32(gc<u8>(0x802C1D40) + 4 * (0))));
      break;
    case 10:
LABEL_15:
      flag_off(291);
      flag_off(297);
      flag_off(301);
      flag_off(305);
      v23 = g_word21CE++;
      make_arc_tbl(0, v23, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      v24 = g_word21CE++;
      make_arc_tbl(1, v24, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      v25 = g_word21CE++;
      make_arc_tbl(2, v25, P(rd32(gc<u8>(0x802C1D28) + 4 * (0))));
      v26 = g_word21CE++;
      v0 = 4;
      make_arc_tbl(3, v26, P(rd32(gc<u8>(0x802C1D40) + 4 * (0))));
      break;
  }
  if ( v0 > 0 )
  {
    make_arc_tbl(v0, 99, nullptr);
    load_arc(0);
  }
  return (s16)v0;
}

// 8003994C flag_set_s0215__Fv
s32 flag_set_s0215() {
    s32 v0 = 0;
    s16 v1 = 0;
    s16 v2 = 0;
    s16 v3 = 0;
    s16 v4 = 0;

  v0 = 0;
  flag_on(286);
  flag_on(287);
  flag_on(288);
  flag_on(289);
  switch ( g_scenario )
  {
    case 3:
    case 4:
    case 5:
      goto LABEL_13;
    case 6:
      flag_off(289);
      flag_off(287);
      v1 = g_word21CE++;
      make_arc_tbl(0, v1, P(rd32(gc<u8>(0x802C1D74) + 4 * (0))));
      v2 = g_word21CE++;
      v0 = 2;
      make_arc_tbl(1, v2, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      break;
    case 7:
    case 8:
      goto LABEL_13;
    case 9:
      flag_off(288);
      v0 = 1;
      v3 = g_word21CE++;
      make_arc_tbl(0, v3, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      break;
    case 10:
LABEL_13:
      flag_off(286);
      v0 = 1;
      v4 = g_word21CE++;
      make_arc_tbl(0, v4, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      break;
  }
  if ( v0 > 0 )
  {
    make_arc_tbl(v0, 99, nullptr);
    load_arc(0);
  }
  return (s16)v0;
}

// 80039BE8 flag_set_s0212__Fv
s32 flag_set_s0212() {
    s32 v0 = 0;
    s16 v1 = 0;
    s16 v2 = 0;
    s16 v3 = 0;
    s16 v4 = 0;
    s16 v5 = 0;
    s16 v6 = 0;
    s16 v7 = 0;
    s16 v8 = 0;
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
    s16 v20 = 0;
    s16 v21 = 0;
    s16 v22 = 0;
    s16 v23 = 0;

  v0 = 0;
  flag_on(253);
  flag_on(254);
  flag_on(255);
  flag_on(256);
  flag_on(257);
  flag_on(258);
  flag_on(259);
  flag_on(260);
  flag_on(261);
  flag_on(262);
  flag_on(263);
  flag_on(264);
  flag_on(265);
  flag_on(266);
  flag_on(267);
  flag_on(268);
  flag_on(269);
  flag_on(270);
  flag_on(271);
  flag_on(272);
  flag_on(273);
  flag_on(274);
  flag_on(275);
  flag_on(276);
  flag_on(277);
  flag_on(278);
  flag_on(279);
  flag_on(247);
  flag_on(248);
  switch ( g_scenario )
  {
    case 2:
      if ( check_flag(372) || !check_flag(347) )
      {
        if ( check_flag(370) )
          flag_off(247);
      }
      else
      {
        flag_off(248);
      }
      v0 = 1;
      v1 = g_word21CE++;
      make_arc_tbl(0, v1, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      break;
    case 3:
      flag_off(253);
      flag_off(258);
      flag_off(265);
      flag_off(270);
      v2 = g_word21CE++;
      make_arc_tbl(0, v2, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      v3 = g_word21CE++;
      make_arc_tbl(1, v3, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      v4 = g_word21CE++;
      v0 = 3;
      make_arc_tbl(2, v4, P(rd32(gc<u8>(0x802C1D28) + 4 * (0))));
      break;
    case 4:
      flag_off(254);
      flag_off(259);
      flag_off(266);
      flag_off(271);
      v5 = g_word21CE++;
      make_arc_tbl(0, v5, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      v6 = g_word21CE++;
      make_arc_tbl(1, v6, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      v7 = g_word21CE++;
      v0 = 3;
      make_arc_tbl(2, v7, P(rd32(gc<u8>(0x802C1D28) + 4 * (0))));
      break;
    case 5:
      flag_off(260);
      flag_off(274);
      flag_off(267);
      flag_off(255);
      v8 = g_word21CE++;
      make_arc_tbl(0, v8, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      v9 = g_word21CE++;
      make_arc_tbl(1, v9, P(rd32(gc<u8>(0x802C1D40) + 4 * (0))));
      v10 = g_word21CE++;
      v0 = 3;
      make_arc_tbl(2, v10, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      break;
    case 6:
      flag_off(261);
      flag_off(275);
      flag_off(268);
      flag_off(256);
      v11 = g_word21CE++;
      make_arc_tbl(0, v11, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      v12 = g_word21CE++;
      make_arc_tbl(1, v12, P(rd32(gc<u8>(0x802C1D40) + 4 * (0))));
      v13 = g_word21CE++;
      v0 = 3;
      make_arc_tbl(2, v13, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      break;
    case 7:
      flag_off(262);
      flag_off(272);
      flag_off(276);
      flag_off(257);
      v14 = g_word21CE++;
      make_arc_tbl(0, v14, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      v15 = g_word21CE++;
      make_arc_tbl(1, v15, P(rd32(gc<u8>(0x802C1D28) + 4 * (0))));
      v16 = g_word21CE++;
      make_arc_tbl(2, v16, P(rd32(gc<u8>(0x802C1D40) + 4 * (0))));
      v17 = g_word21CE++;
      v0 = 4;
      make_arc_tbl(3, v17, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      break;
    case 8:
      flag_off(263);
      flag_off(273);
      flag_off(269);
      flag_off(277);
      v18 = g_word21CE++;
      make_arc_tbl(0, v18, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      v19 = g_word21CE++;
      make_arc_tbl(1, v19, P(rd32(gc<u8>(0x802C1D28) + 4 * (0))));
      v20 = g_word21CE++;
      v0 = 3;
      make_arc_tbl(2, v20, P(rd32(gc<u8>(0x802C1D44) + 4 * (0))));
      break;
    case 9:
      flag_off(278);
      v0 = 1;
      v21 = g_word21CE++;
      make_arc_tbl(0, v21, P(rd32(gc<u8>(0x802C1D44) + 4 * (0))));
      break;
    case 10:
      flag_off(279);
      flag_off(264);
      v22 = g_word21CE++;
      make_arc_tbl(0, v22, P(rd32(gc<u8>(0x802C1D44) + 4 * (0))));
      v23 = g_word21CE++;
      v0 = 2;
      make_arc_tbl(1, v23, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      break;
  }
  if ( v0 > 0 )
  {
    make_arc_tbl(v0, 99, nullptr);
    load_arc(0);
  }
  return (s16)v0;
}

// 8003A1F8 flag_set_s0211__Fv
s32 flag_set_s0211() {
    s32 v0 = 0;
    s16 v1 = 0;
    s16 v2 = 0;
    s16 v3 = 0;
    s16 v4 = 0;
    s16 v5 = 0;
    s16 v6 = 0;
    s16 v7 = 0;
    s16 v8 = 0;
    s16 v9 = 0;
    s16 v10 = 0;
    s16 v11 = 0;
    s16 v12 = 0;
    s16 v13 = 0;

  v0 = 0;
  flag_on(239);
  flag_on(240);
  flag_on(241);
  flag_on(242);
  flag_on(243);
  flag_on(244);
  flag_on(245);
  flag_on(246);
  switch ( g_scenario )
  {
    case 2:
      v1 = g_word21CE;
      v0 = 1;
      ++g_word21CE;
      make_arc_tbl(0, v1, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      break;
    case 3:
    case 4:
      goto LABEL_20;
    case 5:
      flag_off(240);
      flag_off(244);
      v2 = g_word21CE++;
      make_arc_tbl(0, v2, P(rd32(gc<u8>(0x802C1D18) + 4 * (0))));
      v3 = g_word21CE++;
      v0 = 2;
      make_arc_tbl(1, v3, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      break;
    case 6:
      flag_off(241);
      flag_off(245);
      v4 = g_word21CE++;
      make_arc_tbl(0, v4, P(rd32(gc<u8>(0x802C1D18) + 4 * (0))));
      v5 = g_word21CE++;
      v0 = 2;
      make_arc_tbl(1, v5, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      break;
    case 7:
      flag_off(242);
      flag_off(246);
      v6 = g_word21CE++;
      make_arc_tbl(0, v6, P(rd32(gc<u8>(0x802C1D18) + 4 * (0))));
      v7 = g_word21CE++;
      v0 = 2;
      make_arc_tbl(1, v7, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      break;
    case 8:
      flag_off(239);
      flag_off(244);
      v8 = g_word21CE++;
      make_arc_tbl(0, v8, P(rd32(gc<u8>(0x802C1D18) + 4 * (0))));
      v9 = g_word21CE++;
      v0 = 2;
      make_arc_tbl(1, v9, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      break;
    case 9:
      if ( check_flag(1146) )
      {
        flag_off(241);
        flag_off(245);
      }
      else
      {
        flag_off(239);
        flag_off(244);
      }
      v10 = g_word21CE++;
      make_arc_tbl(0, v10, P(rd32(gc<u8>(0x802C1D18) + 4 * (0))));
      v11 = g_word21CE++;
      v0 = 2;
      make_arc_tbl(1, v11, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      break;
    case 10:
LABEL_20:
      flag_off(239);
      flag_off(243);
      v12 = g_word21CE++;
      make_arc_tbl(0, v12, P(rd32(gc<u8>(0x802C1D18) + 4 * (0))));
      v13 = g_word21CE++;
      v0 = 2;
      make_arc_tbl(1, v13, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      break;
  }
  if ( v0 > 0 )
  {
    make_arc_tbl(v0, 99, nullptr);
    load_arc(0);
  }
  return (s16)v0;
}

// 8003A620 flag_set_s0210__Fv
s32 flag_set_s0210() {
    s32 v0 = 0;
    s16 v1 = 0;
    s16 v2 = 0;
    s16 v3 = 0;
    s16 v4 = 0;
    s16 v5 = 0;
    s16 v6 = 0;
    s16 v7 = 0;
    s16 v8 = 0;
    s16 v9 = 0;
    s16 v10 = 0;
    s16 v11 = 0;
    s16 v12 = 0;

  v0 = 0;
  flag_on(225);
  flag_on(226);
  flag_on(227);
  flag_on(228);
  flag_on(229);
  flag_on(230);
  flag_on(231);
  flag_on(232);
  flag_on(233);
  flag_on(234);
  flag_on(235);
  flag_on(236);
  flag_on(237);
  switch ( g_scenario )
  {
    case 3:
      goto LABEL_21;
    case 4:
      flag_off(226);
      v0 = 1;
      v1 = g_word21CE++;
      make_arc_tbl(0, v1, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      break;
    case 5:
      if ( check_flag(932) )
        flag_off(228);
      else
        flag_off(227);
      v0 = 1;
      v2 = g_word21CE++;
      make_arc_tbl(0, v2, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      break;
    case 6:
      flag_off(229);
      flag_off(234);
      flag_off(237);
      v3 = g_word21CE++;
      make_arc_tbl(0, v3, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      v4 = g_word21CE++;
      make_arc_tbl(1, v4, P(rd32(gc<u8>(0x802C1D40) + 4 * (0))));
      v5 = g_word21CE++;
      v0 = 3;
      make_arc_tbl(2, v5, P(rd32(gc<u8>(0x802C1D44) + 4 * (0))));
      break;
    case 7:
      flag_off(230);
      v0 = 1;
      v6 = g_word21CE++;
      make_arc_tbl(0, v6, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      break;
    case 8:
      flag_off(230);
      flag_off(235);
      v7 = g_word21CE++;
      make_arc_tbl(0, v7, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      v8 = g_word21CE++;
      v0 = 2;
      make_arc_tbl(1, v8, P(rd32(gc<u8>(0x802C1D40) + 4 * (0))));
      break;
    case 9:
      if ( check_flag(1146) )
        flag_off(232);
      else
        flag_off(231);
      flag_off(236);
      v9 = g_word21CE++;
      make_arc_tbl(0, v9, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      v10 = g_word21CE++;
      v0 = 2;
      make_arc_tbl(1, v10, P(rd32(gc<u8>(0x802C1D40) + 4 * (0))));
      break;
    case 10:
LABEL_21:
      flag_off(225);
      flag_off(233);
      v11 = g_word21CE++;
      make_arc_tbl(0, v11, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      v12 = g_word21CE++;
      v0 = 2;
      make_arc_tbl(1, v12, P(rd32(gc<u8>(0x802C1D40) + 4 * (0))));
      break;
  }
  if ( v0 > 0 )
  {
    make_arc_tbl(v0, 99, nullptr);
    load_arc(0);
  }
  return (s16)v0;
}

// 8003AA0C flag_set_s0208__Fv
s32 flag_set_s0208() {
    s32 v0 = 0;
    s16 v1 = 0;
    s16 v2 = 0;
    s16 v3 = 0;
    s16 v4 = 0;
    s16 v5 = 0;
    s16 v6 = 0;
    s16 v7 = 0;
    s16 v8 = 0;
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
    s16 v20 = 0;
    s16 v21 = 0;
    s16 v22 = 0;
    s16 v23 = 0;
    s16 v24 = 0;
    s16 v25 = 0;
    s16 v26 = 0;
    s16 v27 = 0;
    s16 v28 = 0;
    s16 v29 = 0;
    s16 v30 = 0;
    s16 v31 = 0;
    s16 v32 = 0;
    s16 v33 = 0;
    s16 v34 = 0;

  v0 = 0;
  flag_on(185);
  flag_on(186);
  flag_on(187);
  flag_on(188);
  flag_on(189);
  flag_on(190);
  flag_on(191);
  flag_on(192);
  flag_on(193);
  flag_on(194);
  flag_on(195);
  flag_on(196);
  flag_on(197);
  flag_on(198);
  flag_on(199);
  flag_on(200);
  flag_on(201);
  flag_on(202);
  flag_on(203);
  flag_on(204);
  flag_on(205);
  flag_on(206);
  flag_on(207);
  flag_on(208);
  flag_on(209);
  flag_on(210);
  flag_on(211);
  flag_on(212);
  flag_on(213);
  flag_on(214);
  flag_on(215);
  flag_on(216);
  flag_on(217);
  flag_on(218);
  flag_on(219);
  flag_on(220);
  flag_on(221);
  flag_on(222);
  flag_on(223);
  flag_on(224);
  switch ( g_scenario )
  {
    case 2:
      v1 = g_word21CE++;
      make_arc_tbl(0, v1, P(rd32(gc<u8>(0x802C1D90) + 4 * (0))));
      flag_off(190);
      flag_off(193);
      flag_off(195);
      v2 = g_word21CE++;
      make_arc_tbl(1, v2, P(rd32(gc<u8>(0x802C1D08) + 4 * (0))));
      v3 = g_word21CE++;
      make_arc_tbl(2, v3, P(rd32(gc<u8>(0x802C1D0C) + 4 * (0))));
      v4 = g_word21CE++;
      make_arc_tbl(3, v4, P(rd32(gc<u8>(0x802C1D18) + 4 * (0))));
      if ( check_flag(343) )
        flag_off(189);
      else
        flag_off(185);
      v5 = g_word21CE;
      v0 = 5;
      ++g_word21CE;
      make_arc_tbl(4, v5, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      break;
    case 3:
      flag_off(204);
      flag_off(196);
      flag_off(209);
      flag_off(213);
      v6 = g_word21CE++;
      make_arc_tbl(0, v6, P(rd32(gc<u8>(0x802C1D44) + 4 * (0))));
      v7 = g_word21CE++;
      make_arc_tbl(1, v7, P(rd32(gc<u8>(0x802C1D18) + 4 * (0))));
      v8 = g_word21CE++;
      make_arc_tbl(2, v8, P(rd32(gc<u8>(0x802C1D28) + 4 * (0))));
      v9 = g_word21CE;
      v0 = 4;
      ++g_word21CE;
      make_arc_tbl(3, v9, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      break;
    case 4:
      flag_off(191);
      flag_off(221);
      flag_off(197);
      v10 = g_word21CE++;
      make_arc_tbl(0, v10, P(rd32(gc<u8>(0x802C1D08) + 4 * (0))));
      v11 = g_word21CE++;
      make_arc_tbl(1, v11, P(rd32(gc<u8>(0x802C1D14) + 4 * (0))));
      v12 = g_word21CE;
      v0 = 3;
      ++g_word21CE;
      make_arc_tbl(2, v12, P(rd32(gc<u8>(0x802C1D18) + 4 * (0))));
      break;
    case 5:
      flag_off(186);
      flag_off(214);
      v13 = g_word21CE++;
      make_arc_tbl(0, v13, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      v14 = g_word21CE;
      v0 = 2;
      ++g_word21CE;
      make_arc_tbl(1, v14, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      if ( check_flag(932) )
      {
        flag_off(217);
        flag_off(218);
      }
      else
      {
        flag_off(215);
        flag_off(216);
      }
      break;
    case 6:
      flag_off(194);
      flag_off(222);
      v15 = g_word21CE++;
      make_arc_tbl(0, v15, P(rd32(gc<u8>(0x802C1D0C) + 4 * (0))));
      v16 = g_word21CE++;
      make_arc_tbl(1, v16, P(rd32(gc<u8>(0x802C1D14) + 4 * (0))));
      if ( check_flag(965) )
      {
        flag_off(199);
        flag_off(211);
      }
      else
      {
        flag_off(198);
        flag_off(210);
      }
      v17 = g_word21CE++;
      make_arc_tbl(2, v17, P(rd32(gc<u8>(0x802C1D18) + 4 * (0))));
      v18 = g_word21CE;
      v0 = 4;
      ++g_word21CE;
      make_arc_tbl(3, v18, P(rd32(gc<u8>(0x802C1D28) + 4 * (0))));
      break;
    case 7:
      flag_off(200);
      flag_off(205);
      flag_off(219);
      flag_off(187);
      v19 = g_word21CE++;
      make_arc_tbl(0, v19, P(rd32(gc<u8>(0x802C1D18) + 4 * (0))));
      v20 = g_word21CE++;
      make_arc_tbl(1, v20, P(rd32(gc<u8>(0x802C1D44) + 4 * (0))));
      v21 = g_word21CE++;
      make_arc_tbl(2, v21, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      v22 = g_word21CE;
      v0 = 4;
      ++g_word21CE;
      make_arc_tbl(3, v22, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      break;
    case 8:
      flag_off(201);
      flag_off(192);
      flag_off(223);
      flag_off(212);
      v23 = g_word21CE++;
      make_arc_tbl(0, v23, P(rd32(gc<u8>(0x802C1D18) + 4 * (0))));
      v24 = g_word21CE++;
      make_arc_tbl(1, v24, P(rd32(gc<u8>(0x802C1D08) + 4 * (0))));
      v25 = g_word21CE++;
      make_arc_tbl(2, v25, P(rd32(gc<u8>(0x802C1D14) + 4 * (0))));
      v26 = g_word21CE;
      v0 = 4;
      ++g_word21CE;
      make_arc_tbl(3, v26, P(rd32(gc<u8>(0x802C1D28) + 4 * (0))));
      break;
    case 9:
      flag_off(202);
      flag_off(206);
      flag_off(220);
      flag_off(188);
      v27 = g_word21CE++;
      make_arc_tbl(0, v27, P(rd32(gc<u8>(0x802C1D18) + 4 * (0))));
      v28 = g_word21CE++;
      make_arc_tbl(1, v28, P(rd32(gc<u8>(0x802C1D44) + 4 * (0))));
      v29 = g_word21CE++;
      make_arc_tbl(2, v29, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      v30 = g_word21CE;
      v0 = 4;
      ++g_word21CE;
      make_arc_tbl(3, v30, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      break;
    case 10:
      flag_off(203);
      flag_off(207);
      flag_off(224);
      flag_off(208);
      v31 = g_word21CE++;
      make_arc_tbl(0, v31, P(rd32(gc<u8>(0x802C1D18) + 4 * (0))));
      v32 = g_word21CE++;
      make_arc_tbl(1, v32, P(rd32(gc<u8>(0x802C1D44) + 4 * (0))));
      v33 = g_word21CE++;
      make_arc_tbl(2, v33, P(rd32(gc<u8>(0x802C1D14) + 4 * (0))));
      v34 = g_word21CE;
      v0 = 4;
      ++g_word21CE;
      make_arc_tbl(3, v34, P(rd32(gc<u8>(0x802C1D10) + 4 * (0))));
      break;
  }
  if ( v0 > 0 )
  {
    make_arc_tbl(v0, 99, nullptr);
    load_arc(0);
  }
  return (s16)v0;
}

// 8003B234 flag_set_s0207__Fv
s32 flag_set_s0207() {
    s32 v0 = 0;
    s16 v1 = 0;
    s16 v2 = 0;
    s16 v3 = 0;
    s16 v4 = 0;
    s16 v5 = 0;
    s16 v6 = 0;
    s16 v7 = 0;
    s16 v8 = 0;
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
    s16 v20 = 0;
    s16 v21 = 0;
    s16 v22 = 0;
    s16 v23 = 0;
    s16 v24 = 0;
    s16 v25 = 0;
    s16 v26 = 0;
    s16 v27 = 0;
    s16 v28 = 0;
    s16 v29 = 0;
    s16 v30 = 0;
    s16 v31 = 0;
    s16 v32 = 0;
    s16 v33 = 0;
    s16 v34 = 0;

  v0 = 0;
  flag_on(144);
  flag_on(145);
  flag_on(146);
  flag_on(147);
  flag_on(148);
  flag_on(149);
  flag_on(150);
  flag_on(151);
  flag_on(152);
  flag_on(153);
  flag_on(154);
  flag_on(155);
  flag_on(156);
  flag_on(157);
  flag_on(158);
  flag_on(159);
  flag_on(160);
  flag_on(161);
  flag_on(162);
  flag_on(163);
  flag_on(164);
  flag_on(165);
  flag_on(166);
  flag_on(167);
  flag_on(168);
  flag_on(169);
  flag_on(170);
  flag_on(171);
  flag_on(172);
  flag_on(173);
  flag_on(174);
  flag_on(175);
  flag_on(176);
  flag_on(177);
  flag_on(178);
  flag_on(179);
  flag_on(180);
  flag_on(181);
  flag_on(182);
  flag_on(183);
  switch ( g_scenario )
  {
    case 2:
      flag_off(144);
      flag_off(152);
      flag_off(156);
      v1 = g_word21CE++;
      make_arc_tbl(0, v1, P(rd32(gc<u8>(0x802C1D28) + 4 * (0))));
      v2 = g_word21CE++;
      make_arc_tbl(1, v2, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      v3 = g_word21CE;
      v0 = 3;
      ++g_word21CE;
      make_arc_tbl(2, v3, P(rd32(gc<u8>(0x802C1D08) + 4 * (0))));
      break;
    case 3:
      flag_off(166);
      flag_off(169);
      v4 = g_word21CE++;
      make_arc_tbl(0, v4, P(rd32(gc<u8>(0x802C1D30) + 4 * (0))));
      v5 = g_word21CE++;
      make_arc_tbl(1, v5, P(rd32(gc<u8>(0x802C1D3C) + 4 * (0))));
      if ( check_flag(801) )
      {
        flag_off(158);
        flag_off(161);
      }
      else
      {
        flag_off(157);
        flag_off(160);
      }
      v6 = g_word21CE++;
      make_arc_tbl(2, v6, P(rd32(gc<u8>(0x802C1D08) + 4 * (0))));
      v7 = g_word21CE;
      v0 = 4;
      ++g_word21CE;
      make_arc_tbl(3, v7, P(rd32(gc<u8>(0x802C1D18) + 4 * (0))));
      break;
    case 4:
      flag_off(162);
      flag_off(176);
      flag_off(173);
      flag_off(153);
      v8 = g_word21CE++;
      make_arc_tbl(0, v8, P(rd32(gc<u8>(0x802C1D18) + 4 * (0))));
      v9 = g_word21CE++;
      make_arc_tbl(1, v9, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      v10 = g_word21CE++;
      make_arc_tbl(2, v10, P(rd32(gc<u8>(0x802C1D44) + 4 * (0))));
      v11 = g_word21CE;
      v0 = 4;
      ++g_word21CE;
      make_arc_tbl(3, v11, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      break;
    case 5:
      flag_off(179);
      flag_off(170);
      v12 = g_word21CE++;
      make_arc_tbl(0, v12, P(rd32(gc<u8>(0x802C1D40) + 4 * (0))));
      v13 = g_word21CE++;
      make_arc_tbl(1, v13, P(rd32(gc<u8>(0x802C1D3C) + 4 * (0))));
      if ( check_flag(932) )
      {
        flag_off(147);
        flag_off(148);
      }
      else
      {
        flag_off(145);
        flag_off(146);
      }
      v14 = g_word21CE;
      v0 = 3;
      ++g_word21CE;
      make_arc_tbl(2, v14, P(rd32(gc<u8>(0x802C1D28) + 4 * (0))));
      break;
    case 6:
      flag_off(167);
      flag_off(171);
      flag_off(177);
      v15 = g_word21CE++;
      make_arc_tbl(0, v15, P(rd32(gc<u8>(0x802C1D30) + 4 * (0))));
      v16 = g_word21CE++;
      make_arc_tbl(1, v16, P(rd32(gc<u8>(0x802C1D3C) + 4 * (0))));
      v17 = g_word21CE;
      v0 = 3;
      ++g_word21CE;
      make_arc_tbl(2, v17, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      if ( check_flag(965) )
      {
        flag_off(180);
        v18 = g_word21CE;
        v0 = 4;
        ++g_word21CE;
        make_arc_tbl(3, v18, P(rd32(gc<u8>(0x802C1D40) + 4 * (0))));
      }
      else
      {
        flag_off(172);
      }
      break;
    case 7:
      flag_off(163);
      flag_off(178);
      flag_off(154);
      flag_off(174);
      v19 = g_word21CE++;
      make_arc_tbl(0, v19, P(rd32(gc<u8>(0x802C1D18) + 4 * (0))));
      v20 = g_word21CE++;
      make_arc_tbl(1, v20, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      v21 = g_word21CE++;
      make_arc_tbl(2, v21, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      v22 = g_word21CE;
      v0 = 4;
      ++g_word21CE;
      make_arc_tbl(3, v22, P(rd32(gc<u8>(0x802C1D44) + 4 * (0))));
      break;
    case 8:
      flag_off(182);
      flag_off(159);
      flag_off(183);
      flag_off(149);
      v23 = g_word21CE++;
      make_arc_tbl(0, v23, P(rd32(gc<u8>(0x802C1D2C) + 4 * (0))));
      v24 = g_word21CE++;
      make_arc_tbl(1, v24, P(rd32(gc<u8>(0x802C1D08) + 4 * (0))));
      v25 = g_word21CE++;
      make_arc_tbl(2, v25, P(rd32(gc<u8>(0x802C1D0C) + 4 * (0))));
      v26 = g_word21CE;
      v0 = 4;
      ++g_word21CE;
      make_arc_tbl(3, v26, P(rd32(gc<u8>(0x802C1D28) + 4 * (0))));
      break;
    case 9:
      flag_off(168);
      flag_off(164);
      flag_off(155);
      flag_off(150);
      v27 = g_word21CE++;
      make_arc_tbl(0, v27, P(rd32(gc<u8>(0x802C1D30) + 4 * (0))));
      v28 = g_word21CE++;
      make_arc_tbl(1, v28, P(rd32(gc<u8>(0x802C1D18) + 4 * (0))));
      v29 = g_word21CE++;
      make_arc_tbl(2, v29, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
      v30 = g_word21CE;
      v0 = 4;
      ++g_word21CE;
      make_arc_tbl(3, v30, P(rd32(gc<u8>(0x802C1D28) + 4 * (0))));
      break;
    case 10:
      flag_off(181);
      flag_off(165);
      flag_off(175);
      flag_off(151);
      v31 = g_word21CE++;
      make_arc_tbl(0, v31, P(rd32(gc<u8>(0x802C1D40) + 4 * (0))));
      v32 = g_word21CE++;
      make_arc_tbl(1, v32, P(rd32(gc<u8>(0x802C1D18) + 4 * (0))));
      v33 = g_word21CE++;
      make_arc_tbl(2, v33, P(rd32(gc<u8>(0x802C1D44) + 4 * (0))));
      v34 = g_word21CE;
      v0 = 4;
      ++g_word21CE;
      make_arc_tbl(3, v34, P(rd32(gc<u8>(0x802C1D28) + 4 * (0))));
      break;
  }
  if ( v0 > 0 )
  {
    make_arc_tbl(v0, 99, nullptr);
    load_arc(0);
  }
  return (s16)v0;
}

// 8003BA68 flag_set_s0206__Fv
s32 flag_set_s0206() {
    s32 v0 = 0;
    s16 v1 = 0;
    s16 v2 = 0;
    s16 v3 = 0;
    s16 v4 = 0;
    s16 v5 = 0;
    s16 v6 = 0;
    s16 v7 = 0;
    s16 v8 = 0;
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
    s16 v20 = 0;
    s16 v21 = 0;
    s16 v22 = 0;
    s16 v23 = 0;
    s16 v24 = 0;
    s16 v25 = 0;
    s16 v26 = 0;
    s16 v27 = 0;
    s16 v28 = 0;
    s16 v29 = 0;
    s16 v30 = 0;
    s16 v31 = 0;
    s16 v32 = 0;
    s16 v33 = 0;

  v0 = 0;
  flag_on(100);
  flag_on(101);
  flag_on(102);
  flag_on(103);
  flag_on(104);
  flag_on(105);
  flag_on(106);
  flag_on(107);
  flag_on(108);
  flag_on(109);
  flag_on(110);
  flag_on(111);
  flag_on(112);
  flag_on(113);
  flag_on(114);
  flag_on(115);
  flag_on(116);
  flag_on(117);
  flag_on(118);
  flag_on(119);
  flag_on(120);
  flag_on(121);
  flag_on(122);
  flag_on(123);
  flag_on(124);
  flag_on(125);
  flag_on(126);
  flag_on(127);
  flag_on(128);
  flag_on(129);
  flag_on(130);
  flag_on(131);
  flag_on(132);
  flag_on(133);
  flag_on(134);
  flag_on(135);
  flag_on(136);
  flag_on(137);
  flag_on(138);
  flag_on(139);
  flag_on(140);
  flag_on(141);
  flag_on(142);
  flag_on(143);
  switch ( g_scenario )
  {
    case 2:
      flag_off(100);
      flag_off(103);
      flag_off(110);
      flag_off(112);
      flag_off(117);
      v1 = g_word21CE++;
      make_arc_tbl(0, v1, P(rd32(gc<u8>(0x802C1D08) + 4 * (0))));
      v2 = g_word21CE++;
      make_arc_tbl(1, v2, P(rd32(gc<u8>(0x802C1D10) + 4 * (0))));
      v3 = g_word21CE++;
      make_arc_tbl(2, v3, P(rd32(gc<u8>(0x802C1D14) + 4 * (0))));
      v4 = g_word21CE++;
      make_arc_tbl(3, v4, P(rd32(gc<u8>(0x802C1D5C) + 4 * (0))));
      v5 = g_word21CE++;
      v0 = 5;
      make_arc_tbl(4, v5, P(rd32(gc<u8>(0x802C1D30) + 4 * (0))));
      break;
    case 3:
      if ( check_flag(801) )
      {
        flag_off(105);
        flag_off(127);
        flag_off(129);
        flag_off(114);
      }
      else
      {
        flag_off(104);
        flag_off(126);
        flag_off(128);
        flag_off(113);
      }
      v6 = g_word21CE++;
      make_arc_tbl(0, v6, P(rd32(gc<u8>(0x802C1D10) + 4 * (0))));
      v7 = g_word21CE++;
      make_arc_tbl(1, v7, P(rd32(gc<u8>(0x802C1D40) + 4 * (0))));
      v8 = g_word21CE++;
      make_arc_tbl(2, v8, P(rd32(gc<u8>(0x802C1D4C) + 4 * (0))));
      v9 = g_word21CE;
      v0 = 4;
      ++g_word21CE;
      make_arc_tbl(3, v9, P(rd32(gc<u8>(0x802C1D5C) + 4 * (0))));
      break;
    case 4:
      if ( check_flag(908) )
      {
        flag_off(106);
        flag_off(119);
        flag_off(116);
        flag_off(135);
      }
      else
      {
        flag_off(101);
        flag_off(118);
        flag_off(115);
        flag_off(134);
      }
      v10 = g_word21CE++;
      make_arc_tbl(0, v10, P(rd32(gc<u8>(0x802C1D08) + 4 * (0))));
      v11 = g_word21CE++;
      make_arc_tbl(1, v11, P(rd32(gc<u8>(0x802C1D30) + 4 * (0))));
      v12 = g_word21CE++;
      make_arc_tbl(2, v12, P(rd32(gc<u8>(0x802C1D5C) + 4 * (0))));
      v13 = g_word21CE++;
      make_arc_tbl(3, v13, P(rd32(gc<u8>(0x802C1D28) + 4 * (0))));
      v0 = 4;
      break;
    case 5:
      if ( check_flag(932) )
      {
        flag_off(131);
        flag_off(121);
        flag_off(108);
      }
      else
      {
        flag_off(130);
        flag_off(120);
        flag_off(107);
      }
      flag_off(136);
      v14 = g_word21CE++;
      make_arc_tbl(0, v14, P(rd32(gc<u8>(0x802C1D4C) + 4 * (0))));
      v15 = g_word21CE++;
      make_arc_tbl(1, v15, P(rd32(gc<u8>(0x802C1D30) + 4 * (0))));
      v16 = g_word21CE++;
      make_arc_tbl(2, v16, P(rd32(gc<u8>(0x802C1D10) + 4 * (0))));
      v17 = g_word21CE++;
      v0 = 4;
      make_arc_tbl(3, v17, P(rd32(gc<u8>(0x802C1D28) + 4 * (0))));
      break;
    case 6:
      if ( check_flag(965) )
      {
        flag_off(132);
        flag_off(123);
        flag_off(140);
        flag_off(138);
      }
      else
      {
        flag_off(132);
        flag_off(122);
        flag_off(140);
        flag_off(137);
      }
      v18 = g_word21CE++;
      make_arc_tbl(0, v18, P(rd32(gc<u8>(0x802C1D4C) + 4 * (0))));
      v19 = g_word21CE++;
      make_arc_tbl(1, v19, P(rd32(gc<u8>(0x802C1D30) + 4 * (0))));
      v20 = g_word21CE++;
      make_arc_tbl(2, v20, P(rd32(gc<u8>(0x802C1D50) + 4 * (0))));
      v21 = g_word21CE++;
      v0 = 4;
      make_arc_tbl(3, v21, P(rd32(gc<u8>(0x802C1D28) + 4 * (0))));
      break;
    case 7:
    case 8:
      flag_off(124);
      flag_off(141);
      flag_off(140);
      flag_off(143);
      v22 = g_word21CE++;
      make_arc_tbl(0, v22, P(rd32(gc<u8>(0x802C1D30) + 4 * (0))));
      v23 = g_word21CE++;
      make_arc_tbl(1, v23, P(rd32(gc<u8>(0x802C1D3C) + 4 * (0))));
      v24 = g_word21CE++;
      make_arc_tbl(2, v24, P(rd32(gc<u8>(0x802C1D50) + 4 * (0))));
      v25 = g_word21CE++;
      v0 = 4;
      make_arc_tbl(3, v25, P(rd32(gc<u8>(0x802C1D40) + 4 * (0))));
      break;
    case 9:
      flag_off(102);
      flag_off(109);
      flag_off(111);
      flag_off(139);
      v26 = g_word21CE++;
      make_arc_tbl(0, v26, P(rd32(gc<u8>(0x802C1D08) + 4 * (0))));
      v27 = g_word21CE++;
      make_arc_tbl(1, v27, P(rd32(gc<u8>(0x802C1D10) + 4 * (0))));
      v28 = g_word21CE++;
      make_arc_tbl(2, v28, P(rd32(gc<u8>(0x802C1D14) + 4 * (0))));
      v29 = g_word21CE++;
      v0 = 4;
      make_arc_tbl(3, v29, P(rd32(gc<u8>(0x802C1D28) + 4 * (0))));
      break;
    case 10:
      flag_off(125);
      flag_off(142);
      flag_off(140);
      flag_off(133);
      v30 = g_word21CE++;
      make_arc_tbl(0, v30, P(rd32(gc<u8>(0x802C1D30) + 4 * (0))));
      v31 = g_word21CE++;
      make_arc_tbl(1, v31, P(rd32(gc<u8>(0x802C1D3C) + 4 * (0))));
      v32 = g_word21CE++;
      make_arc_tbl(2, v32, P(rd32(gc<u8>(0x802C1D50) + 4 * (0))));
      v33 = g_word21CE++;
      v0 = 4;
      make_arc_tbl(3, v33, P(rd32(gc<u8>(0x802C1D4C) + 4 * (0))));
      break;
  }
  if ( v0 > 0 )
  {
    make_arc_tbl(v0, 99, nullptr);
    load_arc(0);
  }
  return (s16)v0;
}

// 8003C3D4 flag_set_s0204__Fv
s32 flag_set_s0204() {
    s16 v0 = 0;
    s16 v1 = 0;
    s16 v2 = 0;
    s16 v3 = 0;
    s16 v4 = 0;
    s16 v5 = 0;
    s16 v6 = 0;
    s16 v7 = 0;
    s16 v8 = 0;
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
    s16 v20 = 0;
    s16 v21 = 0;
    s16 v22 = 0;
    s16 v23 = 0;
    s16 v24 = 0;
    s16 v25 = 0;
    s16 v26 = 0;
    s16 v27 = 0;
    s16 v28 = 0;
    s16 v29 = 0;
    s16 v30 = 0;
    s16 v31 = 0;
    s16 v32 = 0;
    s16 v33 = 0;

  flag_on(55);
  flag_on(56);
  flag_on(57);
  flag_on(58);
  flag_on(59);
  flag_on(60);
  flag_on(61);
  flag_on(62);
  flag_on(63);
  flag_on(64);
  flag_on(65);
  flag_on(66);
  flag_on(67);
  flag_on(68);
  flag_on(69);
  flag_on(70);
  flag_on(71);
  flag_on(72);
  flag_on(73);
  flag_on(74);
  flag_on(75);
  flag_on(76);
  flag_on(77);
  flag_on(78);
  flag_on(79);
  flag_on(80);
  flag_on(81);
  flag_on(82);
  flag_on(83);
  flag_on(84);
  flag_on(85);
  flag_on(86);
  flag_on(87);
  flag_on(88);
  flag_on(89);
  flag_on(90);
  flag_on(91);
  flag_on(92);
  flag_on(93);
  flag_on(94);
  flag_on(95);
  flag_on(96);
  flag_on(97);
  flag_on(98);
  flag_on(99);
  v0 = 1;
  v1 = g_word21CE++;
  make_arc_tbl(0, v1, P(rd32(gc<u8>(0x802C1D34) + 4 * (0))));
  switch ( g_scenario )
  {
    case 3:
      if ( check_flag(801) )
      {
        flag_off(56);
        flag_off(61);
        flag_off(65);
        flag_off(69);
      }
      else
      {
        flag_off(55);
        flag_off(60);
        flag_off(64);
        flag_off(68);
      }
      v2 = g_word21CE++;
      make_arc_tbl(1, v2, P(rd32(gc<u8>(0x802C1D08) + 4 * (0))));
      v3 = g_word21CE++;
      make_arc_tbl(2, v3, P(rd32(gc<u8>(0x802C1D10) + 4 * (0))));
      v4 = g_word21CE++;
      make_arc_tbl(3, v4, P(rd32(gc<u8>(0x802C1D18) + 4 * (0))));
      v5 = g_word21CE;
      v0 = 5;
      ++g_word21CE;
      make_arc_tbl(4, v5, P(rd32(gc<u8>(0x802C1D44) + 4 * (0))));
      break;
    case 4:
      flag_off(72);
      flag_off(75);
      v6 = g_word21CE++;
      make_arc_tbl(1, v6, P(rd32(gc<u8>(0x802C1D3C) + 4 * (0))));
      v7 = g_word21CE++;
      make_arc_tbl(2, v7, P(rd32(gc<u8>(0x802C1D5C) + 4 * (0))));
      if ( check_flag(908) )
      {
        flag_off(78);
        flag_off(85);
      }
      else
      {
        flag_off(78);
        flag_off(84);
      }
      v8 = g_word21CE++;
      make_arc_tbl(3, v8, P(rd32(gc<u8>(0x802C1D30) + 4 * (0))));
      v9 = g_word21CE;
      v0 = 5;
      ++g_word21CE;
      make_arc_tbl(4, v9, P(rd32(gc<u8>(0x802C1D14) + 4 * (0))));
      break;
    case 5:
      flag_off(57);
      flag_off(66);
      v10 = g_word21CE++;
      make_arc_tbl(1, v10, P(rd32(gc<u8>(0x802C1D08) + 4 * (0))));
      v11 = g_word21CE++;
      make_arc_tbl(2, v11, P(rd32(gc<u8>(0x802C1D18) + 4 * (0))));
      if ( check_flag(932) )
      {
        flag_off(81);
        flag_off(90);
      }
      else
      {
        flag_off(80);
        flag_off(89);
      }
      v12 = g_word21CE++;
      make_arc_tbl(3, v12, P(rd32(gc<u8>(0x802C1D30) + 4 * (0))));
      v13 = g_word21CE;
      v0 = 5;
      ++g_word21CE;
      make_arc_tbl(4, v13, P(rd32(gc<u8>(0x802C1D4C) + 4 * (0))));
      break;
    case 6:
      if ( check_flag(965) )
      {
        flag_off(77);
        flag_off(92);
        flag_off(74);
        flag_off(95);
      }
      else
      {
        flag_off(76);
        flag_off(91);
        flag_off(73);
        flag_off(94);
      }
      v14 = g_word21CE++;
      make_arc_tbl(1, v14, P(rd32(gc<u8>(0x802C1D5C) + 4 * (0))));
      v15 = g_word21CE++;
      make_arc_tbl(2, v15, P(rd32(gc<u8>(0x802C1D4C) + 4 * (0))));
      v16 = g_word21CE++;
      make_arc_tbl(3, v16, P(rd32(gc<u8>(0x802C1D3C) + 4 * (0))));
      v17 = g_word21CE;
      v0 = 5;
      ++g_word21CE;
      make_arc_tbl(4, v17, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      break;
    case 7:
      flag_off(58);
      flag_off(97);
      flag_off(62);
      flag_off(86);
      v18 = g_word21CE++;
      make_arc_tbl(1, v18, P(rd32(gc<u8>(0x802C1D08) + 4 * (0))));
      v19 = g_word21CE++;
      make_arc_tbl(2, v19, P(rd32(gc<u8>(0x802C1D0C) + 4 * (0))));
      v20 = g_word21CE++;
      make_arc_tbl(3, v20, P(rd32(gc<u8>(0x802C1D10) + 4 * (0))));
      v21 = g_word21CE;
      v0 = 5;
      ++g_word21CE;
      make_arc_tbl(4, v21, P(rd32(gc<u8>(0x802C1D14) + 4 * (0))));
      break;
    case 8:
      flag_off(96);
      flag_off(87);
      flag_off(67);
      flag_off(70);
      v22 = g_word21CE++;
      make_arc_tbl(1, v22, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
      v23 = g_word21CE++;
      make_arc_tbl(2, v23, P(rd32(gc<u8>(0x802C1D14) + 4 * (0))));
      v24 = g_word21CE++;
      make_arc_tbl(3, v24, P(rd32(gc<u8>(0x802C1D18) + 4 * (0))));
      v25 = g_word21CE;
      v0 = 5;
      ++g_word21CE;
      make_arc_tbl(4, v25, P(rd32(gc<u8>(0x802C1D44) + 4 * (0))));
      break;
    case 9:
      flag_off(98);
      flag_off(63);
      flag_off(82);
      flag_off(71);
      v26 = g_word21CE++;
      make_arc_tbl(1, v26, P(rd32(gc<u8>(0x802C1D0C) + 4 * (0))));
      v27 = g_word21CE++;
      make_arc_tbl(2, v27, P(rd32(gc<u8>(0x802C1D10) + 4 * (0))));
      v28 = g_word21CE++;
      make_arc_tbl(3, v28, P(rd32(gc<u8>(0x802C1D30) + 4 * (0))));
      v29 = g_word21CE;
      v0 = 5;
      ++g_word21CE;
      make_arc_tbl(4, v29, P(rd32(gc<u8>(0x802C1D28) + 4 * (0))));
      break;
    case 10:
      flag_off(59);
      flag_off(88);
      flag_off(83);
      flag_off(93);
      v30 = g_word21CE++;
      make_arc_tbl(1, v30, P(rd32(gc<u8>(0x802C1D08) + 4 * (0))));
      v31 = g_word21CE++;
      make_arc_tbl(2, v31, P(rd32(gc<u8>(0x802C1D14) + 4 * (0))));
      v32 = g_word21CE++;
      make_arc_tbl(3, v32, P(rd32(gc<u8>(0x802C1D30) + 4 * (0))));
      v33 = g_word21CE;
      v0 = 5;
      ++g_word21CE;
      make_arc_tbl(4, v33, P(rd32(gc<u8>(0x802C1D4C) + 4 * (0))));
      break;
  }
  make_arc_tbl(v0, 99, nullptr);
  load_arc(0);
  return v0;
}

// 8003CBF0 flag_set_s0203__Fv
s32 flag_set_s0203() {
    s32 v0 = 0;
    s16 v1 = 0;
    s16 v2 = 0;
    s16 v3 = 0;
    s16 v4 = 0;
    s32 v5 = 0;

  v0 = 0;
  flag_on(47);
  flag_on(48);
  flag_on(49);
  flag_on(50);
  flag_on(51);
  flag_on(52);
  flag_on(53);
  flag_on(54);
  if ( g_scenario == 2 )
  {
    flag_off(47);
    flag_off(49);
    flag_off(50);
    flag_off(51);
    flag_off(52);
    flag_off(53);
    flag_off(54);
    v1 = g_word21CE++;
    make_arc_tbl(0, v1, P(rd32(gc<u8>(0x802C1D30) + 4 * (0))));
    v2 = g_word21CE++;
    make_arc_tbl(1, v2, P(rd32(gc<u8>(0x802C1D60) + 4 * (0))));
    v3 = g_word21CE++;
    v0 = 3;
    make_arc_tbl(2, v3, P(rd32(gc<u8>(0x802C1D54) + 4 * (0))));
  }
  else
  {
    flag_off(48);
  }
  v4 = g_word21CE++;
  make_arc_tbl(v0, v4, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
  v5 = v0 + 1;
  if ( v5 > 0 )
  {
    make_arc_tbl(v5, 99, nullptr);
    load_arc(0);
  }
  return (s16)v5;
}

// 8003CD6C flag_set_s0202__Fv
s32 flag_set_s0202() {
    s32 v0 = 0;
    s16 v1 = 0;
    s16 v2 = 0;
    s16 v3 = 0;
    s16 v4 = 0;
    s16 v5 = 0;

  v0 = 0;
  flag_on(42);
  flag_on(43);
  flag_on(44);
  flag_on(45);
  flag_on(46);
  flag_on(767);
  if ( check_flag(747) )
  {
    if ( !check_flag(758) )
      flag_off(767);
  }
  else if ( g_scenario == 2 )
  {
    flag_off(42);
    flag_off(44);
    flag_off(46);
    v1 = g_word21CE++;
    make_arc_tbl(0, v1, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
    v2 = g_word21CE++;
    make_arc_tbl(1, v2, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
    v3 = g_word21CE++;
    v0 = 3;
    make_arc_tbl(2, v3, P(rd32(gc<u8>(0x802C1D60) + 4 * (0))));
  }
  else if ( g_scenario == 3
         || g_scenario == 4
         || g_scenario == 5
         || g_scenario == 6
         || g_scenario == 7
         || g_scenario == 8
         || g_scenario == 9
         || g_scenario == 10 )
  {
    flag_off(43);
    flag_off(45);
    v4 = g_word21CE++;
    make_arc_tbl(0, v4, P(rd32(gc<u8>(0x802C1D24) + 4 * (0))));
    v5 = g_word21CE++;
    v0 = 2;
    make_arc_tbl(1, v5, P(rd32(gc<u8>(0x802C1D48) + 4 * (0))));
  }
  if ( v0 > 0 )
  {
    make_arc_tbl(v0, 99, nullptr);
    load_arc(0);
  }
  return (s16)v0;
}

// 8003D1EC flag_set_s0201__Fv
s32 flag_set_s0201() {
    s32 v0 = 0;
    s16 v1 = 0;
    s16 v2 = 0;

  v0 = 0;
  if ( check_flag(747) )
  {
    v0 = 1;
    if ( check_flag(749) )
    {
      v2 = g_word21CE++;
      make_arc_tbl(0, v2, P(rd32(gc<u8>(0x802C1D98))));
    }
    else
    {
      v1 = g_word21CE++;
      make_arc_tbl(0, v1, P(rd32(gc<u8>(0x802C1D94) + 4 * (0))));
    }
  }
  if ( v0 > 0 )
  {
    make_arc_tbl(v0, 99, nullptr);
    load_arc(0);
  }
  return (s16)v0;
}
}  // namespace

// Stage 2 areas load their NPC archives from here; stage 5 resets the
// alarm flags and the stage 10 final area picks the boss archives.
s16 set_flag_npc() {
    using SetupFn = s32 (*)();
    static const SetupFn stage2[25] = {
        flag_set_dummy, flag_set_s0201, flag_set_s0202, flag_set_s0203, flag_set_s0204,
        flag_set_dummy, flag_set_s0206, flag_set_s0207, flag_set_s0208, flag_set_dummy,
        flag_set_s0210, flag_set_s0211, flag_set_s0212, flag_set_dummy, flag_set_dummy,
        flag_set_s0215, flag_set_s0216, flag_set_s0217, flag_set_s0218, flag_set_s0219s0223,
        flag_set_s0220, flag_set_s0221, flag_set_dummy, flag_set_s0219s0223, flag_set_dummy,
    };
    s32 n = 0;
    if (g_stage == 2) {
        n = static_cast<s16>(stage2[g_area]());
    } else if (g_stage == 5) {
        for (s16 i = 0; i < 6; ++i) flag_off(static_cast<s16>(i + 944));
    } else if (g_stage == 10 && g_area == 19) {
        auto arc = [](s32 slot, u32 table) { make_arc_tbl(static_cast<s16>(slot), g_word21CE++, gc_str(rd32(gc<u8>(table)))); };
        if (!check_flag(1205)) {
            n = 1;
            arc(0, 0x802C1D8C);
        } else if (!check_flag(1206)) {
            arc(0, 0x802C1D78);
            n = 2;
            arc(1, 0x802C1D84);
        } else if (!check_flag(1207)) {
            n = 1;
            arc(0, 0x802C1D7C);
        } else if (!check_flag(1208)) {
            n = 1;
            arc(0, 0x802C1D88);
        }
        if (n > 0) {
            make_arc_tbl(static_cast<s16>(n), 99, nullptr);
            load_arc(0);
        }
    }
    return static_cast<s16>(n);
}

void script(task_st* t) {
    s16 id = t->at<s16>(40);
    if (id < 32) return script01(t);
    if (id < 52) return script02_000(t);
    if (id < 72) return script02_020(t);
    if (id < 92) return script02_040(t);
    if (id < 112) return script02_060(t);
    if (id < 132) return script02_080(t);
    if (id < 152) return script02_100(t);
    if (id < 172) return script02_120(t);
    if (id < 192) return script02_140(t);
    if (id < 212) return script02_160(t);
    if (id < 232) return script02_180(t);
    if (id < 252) return script02_200(t);
    if (id < 253) return;
    if (id < 309) return script03(t);
    if (id < 345) return script04(t);
    if (id < 406) return script05(t);
    if (id < 452) return script06(t);
    if (id < 494) return script07(t);
    if (id < 545) return script08(t);
    if (id < 576) return script09(t);
    script10(t);
}

void make_script(s16 id, task_st* parent) {
    task_st* t = make_task(script, parent, parent->prio + 1);
    t->at<s16>(40) = id;
    t->mode = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
}
