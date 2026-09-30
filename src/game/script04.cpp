// script04.o: stage 4 event scripts.
#include "game/field.h"
#include "game/gimmick.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/subsystems.h"

// 8007BD80 set_houmotu__FP7task_st
void set_houmotu(task_st* t) {
    s32 result = 0;
    u8* v3 = nullptr;
    s32 v4 = 0;
    u8* v5 = nullptr;
    s32 v6 = 0;
    u8* v7 = nullptr;
    s32 v8 = 0;
    u8* v9 = nullptr;
    s32 v10 = 0;
    u8* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    u8* v14 = nullptr;
    s32 v15 = 0;
    u8* v16 = nullptr;
    s32 v17 = 0;
    u8* v18 = nullptr;
    s32 v19 = 0;
    u8* v20 = nullptr;
    s32 v21 = 0;
    u8* v22 = nullptr;
    s32 v23 = 0;
    u8* v24 = nullptr;
    s32 v25 = 0;
    u8* v26 = nullptr;
    s32 v27 = 0;
    u8* v28 = nullptr;
    s32 v29 = 0;
    u8* v30 = nullptr;
    s32 v31 = 0;
    u8* v32 = nullptr;
    s32 v33 = 0;
    u8* v34 = nullptr;
    s32 v35 = 0;
    u8* v36 = nullptr;
    s32 v37 = 0;
    u8* v38 = nullptr;
    s32 v39 = 0;
    u8* v40 = nullptr;
    s32 v41 = 0;
    u8* v42 = nullptr;

  wr32(gc<u8>(0x802FA540), -1);
  wr32(gc<u8>(0x802FA554), -1);
  wr32(gc<u8>(0x802FA568), -1);
  wr32(gc<u8>(0x802FA57C), -1);
  wr32(gc<u8>(0x802FA590), -1);
  flag_off(1382);
  result = (s32)&G<u8>(0x804A0000);
  switch ( g_areaTimer )
  {
    case 1:
      wr32(gc<u8>(0x802FA540), 10);
      wr32(gc<u8>(0x802FA54C), 262146);
      wr16(gc<u8>(0x802FA550), 1382);
      make_ibg_stopper(t);
      break;
    case 2:
      wr32(gc<u8>(0x802FA540), 10);
      wr16(gc<u8>(0x802FA550), 1382);
      v3 = (u8*)gc<u8>(0x802FA540);
      v4 = 0;
      wr32(gc<u8>(0x802FA54C), 262146);
      wr32(gc<u8>(0x802FA554), 10);
      wr32(gc<u8>(0x802FA560), 6);
      wr16(gc<u8>(0x802FA564), 1382);
      do
      {
        if ( *(u32*)v3 != 10 )
          make_itembox(P(v3), t);
        ++v4;
        v3 += 20;
      }
      while ( v4 < 2 );
      goto LABEL_102;
    case 3:
      wr32(gc<u8>(0x802FA540), 10);
      wr16(gc<u8>(0x802FA550), 1382);
      v5 = (u8*)gc<u8>(0x802FA540);
      v6 = 0;
      wr32(gc<u8>(0x802FA54C), 262147);
      wr32(gc<u8>(0x802FA554), 10);
      wr32(gc<u8>(0x802FA560), 6);
      wr16(gc<u8>(0x802FA564), 1382);
      do
      {
        if ( *(u32*)v5 != 10 )
          make_itembox(P(v5), t);
        ++v6;
        v5 += 20;
      }
      while ( v6 < 2 );
      goto LABEL_102;
    case 4:
      wr32(gc<u8>(0x802FA540), 10);
      v7 = (u8*)gc<u8>(0x802FA540);
      v8 = 0;
      wr32(gc<u8>(0x802FA54C), 262148);
      wr16(gc<u8>(0x802FA550), 1382);
      wr32(gc<u8>(0x802FA554), 10);
      wr32(gc<u8>(0x802FA560), 9);
      wr16(gc<u8>(0x802FA564), 1382);
      wr32(gc<u8>(0x802FA568), 1);
      wr32(gc<u8>(0x802FA574), 65627);
      wr16(gc<u8>(0x802FA578), 1383);
      do
      {
        if ( *(u32*)v7 != 10 )
          make_itembox(P(v7), t);
        ++v8;
        v7 += 20;
      }
      while ( v8 < 3 );
      goto LABEL_102;
    case 5:
      wr32(gc<u8>(0x802FA540), 10);
      wr16(gc<u8>(0x802FA550), 1382);
      v9 = (u8*)gc<u8>(0x802FA540);
      v10 = 0;
      wr32(gc<u8>(0x802FA54C), 262146);
      wr32(gc<u8>(0x802FA554), 10);
      wr32(gc<u8>(0x802FA560), 6);
      wr16(gc<u8>(0x802FA564), 1382);
      do
      {
        if ( *(u32*)v9 != 10 )
          make_itembox(P(v9), t);
        ++v10;
        v9 += 20;
      }
      while ( v10 < 2 );
      goto LABEL_102;
    case 6:
      wr32(gc<u8>(0x802FA540), 10);
      wr16(gc<u8>(0x802FA550), 1382);
      v11 = (u8*)gc<u8>(0x802FA540);
      v12 = 0;
      wr32(gc<u8>(0x802FA54C), 262147);
      wr32(gc<u8>(0x802FA554), 10);
      wr32(gc<u8>(0x802FA560), 6);
      wr16(gc<u8>(0x802FA564), 1382);
      do
      {
        if ( *(u32*)v11 != 10 )
          make_itembox(P(v11), t);
        ++v12;
        v11 += 20;
      }
      while ( v12 < 2 );
      goto LABEL_102;
    case 7:
      v13 = 0;
      wr32(gc<u8>(0x802FA540), 10);
      v14 = (u8*)gc<u8>(0x802FA540);
      wr32(gc<u8>(0x802FA54C), 262147);
      wr16(gc<u8>(0x802FA550), 1382);
      wr32(gc<u8>(0x802FA554), 10);
      wr32(gc<u8>(0x802FA560), 7);
      wr16(gc<u8>(0x802FA564), 1382);
      wr32(gc<u8>(0x802FA568), 0);
      wr32(gc<u8>(0x802FA574), 262157);
      wr16(gc<u8>(0x802FA578), 1384);
      do
      {
        if ( *(u32*)v14 != 10 )
          make_itembox(P(v14), t);
        ++v13;
        v14 += 20;
      }
      while ( v13 < 3 );
      goto LABEL_102;
    case 8:
      v15 = 0;
      wr32(gc<u8>(0x802FA540), 10);
      v16 = (u8*)gc<u8>(0x802FA540);
      wr32(gc<u8>(0x802FA54C), 262147);
      wr16(gc<u8>(0x802FA550), 1382);
      wr32(gc<u8>(0x802FA554), 10);
      wr32(gc<u8>(0x802FA560), 7);
      wr16(gc<u8>(0x802FA564), 1382);
      wr32(gc<u8>(0x802FA568), 0);
      wr32(gc<u8>(0x802FA574), 262157);
      wr16(gc<u8>(0x802FA578), 1385);
      do
      {
        if ( *(u32*)v16 != 10 )
          make_itembox(P(v16), t);
        ++v15;
        v16 += 20;
      }
      while ( v15 < 3 );
      goto LABEL_102;
    case 9:
      v17 = 0;
      wr32(gc<u8>(0x802FA540), 10);
      v18 = (u8*)gc<u8>(0x802FA540);
      wr32(gc<u8>(0x802FA54C), 262147);
      wr16(gc<u8>(0x802FA550), 1382);
      wr32(gc<u8>(0x802FA554), 10);
      wr32(gc<u8>(0x802FA560), 9);
      wr16(gc<u8>(0x802FA564), 1382);
      wr32(gc<u8>(0x802FA568), 0);
      wr32(gc<u8>(0x802FA574), 262157);
      wr16(gc<u8>(0x802FA578), 1386);
      do
      {
        if ( *(u32*)v18 != 10 )
          make_itembox(P(v18), t);
        ++v17;
        v18 += 20;
      }
      while ( v17 < 3 );
      goto LABEL_102;
    case 10:
      v19 = 0;
      wr32(gc<u8>(0x802FA540), 10);
      v20 = (u8*)gc<u8>(0x802FA540);
      wr32(gc<u8>(0x802FA54C), 262147);
      wr16(gc<u8>(0x802FA550), 1382);
      wr32(gc<u8>(0x802FA554), 10);
      wr32(gc<u8>(0x802FA560), 394216);
      wr16(gc<u8>(0x802FA564), 1382);
      wr32(gc<u8>(0x802FA568), 0);
      wr32(gc<u8>(0x802FA574), 17);
      wr16(gc<u8>(0x802FA578), 1387);
      do
      {
        if ( *(u32*)v20 != 10 )
          make_itembox(P(v20), t);
        ++v19;
        v20 += 20;
      }
      while ( v19 < 3 );
      goto LABEL_102;
    case 11:
      v21 = 0;
      wr32(gc<u8>(0x802FA540), 10);
      v22 = (u8*)gc<u8>(0x802FA540);
      wr32(gc<u8>(0x802FA54C), 262147);
      wr16(gc<u8>(0x802FA550), 1382);
      wr32(gc<u8>(0x802FA554), 10);
      wr32(gc<u8>(0x802FA560), 394216);
      wr16(gc<u8>(0x802FA564), 1382);
      wr32(gc<u8>(0x802FA568), 0);
      wr32(gc<u8>(0x802FA574), 18);
      wr16(gc<u8>(0x802FA578), 1388);
      do
      {
        if ( *(u32*)v22 != 10 )
          make_itembox(P(v22), t);
        ++v21;
        v22 += 20;
      }
      while ( v21 < 3 );
      goto LABEL_102;
    case 12:
      v23 = 0;
      wr32(gc<u8>(0x802FA540), 10);
      v24 = (u8*)gc<u8>(0x802FA540);
      wr32(gc<u8>(0x802FA54C), 262147);
      wr16(gc<u8>(0x802FA550), 1382);
      wr32(gc<u8>(0x802FA554), 10);
      wr32(gc<u8>(0x802FA560), 394216);
      wr16(gc<u8>(0x802FA564), 1382);
      wr32(gc<u8>(0x802FA568), 0);
      wr32(gc<u8>(0x802FA574), 16);
      wr16(gc<u8>(0x802FA578), 1389);
      do
      {
        if ( *(u32*)v24 != 10 )
          make_itembox(P(v24), t);
        ++v23;
        v24 += 20;
      }
      while ( v23 < 3 );
      goto LABEL_102;
    case 13:
      v25 = 0;
      wr32(gc<u8>(0x802FA540), 10);
      v26 = (u8*)gc<u8>(0x802FA540);
      wr32(gc<u8>(0x802FA54C), 262148);
      wr16(gc<u8>(0x802FA550), 1382);
      wr32(gc<u8>(0x802FA554), 10);
      wr32(gc<u8>(0x802FA560), 394216);
      wr16(gc<u8>(0x802FA564), 1382);
      wr32(gc<u8>(0x802FA568), 0);
      wr32(gc<u8>(0x802FA574), 19);
      wr16(gc<u8>(0x802FA578), 1390);
      wr32(gc<u8>(0x802FA57C), 0);
      wr32(gc<u8>(0x802FA588), 262157);
      wr16(gc<u8>(0x802FA58C), 1391);
      do
      {
        if ( *(u32*)v26 != 10 )
          make_itembox(P(v26), t);
        ++v25;
        v26 += 20;
      }
      while ( v25 < 4 );
      goto LABEL_102;
    case 14:
      v27 = 0;
      wr32(gc<u8>(0x802FA540), 10);
      v28 = (u8*)gc<u8>(0x802FA540);
      wr32(gc<u8>(0x802FA54C), 262148);
      wr16(gc<u8>(0x802FA550), 1382);
      wr32(gc<u8>(0x802FA554), 10);
      wr32(gc<u8>(0x802FA560), 394216);
      wr16(gc<u8>(0x802FA564), 1382);
      wr32(gc<u8>(0x802FA568), 0);
      wr32(gc<u8>(0x802FA574), 15);
      wr16(gc<u8>(0x802FA578), 1392);
      wr32(gc<u8>(0x802FA57C), 0);
      wr32(gc<u8>(0x802FA588), 262157);
      wr16(gc<u8>(0x802FA58C), 1393);
      do
      {
        if ( *(u32*)v28 != 10 )
          make_itembox(P(v28), t);
        ++v27;
        v28 += 20;
      }
      while ( v27 < 4 );
      goto LABEL_102;
    case 15:
      v29 = 0;
      wr32(gc<u8>(0x802FA540), 10);
      v30 = (u8*)gc<u8>(0x802FA540);
      wr32(gc<u8>(0x802FA54C), 262148);
      wr16(gc<u8>(0x802FA550), 1382);
      wr32(gc<u8>(0x802FA554), 10);
      wr32(gc<u8>(0x802FA560), 394716);
      wr16(gc<u8>(0x802FA564), 1382);
      wr32(gc<u8>(0x802FA568), 0);
      wr32(gc<u8>(0x802FA574), 17);
      wr16(gc<u8>(0x802FA578), 1394);
      wr32(gc<u8>(0x802FA57C), 0);
      wr32(gc<u8>(0x802FA588), 262157);
      wr16(gc<u8>(0x802FA58C), 1395);
      wr32(gc<u8>(0x802FA590), 1);
      wr32(gc<u8>(0x802FA59C), 196637);
      wr16(gc<u8>(0x802FA5A0), 1396);
      do
      {
        if ( *(u32*)v30 != 10 )
          make_itembox(P(v30), t);
        ++v29;
        v30 += 20;
      }
      while ( v29 < 5 );
      goto LABEL_102;
    case 16:
      v31 = 0;
      wr32(gc<u8>(0x802FA540), 10);
      v32 = (u8*)gc<u8>(0x802FA540);
      wr32(gc<u8>(0x802FA54C), 262148);
      wr16(gc<u8>(0x802FA550), 1382);
      wr32(gc<u8>(0x802FA554), 10);
      wr32(gc<u8>(0x802FA560), 394716);
      wr16(gc<u8>(0x802FA564), 1382);
      wr32(gc<u8>(0x802FA568), 0);
      wr32(gc<u8>(0x802FA574), 18);
      wr16(gc<u8>(0x802FA578), 1397);
      wr32(gc<u8>(0x802FA57C), 0);
      wr32(gc<u8>(0x802FA588), 262157);
      wr16(gc<u8>(0x802FA58C), 1398);
      wr32(gc<u8>(0x802FA590), 1);
      wr32(gc<u8>(0x802FA59C), 196629);
      wr16(gc<u8>(0x802FA5A0), 1399);
      do
      {
        if ( *(u32*)v32 != 10 )
          make_itembox(P(v32), t);
        ++v31;
        v32 += 20;
      }
      while ( v31 < 5 );
      goto LABEL_102;
    case 17:
      v33 = 0;
      wr32(gc<u8>(0x802FA540), 10);
      v34 = (u8*)gc<u8>(0x802FA540);
      wr32(gc<u8>(0x802FA54C), 262148);
      wr16(gc<u8>(0x802FA550), 1382);
      wr32(gc<u8>(0x802FA554), 10);
      wr32(gc<u8>(0x802FA560), 394716);
      wr16(gc<u8>(0x802FA564), 1382);
      wr32(gc<u8>(0x802FA568), 0);
      wr32(gc<u8>(0x802FA574), 28);
      wr16(gc<u8>(0x802FA578), 1400);
      wr32(gc<u8>(0x802FA57C), 0);
      wr32(gc<u8>(0x802FA588), 262157);
      wr16(gc<u8>(0x802FA58C), 1401);
      wr32(gc<u8>(0x802FA590), 1);
      wr32(gc<u8>(0x802FA59C), 196630);
      wr16(gc<u8>(0x802FA5A0), 1402);
      do
      {
        if ( *(u32*)v34 != 10 )
          make_itembox(P(v34), t);
        ++v33;
        v34 += 20;
      }
      while ( v33 < 5 );
      goto LABEL_102;
    case 18:
      v35 = 0;
      wr32(gc<u8>(0x802FA540), 10);
      v36 = (u8*)gc<u8>(0x802FA540);
      wr32(gc<u8>(0x802FA54C), 262148);
      wr16(gc<u8>(0x802FA550), 1382);
      wr32(gc<u8>(0x802FA554), 10);
      wr32(gc<u8>(0x802FA560), 394716);
      wr16(gc<u8>(0x802FA564), 1382);
      wr32(gc<u8>(0x802FA568), 0);
      wr32(gc<u8>(0x802FA574), 17);
      wr16(gc<u8>(0x802FA578), 1403);
      wr32(gc<u8>(0x802FA57C), 0);
      wr32(gc<u8>(0x802FA588), 18);
      wr16(gc<u8>(0x802FA58C), 1404);
      wr32(gc<u8>(0x802FA590), 1);
      wr32(gc<u8>(0x802FA59C), 196639);
      wr16(gc<u8>(0x802FA5A0), 1405);
      do
      {
        if ( *(u32*)v36 != 10 )
          make_itembox(P(v36), t);
        ++v35;
        v36 += 20;
      }
      while ( v35 < 5 );
      goto LABEL_102;
    case 19:
      v37 = 0;
      wr32(gc<u8>(0x802FA540), 10);
      v38 = (u8*)gc<u8>(0x802FA540);
      wr32(gc<u8>(0x802FA54C), 262148);
      wr16(gc<u8>(0x802FA550), 1382);
      wr32(gc<u8>(0x802FA554), 10);
      wr32(gc<u8>(0x802FA560), 394716);
      wr16(gc<u8>(0x802FA564), 1382);
      wr32(gc<u8>(0x802FA568), 0);
      wr32(gc<u8>(0x802FA574), 16);
      wr16(gc<u8>(0x802FA578), 1406);
      wr32(gc<u8>(0x802FA57C), 0);
      wr32(gc<u8>(0x802FA588), 19);
      wr16(gc<u8>(0x802FA58C), 1407);
      wr32(gc<u8>(0x802FA590), 1);
      wr32(gc<u8>(0x802FA59C), 196641);
      wr16(gc<u8>(0x802FA5A0), 1408);
      do
      {
        if ( *(u32*)v38 != 10 )
          make_itembox(P(v38), t);
        ++v37;
        v38 += 20;
      }
      while ( v37 < 5 );
      goto LABEL_102;
    case 20:
      v39 = 0;
      wr32(gc<u8>(0x802FA540), 10);
      v40 = (u8*)gc<u8>(0x802FA540);
      wr32(gc<u8>(0x802FA54C), 262148);
      wr16(gc<u8>(0x802FA550), 1382);
      wr32(gc<u8>(0x802FA554), 10);
      wr32(gc<u8>(0x802FA560), 395216);
      wr16(gc<u8>(0x802FA564), 1382);
      wr32(gc<u8>(0x802FA568), 0);
      wr32(gc<u8>(0x802FA574), 28);
      wr16(gc<u8>(0x802FA578), 1409);
      wr32(gc<u8>(0x802FA57C), 1);
      wr32(gc<u8>(0x802FA588), 196628);
      wr16(gc<u8>(0x802FA58C), 1410);
      wr32(gc<u8>(0x802FA590), 2);
      wr32(gc<u8>(0x802FA59C), 458786);
      wr16(gc<u8>(0x802FA5A0), 1411);
      do
      {
        if ( *(u32*)v40 != 10 )
          make_itembox(P(v40), t);
        ++v39;
        v40 += 20;
      }
      while ( v39 < 5 );
      goto LABEL_102;
    case 21:
      v41 = 0;
      wr32(gc<u8>(0x802FA540), 10);
      v42 = (u8*)gc<u8>(0x802FA540);
      wr32(gc<u8>(0x802FA54C), 262148);
      wr16(gc<u8>(0x802FA550), 1382);
      wr32(gc<u8>(0x802FA554), 10);
      wr32(gc<u8>(0x802FA560), 395216);
      wr16(gc<u8>(0x802FA564), 1382);
      wr32(gc<u8>(0x802FA568), 0);
      wr32(gc<u8>(0x802FA574), 30);
      wr16(gc<u8>(0x802FA578), 1412);
      wr32(gc<u8>(0x802FA57C), 1);
      wr32(gc<u8>(0x802FA588), 196646);
      wr16(gc<u8>(0x802FA58C), 1413);
      wr32(gc<u8>(0x802FA590), 2);
      wr32(gc<u8>(0x802FA59C), 262155);
      wr16(gc<u8>(0x802FA5A0), 1414);
      do
      {
        if ( *(u32*)v42 != 10 )
          make_itembox(P(v42), t);
        ++v41;
        v42 += 20;
      }
      while ( v41 < 5 );
LABEL_102:
      make_ibg_stopper(t);
      break;
    default:
      break;
  }
  g_areaTimer = 0;
  return;
}

// 8007C9F0 script04__FP7task_st
void script04(task_st* t) {
    s16 v1 = 0;
    s32 v13 = 0;
    s32 result = 0;
    u64 v15 = 0;
    s32 v16 = 0;
    u64 v17 = 0;
    s32 v23 = 0;
    s16 v24 = 0;
    s32 v30 = 0;
    s16 v31 = 0;
    s32 i = 0;
    s32 v33 = 0;
    u64 v34 = 0;
    s32 v35 = 0;
    u64 v36 = 0;
    s32 v37 = 0;
    u64 v38 = 0;
    s32 v39 = 0;
    u64 v40 = 0;
    s32 v41 = 0;
    u64 v42 = 0;
    u64 v43 = 0;
    s32 v44 = 0;
    u64 v45 = 0;
    u64 v46 = 0;
    s16 v47 = 0;
    u64 v48 = 0;
    s32 v49 = 0;
    s32 v50 = 0;
    f64 v51 = 0;
    s32 v52 = 0;
    s16 v53 = 0;
    s32 v54 = 0;
    s32 v55 = 0;
    s8 v56 = 0;
    s32 v57 = 0;
    s32 v58 = 0;
    s32 v59 = 0;
    u32 v60 = 0;
    s8 v61 = 0;
    f64 v62 = 0;
    s8 v63 = 0;
    s32 v64 = 0;
    u64 v65 = 0;
    u64 v66 = 0;
    u64 v67 = 0;
    u64 v68 = 0;
    u64 v69 = 0;
    s32 v70 = 0;
    u64 v71 = 0;
    u64 v72 = 0;
    s32 v73 = 0;
    u64 v74 = 0;
    u64 v75 = 0;
    u64 v76 = 0;
    u64 v77 = 0;
    u64 v78 = 0;
    u64 v79 = 0;
    u64 v80 = 0;
    s32 v81 = 0;
    u64 v82 = 0;
    u64 v83 = 0;
    s16 v84 = 0;
    u64 v85 = 0;
    s32 v86 = 0;
    u64 v87 = 0;
    u64 v88 = 0;
    u64 v89 = 0;
    u64 v90 = 0;
    u64 v91 = 0;
    s32 v92 = 0;
    u64 v93 = 0;
    u64 v94 = 0;
    s16 v95 = 0;
    u64 v96 = 0;
    u32 v97[2] = {};
    u32 v98[2] = {};
    u32 v99[3] = {};
  v13 = t->at<s16>(40) - 309;
  result = rds32(gc<u8>(0x80251CF4));
  v98[0] = rd8(gc<u8>(0x805B02D8));
  v98[1] = rd8(gc<u8>(0x805B02DC));
  v97[0] = rd8(gc<u8>(0x805B02E0));
  v97[1] = rd8(gc<u8>(0x805B02E4));
  v99[0] = rds32(gc<u8>(0x80251CE8));
  v99[1] = rds32(gc<u8>(0x80251CEC));
  v99[2] = rds32(gc<u8>(0x80251CF0));
  wr32(gc<u8>(0x80251C84) + 4 * (0), rds32(gc<u8>(0x80251CF4)));
  switch ( v13 )
  {
    case 0:
      if ( !t->at<u8>(24) )
        goto LABEL_376;
      return;
    case 1:
      if ( !t->at<u8>(24) )
      {
        if ( check_flag(911) )
          goto LABEL_376;
        result = (s32)gc<u8>(0x803E0000);
        if ( !g_plMode )
        {
          flag_on(911);
          g_gameMode = 0;
          g_gameMode2 = 4;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(t);
        }
      }
      return;
    case 2:
      if ( t->at<u8>(24) == 1 )
      {
        eventeye_on(
          0,
          -37000.0f,
          -1000.0f,
          -1500.0f,
          -33500.0f,
          -1000.0f,
          -500.0f,
          54);
        result = t->child_done;
        if ( result == 1 )
        {
          g_gameMode = 8;
          g_gameMode2 = 268435474;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          flag_on(849);
          flag_on(850);
          return kill_task(t);
        }
        else if ( result >= 100 )
        {
          goto LABEL_303;
        }
      }
      else if ( !t->at<u8>(24) )
      {
        if ( check_flag(912) )
          goto LABEL_376;
        flag_on(912);
        t->child_done = 0;
        v15 = name2id("kaiwa04");
        make_kaiwawin(v15, 0, t);
        ++t->at<u8>(24);
      }
      return;
    case 3:
      if ( !t->at<u8>(24) )
      {
        if ( !check_flag(901) )
        {
          flag_on(901);
          g_gameMode = 4;
          g_gameMode2 = 28;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
        }
        goto LABEL_376;
      }
      return;
    case 4:
      result = (g_stage << 16) | (g_area << 8);
      v16 = rds16(ptr<u8>(rd32(rd32(gc<u8>(0x802BDD08) + 4 * (32 * g_stage + g_area)) + 16))) | result;
      if ( t->at<u8>(24) == 1 )
      {
        result = t->child_done;
        if ( result == 1 )
        {
          g_gameMode2 = v16;
          g_gameMode = 8;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(t);
        }
        else if ( result >= 100 )
        {
          goto LABEL_303;
        }
      }
      else if ( !t->at<u8>(24) )
      {
        t->child_done = 0;
        v17 = name2id("kaiwa04");
        make_kaiwawin(v17, 7, t);
        ++t->at<u8>(24);
      }
      return;
    case 6:
      last_door_flg_on();
      g_gameMode = 7;
      v23 = rd32(gc<u8>(0x80251CF4) + 8 * g_areaTimer + 8);
      g_gameMode2 = rd32(gc<u8>(0x80251CF4) + 8 * g_areaTimer + 4);
      if ( v23 < 0 )
      {
        flag_on(1381);
        flag_on(875);
        flag_on(854);
        v24 = 1437 - rd16(gc<u8>(0x80251CF4) + 8 * g_areaTimer + 8);
        g_areaTimer = -rd32(gc<u8>(0x80251CF4) + 8 * g_areaTimer + 8);
        flag_on(v24);
        return kill_task(t);
      }
      g_areaTimer = v23;
      flag_on(v23 + 1416);
      if ( check_flag(g_areaTimer + 855) )
        flag_on(854);
      else
        flag_off(854);
      if ( check_flag(g_areaTimer + 876) )
        goto LABEL_42;
      goto LABEL_41;
    case 7:
      last_door_flg_on();
      g_gameMode = 7;
      v30 = rd32(gc<u8>(0x80251D94) + 8 * g_areaTimer + 8);
      g_gameMode2 = rd32(gc<u8>(0x80251D94) + 8 * g_areaTimer + 4);
      if ( v30 >= 0 )
      {
        g_areaTimer = v30;
        flag_on(v30 + 1416);
        if ( check_flag(g_areaTimer + 855) )
          flag_on(854);
        else
          flag_off(854);
        if ( check_flag(g_areaTimer + 876) )
LABEL_42:
          flag_on(875);
        else
LABEL_41:
          flag_off(875);
      }
      else
      {
        flag_on(1381);
        flag_on(875);
        flag_on(854);
        v31 = 1437 - rd16(gc<u8>(0x80251D94) + 8 * g_areaTimer + 8);
        g_areaTimer = -rd32(gc<u8>(0x80251D94) + 8 * g_areaTimer + 8);
        flag_on(v31);
      }
      return kill_task(t);
    case 8:
      last_door_flg_on();
      for ( i = 0; i < 42; ++i )
        flag_off(i + 854);
      g_areaTimer = 0;
      if ( g_scenario > 4 )
        flag_on(910);
      else
        flag_off(910);
      g_gameMode2 = 264001;
      g_gameMode = 7;
      return kill_task(t);
    case 9:
      v33 = (s8)t->at<u8>(24);
      if ( v33 == 1 )
      {
        result = t->child_done;
        if ( result == 1 )
        {
          g_gameMode = 8;
          g_gameMode2 = 2 * g_areaTimer + 268435479;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          flag_on(854);
          flag_on(g_areaTimer + 855);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(t);
        }
        else if ( result >= 100 )
        {
          t->child_done = 0;
          v35 = (s16)(result - 100);
          v36 = name2id("kaiwa04");
          make_kaiwawin(v36, v35, t);
          if ( v35 == 63 )
          {
            ++t->at<u8>(24);
          }
        }
        return;
      }
      if ( v33 < 1 )
      {
        if ( v33 >= 0 )
        {
          t->child_done = 0;
          v34 = name2id("kaiwa04");
          make_kaiwawin(v34, 23, t);
          ++t->at<u8>(24);
        }
        return;
      }
      if ( v33 >= 3 )
        return;
      result = t->child_done;
      if ( result == 1 )
        goto LABEL_376;
      if ( result < 100 )
        return;
      goto LABEL_303;
    case 10:
      v37 = (s8)t->at<u8>(24);
      if ( v37 == 1 )
      {
        result = t->child_done;
        if ( result == 1 )
        {
          g_gameMode = 8;
          g_gameMode2 = 2 * g_areaTimer + 268435478;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          flag_on(875);
          flag_on(g_areaTimer + 876);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(t);
        }
        else if ( result >= 100 )
        {
          t->child_done = 0;
          v39 = (s16)(result - 100);
          v40 = name2id("kaiwa04");
          make_kaiwawin(v40, v39, t);
          if ( v39 == 58 )
          {
            ++t->at<u8>(24);
          }
        }
        return;
      }
      if ( v37 < 1 )
      {
        if ( v37 >= 0 )
        {
          t->child_done = 0;
          v38 = name2id("kaiwa04");
          make_kaiwawin(v38, 22, t);
          ++t->at<u8>(24);
        }
        return;
      }
      if ( v37 >= 3 )
        return;
      result = t->child_done;
      if ( result == 1 )
        goto LABEL_376;
      if ( result < 100 )
        return;
      goto LABEL_303;
    case 11:
      if ( t->at<u8>(24) )
        return;
      if ( !check_flag(902) )
      {
        flag_on(902);
        g_gameMode = 4;
        g_gameMode2 = 29;
        mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
      }
      goto LABEL_376;
    case 12:
      if ( t->at<u8>(24) )
        return;
      last_door_flg_on();
      if ( check_flag(909) )
      {
        g_gameMode = 7;
        g_gameMode2 = 264538;
      }
      else
      {
        minimap_flag_on2(9, 0);
        flag_on(909);
        flag_on(1352);
        g_gameMode = 4;
        g_gameMode2 = 36;
      }
      goto LABEL_376;
    case 13:
      v41 = (s8)t->at<u8>(24);
      if ( v41 != 2 )
      {
        if ( v41 >= 2 )
        {
          if ( v41 == 4 )
          {
            eventeye_on(
              0,
              1600.0f,
              -1600.0f,
              10600.0f,
              1300.0f,
              -1000.0f,
              7100.0f,
              54);
            return disp_panel(0, 0, 640, 448, 0xFFu, 18, 4);
          }
          else if ( v41 < 4 )
          {
            eventeye_on(
              0,
              1600.0f,
              -1600.0f,
              10600.0f,
              1300.0f,
              -1000.0f,
              7100.0f,
              54);
            t->at<u32>(32) += 6;
            if ( t->at<s32>(32) > 255 )
            {
              t->at<u32>(32) = 255;
              flag_on(908);
              flag_on(851);
              g_gameMode = 4;
              g_gameMode2 = 35;
              mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
              ++t->at<u8>(24);
            }
            return disp_panel(0, 0, 640, 448, P(t->at<u32>(32)), 18, 4);
          }
        }
        else if ( t->at<u8>(24) )
        {
          if ( v41 >= 0 )
          {
            eventeye_on(
              0,
              1600.0f,
              -1600.0f,
              10600.0f,
              1300.0f,
              -1000.0f,
              7100.0f,
              54);
            g_plX = 1150.0f;
            g_plZ = 9500.0f;
            g_plYaw = 0x8000;
            t->at<u32>(32) = 0;
            t->child_done = 0;
            v42 = name2id("kaiwa04");
            make_kaiwawin(v42, 41, t);
            t->at<u8>(25) = 0;
            v43 = name2id("p00");
            make_npc_face(0, v43, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
            ++t->at<u8>(24);
          }
        }
        else
        {
          if ( check_flag(908) )
            goto LABEL_376;
          g_plMode = 2;
          g_plStep = 0;
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
        return;
      }
      eventeye_on(0, 1600.0f, -1600.0f, 10600.0f, 1300.0f, -1000.0f, 7100.0f, 54);
      result = t->child_done;
      if ( result == 1 )
      {
        t->at<u8>(25) = -1;
        g_plMode = 4;
        g_plStep = 0;
        g_plTargetX = 1000.0f;
        g_plTargetZ = 1000.0f;
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
        return;
      }
      if ( result >= 100 )
        goto LABEL_303;
      return;
    case 14:
      if ( t->at<u8>(24) )
        return;
      if ( check_flag(906) )
        goto LABEL_376;
      flag_on(906);
      flag_off(321);
      g_gameMode = 4;
      g_gameMode2 = 33;
      result = mem<u32>(t->at<u32>(12) + 12);
      mem<u32>(result + 16) = 1;
      return;
    case 16:
      v44 = (s8)t->at<u8>(24);
      if ( v44 == 1 )
      {
        result = t->child_done;
        if ( result == 1 )
        {
          t->at<u8>(25) = -1;
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
        else if ( result >= 100 )
        {
          t->child_done = 0;
          v47 = result - 100;
          t->at<u8>(25) = 1;
          v48 = name2id("kaiwa04");
          return make_kaiwawin(v48, v47, t);
        }
        return;
      }
      if ( v44 >= 1 )
      {
        if ( v44 < 3 )
        {
          result = t->at<u32>(32);
          t->at<u32>(32) = result + 1;
          if ( result + 1 > 10 )
          {
            g_gameMode = 4;
            g_gameMode2 = 34;
            mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            return kill_task(t);
          }
        }
        return;
      }
      if ( v44 < 0 )
        return;
      if ( !check_flag(907) )
      {
        flag_on(907);
        g_plMode = 2;
        g_plStep = 0;
        t->child_done = 0;
        v45 = name2id("kaiwa04");
        make_kaiwawin(v45, 13, t);
        t->at<u8>(25) = 0;
        v46 = name2id("f03");
        make_npc_face(0, v46, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
        ++t->at<u8>(24);
        return;
      }
      goto LABEL_376;
    case 17:
      if ( check_flag(917) )
        goto LABEL_376;
      flag_on(916);
      if ( g_area != 3 )
      {
        if ( g_area >= 3 )
        {
          if ( g_area == 5 )
          {
            v1 = 3;
          }
          else if ( g_area < 5 )
          {
            v1 = 2;
          }
        }
        else if ( g_area == 1 )
        {
          v1 = 0;
        }
        else if ( g_area >= 1 )
        {
          v1 = 1;
        }
      }
      g_plCollide = 0;
      result = clg_floor_check(
                 g_plX,
                 g_plZ,
                 &g_plY,
                 nullptr,
                 (u32*)&g_plFloorColor);
      v49 = (s8)t->at<u8>(24);
      if ( v49 == 2 )
      {
        v54 = 24 * v1;
        eventeye_on(
          0,
          rdf32((gc<u8>(0x80251C0C) + 24) + v54 + 4),
          rdf32((gc<u8>(0x80251C0C) + 24) + v54 + 8),
          rdf32((gc<u8>(0x80251C0C) + 24) + v54 + 12),
          rdf32((gc<u8>(0x80251C0C) + 24) + v54 + 16),
          rdf32((gc<u8>(0x80251C0C) + 24) + v54 + 20),
          rdf32((gc<u8>(0x80251C0C) + 24) + v54 + 24),
          54);
        result = (s32)gc<u8>(0x803E0000);
        if ( g_plMode == 2 )
        {
          flag_off(918);
          t->at<u8>(25) = 0;
          ++t->at<u8>(24);
        }
      }
      else if ( v49 >= 2 )
      {
        if ( v49 == 4 )
        {
          last_door_flg_on();
          v56 = t->at<u8>(25);
          v57 = 24 * v1;
          eventeye_on(
            0,
            rdf32((gc<u8>(0x80251C0C) + 24) + v57 + 4),
            rdf32((gc<u8>(0x80251C0C) + 24) + v57 + 8),
            rdf32((gc<u8>(0x80251C0C) + 24) + v57 + 12),
            rdf32((gc<u8>(0x80251C0C) + 24) + v57 + 16),
            (f32)((f32)((f64)(s32)((20 * v59))) + rdf32((gc<u8>(0x80251C0C) + 24) + v57 + 20)),
            rdf32((gc<u8>(0x80251C0C) + 24) + v57 + 24),
            54);
          if ( v1 && v1 != 2 )
          {
            result = t->at<u8>(25) + 1;
            t->at<u8>(25) = result;
            if ( (s8)result <= 50 )
              return;
          }
          else
          {
            result = t->at<u8>(25) - 1;
            t->at<u8>(25) = result;
            if ( (s8)result >= -50 )
              return;
          }
          flag_off(916);
          g_gameMode2 = v99[v1];
          result = mem<u32>(t->at<u32>(12) + 12);
          mem<u32>(result + 16) = 1;
          return;
        }
        if ( v49 < 4 )
        {
          v55 = 24 * v1;
          eventeye_on(
            0,
            rdf32((gc<u8>(0x80251C0C) + 24) + v55 + 4),
            rdf32((gc<u8>(0x80251C0C) + 24) + v55 + 8),
            rdf32((gc<u8>(0x80251C0C) + 24) + v55 + 12),
            rdf32((gc<u8>(0x80251C0C) + 24) + v55 + 16),
            rdf32((gc<u8>(0x80251C0C) + 24) + v55 + 20),
            rdf32((gc<u8>(0x80251C0C) + 24) + v55 + 24),
            54);
          result = t->at<u8>(25) + 1;
          t->at<u8>(25) = result;
          if ( (s8)result > 30 )
          {
            t->at<u8>(25) = 0;
            Se_On(0, 519, 0);
            ++t->at<u8>(24);
          }
        }
      }
      else if ( t->at<u8>(24) )
      {
        if ( v49 >= 0 )
        {
          v52 = 24 * v1;
          eventeye_on(
            0,
            rdf32((gc<u8>(0x80251C0C) + 24) + v52 + 4),
            rdf32((gc<u8>(0x80251C0C) + 24) + v52 + 8),
            rdf32((gc<u8>(0x80251C0C) + 24) + v52 + 12),
            rdf32((gc<u8>(0x80251C0C) + 24) + v52 + 16),
            rdf32((gc<u8>(0x80251C0C) + 24) + v52 + 20),
            rdf32((gc<u8>(0x80251C0C) + 24) + v52 + 24),
            54);
          result = (s32)gc<u8>(0x803E0000);
          if ( g_plMode == 2 )
          {
            v53 = *((u16*)v98 + v1);
            g_plMode = 5;
            g_plTargetYaw = v53 << 14;
            g_plStep = 0;
            ++t->at<u8>(24);
          }
        }
      }
      else
      {
        flag_on(918);
        v50 = 6 * v1;
        v51 = rdf32(gc<u8>(0x80251C84) + v50 + 3);
        g_plTargetX = rdf32(gc<u8>(0x80251C84) + v50 + 1);
        g_plTargetZ = v51;
        g_plMode = 3;
        g_plStep = 0;
        ++t->at<u8>(24);
      }
      return;
    case 18:
      if ( check_flag(916) )
        goto LABEL_376;
      flag_on(917);
      result = (s32)g_frameCount;
      if ( g_area != 3 )
      {
        if ( g_area >= 3 )
        {
          if ( g_area == 5 )
          {
            v1 = 3;
          }
          else if ( g_area < 5 )
          {
            v1 = 2;
          }
        }
        else if ( g_area == 1 )
        {
          v1 = 0;
        }
        else if ( g_area >= 1 )
        {
          v1 = 1;
        }
      }
      v58 = (s8)t->at<u8>(24);
      if ( v58 == 2 )
      {
        v60 = 24 * v1;
        eventeye_on(
          0,
          rdf32((gc<u8>(0x80251C0C) + 24) + v60 + 4),
          rdf32((gc<u8>(0x80251C0C) + 24) + v60 + 8),
          rdf32((gc<u8>(0x80251C0C) + 24) + v60 + 12),
          g_plX,
          (f32)(g_plY - 1000.0f),
          g_plZ,
          54);
        v61 = t->at<u8>(25) + 1;
        t->at<u8>(25) = v61;
        if ( v61 > 10 )
        {
          v62 = rdf32(gc<u8>(0x80251C84) + v60 / 4 + 6);
          g_plTargetX = rdf32(gc<u8>(0x80251C84) + v60 / 4 + 4);
          g_plTargetZ = v62;
          g_plMode = 3;
          g_plStep = 0;
          ++t->at<u8>(24);
        }
        clg_floor_check(
                 g_plX,
                 g_plZ,
                 &g_plY,
                 nullptr,
                 (u32*)&g_plFloorColor);
  return;
      }
      if ( v58 >= 2 )
      {
        if ( v58 < 4 )
        {
          eventeye_on(
            0,
            rdf32((gc<u8>(0x80251C0C) + 24) + 24 * v1 + 4),
            rdf32((gc<u8>(0x80251C0C) + 24) + 24 * v1 + 8),
            rdf32((gc<u8>(0x80251C0C) + 24) + 24 * v1 + 12),
            g_plX,
            (f32)(g_plY - 1000.0f),
            g_plZ,
            54);
          if ( g_plMode == 2 )
          {
            flag_off(917);
            g_plCollide = 1;
            g_plMode = 0;
            g_plStep = 0;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            return kill_task(t);
          }
          else
          {
            v63 = t->at<u8>(25) + 1;
            v64 = *((s16*)v97 + v1);
            t->at<u8>(25) = v63;
            if ( v63 > v64 )
              flag_off(918);
            clg_floor_check(
                     g_plX,
                     g_plZ,
                     &g_plY,
                     nullptr,
                     (u32*)&g_plFloorColor);
  return;
          }
        }
        return;
      }
      if ( t->at<u8>(24) )
      {
        if ( v58 < 0 )
          return;
        v59 = (s8)t->at<u8>(25);
        eventeye_on(
          0,
          rdf32((gc<u8>(0x80251C0C) + 24) + 24 * v1 + 4),
          rdf32((gc<u8>(0x80251C0C) + 24) + 24 * v1 + 8),
          rdf32((gc<u8>(0x80251C0C) + 24) + 24 * v1 + 12),
          g_plX,
          (f32)((f32)(g_plY - 1000.0f) + (f32)((f64)(s32)((20 * v59)))),
          g_plZ,
          54);
        if ( !v1 || v1 == 2 )
        {
          result = t->at<u8>(25) + 1;
          t->at<u8>(25) = result;
          if ( (u8)result )
            return;
          goto LABEL_203;
        }
        result = t->at<u8>(25) - 1;
        t->at<u8>(25) = result;
        if ( !(u8)result )
        {
LABEL_203:
          flag_on(918);
          ++t->at<u8>(24);
          return;
        }
        return;
      }
      g_plMode = 2;
      g_plCollide = 0;
      clg_floor_check(g_plX, g_plZ, &g_plY, nullptr, (u32*)&g_plFloorColor);
      if ( v1 == 2 )
        goto LABEL_197;
      if ( v1 >= 2 )
      {
        if ( v1 < 4 )
LABEL_198:
          t->at<u8>(25) = 50;
      }
      else
      {
        if ( v1 )
        {
          if ( v1 < 0 )
            goto LABEL_199;
          goto LABEL_198;
        }
LABEL_197:
        t->at<u8>(25) = -50;
      }
LABEL_199:
      Se_On(0, 520, 0);
      ++t->at<u8>(24);
      return;
    case 19:
      if ( !check_flag(912) )
        flag_on(849);
      goto LABEL_376;
    case 20:
      if ( t->at<u8>(24) != 1 )
      {
        if ( !t->at<u8>(24) )
        {
          g_plMode = 2;
          g_plStep = 0;
          t->child_done = 0;
          v65 = name2id("kaiwa04");
          make_kaiwawin(v65, 46, t);
          ++t->at<u8>(24);
        }
        return;
      }
      result = t->child_done;
      if ( result == 1 )
        goto LABEL_369;
      if ( result >= 100 )
        goto LABEL_303;
      return;
    case 21:
      if ( t->at<u8>(24) != 1 )
      {
        if ( t->at<u8>(24) )
          return;
        if ( !check_flag(897) )
        {
          flag_on(897);
          g_plMode = 2;
          g_plStep = 0;
          t->child_done = 0;
          v66 = name2id("kaiwa04");
          make_kaiwawin(v66, 6, t);
          t->at<u8>(25) = 0;
          v67 = name2id("f04");
          make_npc_face(0, v67, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
          ++t->at<u8>(24);
          return;
        }
        goto LABEL_376;
      }
      result = t->child_done;
      if ( result == 1 )
        goto LABEL_230;
      if ( result >= 100 )
        goto LABEL_303;
      return;
    case 22:
      if ( t->at<u8>(24) != 1 )
      {
        if ( !t->at<u8>(24) )
        {
          t->child_done = 0;
          if ( check_flag(898) )
          {
            v69 = name2id("kaiwa04");
            make_kaiwawin(v69, 12, t);
          }
          else
          {
            flag_on(898);
            v68 = name2id("kaiwa04");
            make_kaiwawin(v68, 11, t);
          }
          ++t->at<u8>(24);
        }
        return;
      }
      result = t->child_done;
      if ( result == 1 )
        goto LABEL_376;
      if ( result >= 100 )
        goto LABEL_303;
      return;
    case 23:
      v70 = (s8)t->at<u8>(24);
      if ( v70 == 2 )
      {
        result = t->child_done;
        if ( result == 1 )
        {
          t->child_done = 0;
          item_add(rds32(gc<u8>(0x802FA54C)));
          v73 = rds32(gc<u8>(0x802FA54C)) & 0xF0000;
          if ( (rds32(gc<u8>(0x802FA54C)) & 0xF0000) == 0x40000 )
          {
            set_string_dic(0, 12, (u16)rds32(gc<u8>(0x802FA54C)));
            v75 = name2id("kaiwa04");
            make_kaiwawin(v75, 26, t);
          }
          else if ( (rds32(gc<u8>(0x802FA54C)) & 0xF0000u) >= 0x40000 )
          {
            if ( v73 == 393216 )
            {
              set_string_num(1, (u16)rds32(gc<u8>(0x802FA54C)));
              v76 = name2id("kaiwa04");
              make_kaiwawin(v76, 27, t);
            }
          }
          else if ( !v73 )
          {
            set_string_dic(0, 3, (u16)rds32(gc<u8>(0x802FA54C)));
            v74 = name2id("kaiwa04");
            make_kaiwawin(v74, 26, t);
          }
          ++t->at<u8>(24);
          return;
        }
        if ( result < 100 )
          return;
        goto LABEL_303;
      }
      if ( v70 < 2 )
      {
        if ( !t->at<u8>(24) )
        {
          t->child_done = 0;
          if ( check_flag(1380) )
          {
            v72 = name2id("kaiwa04");
            make_kaiwawin(v72, 24, t);
            ++t->at<u8>(24);
          }
          else
          {
            flag_off(1379);
            flag_on(1380);
            v71 = name2id("kaiwa04");
            make_kaiwawin(v71, 25, t);
            t->at<u8>(24) = 2;
          }
          return;
        }
        if ( v70 < 0 )
          return;
        result = t->child_done;
        if ( result != 1 )
        {
          if ( result < 100 )
            return;
          goto LABEL_303;
        }
        goto LABEL_376;
      }
      if ( v70 >= 4 )
        return;
      result = t->child_done;
      if ( result == 1 )
      {
        if ( rds32(gc<u8>(0x802FA554)) != 10 )
          goto LABEL_376;
        t->child_done = 0;
        item_add(rds32(gc<u8>(0x802FA560)));
        result = rds32(gc<u8>(0x802FA560)) & 0xF0000;
        if ( (rds32(gc<u8>(0x802FA560)) & 0xF0000) == 0x40000 )
        {
          set_string_dic(0, 12, (u16)rds32(gc<u8>(0x802FA560)));
          v78 = name2id("kaiwa04");
          make_kaiwawin(v78, 26, t);
        }
        else if ( (rds32(gc<u8>(0x802FA560)) & 0xF0000u) >= 0x40000 )
        {
          if ( result == 393216 )
          {
            set_string_num(1, (u16)rds32(gc<u8>(0x802FA560)));
            v79 = name2id("kaiwa04");
            make_kaiwawin(v79, 27, t);
          }
        }
        else if ( !result )
        {
          set_string_dic(0, 3, (u16)rds32(gc<u8>(0x802FA560)));
          v77 = name2id("kaiwa04");
          make_kaiwawin(v77, 26, t);
        }
        t->at<u8>(24) = 1;
        return;
      }
      if ( result < 100 )
        return;
      goto LABEL_303;
    case 24:
      if ( t->at<u8>(24) != 1 )
      {
        if ( !t->at<u8>(24) )
        {
          g_plMode = 2;
          g_plStep = 0;
          t->child_done = 0;
          v80 = name2id("kaiwa04");
          make_kaiwawin(v80, 47, t);
          ++t->at<u8>(24);
        }
        return;
      }
      result = t->child_done;
      if ( result == 1 )
        goto LABEL_369;
      if ( result >= 100 )
        goto LABEL_303;
      return;
    case 25:
      v81 = (s8)t->at<u8>(24);
      if ( v81 == 1 )
      {
        result = t->at<u32>(32);
        t->at<u32>(32) = result + 1;
        if ( result + 1 > 60 )
        {
          t->child_done = 0;
          v82 = name2id("kaiwa04");
          make_kaiwawin(v82, 21, t);
          t->at<u8>(25) = -86;
          v83 = name2id("f09");
          make_npc_face(0, v83, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
        return;
      }
      if ( v81 >= 1 )
      {
        if ( v81 < 3 )
        {
          result = t->child_done;
          if ( result == 1 )
          {
LABEL_230:
            t->at<u8>(25) = -1;
            g_plMode = 0;
            g_plStep = 0;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            return kill_task(t);
          }
          else if ( result >= 100 )
          {
LABEL_303:
            t->child_done = 0;
            v84 = result - 100;
            v85 = name2id("kaiwa04");
            return make_kaiwawin(v85, v84, t);
          }
        }
        return;
      }
      if ( v81 < 0 )
        return;
      if ( !check_flag(899) )
      {
        Se_On(0, 332, 0);
        flag_on(899);
        g_plMode = 2;
        g_plStep = 0;
        ++t->at<u8>(24);
        return;
      }
      goto LABEL_376;
    case 26:
      if ( t->at<u8>(24) )
        return;
      if ( check_flag(1381) )
      {
        flag_off(1381);
        flag_off(1380);
        set_houmotu(t);
      }
      goto LABEL_376;
    case 27:
      v86 = (s8)t->at<u8>(24);
      if ( v86 == 3 )
      {
        result = check_fade();
        if ( !result )
        {
          set_fade_in();
          make_help(t, 5, 1);
          ++t->at<u8>(24);
        }
        return;
      }
      if ( v86 >= 3 )
      {
        if ( v86 == 5 )
        {
          result = check_fade();
          if ( result )
          {
            pl_add(4);
            g_plMode = 0;
            g_plStep = 0;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            return kill_task(t);
          }
        }
        else if ( v86 < 5 && t->child_done == 2 )
        {
          set_fade_in();
          ++t->at<u8>(24);
        }
        return;
      }
      if ( v86 == 1 )
      {
        result = t->child_done;
        if ( result == 1 )
        {
          t->child_done = 0;
          v88 = name2id("common");
          make_kaiwawin(v88, 97, t);
          ++t->at<u8>(24);
          return;
        }
        if ( result < 100 )
          return;
      }
      else
      {
        if ( v86 < 1 )
        {
          if ( v86 >= 0 )
          {
            if ( check_flag(914) )
            {
LABEL_376:
              mem<u32>(t->at<u32>(12) + 16) = 1;
              return kill_task(t);
            }
            else
            {
              g_plMode = 2;
              g_plStep = 0;
              flag_on(914);
              set_string_dic(0, 0, 4);
              v87 = name2id("common");
              make_kaiwawin(v87, 100, t);
              t->at<u8>(24) = 1;
            }
          }
          return;
        }
        result = t->child_done;
        if ( result == 1 )
        {
          set_fade_out();
          ++t->at<u8>(24);
          return;
        }
        if ( result < 100 )
          return;
      }
      goto LABEL_371;
    case 28:
      if ( t->at<u8>(24) != 1 )
      {
        if ( !t->at<u8>(24) )
        {
          t->child_done = 0;
          set_string_dic(0, 12, 241);
          v89 = name2id("common");
          make_kaiwawin(v89, 104, t);
          ++t->at<u8>(24);
        }
        return;
      }
      result = t->child_done;
      if ( result == 1 )
      {
        g_plMode = 0;
        g_plStep = 0;
        flag_on(1224);
        set_metto(1);
        mem<u32>(t->at<u32>(12) + 16) = 1;
        return kill_task(t);
      }
      if ( result >= 100 )
        goto LABEL_371;
      return;
    case 29:
      if ( t->at<u8>(24) != 1 )
      {
        if ( !t->at<u8>(24) )
        {
          t->child_done = 0;
          set_string_dic(0, 12, 249);
          v90 = name2id("common");
          make_kaiwawin(v90, 104, t);
          ++t->at<u8>(24);
        }
        return;
      }
      result = t->child_done;
      if ( result == 1 )
      {
        g_plMode = 0;
        g_plStep = 0;
        flag_on(1232);
        set_metto(9);
        mem<u32>(t->at<u32>(12) + 16) = 1;
        return kill_task(t);
      }
      if ( result >= 100 )
        goto LABEL_371;
      return;
    case 30:
      if ( t->at<u8>(24) != 1 )
      {
        if ( !t->at<u8>(24) )
        {
          t->child_done = 0;
          set_string_dic(0, 12, 259);
          v91 = name2id("common");
          make_kaiwawin(v91, 104, t);
          ++t->at<u8>(24);
        }
        return;
      }
      result = t->child_done;
      if ( result == 1 )
      {
        g_plMode = 0;
        g_plStep = 0;
        flag_on(1242);
        set_metto(19);
        mem<u32>(t->at<u32>(12) + 16) = 1;
        return kill_task(t);
      }
      if ( result >= 100 )
        goto LABEL_371;
      return;
    case 31:
      v92 = (s8)t->at<u8>(24);
      if ( v92 == 1 )
      {
        result = t->child_done;
        if ( result == 1 )
        {
          g_plMode = 0;
          g_plStep = 0;
          flag_on(1233);
          set_metto(10);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(t);
        }
        if ( result < 100 )
          return;
LABEL_371:
        t->child_done = 0;
        v95 = result - 100;
        v96 = name2id("common");
        return make_kaiwawin(v96, v95, t);
      }
      if ( v92 < 1 )
      {
        if ( v92 >= 0 )
        {
          t->child_done = 0;
          set_string_dic(0, 12, 250);
          set_string_dic(1, 2, 34);
          if ( check_flag(1948) )
          {
            flag_off(1948);
            v94 = name2id("common");
            make_kaiwawin(v94, 106, t);
            ++t->at<u8>(24);
          }
          else
          {
            v93 = name2id("common");
            make_kaiwawin(v93, 105, t);
            t->at<u8>(24) = 2;
          }
        }
        return;
      }
      if ( v92 >= 3 )
        return;
      result = t->child_done;
      if ( result == 1 )
      {
LABEL_369:
        g_plMode = 0;
        g_plStep = 0;
        mem<u32>(t->at<u32>(12) + 16) = 1;
        return kill_task(t);
      }
      if ( result >= 100 )
        goto LABEL_371;
      return;
    case 32:
      if ( t->at<u8>(24) )
        return;
      if ( !check_flag(1379) && !check_flag(1380) )
        flag_on(1379);
      goto LABEL_376;
    default:
      return;
  }
}
