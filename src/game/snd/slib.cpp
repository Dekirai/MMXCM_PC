// slib.a: draft translation, see work/tools/dec2cpp.py.
#include "game/snd/snd.h"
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

// 8022B104 CpCall_SndDriver
s32* CpCall_SndDriver(s32 a1, s32 a2) {
    u8 v2 = 0;
    s32 v3 = 0;
    bool v4 = 0;
    s32* result = nullptr;
    bool v6 = 0;

  v2 = a1;
  v3 = a1 & 0xFFFF0000;
  v4 = (s32)(a1 & 0xFFFF0000) < 2031616;
  v6 = (a1 & 0xFFFF0000) == 2031616;
  result = nullptr;
  if ( v6 )
  {
    mem<s32>(gc<u8>(0x805AC458)) = P(CpDVDStrGetVolume(a2));
    return P((gc<u8>(0x805AC458)));
  }
  else if ( v4 )
  {
    if ( v3 == 983040 )
    {
      mem<s32>(gc<u8>(0x805AC458)) = P(CpSqStop(a2));
      return P((gc<u8>(0x805AC458)));
    }
    else if ( v3 >= 983040 )
    {
      if ( v3 == 1507328 )
      {
        mem<s32>(gc<u8>(0x805AC458)) = P(CpDVDStrRegisterAdpFile(a2));
        return P((gc<u8>(0x805AC458)));
      }
      else if ( v3 >= 1507328 )
      {
        if ( v3 == 1769472 )
        {
          mem<s32>(gc<u8>(0x805AC458)) = P(CpDVDStrStop());
          return P((gc<u8>(0x805AC458)));
        }
        else if ( v3 >= 1769472 )
        {
          if ( v3 == 1900544 )
          {
            mem<s32>(gc<u8>(0x805AC458)) = P(CpDVDStrContinue());
            return P((gc<u8>(0x805AC458)));
          }
          else if ( v3 >= 1900544 )
          {
            if ( v3 == 1966080 )
            {
              mem<s32>(gc<u8>(0x805AC458)) = P(CpDVDStrSetVolume(a2));
              return P((gc<u8>(0x805AC458)));
            }
          }
          else if ( v3 == 1835008 )
          {
            mem<s32>(gc<u8>(0x805AC458)) = P(CpDVDStrPause());
            return P((gc<u8>(0x805AC458)));
          }
        }
        else if ( v3 == 1638400 )
        {
          mem<s32>(gc<u8>(0x805AC458)) = P(CpDVDStrFlushTrack());
          return P((gc<u8>(0x805AC458)));
        }
        else if ( v3 >= 1638400 )
        {
          if ( v3 == 1703936 )
          {
            mem<s32>(gc<u8>(0x805AC458)) = P(CpDVDStrStart());
            return P((gc<u8>(0x805AC458)));
          }
        }
        else if ( v3 == 1572864 )
        {
          mem<s32>(gc<u8>(0x805AC458)) = P(CpDVDStrClearAdpFile(a2));
          return P((gc<u8>(0x805AC458)));
        }
      }
      else if ( v3 == 1245184 )
      {
        mem<s32>(gc<u8>(0x805AC458)) = P(CpStopSE(a2));
        return P((gc<u8>(0x805AC458)));
      }
      else if ( v3 >= 1245184 )
      {
        if ( v3 == 1376256 )
        {
          mem<s32>(gc<u8>(0x805AC458)) = P(CpDVDStrInit());
          return P((gc<u8>(0x805AC458)));
        }
        else if ( v3 >= 1376256 )
        {
          if ( v3 == 1441792 )
          {
            mem<s32>(gc<u8>(0x805AC458)) = P(CpDVDStrSetSampleRate(a2));
            return P((gc<u8>(0x805AC458)));
          }
        }
        else if ( v3 == 1310720 )
        {
          mem<s32>(gc<u8>(0x805AC458)) = P(CpWaitForSEStop(a2));
          return P((gc<u8>(0x805AC458)));
        }
      }
      else if ( v3 == 1114112 )
      {
        mem<s32>(gc<u8>(0x805AC458)) = P(CpSqReStart(a2));
        return P((gc<u8>(0x805AC458)));
      }
      else if ( v3 >= 1114112 )
      {
        if ( v3 == 1179648 )
        {
          mem<s32>(gc<u8>(0x805AC458)) = P(CpPlaySE(a2));
          return P((gc<u8>(0x805AC458)));
        }
      }
      else if ( v3 == 0x100000 )
      {
        mem<s32>(gc<u8>(0x805AC458)) = P(CpSqPause(a2));
        return P((gc<u8>(0x805AC458)));
      }
    }
    else if ( v3 == 458752 )
    {
      mem<s32>(gc<u8>(0x805AC458)) = P(CpClearMLS(v2));
      return P((gc<u8>(0x805AC458)));
    }
    else if ( v3 >= 458752 )
    {
      if ( v3 == 720896 )
      {
        mem<s32>(gc<u8>(0x805AC458)) = P(CpDisConnectSqWithSlot(a2));
        return P((gc<u8>(0x805AC458)));
      }
      else if ( v3 >= 720896 )
      {
        if ( v3 == 851968 )
        {
          mem<s32>(gc<u8>(0x805AC458)) = P(CpReadDVDData(a2));
          return P((gc<u8>(0x805AC458)));
        }
        else if ( v3 >= 851968 )
        {
          if ( v3 == 917504 )
          {
            mem<s32>(gc<u8>(0x805AC458)) = P(CpSqStart(P((u32*)a2)));
            return P((gc<u8>(0x805AC458)));
          }
        }
        else if ( v3 == 786432 )
        {
          mem<s32>(gc<u8>(0x805AC458)) = P(CpSqStatus(a2));
          return P((gc<u8>(0x805AC458)));
        }
      }
      else if ( v3 == 589824 )
      {
        mem<s32>(gc<u8>(0x805AC458)) = P(CpPopMLS());
        return P((gc<u8>(0x805AC458)));
      }
      else if ( v3 >= 589824 )
      {
        if ( v3 == 655360 )
        {
          mem<s32>(gc<u8>(0x805AC458)) = P(CpConnectSqWithSlot(P((u32*)a2)));
          return P((gc<u8>(0x805AC458)));
        }
      }
      else if ( v3 == 0x80000 )
      {
        mem<s32>(gc<u8>(0x805AC458)) = P(CpPushMLS(P((u32*)a2)));
        return P((gc<u8>(0x805AC458)));
      }
    }
    else if ( v3 == 196608 )
    {
      mem<s32>(gc<u8>(0x805AC458)) = P(CpKillSoundDriver(a2));
      return P((gc<u8>(0x805AC458)));
    }
    else if ( v3 >= 196608 )
    {
      if ( v3 == 327680 )
      {
        mem<s32>(gc<u8>(0x805AC458)) = P(CpResetSoundDriver());
        return P((gc<u8>(0x805AC458)));
      }
      else if ( v3 >= 327680 )
      {
        if ( v3 == 393216 )
        {
          mem<s32>(gc<u8>(0x805AC458)) = P(CpRegisterMLS(a2, v2));
          return P((gc<u8>(0x805AC458)));
        }
      }
      else if ( v3 == 0x40000 )
      {
        mem<s32>(gc<u8>(0x805AC458)) = P(CpInitSoundTimer());
        return P((gc<u8>(0x805AC458)));
      }
    }
    else if ( v3 == 0x10000 )
    {
      mem<s32>(gc<u8>(0x805AC458)) = 0;
      return (s32*)CpGetSndDrvInfo();
    }
    else if ( v3 == 0x20000 )
    {
      mem<s32>(gc<u8>(0x805AC458)) = P(CpInitSoundDriver(P((u32*)a2)));
      return P((gc<u8>(0x805AC458)));
    }
  }
  else if ( v3 == 3080192 )
  {
    mem<s32>(gc<u8>(0x805AC458)) = P(CpPlayControlSoftStream(P((u32*)a2)));
    return P((gc<u8>(0x805AC458)));
  }
  else if ( v3 >= 3080192 )
  {
    if ( v3 == 3604480 )
    {
      mem<s32>(gc<u8>(0x805AC458)) = P(CpSqSetCtrlChange(P((u32*)a2)));
      return P((gc<u8>(0x805AC458)));
    }
    else if ( v3 >= 3604480 )
    {
      if ( v3 == 3866624 )
      {
        mem<s32>(gc<u8>(0x805AC458)) = P(CpCheckRegisterSoftDspSlot(a2));
        return P((gc<u8>(0x805AC458)));
      }
      else if ( v3 >= 3866624 )
      {
        if ( v3 == 3997696 )
        {
          mem<s32>(gc<u8>(0x805AC458)) = P(CpGetSlotVolSoftStream(a2));
          return P((gc<u8>(0x805AC458)));
        }
        else if ( v3 >= 3997696 )
        {
          if ( v3 == 4063232 )
            return (s32*)CpGetSESlotStat(a2);
        }
        else if ( v3 == 3932160 )
        {
          mem<s32>(gc<u8>(0x805AC458)) = P(CpCancelDVDCueSoftStream());
          return P((gc<u8>(0x805AC458)));
        }
      }
      else if ( v3 == 3735552 )
      {
        mem<s32>(gc<u8>(0x805AC458)) = P(CpSsStatus(a2));
        return P((gc<u8>(0x805AC458)));
      }
      else if ( v3 >= 3735552 )
      {
        if ( v3 == 3801088 )
        {
          mem<s32>(gc<u8>(0x805AC458)) = P(CpStopSEAnySlot(a2));
          return P((gc<u8>(0x805AC458)));
        }
      }
      else if ( v3 == 3670016 )
      {
        mem<s32>(gc<u8>(0x805AC458)) = P(CpSESlotControl(P((u32*)a2)));
        return P((gc<u8>(0x805AC458)));
      }
    }
    else if ( v3 == 3342336 )
    {
      mem<s32>(gc<u8>(0x805AC458)) = P(CpSqSetVolume(P((u32*)a2)));
      return P((gc<u8>(0x805AC458)));
    }
    else if ( v3 >= 3342336 )
    {
      if ( v3 == 3473408 )
      {
        mem<s32>(gc<u8>(0x805AC458)) = P(CpSetOutputMode(a2));
        return P((gc<u8>(0x805AC458)));
      }
      else if ( v3 >= 3473408 )
      {
        if ( v3 == 3538944 )
        {
          mem<s32>(gc<u8>(0x805AC458)) = P(CpCheckSDTKeyOn(a2));
          return P((gc<u8>(0x805AC458)));
        }
      }
      else if ( v3 == 3407872 )
      {
        mem<s32>(gc<u8>(0x805AC458)) = P(CpGetFadeComplete(a2));
        return P((gc<u8>(0x805AC458)));
      }
    }
    else if ( v3 == 3211264 )
    {
      mem<s32>(gc<u8>(0x805AC458)) = P(CpSetMasterVol_BGM(a2));
      return P((gc<u8>(0x805AC458)));
    }
    else if ( v3 >= 3211264 )
    {
      if ( v3 == 3276800 )
      {
        mem<s32>(gc<u8>(0x805AC458)) = P(CpSetMasterVol_SE(a2));
        return P((gc<u8>(0x805AC458)));
      }
    }
    else if ( v3 == 3145728 )
    {
      mem<s32>(gc<u8>(0x805AC458)) = P(CpGetReadySyncSoftStream());
      return P((gc<u8>(0x805AC458)));
    }
  }
  else if ( v3 == 2555904 )
  {
    mem<s32>(gc<u8>(0x805AC458)) = P(CpPlaySoftStream(P((u32*)a2)));
    return P((gc<u8>(0x805AC458)));
  }
  else if ( v3 >= 2555904 )
  {
    if ( v3 == 2818048 )
    {
      mem<s32>(gc<u8>(0x805AC458)) = P(CpStopSE_SDT(P((u32*)a2)));
      return P((gc<u8>(0x805AC458)));
    }
    else if ( v3 >= 2818048 )
    {
      if ( v3 == 2949120 )
      {
        mem<s32>(gc<u8>(0x805AC458)) = P(CpSetEffectParam(P((u32*)a2)));
        return P((gc<u8>(0x805AC458)));
      }
      else if ( v3 >= 2949120 )
      {
        if ( v3 == 3014656 )
        {
          mem<s32>(gc<u8>(0x805AC458)) = P(CpPlaySyncSoftStream());
          return P((gc<u8>(0x805AC458)));
        }
      }
      else if ( v3 == 2883584 )
      {
        mem<s32>(gc<u8>(0x805AC458)) = P(CpSetDinamicAllocStartVoice(a2));
        return P((gc<u8>(0x805AC458)));
      }
    }
    else if ( v3 == 2686976 )
    {
      mem<s32>(gc<u8>(0x805AC458)) = P(CpChangeVolSoftStream(a2));
      return P((gc<u8>(0x805AC458)));
    }
    else if ( v3 >= 2686976 )
    {
      if ( v3 == 2752512 )
      {
        mem<s32>(gc<u8>(0x805AC458)) = P(CpPlaySE_SDT(P((u32*)a2)));
        return P((gc<u8>(0x805AC458)));
      }
    }
    else if ( v3 == 2621440 )
    {
      mem<s32>(gc<u8>(0x805AC458)) = P(CpStopSoftStream(a2));
      return P((gc<u8>(0x805AC458)));
    }
  }
  else if ( v3 == 2293760 )
  {
    mem<s32>(gc<u8>(0x805AC458)) = P(CpDVDStrMoveToPrevTrack());
    return P((gc<u8>(0x805AC458)));
  }
  else if ( v3 >= 2293760 )
  {
    if ( v3 == 2424832 )
    {
      mem<s32>(gc<u8>(0x805AC458)) = P(CpRegisterSoftDspSlot(a2));
      return P((gc<u8>(0x805AC458)));
    }
    else if ( v3 >= 2424832 )
    {
      if ( v3 == 2490368 )
      {
        mem<s32>(gc<u8>(0x805AC458)) = P(CpClearSoftDspSlot(a2));
        return P((gc<u8>(0x805AC458)));
      }
    }
    else if ( v3 == 2359296 )
    {
      mem<s32>(gc<u8>(0x805AC458)) = P(CpSoftStrInit());
      return P((gc<u8>(0x805AC458)));
    }
  }
  else if ( v3 == 2162688 )
  {
    mem<s32>(gc<u8>(0x805AC458)) = P(CpDVDStrGetRepeatMode(a2));
    return P((gc<u8>(0x805AC458)));
  }
  else if ( v3 >= 2162688 )
  {
    if ( v3 == 2228224 )
    {
      mem<s32>(gc<u8>(0x805AC458)) = P(CpDVDStrMoveToNextTrack());
      return P((gc<u8>(0x805AC458)));
    }
  }
  else if ( v3 == 0x200000 )
  {
    mem<s32>(gc<u8>(0x805AC458)) = P(CpDVDStrSetRepeatMode(a2));
    return P((gc<u8>(0x805AC458)));
  }
  return result;
}

// 8022B9B8 CpGetSlotVolSoftStream
s32 CpGetSlotVolSoftStream(s32 a1) {
    s32 result = 0;
    u32 v2 = 0;
    s32 v3 = 0;

  v2 = (u8)mem<u32>(a1 + 8);
  result = -1;
  if ( v2 == 2 )
  {
    if ( mem<s32>(gc<u8>(0x803D48E8)) == 255 )
      return 0;
    else
      return (u8)mem<u8>(gc<u8>(0x805A4820) + 1 * (384 * mem<s32>(gc<u8>(0x803D48E8)) + 22)) | ((u8)mem<u8>(gc<u8>(0x805A4820) + 1 * (384 * mem<s32>(gc<u8>(0x803D48E8)) + 20)) << 16) & 0xFF0000 | (u16)((u8)mem<u8>(gc<u8>(0x805A4820) + 1 * (384 * mem<s32>(gc<u8>(0x803D48E8)) + 21)) << 8);
  }
  else if ( v2 < 2 )
  {
    v3 = mem<s32>((char*)(gc<u8>(0x803D48D0)) + ((4 * v2) & 0x3FC));
    if ( v3 == 255 )
      return 0;
    else
      return (u8)mem<u8>(gc<u8>(0x805A4820) + 1 * (384 * v3 + 22)) | ((u8)mem<u8>(gc<u8>(0x805A4820) + 1 * (384 * v3 + 20)) << 16) & 0xFF0000 | (u16)((u8)mem<u8>(gc<u8>(0x805A4820) + 1 * (384 * v3 + 21)) << 8);
  }
  return result;
}

// 8022BA78 CpCancelDVDCueSoftStream
s32 CpCancelDVDCueSoftStream() {
  if ( mem<s32>(gc<u8>(0x805AC4C8)) == -1 )
    DVDCancel(P(P(gc<u8>(0x805A2474))));
  if ( mem<s32>(gc<u8>(0x805AC4CC)) == -1 )
    DVDCancel(P(P(gc<u8>(0x805A2438))));
  if ( mem<s32>(gc<u8>(0x805AC4D0)) == -1 )
    DVDCancel(P(P(gc<u8>(0x805A23FC))));
  if ( mem<s32>(gc<u8>(0x805AC4D4)) == -1 )
    DVDCancel(P(P(gc<u8>(0x805A23C0))));
  smgrCancelSoftStrDVDFileInfo();
  return 0;
}

// 8022BAFC CpPlayControlSoftStream
s32 CpPlayControlSoftStream(u32* a1) {
  smgrSlotControl(P(mem<u32>(a1 + (2))), P(mem<u32>(a1 + (3))), P(mem<u32>(a1 + (4))));
  return 0;
}

// 8022BB30 CpChangeVolSoftStream
s32 CpChangeVolSoftStream(s32 a1) {
  smgrChangeSlotParam( P(mem<u32>(a1 + 8)), byte2(mem<u32>(a1 + 12)), P(mem<u32>(a1 + 12)), byte1(mem<u32>(a1 + 12)));
  return 0;
}

// 8022BB68 CpStopSoftStream
s32 CpStopSoftStream(s32 a1) {
    u32 v2 = 0;

  v2 = mem<u32>(a1 + 8);
  if ( v2 == 2 )
  {
    if ( smgrIsActive(mem<s32>(gc<u8>(0x805AC494))) == 1 )
    {
      smgrFree(mem<s32>(gc<u8>(0x805AC494)));
      mem<s32>(gc<u8>(0x805AC494)) = -1;
    }
  }
  else if ( v2 <= 1 && smgrIsActive(mem<s32>(gc<u8>(0x805AC48C) + 4 * (v2))) == 1 )
  {
    smgrFree(mem<s32>(gc<u8>(0x805AC48C) + 4 * (mem<u32>(a1 + 8))));
    mem<s32>(gc<u8>(0x805AC48C) + 4 * (mem<u32>(a1 + 8))) = -1;
  }
  return 0;
}

// 8022BC14 CpGetReadySyncSoftStream
s32 CpGetReadySyncSoftStream() {
  return smgrGetReadySyncPlay();
}

// 8022BC34 CpPlaySyncSoftStream
s32 CpPlaySyncSoftStream() {
  smgrSyncPlay();
  return 0;
}

// 8022BC58 CpPlaySoftStream
s32 CpPlaySoftStream(u32* a1) {
    u32 v2 = 0;
    u32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    char v8 = 0;
    s32 v9 = 0;
    char v10 = 0;

  v2 = mem<u32>(a1 + (2));
  v4 = mem<u32>(a1 + (4));
  v5 = mem<u32>(a1 + (5));
  v6 = v2;
  v3 = mem<u32>(a1 + (3));
  v7 = (v3 >> 8) & 0x7F;
  v8 = v3 & 0x7F;
  v9 = hiword(v3) & 0x7F;
  v10 = v4;
  if ( v2 == 2 )
  {
    if ( !smgrIsActive(mem<s32>(gc<u8>(0x805AC494))) )
      mem<s32>(gc<u8>(0x805AC494)) = P(smgrAllocateStereo( (s32)(gc<u8>(0x805A2600)) + 192 * mem<u32>(a1 + (2)), (s32)(gc<u8>(0x805A2600)) + 192 * mem<u32>(a1 + (2)) + 192, v7, v9, 2, v10, v5));
  }
  else if ( v2 <= 1 && !smgrIsActive(mem<s32>(gc<u8>(0x805AC48C) + 4 * (v2))) )
  {
    mem<s32>(gc<u8>(0x805AC48C) + 4 * (mem<u32>(a1 + (2)))) = P(smgrAllocateMonoral((s32)(gc<u8>(0x805A2600)) + 192 * mem<u32>(a1 + (2)), v7, v8, v9, v6, v10, v5));
  }
  return 0;
}

// 8022BD74 CpSsStatus
s32 CpSsStatus(s32 a1) {
    s32 v1 = 0;
    s32 result = 0;

  v1 = mem<u32>(a1 + 8);
  result = 0;
  if ( v1 == 1 )
    return ((u32)mem<s32>(gc<u8>(0x805A4E2C)) >> 1) & 1;
  if ( v1 >= 1 )
  {
    if ( v1 < 3 )
      return ((u32)mem<s32>(gc<u8>(0x805A4E2C)) >> 2) & 1;
  }
  else if ( v1 == -1 )
  {
    return mem<s32>(gc<u8>(0x805A4E2C));
  }
  else if ( v1 >= -1 )
  {
    return mem<s32>(gc<u8>(0x805A4E2C)) & 1;
  }
  return result;
}

// 8022BDFC CpClearSoftDspSlot
s32 CpClearSoftDspSlot(s32 a1) {
    u32 v1 = 0;

  v1 = mem<u32>(a1 + 8);
  if ( v1 == 2 )
  {
    if ( smgrIsActive(mem<s32>(gc<u8>(0x805AC494))) == 1 )
    {
      mem<s32>(gc<u8>(0x805A2B9C)) = 2;
      if ( smgrIsActive(mem<s32>(gc<u8>(0x805AC494))) == 1 )
        smgrFree(mem<s32>(gc<u8>(0x805AC494)));
    }
    mem<s32>(gc<u8>(0x805AC494)) = -1;
  }
  else if ( v1 <= 1 )
  {
    if ( smgrIsActive(mem<s32>(gc<u8>(0x805AC48C) + 4 * (v1))) == 1 )
    {
      mem<s32>(gc<u8>(0x805A2B9C)) = P(v1);
      if ( smgrIsActive(mem<s32>(gc<u8>(0x805AC48C) + 4 * (v1))) == 1 )
      {
        smgrFree(mem<s32>(gc<u8>(0x805AC48C) + 4 * (mem<s32>(gc<u8>(0x805A2B9C)))));
        mem<s32>(gc<u8>(0x805AC48C) + 4 * (mem<s32>(gc<u8>(0x805A2B9C)))) = -1;
      }
    }
    mem<s32>(gc<u8>(0x805AC48C) + 4 * (v1)) = -1;
  }
  return 0;
}

// 8022BF9C CpCheckRegisterSoftDspSlot
bool CpCheckRegisterSoftDspSlot(s32 a1) {
    s32 v1 = 0;

  v1 = mem<u32>(a1 + 8);
  a1 = (1);
  if ( v1 == 1 )
  {
    return ((1 - mem<s32>(gc<u8>(0x805AC4CC))) | (u32)(mem<s32>(gc<u8>(0x805AC4CC)) - 1)) >> 31;
  }
  else if ( v1 >= 1 )
  {
    if ( v1 < 3 && mem<s32>(gc<u8>(0x805AC4D0)) == 1 )
      a1 = (mem<s32>(gc<u8>(0x805AC4D4)) != 1);
  }
  else if ( v1 >= 0 )
  {
    return ((1 - mem<s32>(gc<u8>(0x805AC4C8))) | (u32)(mem<s32>(gc<u8>(0x805AC4C8)) - 1)) >> 31;
  }
  return a1;
}

// 8022C020 CpRegisterSoftDspSlot
s32 CpRegisterSoftDspSlot(s32 a1) {
    u32 v2 = 0;
    u8* v3 = nullptr;
    s32 v4 = 0;
    u8* v5 = nullptr;
    u8* v6 = nullptr;
    s32 v7 = 0;

  v2 = mem<u32>(a1 + 8);
  if ( v2 == 2 )
  {
    v5 = P(mem<u32>(a1 + 12));
    v6 = P(mem<u32>(a1 + 16));
    if ( mem<u32>(a1 + 20) == 1 )
    {
      mem<u32>(gc<u8>(0x805A2780)) = P(mem<u32>(a1 + 12));
      v7 = 192 * mem<u32>(a1 + 8);
      mem<s32>(gc<u8>(0x805AC4D4)) = -1;
      mem<s32>(gc<u8>(0x805AC4D0)) = -1;
      mem<u32>((char*)(gc<u8>(0x805A2600)) + v7 + 192) = P(v6);
      DVDOpen(P(v5), P((DVDFileInfo *)(gc<u8>(0x805A23FC))));
      DVDOpen(P(v6), P((DVDFileInfo *)(gc<u8>(0x805A23C0))));
      DVDReadAsyncPrio( (DVDFileInfo *)(gc<u8>(0x805A23FC)), (char*)(gc<u8>(0x805A2620)) + 192 * mem<u32>(a1 + 8), 96, 0, reinterpret_cast<u32>(&CB_RegisterSoftDsp_StL), 2);
      DVDReadAsyncPrio( (DVDFileInfo *)(gc<u8>(0x805A23C0)), (char*)(gc<u8>(0x805A2620)) + 192 * mem<u32>(a1 + 8) + 192, 96, 0, reinterpret_cast<u32>(&CB_RegisterSoftDsp_StR), 2);
    }
    else
    {
      DVDOpen(P(mem<u32>(a1 + 12)), P((DVDFileInfo *)(gc<u8>(0x805A23FC))));
      DVDOpen(P(v6), P((DVDFileInfo *)(gc<u8>(0x805A23C0))));
      DVDReadPrio(P(P(gc<u8>(0x805A23FC))), P((s32)(gc<u8>(0x805A2620)) + 192 * mem<u32>(a1 + 8)), 96, 0, 2);
      DVDReadPrio(P(P(gc<u8>(0x805A23C0))), P((s32)(gc<u8>(0x805A2620)) + 192 * mem<u32>(a1 + 8) + 192), 96, 0, 2);
      DVDClose(P((DVDFileInfo *)(gc<u8>(0x805A23FC))));
      DVDClose(P((DVDFileInfo *)(gc<u8>(0x805A23C0))));
      gc_memmove( (u32)(gc<u8>(0x805A268C)) + 192 * mem<u32>(a1 + 8), (u32)(gc<u8>(0x805A262C) + (192 * mem<u32>(a1 + 8) + 16)), 32);
      mem<u32>((u32)(P(gc<u8>(0x805A2600))) + 4 * (48 * mem<u32>(a1 + 8))) = v5;
      mem<u16>((u32)(P(gc<u8>(0x805A2600))) + 2 * (96 * mem<u32>(a1 + 8) + 64)) = mem<u32>((u32)(P(gc<u8>(0x805A2600))) + 4 * (48 * mem<u32>(a1 + 8) + 10));
      mem<u32>((u32)(P(gc<u8>(0x805A2600))) + 4 * (48 * mem<u32>(a1 + 8) + 34)) = (mem<u32>((u32)(P(gc<u8>(0x805A2600))) + 4 * (48 * mem<u32>(a1 + 8) + 9)) >> 1) & 0x7FFFFFE0;
      mem<u32>((u32)(P(gc<u8>(0x805A2600))) + 4 * (48 * mem<u32>(a1 + 8) + 33)) = 96;
      gc_memmove( (u32)(gc<u8>(0x805A268C)) + 192 * mem<u32>(a1 + 8) + 192, (u32)(gc<u8>(0x805A262C) + (192 * mem<u32>(a1 + 8) + 208)), 32);
      mem<u32>((u32)(P(gc<u8>(0x805A2600))) + 4 * (48 * mem<u32>(a1 + 8) + 48)) = v6;
      mem<u16>((u32)(P(gc<u8>(0x805A2600))) + 2 * (96 * mem<u32>(a1 + 8) + 160)) = mem<u32>((u32)(P(gc<u8>(0x805A2600))) + 4 * (48 * mem<u32>(a1 + 8) + 58));
      mem<u32>((u32)(P(gc<u8>(0x805A2600))) + 4 * (48 * mem<u32>(a1 + 8) + 82)) = (mem<u32>((u32)(P(gc<u8>(0x805A2600))) + 4 * (48 * mem<u32>(a1 + 8) + 57)) >> 1) & 0x7FFFFFE0;
      mem<u32>((u32)(P(gc<u8>(0x805A2600))) + 4 * (48 * mem<u32>(a1 + 8) + 81)) = 96;
    }
  }
  else if ( v2 <= 1 )
  {
    v3 = P(mem<u32>(a1 + 12));
    if ( mem<u32>(a1 + 20) == 1 )
    {
      mem<u32>((gc<u8>(0x805A2600)) + 4 * (48 * v2)) = P(v3);
      v4 = mem<u32>(a1 + 8);
      if ( v4 == 1 )
      {
        mem<s32>(gc<u8>(0x805AC4CC)) = -1;
        DVDOpen(P(v3), P((DVDFileInfo *)(gc<u8>(0x805A2438))));
        DVDReadAsyncPrio( (DVDFileInfo *)(gc<u8>(0x805A2438)), (char*)(gc<u8>(0x805A2620)) + 192 * mem<u32>(a1 + 8), 96, 0, reinterpret_cast<u32>(&CB_RegisterSoftDsp_Mono2), 2);
      }
      else if ( !v4 )
      {
        mem<s32>(gc<u8>(0x805AC4C8)) = -1;
        DVDOpen(P(v3), P((DVDFileInfo *)(gc<u8>(0x805A2474))));
        DVDReadAsyncPrio( (DVDFileInfo *)(gc<u8>(0x805A2474)), (char*)(gc<u8>(0x805A2620)) + 192 * mem<u32>(a1 + 8), 96, 0, reinterpret_cast<u32>(&CB_RegisterSoftDsp_Mono1), 2);
      }
    }
    else
    {
      DVDOpen(P(mem<u32>(a1 + 12)), P((DVDFileInfo *)(gc<u8>(0x805A2474))));
      DVDReadPrio(P(P(gc<u8>(0x805A2474))), P((s32)(gc<u8>(0x805A2620)) + 192 * mem<u32>(a1 + 8)), 96, 0, 2);
      DVDClose(P((DVDFileInfo *)(gc<u8>(0x805A2474))));
      gc_memmove( (u32)(gc<u8>(0x805A268C)) + 192 * mem<u32>(a1 + 8), (u32)(gc<u8>(0x805A262C) + (192 * mem<u32>(a1 + 8) + 16)), 32);
      mem<u32>((u32)(P(gc<u8>(0x805A2600))) + 4 * (48 * mem<u32>(a1 + 8))) = v3;
      mem<u16>((u32)(P(gc<u8>(0x805A2600))) + 2 * (96 * mem<u32>(a1 + 8) + 64)) = mem<u32>((u32)(P(gc<u8>(0x805A2600))) + 4 * (48 * mem<u32>(a1 + 8) + 10));
      mem<u32>((u32)(P(gc<u8>(0x805A2600))) + 4 * (48 * mem<u32>(a1 + 8) + 34)) = (mem<u32>((u32)(P(gc<u8>(0x805A2600))) + 4 * (48 * mem<u32>(a1 + 8) + 9)) >> 1) & 0x7FFFFFE0;
      mem<u32>((u32)(P(gc<u8>(0x805A2600))) + 4 * (48 * mem<u32>(a1 + 8) + 33)) = 96;
    }
  }
  return 0;
}

// 8022C488 CpSoftStrInit
s32 CpSoftStrInit() {
  smgrInit();
  mem<s32>(gc<u8>(0x805AC494)) = -1;
  mem<s32>(gc<u8>(0x805AC48C) + 4 * (0)) = -1;
  mem<s32>(gc<u8>(0x805AC490)) = -1;
  return 0;
}

// 8022C4C0 CpDVDStrMoveToPrevTrack
s32 CpDVDStrMoveToPrevTrack() {
  DTKPrevTrack();
  return 0;
}

// 8022C4E4 CpDVDStrMoveToNextTrack
s32 CpDVDStrMoveToNextTrack() {
  DTKNextTrack();
  return 0;
}

// 8022C508 CpDVDStrGetRepeatMode
s32 CpDVDStrGetRepeatMode(s32 a1) {
    s32* v1 = nullptr;

  v1 = P(mem<u32>(a1 + 8));
  mem<s32>(v1) = P(DTKGetRepeatMode());
  return 0;
}

// 8022C53C CpDVDStrSetRepeatMode
s32 CpDVDStrSetRepeatMode(s32 a1) {
  DTKSetRepeatMode(P(mem<u32>(a1 + 8)));
  return 0;
}

// 8022C564 CpDVDStrGetVolume
s32 CpDVDStrGetVolume(s32 a1) {
    u16* v1 = nullptr;

  v1 = P(mem<u32>(a1 + 8));
  mem<u16>(v1) = P(DTKGetVolume());
  return 0;
}

// 8022C598 CpDVDStrSetVolume
s32 CpDVDStrSetVolume(s32 a1) {
  DTKSetVolume((u8)mem<u32>(a1 + 8), byte2(mem<u32>(a1 + 8)));
  return 0;
}

// 8022C5C8 CpDVDStrContinue
s32 CpDVDStrContinue() {
  while ( DTKGetState() == 3 )
    ;
  DTKSetState(1);
  return 0;
}

// 8022C5FC CpDVDStrPause
s32 CpDVDStrPause() {
  while ( DTKGetState() == 3 )
    ;
  DTKSetState(2);
  return 0;
}

// 8022C630 CpDVDStrStop
s32 CpDVDStrStop() {
  while ( DTKGetState() == 3 )
    ;
  DTKSetState(0);
  return 0;
}

// 8022C664 CpDVDStrStart
s32 CpDVDStrStart() {
  while ( DTKGetState() == 3 )
    ;
  DTKSetState(1);
  return 0;
}

// 8022C698 CpDVDStrFlushTrack
s32 CpDVDStrFlushTrack() {
  DTKFlushTracks(nullptr);
  return 0;
}

// 8022C6C0 CpDVDStrClearAdpFile
s32 CpDVDStrClearAdpFile(s32 a1) {
    s32 v1 = 0;

  v1 = 0;
  if ( DTKRemoveTrack((s32)(gc<u8>(0x805A2920)) + 80 * mem<u32>(a1 + 8)) )
    return -1;
  return v1;
}

// 8022C710 CpDVDStrRegisterAdpFile
s32 CpDVDStrRegisterAdpFile(s32 a1) {
    s32 v1 = 0;

  v1 = 0;
  if ( DTKQueueTrack(P(mem<u32>(a1 + 8)), (s32)(gc<u8>(0x805A2920)) + 80 * mem<u32>(a1 + 12), 0, 0) )
    return -1;
  return v1;
}

// 8022C76C CpDVDStrSetSampleRate
s32 CpDVDStrSetSampleRate(s32 a1) {
  DTKSetSampleRate();
  return 0;
}

// 8022C794 CpDVDStrInit
s32 CpDVDStrInit() {
  DTKInit();
  return 0;
}

// 8022C7B8 CpSqSetCtrlChange
s32 CpSqSetCtrlChange(u32* a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s16 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 k = 0;
    s32 i = 0;
    u16 v14 = 0;
    u16 v15 = 0;
    s32 j = 0;
    s16 v17 = 0;
    s16 v18 = 0;

  v1 = 0;
  v2 = mem<u32>(a1 + (3));
  v3 = (4 * mem<u32>(a1 + (2))) & 0x3FFFC;
  v4 = mem<s32>((char*)(gc<u8>(0x805A2B74)) + v3);
  v5 = mem<u32>(a1 + (4));
  v6 = byte2(v2);
  v7 = (u8)v2;
  if ( !v4 || !mem<u8>(v4) )
    return -4;
  v9 = mem<u32>(a1 + (5));
  if ( v9 == 1 )
  {
    if ( byte2(v2) != 91 )
    {
      if ( byte2(v2) >= 0x5Bu )
      {
        if ( byte2(v2) == 128 )
        {
          if ( (u8)v2 == 255 )
          {
            for ( i = 0; i < 16; ++i )
            {
              v14 = sndSeqGetMidiCtrl14( P(mem<u32>(mem<s32>((char*)(gc<u8>(0x805A2B74)) + v3) + 180)), (u8)i, v6) + v5;
              if ( (u32)(s16)v14 < 0x4000 )
                v1 = sndSeqSetMidiCtrl14( P(mem<u32>(mem<s32>((char*)(gc<u8>(0x805A2B74)) + v3) + 180)), (u8)i, v6, v14);
              if ( !v1 )
                v1 = -2;
            }
          }
          else
          {
            v15 = sndSeqGetMidiCtrl14(P(mem<u32>(v4 + 180)), (u8)v2, 128) + v5;
            if ( (u32)(s16)v15 < 0x4000 )
              v1 = sndSeqSetMidiCtrl14(P(mem<u32>(mem<s32>((char*)(gc<u8>(0x805A2B74)) + v3) + 180)), v7, v6, v15);
          }
          goto LABEL_74;
        }
        if ( byte2(v2) >= 0x80u )
        {
          if ( byte2(v2) >= 0x85u || byte2(v2) < 0x83u )
          {
LABEL_74:
            if ( !v1 )
              v1 = -2;
            return v1 & ~(~((v1 - 1) | (1 - v1)) >> 31);
          }
        }
        else if ( byte2(v2) != 93 )
        {
          goto LABEL_74;
        }
      }
      else if ( byte2(v2) != 10 )
      {
        if ( byte2(v2) >= 0xAu )
        {
          if ( byte2(v2) != 64 )
            goto LABEL_74;
        }
        else if ( byte2(v2) != 7 && byte2(v2) != 1 )
        {
          goto LABEL_74;
        }
      }
    }
    if ( (u8)v2 == 255 )
    {
      for ( j = 0; j < 16; ++j )
      {
        v17 = (u8)sndSeqGetMidiCtrl( P(mem<u32>(mem<s32>((char*)(gc<u8>(0x805A2B74)) + v3) + 180)), (u8)j, v6) + v5;
        if ( (u32)v17 < 0x80 )
          v1 = sndSeqSetMidiCtrl( P(mem<u32>(mem<s32>((char*)(gc<u8>(0x805A2B74)) + v3) + 180)), (u8)j, v6, (u8)v17);
        if ( !v1 )
          v1 = -2;
      }
    }
    else
    {
      v18 = (u8)sndSeqGetMidiCtrl(P(mem<u32>(v4 + 180)), (u8)v2, byte2(v2)) + v5;
      if ( (u32)v18 < 0x80 )
        v1 = sndSeqSetMidiCtrl(P(mem<u32>(mem<s32>((char*)(gc<u8>(0x805A2B74)) + v3) + 180)), v7, v6, (u8)v18);
    }
    goto LABEL_74;
  }
  if ( !v9 )
  {
    if ( byte2(v2) == 91 )
      goto LABEL_29;
    if ( byte2(v2) >= 0x5Bu )
    {
      if ( byte2(v2) == 128 )
      {
        if ( (u8)v2 == 255 )
        {
          v10 = 0;
          v11 = (u16)mem<u32>(a1 + (4));
          do
          {
            v1 = sndSeqSetMidiCtrl14( P(mem<u32>(mem<s32>((char*)(gc<u8>(0x805A2B74)) + v3) + 180)), (u8)v10, v6, v11);
            if ( !v1 )
              v1 = -1;
            ++v10;
          }
          while ( v10 < 16 );
        }
        else
        {
          v1 = sndSeqSetMidiCtrl14(P(mem<u32>(v4 + 180)), (u8)v2, 128, (u16)mem<u32>(a1 + (4)));
        }
        goto LABEL_36;
      }
      if ( byte2(v2) >= 0x80u )
      {
        if ( byte2(v2) >= 0x85u || byte2(v2) < 0x83u )
          goto LABEL_36;
        goto LABEL_29;
      }
      if ( byte2(v2) == 93 )
        goto LABEL_29;
    }
    else
    {
      if ( byte2(v2) == 10 )
        goto LABEL_29;
      if ( byte2(v2) < 0xAu )
      {
        if ( byte2(v2) != 7 && byte2(v2) != 1 )
          goto LABEL_36;
LABEL_29:
        if ( (u8)v2 == 255 )
        {
          for ( k = 0; k < 16; ++k )
          {
            v1 = sndSeqSetMidiCtrl( P(mem<u32>(mem<s32>((char*)(gc<u8>(0x805A2B74)) + v3) + 180)), (u8)k, v6, (u8)v5);
            if ( !v1 )
              v1 = -1;
          }
        }
        else
        {
          v1 = sndSeqSetMidiCtrl(P(mem<u32>(v4 + 180)), (u8)v2, byte2(v2), (u8)mem<u32>(a1 + (4)));
        }
        goto LABEL_36;
      }
      if ( byte2(v2) == 64 )
        goto LABEL_29;
    }
LABEL_36:
    if ( !v1 )
      v1 = -1;
    return v1 & ~(~((v1 - 1) | (1 - v1)) >> 31);
  }
  v1 = -3;
  return v1 & ~(~((v1 - 1) | (1 - v1)) >> 31);
}

// 8022CB7C CpSqSetVolume
s32 CpSqSetVolume(u32* a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    char v6 = 0;

  v1 = 0;
  v2 = (4 * mem<u32>(a1 + (2))) & 0x3FFFC;
  v3 = mem<s32>((char*)(gc<u8>(0x805A2B74)) + v2);
  v5 = (u16)mem<u32>(a1 + (3));
  v6 = mem<u32>(a1 + (4));
  v4 = (u8)byte1(mem<u32>(a1 + (3)));
  if ( !v3 || !mem<u8>(v3) )
    return -1;
  sndSeqVolume(v4, v5, P(mem<u32>(v3 + 180)), v6);
  mem<s32>((char*)(gc<u8>(0x805A24B0)) + v2) = P((v5 + 4) & 0xFFFFFFFC);
  return v1;
}

// 8022CC1C CpSqStatus
s32 CpSqStatus(s32 a1) {
    s32 v1 = 0;

  v1 = mem<s32>((char*)(gc<u8>(0x805A2B74)) + ((4 * mem<u32>(a1 + 8)) & 0x3FFFC));
  if ( v1 && mem<u8>(v1) )
    return (mem<u32>(v1 + 184) >> 6) & 1;
  else
    return -1;
}

// 8022CC58 CpDisConnectSqWithSlot
s32 CpDisConnectSqWithSlot(s32 a1) {
    s32 v1 = 0;

  v1 = (4 * mem<u32>(a1 + 8)) & 0x3FFFC;
  mem<u16>(mem<s32>((char*)(gc<u8>(0x805A2B74)) + v1) + 176) = -1;
  mem<s32>((char*)(gc<u8>(0x805A2B74)) + v1) = 0;
  return 0;
}

// 8022CC88 CpConnectSqWithSlot
s32 CpConnectSqWithSlot(u32* a1) {
    s32 v1 = 0;
    s32 v2 = 0;

  v1 = mem<u32>(a1 + (2));
  v2 = (4 * v1) & 0x3FFFC;
  mem<s32>((char*)(gc<u8>(0x805A2B74)) + v2) = P((s32)(gc<u8>(0x805A2C98) + 1 * (196 * mem<u32>(a1))));
  mem<u16>(mem<s32>((char*)(gc<u8>(0x805A2B74)) + v2) + 176) = P(v1);
  return 0;
}

// 8022CCC0 CpSqReStart
s32 CpSqReStart(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;

  v1 = (4 * mem<u32>(a1 + 8)) & 0x3FFFC;
  v2 = mem<s32>((char*)(gc<u8>(0x805A2B74)) + v1);
  if ( !v2 || !mem<u8>(v2) )
    return -2;
  if ( (mem<u32>(v2 + 184) & 0x40) != 0 )
    return -1;
  sndSeqContinue(P(mem<u32>(v2 + 180)));
  mem<u32>(mem<s32>((char*)(gc<u8>(0x805A2B74)) + v1) + 184) &= ~0x40u;
  return 0;
}

// 8022CD4C CpSqPause
s32 CpSqPause(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;

  v1 = (4 * mem<u32>(a1 + 8)) & 0x3FFFC;
  v2 = mem<s32>((char*)(gc<u8>(0x805A2B74)) + v1);
  if ( !v2 || !mem<u8>(v2) )
    return -2;
  if ( (mem<u32>(v2 + 184) & 0x40) != 0x40 )
    return -1;
  sndSeqPause(P(mem<u32>(v2 + 180)));
  mem<u32>(mem<s32>((char*)(gc<u8>(0x805A2B74)) + v1) + 184) &= ~0x40u;
  return 0;
}

// 8022CDDC CpSqStop
s32 CpSqStop(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;

  v1 = (4 * mem<u32>(a1 + 8)) & 0x3FFFC;
  v2 = mem<s32>((char*)(gc<u8>(0x805A2B74)) + v1);
  if ( !v2 || !mem<u8>(v2) )
    return -2;
  if ( (mem<u32>(v2 + 184) & 0x40) != 0x40 )
    return -1;
  sndSeqVolume(4, 1, P(mem<u32>(v2 + 180)), 1);
  while ( sndSeqGetValid(P(mem<u32>(mem<s32>((char*)(gc<u8>(0x805A2B74)) + v1) + 180))) == 1 )
    ;
  mem<u32>(mem<s32>((char*)(gc<u8>(0x805A2B74)) + v1) + 184) &= ~0x40u;
  return 0;
}

// 8022CE8C CpSqStart
s32 CpSqStart(u32* a1) {
    BeFrame frame_(80);  // original stack layout
    auto v20 = frame_.ref<s32>(8);
    auto v21 = frame_.ref<s32>(12);
    auto v22 = frame_.array<u32>(16);
    auto v23 = frame_.array<u16>(32);
    s32 v1 = 0;
    u32* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u8* v7 = nullptr;
    u8* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    u16 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u32* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;

  v1 = mem<u32>(a1 + (2));
  v2 = P((u32*)mem<u32>(a1 + (5)));
  v3 = (4 * v1) & 0x3FFFC;
  v4 = (u16)v1;
  v5 = mem<s32>((char*)(gc<u8>(0x805A2B74)) + v3);
  if ( !v5 || !mem<u8>(v5) )
    return -3;
  if ( v1 >= 0 )
  {
    v12 = mem<u32>(a1 + (4));
    v11 = hiword(mem<u32>(a1 + (4)));
  }
  else
  {
    v7 = P(mem<u32>(v5 + 148));
    GetSdtInfo(P(v7), P(mem<u32>(a1 + (6))), P((frame_ + 12)), P((frame_ + 8)));
    v8 = P(&v7[16 * v21]);
    v9 = at<u32>(v8, 4);
    v22[0] = mem<u32>(v8);
    v22[1] = v9;
    v10 = at<u32>(v8, 12);
    v22[2] = at<u32>(v8, 8);
    v22[3] = v10;
    TransrateSEPackToSEREQ(P((u8*)v22), (s32)v23);
    v11 = set_loword(v11, v23[0]);
    v12 = v23[1];
  }
  v13 = mem<s32>((char*)(gc<u8>(0x805A2B74)) + v3);
  if ( (mem<u32>(v13 + 184) & 0x40) != 0 )
    return -1;
  mem<u32>(mem<s32>((char*)(gc<u8>(0x805A2B74)) + v3) + 180) = P(sndSeqPlayEx( v11, v12, P(mem<u32>(v13 + 144)), (s32)v2, 0));
  if ( v2 )
  {
    v14 = mem<u32>(v2 + (1));
    v15 = P((u32*)((char*)(gc<u8>(0x805A2A74)) + 32 * v4));
    mem<u32>(v15) = P(mem<u32>(v2));
    mem<u32>(v15 + (1)) = P(v14);
    v16 = mem<u32>(v2 + (3));
    mem<u32>(v15 + (2)) = P(mem<u32>(v2 + (2)));
    mem<u32>(v15 + (3)) = P(v16);
    v17 = mem<u32>(v2 + (5));
    mem<u32>(v15 + (4)) = P(mem<u32>(v2 + (4)));
    mem<u32>(v15 + (5)) = P(v17);
    v18 = mem<u32>(v2 + (7));
    mem<u32>(v15 + (6)) = P(mem<u32>(v2 + (6)));
    mem<u32>(v15 + (7)) = P(v18);
  }
  v19 = mem<s32>((char*)(gc<u8>(0x805A2B74)) + v3);
  if ( mem<u32>(v19 + 180) == -1 )
    return -2;
  mem<u32>(v19 + 184) |= 0x40u;
  return 0;
}

// 8022D010 CpGetSESlotStat
s32 CpGetSESlotStat(s32 a1) {
  return mem<s32>(gc<u8>(0x805A2A60)) + 36 * mem<u32>(a1 + 8);
}

// 8022D02C CpSESlotControl
s32 CpSESlotControl(u32* a1) {
    s32 v2 = 0;
    u32 v3 = 0;
    s32 v4 = 0;

  v2 = 0;
  v3 = mem<u32>(a1 + (7));
  v4 = mem<s32>(gc<u8>(0x805A2A60));
  while ( v2 < (u8)mem<u8>(gc<u8>(0x805A2552)) )
  {
    if ( ((v3 >> v2) & 1) != 0 && (mem<u32>(v4 + 8) & 1) == 1 )
    {
      if ( (mem<u32>(a1 + (2)) & 0x10000) == 0x10000 )
        sndFXCtrl(P(mem<u32>(v4 + 4)), 10, P(mem<u32>(a1 + (3)) & 0x7F));
      if ( (mem<u32>(a1 + (2)) & 0x20000) == 0x20000 )
        sndFXCtrl(P(mem<u32>(v4 + 4)), 131, hiword(mem<u32>(a1 + (3))) & 0x7F);
      if ( (mem<u32>(a1 + (2)) & 0x80000) == 0x80000 )
        sndFXCtrl(P(mem<u32>(v4 + 4)), 7, (mem<u32>(a1 + (3)) >> 8) & 0x7F);
      if ( (mem<u32>(a1 + (2)) & 0x4000000) == 0x4000000 )
        sndFXCtrl(P(mem<u32>(v4 + 4)), 91, (mem<u32>(a1 + (5)) >> 8) & 0x7F);
      if ( (mem<u32>(a1 + (2)) & 0x8000000) == 0x8000000 )
        sndFXCtrl(P(mem<u32>(v4 + 4)), 93, P(mem<u32>(a1 + (5)) & 0x7F));
    }
    v4 += 36;
    ++v2;
  }
  return 0;
}

// 8022D16C CpStopSEAnySlot
s32 CpStopSEAnySlot(s32 a1) {
  CpSetSWVoiceKeyOff(P(mem<u32>(a1 + 8)));
  return 0;
}

// 8022D194 CpStopSE_SDT
s32 CpStopSE_SDT(u32* a1) {
    BeFrame frame_(80);  // original stack layout
    auto v19 = frame_.ref<s32>(8);
    auto v20 = frame_.ref<s32>(12);
    auto v21 = frame_.array<u32>(16);
    auto v22 = frame_.array<u8>(32);
    auto v23 = frame_.ref<char>(38);
    u8* v1 = nullptr;
    u32 v2 = 0;
    s32 i = 0;
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;

  v1 = P(mem<u32>(gc<u8>(0x805A2C98) + 1 * (196 * mem<u32>(a1) + 148)));
  GetSdtInfo(P(v1), (u16)mem<u32>(a1 + (2)), P((frame_ + 12)), P((frame_ + 8)));
  v2 = 0;
  for ( i = 0; i < v19; ++i )
  {
    v4 = P(&v1[16 * v20 + 16 * i]);
    v5 = at<u32>(v4, 4);
    v21[0] = mem<u32>(v4);
    v21[1] = v5;
    v6 = at<u32>(v4, 12);
    v21[2] = at<u32>(v4, 8);
    v21[3] = v6;
    TransrateSEPackToSEREQ(P((u8*)v21), (s32)v22);
    if ( hibyte(v21[0]) == 1 )
    {
      v7 = 36 * v23;
      v2 |= 1 << v23;
      mem<u8>(mem<s32>(gc<u8>(0x805A2A60)) + v7 + 16) = 0;
      mem<u8>(mem<s32>(gc<u8>(0x805A2A60)) + v7 + 17) = 1;
    }
  }
  v8 = -1;
  v9 = 0;
  v10 = 4;
  do
  {
    if ( ((v2 >> v9) & 1) == 1 )
      v8 = v9;
    v11 = v9 + 1;
    if ( ((v2 >> v11) & 1) == 1 )
      v8 = v11;
    v12 = v11 + 1;
    if ( ((v2 >> v12) & 1) == 1 )
      v8 = v12;
    v13 = v12 + 1;
    if ( ((v2 >> v13) & 1) == 1 )
      v8 = v13;
    v14 = v13 + 1;
    if ( ((v2 >> v14) & 1) == 1 )
      v8 = v14;
    v15 = v14 + 1;
    if ( ((v2 >> v15) & 1) == 1 )
      v8 = v15;
    v16 = v15 + 1;
    if ( ((v2 >> v16) & 1) == 1 )
      v8 = v16;
    v17 = v16 + 1;
    if ( ((v2 >> v17) & 1) == 1 )
      v8 = v17;
    v9 = v17 + 1;
    --v10;
  }
  while ( v10 );
  if ( v8 != -1 )
    CpSetSWVoiceKeyOff(v2);
  return 0;
}

// 8022D38C CpPlaySE_SDT
s32 CpPlaySE_SDT(u32* a1) {
    BeFrame frame_(112);  // original stack layout
    auto v51 = frame_.ref<s32>(8);
    auto v52 = frame_.ref<s32>(12);
    auto v53 = frame_.array<u32>(16);
    auto v54 = frame_.ref<s16>(32);
    auto v55 = frame_.ref<u8>(34);
    auto v56 = frame_.ref<s16>(36);
    auto v57 = frame_.ref<u8>(38);
    auto v58 = frame_.ref<char>(39);
    auto v59 = frame_.ref<char>(40);
    auto v60 = frame_.ref<char>(41);
    auto v61 = frame_.ref<char>(42);
    auto v62 = frame_.ref<char>(44);
    auto v63 = frame_.ref<char>(45);
    auto v64 = frame_.ref<char>(46);
    s16 v1 = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    u8* v5 = nullptr;
    s32 i = 0;
    u8* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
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
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    u32 v39 = 0;
    s32 v40 = 0;
    s32 j = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    s32 v48 = 0;
    s32 v49 = 0;

  v3 = 0;
  v4 = P((u32*)mem<u32>(a1 + (6)));
  v5 = P(mem<u32>(gc<u8>(0x805A2C98) + 1 * (196 * mem<u32>(a1) + 148)));
  GetSdtInfo(P(v5), (u16)mem<u32>(a1 + (2)), P((frame_ + 12)), P((frame_ + 8)));
  for ( i = 0; i < v51; ++i )
  {
    v7 = P(&v5[16 * v52 + 16 * i]);
    v8 = at<u32>(v7, 4);
    v53[0] = mem<u32>(v7);
    v53[1] = v8;
    v9 = at<u32>(v7, 12);
    v53[2] = at<u32>(v7, 8);
    v53[3] = v9;
    TransrateSEPackToSEREQ(P((u8*)v53), (s32)(frame_ + 32));
    if ( hibyte(v53[0]) == 1 )
    {
      if ( mem<u32>(a1 + (4)) != 255 )
        v55 = mem<u32>(a1 + (4));
      if ( v55 >= 0x20u )
        return -1;
      if ( (v54 & 0x20) == 0x20 )
        return -2;
      v10 = mem<u32>(a1 + (2));
      if ( (v10 & 0x20000000) == 0x20000000 && (v10 & 0x1000000) == 0x1000000 )
      {
        v1 = hibyte(mem<u32>(a1 + (3)));
      }
      else
      {
        if ( (v54 & 0x10) == 0x10 )
        {
          v19 = (u8)mem<s32>(gc<u8>(0x805A2A64));
          mem<s32>(gc<u8>(0x805AC460)) = -1;
          v20 = (u8)(mem<u8>(gc<u8>(0x805A2552)) - 1);
          if ( (u8)mem<s32>(gc<u8>(0x805A2A64)) < (u32)(u8)mem<u8>(gc<u8>(0x805A2552)) && v20 < (u32)(u8)mem<u8>(gc<u8>(0x805A2552)) )
          {
            v21 = (u8)mem<s32>(gc<u8>(0x805A2A64));
            v22 = mem<s32>(gc<u8>(0x805A2A60)) + 36 * (u8)mem<s32>(gc<u8>(0x805A2A64));
            v23 = v20 + 1 - (u8)mem<s32>(gc<u8>(0x805A2A64));
            if ( (u8)mem<s32>(gc<u8>(0x805A2A64)) > v20 )
            {
LABEL_37:
              v24 = mem<s32>(gc<u8>(0x805A2A60)) + 36 * (u8)mem<s32>(gc<u8>(0x805A2A64));
              v25 = v20 + 1 - (u8)mem<s32>(gc<u8>(0x805A2A64));
              if ( (u8)mem<s32>(gc<u8>(0x805A2A64)) <= v20 )
              {
                while ( 1 )
                {
                  v26 = mem<s8>(v24 + 16);
                  if ( v58 > v26 )
                  {
                    mem<s32>(gc<u8>(0x805AC460)) = P(v19);
                    goto LABEL_44;
                  }
                  if ( v58 < v26 )
                    goto LABEL_44;
                  if ( mem<u8>(v24 + 17) == 1 )
                    break;
                  v24 += 36;
                  ++v19;
                  if ( !--v25 )
                    goto LABEL_44;
                }
                mem<s32>(gc<u8>(0x805AC460)) = P(v19);
              }
            }
            else
            {
              while ( (mem<u32>(v22 + 8) & 1) != 0 )
              {
                v22 += 36;
                ++v21;
                if ( !--v23 )
                  goto LABEL_37;
              }
              mem<s32>(gc<u8>(0x805AC460)) = P(v21);
            }
          }
LABEL_44:
          v1 = mem<s32>(gc<u8>(0x805AC460));
          if ( (s16)mem<s32>(gc<u8>(0x805AC460)) == -1 )
            return -3;
        }
        else if ( (v54 & 0x10u) < 0x10 && (v54 & 0x10) == 0 )
        {
          v1 = (s8)v57;
          if ( v62 > 0 )
          {
            v11 = v57;
            mem<s32>(gc<u8>(0x805AC460)) = -1;
            v12 = (u8)(v57 + v62);
            if ( v57 < (u32)(u8)mem<u8>(gc<u8>(0x805A2552)) && v12 < (u32)(u8)mem<u8>(gc<u8>(0x805A2552)) )
            {
              v13 = v57;
              v14 = mem<s32>(gc<u8>(0x805A2A60)) + 36 * v57;
              v15 = v12 + 1 - v57;
              if ( v57 > v12 )
              {
LABEL_22:
                v16 = mem<s32>(gc<u8>(0x805A2A60)) + 36 * v57;
                v17 = v12 + 1 - v57;
                if ( v57 <= v12 )
                {
                  while ( 1 )
                  {
                    v18 = mem<s8>(v16 + 16);
                    if ( v58 > v18 )
                    {
                      mem<s32>(gc<u8>(0x805AC460)) = P(v11);
                      goto LABEL_29;
                    }
                    if ( v58 < v18 )
                      goto LABEL_29;
                    if ( mem<u8>(v16 + 17) == 1 )
                      break;
                    v16 += 36;
                    ++v11;
                    if ( !--v17 )
                      goto LABEL_29;
                  }
                  mem<s32>(gc<u8>(0x805AC460)) = P(v11);
                }
              }
              else
              {
                while ( (mem<u32>(v14 + 8) & 1) != 0 )
                {
                  v14 += 36;
                  ++v13;
                  if ( !--v15 )
                    goto LABEL_22;
                }
                mem<s32>(gc<u8>(0x805AC460)) = P(v13);
              }
            }
LABEL_29:
            v1 = mem<s32>(gc<u8>(0x805AC460));
            if ( (s16)mem<s32>(gc<u8>(0x805AC460)) == -1 )
              return -3;
          }
        }
        v27 = mem<u32>(a1 + (2));
        if ( (v27 & 0x20000000) == 0x20000000 && (v27 & 0x2000000) == 0x2000000 )
        {
          v1 += (s8)hibyte(mem<u32>(a1 + (3)));
          if ( v1 < (s32)(u8)mem<u8>(gc<u8>(0x805A2552)) )
          {
            if ( v1 < 0 )
              v1 = 0;
          }
          else
          {
            v1 = (u8)mem<u8>(gc<u8>(0x805A2552)) - 1;
          }
        }
      }
      v28 = 36 * v1;
      v29 = mem<s8>(mem<s32>(gc<u8>(0x805A2A60)) + v28 + 16);
      if ( v29 > v58 || v29 >= v58 && (v54 & 1) != 1 )
        return v3;
      if ( (mem<u32>(a1 + (2)) & 0x80000000) == 0x80000000 )
        CpSetSWVoiceKeyOff(1 << v1);
      v30 = mem<s32>(gc<u8>(0x805A2A60)) + 36 * v1;
      mem<u16>(v30) = v56;
      if ( (v54 & 2) == 2 )
      {
        mem<u8>(v30 + 20) = P(v59);
      }
      else
      {
        v31 = mem<u32>(a1 + (2));
        if ( (v31 & 0x20000000) == 0x20000000 && (v31 & 0x10000) == 0x10000 )
        {
          mem<u8>(v30 + 20) = P(mem<u32>(a1 + (3)) & 0x7F);
        }
        else if ( (v31 & 0x20000000) != 0x20000000 || (v31 & 0x40000) != 0x40000 )
        {
          mem<u8>(v30 + 20) = -1;
        }
        v32 = mem<u32>(a1 + (2));
        if ( (v32 & 0x20000000) == 0x20000000 && (v32 & 0x20000) == 0x20000 )
          mem<u8>(v30 + 21) = P(hiword(mem<u32>(a1 + (5))) & 0x7F);
      }
      v33 = mem<u32>(a1 + (2));
      if ( (v33 & 0x20000000) == 0x20000000 && (v33 & 0x400000) == 0x400000 )
      {
        mem<u16>(v30 + 24) = 0x2000;
      }
      else if ( (v33 & 0x20000000) == 0x20000000 && (v33 & 0x800000) == 0x800000 )
      {
        mem<u16>(v30 + 24) = P(((u8)byte1(mem<u32>(a1 + (3))) << 7) + 0x2000);
        if ( mem<u16>(v30 + 24) > 0x4000u )
          mem<u16>(v30 + 24) = 0x4000;
      }
      else
      {
        mem<u16>(v30 + 24) = P((v61 << 7) + 0x2000);
        if ( mem<u16>(v30 + 24) > 0x4000u )
          mem<u16>(v30 + 24) = 0x4000;
      }
      if ( v60 == -1 )
      {
        mem<u8>(v30 + 19) = -1;
      }
      else
      {
        mem<u8>(v30 + 19) = P(v60);
        v34 = mem<u32>(a1 + (2));
        if ( (v34 & 0x20000000) == 0x20000000 )
        {
          if ( (v34 & 0x80000) == 0x80000 )
          {
            mem<u8>(v30 + 19) = P(byte2(mem<u32>(a1 + (3))) & 0x7F);
          }
          else if ( (v34 & 0x100000) == 0x100000 )
          {
            mem<u8>(v30 + 19) = P(byte2(mem<u32>(a1 + (3))) & 0x7F);
          }
          else if ( (v34 & 0x200000) == 0x200000 )
          {
            mem<u8>(v30 + 19) = P(byte2(mem<u32>(a1 + (3))) & 0x7F);
          }
          else
          {
            mem<u8>(v30 + 19) = 127;
          }
        }
      }
      if ( v63 < 0 )
      {
        mem<u8>(v30 + 22) = P(v63 & 0x7F);
      }
      else
      {
        v35 = mem<u32>(a1 + (2));
        if ( (v35 & 0x20000000) == 0x20000000 && (v35 & 0x4000000) == 0x4000000 )
          mem<u8>(v30 + 22) = P(byte2(mem<u32>(a1 + (5))) & 0x7F);
        else
          mem<u8>(v30 + 22) = P(v63 & 0x7F);
      }
      if ( v64 < 0 )
      {
        mem<u8>(v30 + 23) = P(v64 & 0x7F);
      }
      else
      {
        v36 = mem<u32>(a1 + (2));
        if ( (v36 & 0x20000000) == 0x20000000 && (v36 & 0x8000000) == 0x8000000 )
          mem<u8>(v30 + 23) = P(mem<u32>(a1 + (5)) & 0x7F);
        else
          mem<u8>(v30 + 23) = P(v64 & 0x7F);
      }
      mem<u8>(v30 + 16) = P(v58);
      mem<u8>(v30 + 17) = P(v54 & 1);
      v37 = mem<u32>(a1 + (2));
      if ( (v37 & 0x80000000) == 0x80000000 )
      {
        v38 = mem<s32>(gc<u8>(0x805A2A60)) + v28;
        mem<u8>(v38 + 26) = P(mem<u32>(a1));
        mem<u16>(v38 + 28) = P(mem<u32>(a1 + (2)));
        CpSetSWVoiceKeyOn(1 << v1);
        if ( v4 )
          mem<u32>(v4) = P(1 << v1);
      }
      else if ( (v37 & 0x10000000) == 0x10000000 )
      {
        v39 = mem<u32>(a1 + (7));
        v40 = mem<s32>(gc<u8>(0x805A2A60));
        for ( j = 0; j < (u8)mem<u8>(gc<u8>(0x805A2552)); ++j )
        {
          if ( ((v39 >> j) & 1) != 0 && (mem<u32>(v40 + 8) & 1) == 1 )
          {
            v42 = mem<u32>(a1 + (2));
            if ( (v42 & 0x20000000) == 0x20000000 )
            {
              if ( (v42 & 0x10000) == 0x10000 || (v42 & 0x40000) == 0x40000 )
                sndFXCtrl(P(mem<u32>(v40 + 4)), 10, mem<u8>(v40 + 20));
              if ( (mem<u32>(a1 + (2)) & 0x20000) == 0x20000 )
                sndFXCtrl(P(mem<u32>(v40 + 4)), 131, mem<u8>(v40 + 21));
              v43 = mem<u32>(a1 + (2));
              if ( (v43 & 0x80000) == 0x80000 || (v43 & 0x100000) == 0x100000 || (v43 & 0x200000) == 0x200000 )
                sndFXCtrl(P(mem<u32>(v40 + 4)), 7, mem<u8>(v40 + 19));
              v44 = mem<u32>(a1 + (2));
              if ( (v44 & 0x400000) == 0x400000 || (v44 & 0x800000) == 0x800000 )
                sndFXCtrl14(P(mem<u32>(v40 + 4)), 128, mem<u16>(v40 + 24));
              if ( (mem<u32>(a1 + (2)) & 0x4000000) == 0x4000000 )
                sndFXCtrl(P(mem<u32>(v40 + 4)), 91, mem<u8>(v40 + 22));
              if ( (mem<u32>(a1 + (2)) & 0x8000000) == 0x8000000 )
                sndFXCtrl(P(mem<u32>(v40 + 4)), 93, mem<u8>(v40 + 23));
            }
          }
          v40 += 36;
        }
      }
      else
      {
        v45 = v1;
        v46 = mem<s32>(gc<u8>(0x805A2A60)) + v28;
        while ( v45 < v1 + v62 + 1 )
        {
          if ( (mem<u32>(v46 + 8) & 1) == 1 )
          {
            v47 = mem<u32>(a1 + (2));
            if ( (v47 & 0x20000000) == 0x20000000 )
            {
              if ( (v47 & 0x10000) == 0x10000 || (v47 & 0x40000) == 0x40000 )
                sndFXCtrl(P(mem<u32>(v46 + 4)), 10, mem<u8>(v46 + 20));
              if ( (mem<u32>(a1 + (2)) & 0x20000) == 0x20000 )
                sndFXCtrl(P(mem<u32>(v46 + 4)), 131, mem<u8>(v46 + 21));
              v48 = mem<u32>(a1 + (2));
              if ( (v48 & 0x80000) == 0x80000 || (v48 & 0x100000) == 0x100000 || (v48 & 0x200000) == 0x200000 )
                sndFXCtrl(P(mem<u32>(v46 + 4)), 7, mem<u8>(v46 + 19));
              v49 = mem<u32>(a1 + (2));
              if ( (v49 & 0x400000) == 0x400000 || (v49 & 0x800000) == 0x800000 )
                sndFXCtrl14(P(mem<u32>(v46 + 4)), 128, mem<u16>(v46 + 24));
              if ( (mem<u32>(a1 + (2)) & 0x4000000) == 0x4000000 )
                sndFXCtrl(P(mem<u32>(v46 + 4)), 91, mem<u8>(v46 + 22));
              if ( (mem<u32>(a1 + (2)) & 0x8000000) == 0x8000000 )
                sndFXCtrl(P(mem<u32>(v46 + 4)), 93, mem<u8>(v46 + 23));
            }
          }
          v46 += 36;
          ++v45;
        }
      }
    }
  }
  return v3;
}

// 8022DDB4 CpSetDinamicAllocStartVoice
s32 CpSetDinamicAllocStartVoice(s32 a1) {
  mem<s32>(gc<u8>(0x805A2A64)) = P(mem<u32>(a1 + 8));
  return 0;
}

// 8022DDCC CpWaitForSEStop
s32 CpWaitForSEStop(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    u16* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;

  v1 = (u16)mem<u32>(a1 + 8);
  v2 = mem<u32>(a1 + 12);
  v3 = P((u16*)mem<s32>(gc<u8>(0x805A2A60)));
  v4 = 0;
  v5 = (u8)mem<u8>(gc<u8>(0x805A2552));
  if ( mem<u8>(gc<u8>(0x805A2552)) )
  {
    while ( (mem<u32>(reinterpret_cast<u8*>(v3) + 8) & 1) != 1 || v1 != mem<u16>(v3) )
    {
      v3 += 18;
      ++v4;
      if ( !--v5 )
        goto LABEL_6;
    }
    v6 = mem<s32>(gc<u8>(0x805A2A60)) + 36 * v4;
  }
  else
  {
LABEL_6:
    v6 = 0;
  }
  if ( v6 )
  {
    while ( mem<u32>(v6 + 4) == sndFXCheck(P(mem<u32>(v6 + 4))) )
      CpWaitMicroSec(v2);
    ClearSlotStatus(v6);
  }
  return 0;
}

// 8022DE98 CpStopSE
s32 CpStopSE(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    u16* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;

  v1 = 0;
  v2 = (u16)mem<u32>(a1 + 8);
  v3 = P((u16*)mem<s32>(gc<u8>(0x805A2A60)));
  v4 = 0;
  v5 = (u8)mem<u8>(gc<u8>(0x805A2552));
  if ( mem<u8>(gc<u8>(0x805A2552)) )
  {
    while ( (mem<u32>(reinterpret_cast<u8*>(v3) + 8) & 1) != 1 || v2 != mem<u16>(v3) )
    {
      v3 += 18;
      ++v4;
      if ( !--v5 )
        goto LABEL_6;
    }
    v6 = mem<s32>(gc<u8>(0x805A2A60)) + 36 * v4;
  }
  else
  {
LABEL_6:
    v6 = 0;
  }
  if ( v6 )
  {
    if ( sndFXKeyOff(P(mem<u32>(v6 + 4))) == 1 )
    {
      v1 = 0;
      mem<u8>(v6 + 17) = 1;
    }
    else
    {
      v1 = -1;
    }
    ClearSlotStatus(v6);
  }
  return v1;
}

// 8022DF68 CpPlaySE
s32 CpPlaySE(s32 a1) {
    s32 v1 = 0;
    u32 v2 = 0;
    s32 v3 = 0;
    u16 v4 = 0;
    s32 result = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    u32 v12 = 0;
    s32 v13 = 0;

  v1 = (u8)mem<u32>(a1 + 8);
  v2 = (u8)(mem<u8>(gc<u8>(0x805A2552)) - 1);
  v3 = (u8)byte2(mem<u32>(a1 + 8));
  v4 = mem<u32>(a1 + 12);
  mem<s32>(gc<u8>(0x805AC460)) = -1;
  result = 0;
  if ( mem<u8>(gc<u8>(0x805A2552)) && v2 < (u8)mem<u8>(gc<u8>(0x805A2552)) )
  {
    v6 = 0;
    v7 = mem<s32>(gc<u8>(0x805A2A60));
    v8 = v2 + 1;
    do
    {
      if ( (mem<u32>(v7 + 8) & 1) == 0 )
      {
        mem<s32>(gc<u8>(0x805AC460)) = P(v6);
        v9 = mem<s32>(gc<u8>(0x805A2A60)) + 36 * v6;
        goto LABEL_14;
      }
      v7 += 36;
      ++v6;
      --v8;
    }
    while ( v8 );
    v10 = mem<s32>(gc<u8>(0x805A2A60));
    v11 = 0;
    v12 = v2 + 1;
    while ( 1 )
    {
      if ( mem<u8>(v10 + 16) != 127 )
      {
        mem<s32>(gc<u8>(0x805AC460)) = P(v11);
        v9 = mem<s32>(gc<u8>(0x805A2A60)) + 36 * v11;
        goto LABEL_14;
      }
      if ( mem<u8>(v10 + 17) == 1 )
        break;
      v10 += 36;
      ++v11;
      if ( !--v12 )
        goto LABEL_13;
    }
    mem<s32>(gc<u8>(0x805AC460)) = P(v11);
    v9 = mem<s32>(gc<u8>(0x805A2A60)) + 36 * v11;
  }
  else
  {
LABEL_13:
    v9 = 0;
  }
LABEL_14:
  if ( v9 )
  {
    v13 = sndFXStartEx(v4, v1, v3, 0);
    mem<u32>(v9 + 4) = P(v13);
    if ( v13 == -1 )
    {
      return -1;
    }
    else
    {
      mem<u16>(v9) = v4;
      mem<u32>(v9 + 8) |= 1u;
      mem<u8>(v9 + 17) = 1;
      return 0;
    }
  }
  return result;
}

// 8022E0D0 CpPopMLS
s32 CpPopMLS() {
  if ( !mem<u8>(gc<u8>(0x805A2568)) )
    return -1;
  --mem<u8>(gc<u8>(0x805A2568));
  while ( sndPopGroup() != 1 )
    ;
  mem<s32>(gc<u8>(0x805A255C)) += mem<u32>(gc<u8>(0x805A2C98) + 1 * (196 * (u8)mem<u8>(gc<u8>(0x805A256A) + 1 * ((u8)--mem<u8>(gc<u8>(0x805A2569)))) + 160));
  mem<u8>(gc<u8>(0x805A256A) + 1 * ((u8)mem<u8>(gc<u8>(0x805A2569)))) = -1;
  return 0;
}

// 8022E16C CpPushMLS
s32 CpPushMLS(u32* a1) {
    u32 v1 = 0;
    s32 v2 = 0;
    u32 v4 = 0;
    u32* v5 = nullptr;
    u32* v6 = nullptr;
    u16* v7 = nullptr;
    s32* v8 = nullptr;
    s32 v9 = 0;
    char* v10 = nullptr;

  v1 = mem<u32>(a1 + (2));
  v2 = (u16)mem<u32>(a1);
  if ( v1 < ARQGetChunkSize() )
    return -2;
  if ( (u8)mem<u8>(gc<u8>(0x805A2568)) > 0x7Fu )
    return -1;
  v4 = 196 * v2;
  if ( mem<s32>(gc<u8>(0x805A2D38) + 4 * (49 * v2)) > (u32)mem<s32>(gc<u8>(0x805A255C)) )
    return -1;
  sndSetSampleDataUploadCallback((s32)0x8022E284u, v1);
  v5 = P((u32*)((char*)(gc<u8>(0x805A2D18)) + v4));
  v6 = P((u32*)((char*)(gc<u8>(0x805A2D24)) + v4));
  v7 = P((u16*)(gc<u8>(0x805A2D38) + 4 * (v4 / 4 + 7)));
  mem<s32>(gc<u8>(0x805AC464)) = P(mem<u32>(gc<u8>(0x805A2C98) + 1 * (v4 + 136)));
  v8 = P((s32*)((char*)(gc<u8>(0x805A2D1C)) + v4));
  while ( sndPushGroup(mem<s32>(v8), mem<u16>(v7), 0, P(mem<u32>(v6)), P(mem<u32>(v5))) != 1 )
    ;
  v9 = mem<s32>(gc<u8>(0x805A2D38) + 4 * (49 * v2));
  ++mem<u8>(gc<u8>(0x805A2568));
  v10 = P(P(gc<u8>(0x805A24D0) + 1 * ((u8)mem<u8>(gc<u8>(0x805A2569)))));
  mem<s32>(gc<u8>(0x805A255C)) -= v9;
  ++mem<u8>(gc<u8>(0x805A2569));
  v10[154] = v2;
  return 0;
}

// 8022E290 CpClearMLS
s32 CpClearMLS(u32 a1) {
    char* v1 = nullptr;
    s32 v2 = 0;
    char* v4 = nullptr;

  if ( a1 == -1 )
  {
    v1 = P(P(gc<u8>(0x805A2C98)));
    v2 = 16;
    do
    {
      *v1 = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 128) = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 132) = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 136) = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 140) = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 144) = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 148) = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 152) = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 156) = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 160) = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 164) = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 168) = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 172) = 0;
      mem<u16>(reinterpret_cast<u8*>(v1) + 176) = -1;
      mem<u32>(reinterpret_cast<u8*>(v1) + 180) = 0xFFFF;
      mem<u32>(reinterpret_cast<u8*>(v1) + 184) = 0;
      mem<u16>(reinterpret_cast<u8*>(v1) + 188) = -1;
      mem<u32>(reinterpret_cast<u8*>(v1) + 192) = -1;
      v1[196] = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 324) = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 328) = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 332) = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 336) = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 340) = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 344) = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 348) = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 352) = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 356) = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 360) = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 364) = 0;
      mem<u32>(reinterpret_cast<u8*>(v1) + 368) = 0;
      mem<u16>(reinterpret_cast<u8*>(v1) + 372) = -1;
      mem<u32>(reinterpret_cast<u8*>(v1) + 376) = 0xFFFF;
      mem<u32>(reinterpret_cast<u8*>(v1) + 380) = 0;
      mem<u16>(reinterpret_cast<u8*>(v1) + 384) = -1;
      mem<u32>(reinterpret_cast<u8*>(v1) + 388) = -1;
      v1 += 392;
      --v2;
    }
    while ( v2 );
    return 0;
  }
  else if ( a1 >= 0x20 )
  {
    return -1;
  }
  else
  {
    mem<u8>(gc<u8>(0x805A2C98) + 1 * (196 * a1)) = 0;
    v4 = P(P(gc<u8>(0x805A2C98) + 1 * (196 * a1)));
    mem<u32>(reinterpret_cast<u8*>(v4) + 128) = 0;
    mem<u32>(reinterpret_cast<u8*>(v4) + 132) = 0;
    mem<u32>(reinterpret_cast<u8*>(v4) + 136) = 0;
    mem<u32>(reinterpret_cast<u8*>(v4) + 140) = 0;
    mem<u32>(reinterpret_cast<u8*>(v4) + 144) = 0;
    mem<u32>(reinterpret_cast<u8*>(v4) + 148) = 0;
    mem<u32>(reinterpret_cast<u8*>(v4) + 152) = 0;
    mem<u32>(reinterpret_cast<u8*>(v4) + 156) = 0;
    mem<u32>(reinterpret_cast<u8*>(v4) + 160) = 0;
    mem<u32>(reinterpret_cast<u8*>(v4) + 164) = 0;
    mem<u32>(reinterpret_cast<u8*>(v4) + 168) = 0;
    mem<u32>(reinterpret_cast<u8*>(v4) + 172) = 0;
    mem<u16>(reinterpret_cast<u8*>(v4) + 176) = -1;
    mem<u32>(reinterpret_cast<u8*>(v4) + 180) = 0xFFFF;
    mem<u32>(reinterpret_cast<u8*>(v4) + 184) = 0;
    mem<u16>(reinterpret_cast<u8*>(v4) + 188) = -1;
    mem<u32>(reinterpret_cast<u8*>(v4) + 192) = -1;
    return 0;
  }
}

// 8022E3E0 CpRegisterMLS
s32 CpRegisterMLS(s32 a1, u32 a2) {
    u32 v3 = 0;
    char* v5 = nullptr;

  if ( !a1 || a2 >= 0x20 )
    return -1;
  v3 = 196 * a2;
  strcpy(P(P(gc<u8>(0x805A2C98) + 1 * (196 * a2))), P((const char *)a1));
  v5 = P(P(gc<u8>(0x805A2C98) + 1 * (v3)));
  mem<u32>(reinterpret_cast<u8*>(v5) + 128) = P(mem<u32>(a1 + 128));
  mem<u32>(reinterpret_cast<u8*>(v5) + 132) = P(mem<u32>(a1 + 132));
  mem<u32>(reinterpret_cast<u8*>(v5) + 136) = P(mem<u32>(a1 + 136));
  mem<u32>(reinterpret_cast<u8*>(v5) + 140) = P(mem<u32>(a1 + 140));
  mem<u32>(reinterpret_cast<u8*>(v5) + 144) = P(mem<u32>(a1 + 144));
  mem<u32>(reinterpret_cast<u8*>(v5) + 148) = P(mem<u32>(a1 + 148));
  mem<u32>(reinterpret_cast<u8*>(v5) + 152) = P(mem<u32>(a1 + 152));
  mem<u32>(reinterpret_cast<u8*>(v5) + 156) = P(mem<u32>(a1 + 156));
  mem<u32>(reinterpret_cast<u8*>(v5) + 160) = P(mem<u32>(a1 + 160));
  mem<u32>(reinterpret_cast<u8*>(v5) + 164) = P(mem<u32>(a1 + 164));
  mem<u32>(reinterpret_cast<u8*>(v5) + 168) = P(mem<u32>(a1 + 168));
  mem<u32>(reinterpret_cast<u8*>(v5) + 172) = P(mem<u32>(a1 + 172));
  mem<u16>(reinterpret_cast<u8*>(v5) + 188) = P(mem<u16>(a1 + 188));
  return 0;
}

// 8022E4BC CpCheckSDTKeyOn
s32 CpCheckSDTKeyOn(s32 a1) {
    s32 result = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    u16* v4 = nullptr;
    s32 v5 = 0;

  v2 = (u8)byte1(mem<u32>(a1 + 8));
  v3 = (u16)mem<u32>(a1 + 8);
  result = 0;
  if ( !mem<u8>(gc<u8>(0x805A2C98) + 1 * (196 * v2)) )
    return -1;
  v4 = P((u16*)mem<s32>(gc<u8>(0x805A2A60)));
  v5 = (u8)mem<u8>(gc<u8>(0x805A2552));
  if ( mem<u8>(gc<u8>(0x805A2552)) )
  {
    while ( mem<u16>(v4) == 0xFFFF || v2 != mem<u8>(reinterpret_cast<u8*>(v4) + 26) || v3 != mem<u16>(v4 + (14)) )
    {
      v4 += 18;
      if ( !--v5 )
        return result;
    }
    return 1;
  }
  return result;
}

// 8022E548 CpGetFadeComplete
u32 CpGetFadeComplete(s32 a1) {
    u32 result = 0;
    s32 v2 = 0;

  v2 = (u8)mem<u32>(a1 + 8);
  result = 0;
  if ( v2 == 1 )
    return mem<s32>(gc<u8>(0x805AC480)) != 0;
  if ( !v2 )
    return mem<s32>(gc<u8>(0x805AC484)) != 0;
  if ( v2 < 3 )
    return ((-mem<s32>(gc<u8>(0x805A24B0)) | (u32)mem<s32>(gc<u8>(0x805A24B0))) >> 31) | (2 * ((-mem<s32>(gc<u8>(0x805A24B4)) | (u32)mem<s32>(gc<u8>(0x805A24B4))) >> 31)) | (4 * ((-mem<s32>(gc<u8>(0x805A24B8)) | (u32)mem<s32>(gc<u8>(0x805A24B8))) >> 31)) | (8 * ((-mem<s32>(gc<u8>(0x805A24BC)) | (u32)mem<s32>(gc<u8>(0x805A24BC))) >> 31)) | (16 * ((-mem<s32>(gc<u8>(0x805A24C0)) | (u32)mem<s32>(gc<u8>(0x805A24C0))) >> 31)) | (32 * ((-mem<s32>(gc<u8>(0x805A24C4)) | (u32)mem<s32>(gc<u8>(0x805A24C4))) >> 31)) | ((-mem<s32>(gc<u8>(0x805A24C8)) | (u32)mem<s32>(gc<u8>(0x805A24C8))) >> 31 << 6) | ((-mem<s32>(gc<u8>(0x805A24CC)) | (u32)mem<s32>(gc<u8>(0x805A24CC))) >> 31 << 7);
  return result;
}

// 8022E69C CpSetOutputMode
s32 CpSetOutputMode(s32 a1) {
    s32 v1 = 0;

  v1 = mem<u32>(a1 + 8);
  sndMasterVolume(0, 4u, 1, 1);
  sndOutputMode(v1);
  sndMasterVolume(mem<u8>(gc<u8>(0x805A2560)), 4u, 1, 0);
  sndMasterVolume(mem<u8>(gc<u8>(0x805A2561)), 4u, 0, 1);
  mem<s32>(gc<u8>(0x805A2564)) = P(v1);
  return 0;
}

// 8022E728 CpSetMasterVol_SE
s32 CpSetMasterVol_SE(s32 a1) {
    u8 v1 = 0;
    s32 v2 = 0;

  v1 = mem<u32>(a1 + 8);
  v2 = (u16)mem<u32>(a1 + 12);
  sndMasterVolume(v1, P(mem<u32>(a1 + 12)), 0, 1);
  mem<s32>(gc<u8>(0x805AC480)) = P((v2 + 4) & 0xFFFFFFFC);
  mem<u8>(gc<u8>(0x805A2561)) = P(v1);
  return 0;
}

// 8022E794 CpSetMasterVol_BGM
s32 CpSetMasterVol_BGM(s32 a1) {
    u8 v1 = 0;
    s32 v2 = 0;

  v1 = mem<u32>(a1 + 8);
  v2 = (u16)mem<u32>(a1 + 12);
  sndMasterVolume(v1, P(mem<u32>(a1 + 12)), 1, 0);
  mem<s32>(gc<u8>(0x805AC484)) = P((v2 + 4) & 0xFFFFFFFC);
  mem<u8>(gc<u8>(0x805A2560)) = P(v1);
  return 0;
}

// 8022E800 CpReadDVDData
s32 CpReadDVDData(s32 a1) {
    BeFrame frame_(96);  // original stack layout
    DVDFileInfo& v11 = *reinterpret_cast<DVDFileInfo*>(frame_ + 8);
    s32* v1 = nullptr;
    u32* v2 = nullptr;
    u32 v3 = 0;
    u32 v4 = 0;
    bool v5 = 0;
    u32 v6 = 0;
    u32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;

  v1 = P(mem<u32>(a1 + 12));
  v2 = P(mem<u32>(a1 + 16));
  if ( DVDOpen(P(mem<u32>(a1 + 8)), P(&v11)) )
  {
    v4 = v11.d[13];
    v5 = v11.d[13] == 0;
    mem<u32>(v2) = 0;
    if ( !v5 )
    {
      v6 = v4 + 31;
      v7 = v6 & 0xFFFFFFE0;
      if ( mem<s32>(v1) )
      {
        do
        {
          v9 = DVDReadPrio(P(&v11), P(mem<s32>(v1)), v7, 0, 2);
          mem<u32>(v2) = P(v7);
        }
        while ( v9 <= 0 );
      }
      else
      {
        mem<s32>(v1) = P((s32)snd_heap_alloc(mem<s32>(gc<u8>(0x805A4518)), v6 & 0xFFFFFFE0));
        if ( mem<s32>(v1) )
        {
          do
          {
            v8 = DVDReadPrio(P(&v11), P(mem<s32>(v1)), v7, 0, 2);
            mem<u32>(v2) = P(v7);
          }
          while ( v8 <= 0 );
        }
      }
    }
  }
  else
  {
    sprintf(P(P(gc<u8>(0x803D4850))), "snddrv: Error:");
    v3 = 127 - strlen(P(P(gc<u8>(0x803D4850))));
    if ( strlen("Sound driver has Halted") <= v3 )
    {
      strcat(P(P(gc<u8>(0x803D4850))), "Sound driver has Halted");
      printf("%s\n", "Sound driver has Halted");
    }
    else
    {
      printf("snddrv: Error: string over flow at CpSoundDriverHalt().");
    }
    CpWaitMicroSec(1000000);
  }
  return 0;
}

// 8022E974 CpInitSoundTimer
s32 CpInitSoundTimer() {
  mem<s32>(gc<u8>(0x805AC4BC)) = 0;
  mem<s32>(gc<u8>(0x805AC4B8)) = 0;
  mem<s32>(gc<u8>(0x805AC4B4)) = 0;
  return 0;
}

// 8022E98C CpKillSoundDriver
s32 CpKillSoundDriver(s32 a1) {
    s64 v2 = 0;
    s64 v3 = 0;

  sndSilence();
  sndVolume(0, 0, 0xFFu);
  OSCancelAlarm(P(P(gc<u8>(0x805A47F8))));
  OSCancelAlarm(P(P(gc<u8>(0x805A47D0))));
  OSCancelAlarm(P(P(gc<u8>(0x805A47A8))));
  v2 = OSGetTime();
  do
  {
    if ( sndIsIdle() )
      break;
    v3 = OSGetTime();
  }
  while ( ((u64)(((u64)((v3 - v2) / (OS_BUS_CLOCK / 0xFA0u)) >> 32) ^ 0x80000000) << 32 | (u32)((v3 - v2) / (OS_BUS_CLOCK / 0xFA0u))) < (mem<u32>(a1 + 8) | 0x8000000000000000LL) );
  sndQuit();
  if ( mem<s32>(gc<u8>(0x805AC49C)) )
  {
    snd_heap_free(mem<s32>(gc<u8>(0x805A4518)), P((void *)mem<s32>(gc<u8>(0x805AC49C))));
    mem<s32>(gc<u8>(0x805AC49C)) = 0;
  }
  if ( mem<s32>(gc<u8>(0x805A2A60)) )
  {
    snd_heap_free(mem<s32>(gc<u8>(0x805A4518)), P((void *)mem<s32>(gc<u8>(0x805A2A60))));
    mem<s32>(gc<u8>(0x805A2A60)) = 0;
  }
  if ( mem<s32>(gc<u8>(0x805A2554)) )
  {
    ARFree(nullptr);
    mem<s32>(gc<u8>(0x805A2554)) = 0;
  }
  return 0;
}

// 8022EAD8 CpResetSoundDriver
s32 CpResetSoundDriver() {
  return 0;
}

// 8022EAE0 CpSetEffectParam
s32 CpSetEffectParam(u32* a1) {
    u32 v1 = 0;
    u32 v2 = 0;
    u8 v3 = 0;
    u32* v4 = nullptr;
    u32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    u32 v9 = 0;

  v1 = mem<u32>(a1 + (2));
  v2 = mem<u32>(a1 + (3));
  v3 = mem<u32>(a1 + (6));
  v4 = P((u32*)mem<u32>(a1 + (4)));
  v5 = P((u32*)mem<u32>(a1 + (5)));
  sndVolume(0, 0, 0xFFu);
  if ( v1 )
  {
    if ( (char*)v1 == (char*)reinterpret_cast<u32>(&sndAuxCallbackReverbHI) )
    {
      sndAuxCallbackPrepareReverbHI((s32)v4);
    }
    else if ( (char*)v1 == (char*)reinterpret_cast<u32>(&sndAuxCallbackReverbSTD) )
    {
      sndAuxCallbackPrepareReverbSTD((s32)v4);
    }
    else if ( (char*)v1 == (char*)reinterpret_cast<u32>(&sndAuxCallbackDelay) )
    {
      sndAuxCallbackPrepareDelay(P(v4), v7, v6);
    }
    else if ( v1 == reinterpret_cast<u32>(&sndAuxCallbackChorus) )
    {
      sndAuxCallbackPrepareChorus((s32)v4, v7, v6);
    }
    else
    {
      sprintf(P(P(gc<u8>(0x803D4850))), "snddrv: Error:");
      v8 = 127 - strlen(P(P(gc<u8>(0x803D4850))));
      if ( strlen("snddrv: Error: unkown effect algorythm  Aux A\n") <= v8 )
      {
        strcat(P(P(gc<u8>(0x803D4850))), "snddrv: Error: unkown effect algorythm  Aux A\n");
        printf("%s\n", "snddrv: Error: unkown effect algorythm  Aux A\n");
      }
      else
      {
        printf("snddrv: Error: string over flow at CpSoundDriverHalt().");
      }
      CpWaitMicroSec(1000000);
    }
  }
  if ( v2 )
  {
    if ( (char*)v2 == (char*)reinterpret_cast<u32>(&sndAuxCallbackReverbHI) )
    {
      sndAuxCallbackPrepareReverbHI((s32)v5);
    }
    else if ( (char*)v2 == (char*)reinterpret_cast<u32>(&sndAuxCallbackReverbSTD) )
    {
      sndAuxCallbackPrepareReverbSTD((s32)v5);
    }
    else if ( (char*)v2 == (char*)reinterpret_cast<u32>(&sndAuxCallbackDelay) )
    {
      sndAuxCallbackPrepareDelay(P(v5), v7, v6);
    }
    else if ( v2 == reinterpret_cast<u32>(&sndAuxCallbackChorus) )
    {
      sndAuxCallbackPrepareChorus((s32)v5, v7, v6);
    }
    else
    {
      sprintf(P(P(gc<u8>(0x803D4850))), "snddrv: Error:");
      v9 = 127 - strlen(P(P(gc<u8>(0x803D4850))));
      if ( strlen("snddrv: Error: unkown effect algorythm  Aux B\n") <= v9 )
      {
        strcat(P(P(gc<u8>(0x803D4850))), "snddrv: Error: unkown effect algorythm  Aux B\n");
        printf("%s\n", "snddrv: Error: unkown effect algorythm  Aux B\n");
      }
      else
      {
        printf("snddrv: Error: string over flow at CpSoundDriverHalt().");
      }
      CpWaitMicroSec(1000000);
    }
  }
  sndSetAuxProcessingCallbacks(0, (s32)v1, (s32)v4, 0xFFu, 0, (s32)v2, (s32)v5, 0xFFu, 0);
  sndVolume(v3, 0, 0xFFu);
  return 0;
}

// 8022ED5C CpInitSoundDriver
s32 CpInitSoundDriver(u32* a1) {
    u32 v1 = 0;
    s32 v2 = 0;
    s32* v3 = nullptr;
    u8 v4 = 0;
    s32 v5 = 0;
    char v6 = 0;
    s32 v7 = 0;
    u8 v8 = 0;
    u32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    u64 v14 = 0;
    u32 v15 = 0;
    u32 v16 = 0;
    u32 v17 = 0;
    u32 v18 = 0;
    u32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    u32 v23 = 0;
    f64 v24 = 0;

  v1 = mem<u32>(a1 + (2));
  v2 = mem<u32>(a1 + (3));
  v3 = P((s32*)mem<u32>(a1 + (4)));
  v4 = byte1(mem<u32>(a1 + (5)));
  v5 = mem<u32>(a1 + (6));
  v6 = byte2(mem<u32>(a1 + (5)));
  v7 = mem<u32>(a1 + (7));
  v8 = mem<u32>(a1 + (5));
  v9 = mem<u32>(a1 + (8));
  v10 = mem<u32>(a1 + (9));
  CpInitGvar();
  v11 = mem<s32>(v3 + (1));
  mem<s32>(gc<u8>(0x805A4518)) = P(mem<s32>(v3));
  mem<s32>(gc<u8>(0x805A451C)) = P(v11);
  v12 = mem<s32>(v3 + (2));
  v13 = mem<s32>(v3 + (3));
  mem<s32>(gc<u8>(0x805AC4BC)) = 0;
  mem<s32>(gc<u8>(0x805AC4B8)) = 0;
  mem<s32>(gc<u8>(0x805A4520)) = P(v12);
  mem<s32>(gc<u8>(0x805A4524)) = P(v13);
  mem<s32>(gc<u8>(0x805AC488)) = P(v5);
  mem<s32>(gc<u8>(0x805AC4B4)) = 0;
  OSCreateAlarm(P(P(gc<u8>(0x805A47F8))));
  v24 = OS_BUS_CLOCK / 0xFA0u;
  v14 = _cvt_dbl_usll(0.5 * ((f64)(u32)((u32)(s64)(v24))));
  v15 = OSGetTick();
  OSSetPeriodicAlarm(P(P(gc<u8>(0x805A47F8))), v15, v14, reinterpret_cast<u32>(&my500microsecTimerHandler));
  OSCreateAlarm(P(P(gc<u8>(0x805A47D0))));
  v16 = OSGetTick();
  OSSetPeriodicAlarm(P(P(gc<u8>(0x805A47D0))), v16, (OS_BUS_CLOCK / 0x3E8u) & 0xFFFFFFC, reinterpret_cast<u32>(&my4msecTimerHandler));
  OSCreateAlarm(P(P(gc<u8>(0x805A47A8))));
  v17 = OSGetTick();
  OSSetPeriodicAlarm( P(P(gc<u8>(0x805A47A8))), v17, ((u32)((274877907 * (u64)(OS_BUS_CLOCK >> 2)) >> 32) >> 2) & 0x3FFFFFF0, reinterpret_cast<u32>(&my16msecTimerHandler));
  mem<s32>(gc<u8>(0x805AC49C)) = P((s32)snd_heap_alloc(mem<s32>(gc<u8>(0x805A4518)), 4 * v1));
  if ( !mem<s32>(gc<u8>(0x805AC49C)) )
  {
    sprintf(P(P(gc<u8>(0x803D4850))), "snddrv: Error:");
    v18 = 127 - strlen(P(P(gc<u8>(0x803D4850))));
    if ( strlen("Fail to allocate maxARAMBlocks") <= v18 )
    {
      strcat(P(P(gc<u8>(0x803D4850))), "Fail to allocate maxARAMBlocks");
      printf("%s\n", "Fail to allocate maxARAMBlocks");
    }
    else
    {
      printf("snddrv: Error: string over flow at CpSoundDriverHalt().");
    }
    CpWaitMicroSec(1000000);
  }
  ARReset();
  ARInit(P((u32*)mem<s32>(gc<u8>(0x805AC49C))), v1);
  ARQReset();
  ARQInit();
  AIReset();
  if ( v7 )
    gc_memset(v7 - v9, 0xFFu, v9);
  AIInit(P(v7));
  mem<s32>(gc<u8>(0x805AC4A4)) = P(v7);
  mem<s32>(gc<u8>(0x805AC4A0)) = P(v9);
  sndSetHooks(P((s32*)(gc<u8>(0x805ABB20))));
  mem<s32>(gc<u8>(0x805A2A60)) = P((s32)snd_heap_alloc(mem<s32>(gc<u8>(0x805A4518)), 36 * v8));
  if ( !mem<s32>(gc<u8>(0x805A2A60)) )
  {
    sprintf(P(P(gc<u8>(0x803D4850))), "snddrv: Error:");
    v19 = 127 - strlen(P(P(gc<u8>(0x803D4850))));
    if ( strlen("Fail to allocate gSESlot.slot") <= v19 )
    {
      strcat(P(P(gc<u8>(0x803D4850))), "Fail to allocate gSESlot.slot");
      printf("%s\n", "Fail to allocate gSESlot.slot");
    }
    else
    {
      printf("snddrv: Error: string over flow at CpSoundDriverHalt().");
    }
    CpWaitMicroSec(1000000);
  }
  v20 = 0;
  v21 = 0;
  while ( v20 < v8 )
  {
    ClearSlotStatus(mem<s32>(gc<u8>(0x805A2A60)) + v21);
    v21 += 36;
    ++v20;
  }
  sndInit(v4, v6, v8, 1u, v10, v2);
  if ( (v2 & 0x1F) != 0 )
    return -1;
  if ( !mem<s32>(gc<u8>(0x805A2554)) )
    mem<s32>(gc<u8>(0x805A2554)) = P(ARAlloc(v2));
  mem<u8>(gc<u8>(0x805A2550)) = P(v4);
  mem<u8>(gc<u8>(0x805A2551)) = P(v6);
  mem<u8>(gc<u8>(0x805A2552)) = P(v8);
  mem<s32>(gc<u8>(0x805A2558)) = P(v2);
  mem<s32>(gc<u8>(0x805A255C)) = P(v2);
  mem<u8>(gc<u8>(0x805A2560)) = 0;
  mem<u8>(gc<u8>(0x805A2561)) = 0;
  mem<s32>(gc<u8>(0x805A2564)) = P(OSGetSoundMode());
  sndMasterVolume(0, 0, 1, 1);
  mem<s32>(gc<u8>(0x805AC498)) = P((s32)snd_heap_alloc(mem<s32>(gc<u8>(0x805A4518)), 0xD680u));
  if ( !mem<s32>(gc<u8>(0x805AC498)) )
  {
    sprintf(P(P(gc<u8>(0x803D4850))), "snddrv: Error:");
    v23 = 127 - strlen(P(P(gc<u8>(0x803D4850))));
    if ( strlen("Fail to allocate gSsZeroBuffer") <= v23 )
    {
      strcat(P(P(gc<u8>(0x803D4850))), "Fail to allocate gSsZeroBuffer");
      printf("%s\n", "Fail to allocate gSsZeroBuffer");
    }
    else
    {
      printf("snddrv: Error: string over flow at CpSoundDriverHalt().");
    }
    CpWaitMicroSec(1000000);
  }
  return 0;
}

// 8022F20C CpGetSndDrvInfo
u8* CpGetSndDrvInfo() {
  return P((gc<u8>(0x805A24D0)));
}

// 8022F218 CpInitGvar
s32 CpInitGvar() {
    char* v0 = nullptr;
    s32 v1 = 0;
    s32 v2 = 0;
    s32* v3 = nullptr;
    char* v4 = nullptr;

  mem<s32>(gc<u8>(0x805AC4C0)) = 0;
  mem<s32>(gc<u8>(0x805AC4BC)) = 0;
  mem<s32>(gc<u8>(0x805AC4B8)) = 0;
  mem<s32>(gc<u8>(0x805AC4B4)) = 0;
  sprintf(P(P(gc<u8>(0x805A24D0))), "%s\n", P(mem<u32>(gc<u8>(0x805ABB28))));
  mem<s32>(gc<u8>(0x805A4518)) = 0;
  v0 = P(P(gc<u8>(0x805A2C98)));
  mem<s32>(gc<u8>(0x805AC49C)) = 0;
  mem<s32>(gc<u8>(0x805A451C)) = 0;
  mem<s32>(gc<u8>(0x805A4520)) = 0;
  mem<s32>(gc<u8>(0x805A4524)) = 0;
  v1 = 16;
  do
  {
    *v0 = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 128) = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 132) = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 136) = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 140) = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 144) = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 148) = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 152) = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 156) = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 160) = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 164) = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 168) = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 172) = 0;
    mem<u16>(reinterpret_cast<u8*>(v0) + 176) = -1;
    mem<u32>(reinterpret_cast<u8*>(v0) + 180) = 0xFFFF;
    mem<u32>(reinterpret_cast<u8*>(v0) + 184) = 0;
    mem<u16>(reinterpret_cast<u8*>(v0) + 188) = -1;
    mem<u32>(reinterpret_cast<u8*>(v0) + 192) = -1;
    v0[196] = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 324) = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 328) = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 332) = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 336) = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 340) = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 344) = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 348) = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 352) = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 356) = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 360) = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 364) = 0;
    mem<u32>(reinterpret_cast<u8*>(v0) + 368) = 0;
    mem<u16>(reinterpret_cast<u8*>(v0) + 372) = -1;
    mem<u32>(reinterpret_cast<u8*>(v0) + 376) = 0xFFFF;
    mem<u32>(reinterpret_cast<u8*>(v0) + 380) = 0;
    mem<u16>(reinterpret_cast<u8*>(v0) + 384) = -1;
    mem<u32>(reinterpret_cast<u8*>(v0) + 388) = -1;
    v0 += 392;
    --v1;
  }
  while ( v1 );
  v2 = 0;
  mem<s32>(gc<u8>(0x805A2B94)) = 0;
  v3 = P(P(gc<u8>(0x805A2B74)));
  mem<u8>(gc<u8>(0x805A2BD4)) = 0;
  v4 = P((char*)(gc<u8>(0x805A2A74)));
  mem<s32>(gc<u8>(0x805A2C54)) = 0;
  mem<s32>(gc<u8>(0x805A2C58)) = 0;
  mem<s32>(gc<u8>(0x805A2C5C)) = 0;
  mem<s32>(gc<u8>(0x805A2C60)) = 0;
  mem<s32>(gc<u8>(0x805A2C64)) = 0;
  mem<s32>(gc<u8>(0x805A2C68)) = 0;
  mem<s32>(gc<u8>(0x805A2C6C)) = 0;
  mem<s32>(gc<u8>(0x805A2C70)) = 0;
  mem<s32>(gc<u8>(0x805A2C74)) = 0;
  mem<s32>(gc<u8>(0x805A2C78)) = 0;
  mem<s32>(gc<u8>(0x805A2C7C)) = 0;
  mem<s32>(gc<u8>(0x805A2C80)) = 0;
  mem<s16>(gc<u8>(0x805A2C84)) = -1;
  mem<s32>(gc<u8>(0x805A2C88)) = 0xFFFF;
  mem<s32>(gc<u8>(0x805A2C8C)) = 0;
  mem<s16>(gc<u8>(0x805A2C90)) = -1;
  mem<s32>(gc<u8>(0x805A2C94)) = -1;
  mem<s32>(gc<u8>(0x805A2B98)) = 0;
  mem<s32>(gc<u8>(0x805A2B9C)) = 0;
  mem<s32>(gc<u8>(0x805A2BA0)) = 0;
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BA8)) = 0;
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  do
  {
    mem<s32>(v3) = 0;
    gc_memset((s32)v4, 0, 0x20u);
    ++v2;
    v4 += 32;
    ++v3;
  }
  while ( v2 < 8 );
  gc_memset((s32)(gc<u8>(0x805A2A60)), 0, 0x14u);
  gc_memset((s32)(gc<u8>(0x805A2920)), 0, 0x140u);
  mem<s32>(gc<u8>(0x805A2910)) = 0;
  mem<s32>(gc<u8>(0x805A2900)) = 0;
  mem<s32>(gc<u8>(0x805A2914)) = 0;
  mem<s32>(gc<u8>(0x805A2904)) = 0;
  mem<s32>(gc<u8>(0x805A2918)) = 0;
  mem<s32>(gc<u8>(0x805A2908)) = 0;
  mem<s32>(gc<u8>(0x805A291C)) = 0;
  mem<s32>(gc<u8>(0x805A290C)) = 0;
  gc_memset((s32)(gc<u8>(0x805A2600)), 0, 0x300u);
  mem<s32>(gc<u8>(0x805AC494)) = -1;
  mem<s32>(gc<u8>(0x805AC48C) + 4 * (0)) = -1;
  mem<s32>(gc<u8>(0x805AC490)) = -1;
  mem<u8>(gc<u8>(0x805A2552)) = 0;
  mem<u8>(gc<u8>(0x805A2551)) = 0;
  mem<u8>(gc<u8>(0x805A2550)) = 0;
  mem<s32>(gc<u8>(0x805A2554)) = 0;
  mem<s32>(gc<u8>(0x805A255C)) = 0;
  mem<s32>(gc<u8>(0x805A2558)) = 0;
  mem<u8>(gc<u8>(0x805A2568)) = 0;
  mem<u8>(gc<u8>(0x805A2569)) = 0;
  gc_memset((s32)(gc<u8>(0x805A256A)), 0xFFu, 0x80u);
  mem<s32>(gc<u8>(0x805AC484)) = 0;
  mem<s32>(gc<u8>(0x805AC480)) = 0;
  return gc_memset((s32)(gc<u8>(0x805A24B0)), 0, 0x20u);
}

// 8022F4F0 _CB_RegisterSoftDsp_StR
s32 CB_RegisterSoftDsp_StR(s32 a1, u8* a2) {
  DVDClose(P(a2));
  gc_memmove((u32)(gc<u8>(0x805A28CC)), (u32)(gc<u8>(0x805A287C)), 32);
  mem<s32>(gc<u8>(0x805AC4D4)) = 1;
  mem<s32>(gc<u8>(0x805A28C4)) = 96;
  mem<s16>(gc<u8>(0x805A28C0)) = P(mem<s32>(gc<u8>(0x805A2868)));
  mem<s32>(gc<u8>(0x805A28C8)) = P(((u32)mem<s32>(gc<u8>(0x805A2864)) >> 1) & 0x7FFFFFE0);
  return 96;
}

// 8022F558 _CB_RegisterSoftDsp_StL
s32 CB_RegisterSoftDsp_StL(s32 a1, u8* a2) {
  DVDClose(P(a2));
  gc_memmove((u32)(gc<u8>(0x805A280C)), (u32)(gc<u8>(0x805A27AC) + (16)), 32);
  mem<s32>(gc<u8>(0x805AC4D0)) = 1;
  mem<s32>(gc<u8>(0x805A2804)) = 96;
  mem<s16>(gc<u8>(0x805A2800)) = P(mem<s32>(gc<u8>(0x805A27A8)));
  mem<s32>(gc<u8>(0x805A2808)) = P(((u32)mem<s32>(gc<u8>(0x805A27A4)) >> 1) & 0x7FFFFFE0);
  return 96;
}

// 8022F5C0 _CB_RegisterSoftDsp_Mono2
s32 CB_RegisterSoftDsp_Mono2(s32 a1, u8* a2) {
  DVDClose(P(a2));
  gc_memmove((u32)(gc<u8>(0x805A274C)), (u32)(gc<u8>(0x805A26FC)), 32);
  mem<s32>(gc<u8>(0x805AC4CC)) = 1;
  mem<s32>(gc<u8>(0x805A2744)) = 96;
  mem<s16>(gc<u8>(0x805A2740)) = P(mem<s32>(gc<u8>(0x805A26E8)));
  mem<s32>(gc<u8>(0x805A2748)) = P(((u32)mem<s32>(gc<u8>(0x805A26E4)) >> 1) & 0x7FFFFFE0);
  return 96;
}

// 8022F628 _CB_RegisterSoftDsp_Mono1
s32 CB_RegisterSoftDsp_Mono1(s32 a1, u8* a2) {
  DVDClose(P(a2));
  gc_memmove((u32)(gc<u8>(0x805A268C)), (u32)(gc<u8>(0x805A262C) + (16)), 32);
  mem<s32>(gc<u8>(0x805AC4C8)) = 1;
  mem<s32>(gc<u8>(0x805A2684)) = 96;
  mem<s16>(gc<u8>(0x805A2680)) = P(mem<s32>(gc<u8>(0x805A2628)));
  mem<s32>(gc<u8>(0x805A2688)) = P(((u32)mem<s32>(gc<u8>(0x805A2624)) >> 1) & 0x7FFFFFE0);
  return 96;
}

// 8022F690 DoFree
void DoFree(u8* a1) {
  snd_heap_free(mem<s32>(gc<u8>(0x805A4518)), P(a1));
}

// 8022F6C0 DoMalloc
u8* DoMalloc(u32 a1) {
  return snd_heap_alloc(mem<s32>(gc<u8>(0x805A4518)), a1);
}

// 8022F6F0 CpWaitMicroSec
u32 CpWaitMicroSec(s32 a1) {
    s32 v2 = 0;
    u32 result = 0;

  v2 = OSGetTime();
  do
    result = OSGetTime() - v2;
  while ( result < (a1 * (OS_BUS_CLOCK / 0x7A120u)) >> 3 );
  return result;
}

// 8022F76C CpSndSoftStreamFadeControl
s32 CpSndSoftStreamFadeControl() {
    char* v0 = nullptr;
    s32 i = 0;
    u32* v2 = nullptr;
    s32* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32* v7 = nullptr;
    s32* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    u32* v12 = nullptr;
    s32* v13 = nullptr;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    u32* v17 = nullptr;
    s32* v18 = nullptr;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;

  v0 = P(P(gc<u8>(0x805A4820)));
  for ( i = 0; i < 4; ++i )
  {
    if ( v0[376] == 2 )
    {
      OSCancelAlarm(P(v0 + 336));
      v0[376] = 0;
    }
    v0 += 384;
  }
  if ( DVDGetDriveStatus() == -1 || DVDGetDriveStatus() == 4 || DVDGetDriveStatus() == 5 || DVDGetDriveStatus() == 6 || DVDGetDriveStatus() == 11 )
  {
    if ( !mem<s32>(gc<u8>(0x805AC468)) )
    {
      if ( (mem<s32>(gc<u8>(0x805AC488)) & 1) != 0 )
      {
        mem<s32>(gc<u8>(0x805AC46C)) = P(mem<s32>(gc<u8>(0x805A4E2C)));
        smgrSlotControl(0, 2, 128);
        smgrSlotControl(1u, 2, 128);
        smgrSlotControl(2u, 2, 128);
      }
      mem<s32>(gc<u8>(0x805AC468)) = 1;
    }
  }
  else if ( mem<s32>(gc<u8>(0x805AC468)) == 1 )
  {
    if ( (mem<s32>(gc<u8>(0x805AC488)) & 2) != 0 )
    {
      if ( (mem<s32>(gc<u8>(0x805AC46C)) & 1) != 0 )
      {
        v2 = P(P(gc<u8>(0x805A25FC)));
        v3 = P((s32*)(gc<u8>(0x805A4E30) + (12)));
        v4 = 24;
        do
        {
          v5 = mem<s32>(v3 + (1));
          v3 += 2;
          v6 = mem<s32>(v3);
          mem<u32>(v2 + (1)) = P(v5);
          v2 += 2;
          mem<u32>(v2) = P(v6);
          --v4;
        }
        while ( v4 );
        if ( !smgrIsActive(mem<s32>(gc<u8>(0x805AC48C) + 4 * (0))) )
          mem<s32>(gc<u8>(0x805AC48C) + 4 * (0)) = P(smgrAllocateMonoral( (s32)(gc<u8>(0x805A2600)), mem<u8>(gc<u8>(0x805A4F00)), mem<u8>(gc<u8>(0x805A4F01)), mem<u8>(gc<u8>(0x805A4F02)), 0, 0, -1));
      }
      if ( (mem<s32>(gc<u8>(0x805AC46C)) & 2) != 0 )
      {
        v7 = P(P(gc<u8>(0x805A26BC)));
        v8 = P((s32*)(gc<u8>(0x805A4F1C)));
        v9 = 24;
        do
        {
          v10 = mem<s32>(v8 + (1));
          v8 += 2;
          v11 = mem<s32>(v8);
          mem<u32>(v7 + (1)) = P(v10);
          v7 += 2;
          mem<u32>(v7) = P(v11);
          --v9;
        }
        while ( v9 );
        if ( !smgrIsActive(mem<s32>(gc<u8>(0x805AC490))) )
          mem<s32>(gc<u8>(0x805AC490)) = P(smgrAllocateMonoral( (s32)(gc<u8>(0x805A26C0)), mem<u8>(gc<u8>(0x805A4FE0)), mem<u8>(gc<u8>(0x805A4FE1)), mem<u8>(gc<u8>(0x805A4FE2)), 1, 0, -1));
      }
      if ( (mem<s32>(gc<u8>(0x805AC46C)) & 4) != 0 )
      {
        v12 = P(P(gc<u8>(0x805A277C)));
        v13 = P((s32*)(gc<u8>(0x805A4FFC)));
        v14 = 24;
        do
        {
          v15 = mem<s32>(v13 + (1));
          v13 += 2;
          v16 = mem<s32>(v13);
          mem<u32>(v12 + (1)) = P(v15);
          v12 += 2;
          mem<u32>(v12) = P(v16);
          --v14;
        }
        while ( v14 );
        v17 = P(P(gc<u8>(0x805A283C)));
        v18 = P((s32*)(gc<u8>(0x805A50DC)));
        v19 = 24;
        do
        {
          v20 = mem<s32>(v18 + (1));
          v18 += 2;
          v21 = mem<s32>(v18);
          mem<u32>(v17 + (1)) = P(v20);
          v17 += 2;
          mem<u32>(v17) = P(v21);
          --v19;
        }
        while ( v19 );
        if ( !smgrIsActive(mem<s32>(gc<u8>(0x805AC494))) )
          mem<s32>(gc<u8>(0x805AC494)) = P(smgrAllocateStereo( (s32)(gc<u8>(0x805A2780)), (s32)(gc<u8>(0x805A2840)), mem<u8>(gc<u8>(0x805A50C0)), mem<u8>(gc<u8>(0x805A50C2)), 2, 0, -1));
      }
    }
    mem<s32>(gc<u8>(0x805AC468)) = 0;
  }
  return 0;
}

// 8022FA64 CpSndDrvExecute
s32 CpSndDrvExecute() {
    s32 v0 = 0;
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    s32* v4 = nullptr;
    s32 v5 = 0;

  v0 = 0;
  v1 = 0;
  v2 = 0;
  mem<s32>(gc<u8>(0x805A2A68)) = 0;
  while ( v2 < (u8)mem<u8>(gc<u8>(0x805A2552)) )
  {
    if ( mem<u16>(mem<s32>(gc<u8>(0x805A2A60)) + v0) != 0xFFFF )
    {
      if ( mem<u32>(mem<s32>(gc<u8>(0x805A2A60)) + v0 + 4) == sndFXCheck(P(mem<u32>(mem<s32>(gc<u8>(0x805A2A60)) + v0 + 4))) )
      {
        ++v1;
        mem<s32>(gc<u8>(0x805A2A68)) |= 1 << v2;
      }
      else
      {
        ClearSlotStatus(mem<s32>(gc<u8>(0x805A2A60)) + v0);
        mem<s32>(gc<u8>(0x805A2A68)) &= ~(1 << v2);
      }
    }
    v0 += 36;
    ++v2;
  }
  v3 = 0;
  v4 = P(P(gc<u8>(0x805A2B74)));
  do
  {
    v5 = mem<s32>(v4);
    if ( mem<s32>(v4) && (mem<u32>(v5 + 184) & 0x40) == 0x40 && sndSeqGetValid(P(mem<u32>(v5 + 180))) != 1 )
      mem<u32>(mem<s32>(v4) + 184) &= ~0x40u;
    ++v3;
    ++v4;
  }
  while ( v3 < 8 );
  if ( mem<s32>(gc<u8>(0x805AC484)) )
    mem<s32>(gc<u8>(0x805AC484)) -= 4;
  if ( mem<s32>(gc<u8>(0x805AC480)) )
    mem<s32>(gc<u8>(0x805AC480)) -= 4;
  if ( mem<s32>(gc<u8>(0x805A24B0)) )
    mem<s32>(gc<u8>(0x805A24B0)) -= 4;
  if ( mem<s32>(gc<u8>(0x805A24B4)) )
    mem<s32>(gc<u8>(0x805A24B4)) -= 4;
  if ( mem<s32>(gc<u8>(0x805A24B8)) )
    mem<s32>(gc<u8>(0x805A24B8)) -= 4;
  if ( mem<s32>(gc<u8>(0x805A24BC)) )
    mem<s32>(gc<u8>(0x805A24BC)) -= 4;
  if ( mem<s32>(gc<u8>(0x805A24C0)) )
    mem<s32>(gc<u8>(0x805A24C0)) -= 4;
  if ( mem<s32>(gc<u8>(0x805A24C4)) )
    mem<s32>(gc<u8>(0x805A24C4)) -= 4;
  if ( mem<s32>(gc<u8>(0x805A24C8)) )
    mem<s32>(gc<u8>(0x805A24C8)) -= 4;
  if ( mem<s32>(gc<u8>(0x805A24CC)) )
    mem<s32>(gc<u8>(0x805A24CC)) -= 4;
  return v1;
}

// 8022FC80 my16msecTimerHandler
s32 my16msecTimerHandler() {
  return CpSndSoftStreamFadeControl();
}

// 8022FCA0 my4msecTimerHandler
s32 my4msecTimerHandler() {
    s32 result = 0;

  mem<s32>(gc<u8>(0x805AC4B8)) = P((u32)++mem<s32>(gc<u8>(0x805AC4BC)) >> 1);
  mem<s32>(gc<u8>(0x805AC4B4)) = P((u32)mem<s32>(gc<u8>(0x805AC4BC)) >> 2);
  mem<s32>(gc<u8>(0x805AC4B0)) = 1;
  result = CpSndDrvExecute();
  if ( (mem<s32>(gc<u8>(0x805AC4BC)) & 1) == 0 )
    mem<s32>(gc<u8>(0x805AC4AC)) = 1;
  if ( (mem<s32>(gc<u8>(0x805AC4BC)) & 3) == 0 )
    mem<s32>(gc<u8>(0x805AC4A8)) = 1;
  return result;
}

// 8022FD14 my500microsecTimerHandler
s32 my500microsecTimerHandler() {
    s32 i = 0;
    s32 v1 = 0;
    s32 v2 = 0;
    s32 result = 0;

  mem<s32>(gc<u8>(0x805AC47C)) = 0;
  for ( i = mem<s32>(gc<u8>(0x805A2A60)); ; i += 36 )
  {
    result = mem<s32>(gc<u8>(0x805AC47C));
    if ( mem<s32>(gc<u8>(0x805AC47C)) >= (u8)mem<u8>(gc<u8>(0x805A2552)) )
      break;
    if ( (mem<u32>(i + 8) & 1) == 1 && (mem<u8>(i + 20) != mem<u8>(i + 31) || mem<u8>(i + 21) != mem<u8>(i + 32)) )
    {
      if ( !mem<s32>(gc<u8>(0x805AC478)) )
      {
        mem<s32>(gc<u8>(0x805AC474)) = P((mem<u8>(i + 20) - mem<u8>(i + 31)) / 4);
        mem<s32>(gc<u8>(0x805AC470)) = P((mem<u8>(i + 21) - mem<u8>(i + 32)) / 4);
      }
      mem<u8>(i + 31) += mem<s32>(gc<u8>(0x805AC474));
      mem<u8>(i + 32) += mem<s32>(gc<u8>(0x805AC470));
      mem<u8>(i + 30) = 0;
      if ( ++mem<s32>(gc<u8>(0x805AC478)) == 4 )
      {
        mem<u8>(i + 30) = P(mem<u8>(i + 19));
        mem<u8>(i + 31) = P(mem<u8>(i + 20));
        mem<u8>(i + 32) = P(mem<u8>(i + 21));
        mem<s32>(gc<u8>(0x805AC478)) = 0;
      }
      mem<s32>(gc<u8>(0x805A2388)) = 720896;
      v1 = mem<u8>(i + 31);
      v2 = (mem<u8>(i + 32) << 16) & 0xFF0000 | (u16)(mem<u8>(i + 30) << 8);
      mem<s32>(gc<u8>(0x805A239C)) = P(1 << mem<s32>(gc<u8>(0x805AC47C)));
      mem<s32>(gc<u8>(0x805A238C)) = P(v1 | v2);
      CpCall_SndDriver(3670016, (s32)(gc<u8>(0x805A2380)));
    }
    ++mem<s32>(gc<u8>(0x805AC47C));
  }
  return result;
}

// 8022FEA8 smgrCancelSoftStrDVDFileInfo
s32 smgrCancelSoftStrDVDFileInfo() {
    s32 v1 = 0;
    char* v2 = nullptr;
    s32 v3 = 0;

  if ( mem<s32>(gc<u8>(0x805A4E28))++ == 0 )
  {
    mem<u64>(gc<u8>(0x805AC4E0)) = OSGetTime();
    mem<s32>(gc<u8>(0x805A4E24)) = P(OSDisableInterrupts());
  }
  v1 = 0;
  v2 = P(P(gc<u8>(0x805A4820)));
  do
  {
    if ( *v2 )
    {
      DVDCancel(P(v2 + 120));
      DVDCancel(P(v2 + 180));
      *v2 = 0;
    }
    ++v1;
    v2 += 384;
  }
  while ( v1 < 4 );
  v3 = mem<s32>(gc<u8>(0x805A4E28));
  if ( mem<s32>(gc<u8>(0x805A4E28)) )
  {
    --mem<s32>(gc<u8>(0x805A4E28));
    if ( v3 == 1 )
    {
      OSRestoreInterrupts(mem<s32>(gc<u8>(0x805A4E24)));
      OSGetTime();
    }
  }
  return 0;
}

// 8022FF8C smgrGetReadySyncPlay
bool smgrGetReadySyncPlay() {
    s32 v0 = 0;
    s32 v2 = 0;
    bool v3 = 0;

  v0 = 0;
  if ( mem<s32>(gc<u8>(0x805A4E28))++ == 0 )
  {
    mem<u64>(gc<u8>(0x805AC4E0)) = OSGetTime();
    mem<s32>(gc<u8>(0x805A4E24)) = P(OSDisableInterrupts());
  }
  if ( !mem<s32>(gc<u8>(0x805A494C)) )
    v0 = 1;
  if ( !mem<s32>(gc<u8>(0x805A4ACC)) )
    v0 |= 2u;
  if ( !mem<s32>(gc<u8>(0x805A4C4C)) )
    v0 |= 4u;
  if ( !mem<s32>(gc<u8>(0x805A4DCC)) )
    v0 |= 8u;
  v2 = mem<s32>(gc<u8>(0x805A4E28));
  v3 = v0 == 15;
  if ( mem<s32>(gc<u8>(0x805A4E28)) )
  {
    --mem<s32>(gc<u8>(0x805A4E28));
    if ( v2 == 1 )
    {
      OSRestoreInterrupts(mem<s32>(gc<u8>(0x805A4E24)));
      OSGetTime();
    }
  }
  return v3;
}

// 802300A4 smgrSyncPlay
u8* smgrSyncPlay() {
    u8* result = nullptr;
    char* v1 = nullptr;
    u32 i = 0;

  result = P(P(gc<u8>(0x805A0000)));
  v1 = P(P(gc<u8>(0x805A4820)));
  for ( i = 0; i < 4; ++i )
  {
    if ( v1[285] == 1 && *v1 != 4 )
    {
      sndStreamMixParameterEx( P(mem<u32>(reinterpret_cast<u8*>(v1) + 240)), (u8)v1[20], (u8)v1[21], (u8)v1[22], 0, 0);
      sndStreamFrq(P(mem<u32>(reinterpret_cast<u8*>(v1) + 240)), mem<u16>(mem<u32>(reinterpret_cast<u8*>(v1) + 16) + 128));
      sndStreamADPCMParameter(P(mem<u32>(reinterpret_cast<u8*>(v1) + 240)), P((u16*)(mem<u32>(reinterpret_cast<u8*>(v1) + 16) + 140)));
      sndStreamARAMUpdate(P(mem<u32>(reinterpret_cast<u8*>(v1) + 240)), 0, P(mem<u32>(reinterpret_cast<u8*>(v1) + 280) >> 1), 0, 0);
      if ( sndStreamActivate(P(mem<u32>(reinterpret_cast<u8*>(v1) + 240))) )
      {
        *v1 = 4;
        result = P((void *)smgrStreamData((s32)v1));
      }
      else
      {
        *v1 = 0;
        DVDClose(P((DVDFileInfo *)v1 + 2));
        result = P((void *)DVDClose(P((DVDFileInfo *)v1 + 3)));
      }
      v1[285] = 0;
    }
    v1 += 384;
  }
  return result;
}

// 802301A0 smgrSlotControl
u32 smgrSlotControl(u32 a1, s32 a2, s32 a3) {
    s32 v4 = 0;
    char* v5 = nullptr;
    s32 v6 = 0;
    char* v7 = nullptr;
    char* v8 = nullptr;
    s32 v9 = 0;
    u32 v10 = 0;
    u32 v11 = 0;
    char* v12 = nullptr;
    s32 v13 = 0;
    u32 v14 = 0;
    u32 v15 = 0;
    s32 v16 = 0;
    char* v17 = nullptr;
    char* v18 = nullptr;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    char* v22 = nullptr;
    char* v23 = nullptr;
    char* v24 = nullptr;
    char* v25 = nullptr;
    s32 v26 = 0;
    u32 v27 = 0;
    u32 v28 = 0;
    s32 v29 = 0;
    u32 v30 = 0;
    u32 v31 = 0;

  if ( a1 == 2 )
  {
    v16 = mem<s32>(gc<u8>(0x803D48E8));
    a1 = (u32)mem<s32>(gc<u8>(0x803D48E0));
    if ( mem<s32>(gc<u8>(0x803D48E8)) != 255 )
    {
      if ( a2 == 1 )
      {
        v22 = P(P(gc<u8>(0x805A4820) + 1 * (384 * mem<s32>(gc<u8>(0x803D48E8)))));
        v22[320] = 0;
        sndStreamMixParameterEx( P(mem<u32>(reinterpret_cast<u8*>(v22) + 240)), (u8)v22[20], (u8)v22[21], (u8)v22[22], 0, 0);
        sndStreamFrq(P(mem<u32>(reinterpret_cast<u8*>(v22) + 240)), mem<u16>(mem<u32>(reinterpret_cast<u8*>(v22) + 16) + 128));
        sndStreamADPCMParameter(P(mem<u32>(reinterpret_cast<u8*>(v22) + 240)), P((u16*)(mem<u32>(reinterpret_cast<u8*>(v22) + 16) + 140)));
        sndStreamARAMUpdate(P(mem<u32>(reinterpret_cast<u8*>(v22) + 240)), 0, P(mem<u32>(reinterpret_cast<u8*>(v22) + 280) >> 1), 0, 0);
        sndStreamActivate(P(mem<u32>(reinterpret_cast<u8*>(v22) + 240)));
        *v22 = 4;
        smgrStreamData((s32)(gc<u8>(0x805A4820) + 1 * (384 * v16)));
        v23 = P(P(gc<u8>(0x805A4820) + 1 * (384 * v16 + 384)));
        v23[320] = 0;
        sndStreamMixParameterEx( P(mem<u32>(reinterpret_cast<u8*>(v23) + 240)), (u8)v23[20], (u8)v23[21], (u8)v23[22], 0, 0);
        sndStreamFrq(P(mem<u32>(reinterpret_cast<u8*>(v23) + 240)), mem<u16>(mem<u32>(reinterpret_cast<u8*>(v23) + 16) + 128));
        sndStreamADPCMParameter(P(mem<u32>(reinterpret_cast<u8*>(v23) + 240)), P((u16*)(mem<u32>(reinterpret_cast<u8*>(v23) + 16) + 140)));
        sndStreamARAMUpdate(P(mem<u32>(reinterpret_cast<u8*>(v23) + 240)), 0, P(mem<u32>(reinterpret_cast<u8*>(v23) + 280) >> 1), 0, 0);
        sndStreamActivate(P(mem<u32>(reinterpret_cast<u8*>(v23) + 240)));
        *v23 = 4;
        a1 = smgrStreamData((s32)v23);
        while ( mem<u32>(reinterpret_cast<u8*>(v23) + 296) == 1 )
          ;
      }
      else if ( a2 >= 1 )
      {
        if ( a2 < 3 )
        {
          a1 = (u32)(gc<u8>(0x805A0000));
          if ( (mem<s32>(gc<u8>(0x805A4E2C)) & 4) != 0 )
          {
            v24 = P(P(gc<u8>(0x805A4820) + 1 * (384 * mem<s32>(gc<u8>(0x803D48E8)))));
            a1 = 384 * (mem<s32>(gc<u8>(0x803D48E8)) + 1);
            v25 = P(P(gc<u8>(0x805A4820) + 1 * (a1)));
            if ( v24[376] != 1 )
            {
              v26 = (mem<u32>(reinterpret_cast<u8*>(v24) + 248) - mem<u32>(reinterpret_cast<u8*>(v24) + 276)) & ((mem<u32>(reinterpret_cast<u8*>(v24) + 276) >= mem<u32>(reinterpret_cast<u8*>(v24) + 248)) - 1);
              mem<u32>(reinterpret_cast<u8*>(v24) + 268) = P(v26 + sndStreamAllocLength(P(mem<u32>(reinterpret_cast<u8*>(v24) + 304)), 1));
              mem<s32>(gc<u8>(0x805A50C8)) = P(mem<u32>(reinterpret_cast<u8*>(v24) + 248));
              v24[376] = 4;
              mem<u32>(reinterpret_cast<u8*>(v24) + 380) = P(a3);
              v27 = mem<u32>(reinterpret_cast<u8*>(v24) + 380) / (u32)(u8)v24[20];
              if ( !v27 )
                v27 = 2;
              OSCancelAlarm(P(v24 + 336));
              OSCreateAlarm(P(v24 + 336));
              v28 = OSGetTick();
              OSSetPeriodicAlarm(P(v24 + 336), v28, v27 * (OS_BUS_CLOCK / 0xFA0u), reinterpret_cast<u32>(&smgrSSFadeCotrolHandler_STEREO));
              v24[376] = 1;
            }
            if ( v25[376] != 1 )
            {
              v29 = (mem<u32>(reinterpret_cast<u8*>(v25) + 248) - mem<u32>(reinterpret_cast<u8*>(v25) + 276)) & ((mem<u32>(reinterpret_cast<u8*>(v25) + 276) >= mem<u32>(reinterpret_cast<u8*>(v25) + 248)) - 1);
              mem<u32>(reinterpret_cast<u8*>(v25) + 268) = P(v29 + sndStreamAllocLength(P(mem<u32>(reinterpret_cast<u8*>(v25) + 304)), 1));
              mem<s32>(gc<u8>(0x805A51A8)) = P(mem<u32>(reinterpret_cast<u8*>(v25) + 248));
              v25[376] = 4;
              mem<u32>(reinterpret_cast<u8*>(v25) + 380) = P(a3);
              v30 = mem<u32>(reinterpret_cast<u8*>(v25) + 380) / (u32)(u8)v25[20];
              if ( !v30 )
                v30 = 2;
              OSCancelAlarm(P(v25 + 336));
              OSCreateAlarm(P(v25 + 336));
              v31 = OSGetTick();
              OSSetPeriodicAlarm(P(v25 + 336), v31, v30 * (OS_BUS_CLOCK / 0xFA0u), 0x80230C08u);
              v25[376] = 1;
            }
          }
        }
      }
      else if ( a2 >= 0 )
      {
        v17 = P(P(gc<u8>(0x805A4820) + 1 * (384 * mem<s32>(gc<u8>(0x803D48E8)))));
        v17[320] = 1;
        v17[704] = 1;
        sndStreamDeactivate(P(mem<u32>(reinterpret_cast<u8*>(v17) + 240)));
        *v17 = 5;
        v18 = P(P(gc<u8>(0x805A4820) + 1 * (384 * v16 + 384)));
        sndStreamDeactivate(P(mem<u32>(reinterpret_cast<u8*>(v18) + 240)));
        *v18 = 5;
        v19 = (mem<u32>(reinterpret_cast<u8*>(v17) + 248) - mem<u32>(reinterpret_cast<u8*>(v17) + 276)) & ((mem<u32>(reinterpret_cast<u8*>(v17) + 276) >= mem<u32>(reinterpret_cast<u8*>(v17) + 248)) - 1);
        mem<u32>(reinterpret_cast<u8*>(v17) + 248) = P(v19 + sndStreamAllocLength(P(mem<u32>(reinterpret_cast<u8*>(v17) + 304)), 1));
        v20 = mem<u32>(reinterpret_cast<u8*>(v17) + 248);
        mem<u32>(reinterpret_cast<u8*>(v17) + 268) = P(v20);
        v21 = mem<u32>(reinterpret_cast<u8*>(v17) + 268);
        mem<u32>(reinterpret_cast<u8*>(v18) + 248) = P(v20);
        mem<u32>(reinterpret_cast<u8*>(v18) + 268) = P(v21);
        mem<u32>(reinterpret_cast<u8*>(v17) + 248) = P(mem<u32>(reinterpret_cast<u8*>(v17) + 268));
        v17[284] = 0;
        smgrStreamData((s32)(gc<u8>(0x805A4820) + 1 * (384 * v16)));
        while ( mem<u32>(reinterpret_cast<u8*>(v17) + 296) == 1 )
          ;
        mem<u32>(reinterpret_cast<u8*>(v18) + 248) = P(mem<u32>(reinterpret_cast<u8*>(v18) + 268));
        v18[284] = 0;
        a1 = smgrStreamData((s32)v18);
        while ( mem<u32>(reinterpret_cast<u8*>(v18) + 296) == 1 )
          ;
      }
    }
  }
  else if ( a1 <= 1 )
  {
    v4 = mem<s32>(gc<u8>(0x803D48D0) + 4 * (a1));
    if ( v4 != 255 )
    {
      if ( a2 == 1 )
      {
        v7 = P(P(gc<u8>(0x805A4820) + 1 * (384 * v4)));
        v7[320] = 0;
        sndStreamMixParameterEx( P(mem<u32>(reinterpret_cast<u8*>(v7) + 240)), (u8)v7[20], (u8)v7[21], (u8)v7[22], 0, 0);
        sndStreamFrq(P(mem<u32>(reinterpret_cast<u8*>(v7) + 240)), mem<u16>(mem<u32>(reinterpret_cast<u8*>(v7) + 16) + 128));
        sndStreamADPCMParameter(P(mem<u32>(reinterpret_cast<u8*>(v7) + 240)), P((u16*)(mem<u32>(reinterpret_cast<u8*>(v7) + 16) + 140)));
        sndStreamARAMUpdate(P(mem<u32>(reinterpret_cast<u8*>(v7) + 240)), 0, P(mem<u32>(reinterpret_cast<u8*>(v7) + 280) >> 1), 0, 0);
        sndStreamActivate(P(mem<u32>(reinterpret_cast<u8*>(v7) + 240)));
        *v7 = 4;
        a1 = smgrStreamData((s32)v7);
        while ( mem<u32>(reinterpret_cast<u8*>(v7) + 296) == 1 )
          ;
      }
      else if ( a2 >= 1 )
      {
        if ( a2 < 3 )
        {
          if ( a1 == 1 )
          {
            a1 = (u32)mem<u8>(gc<u8>(0x805A4820));
            if ( (mem<s32>(gc<u8>(0x805A4E2C)) & 2) != 0 )
            {
              v12 = P(P(gc<u8>(0x805A4820) + 1 * (384 * v4)));
              if ( v12[376] != 1 )
              {
                v13 = (mem<u32>(reinterpret_cast<u8*>(v12) + 248) - mem<u32>(reinterpret_cast<u8*>(v12) + 276)) & ((mem<u32>(reinterpret_cast<u8*>(v12) + 276) >= mem<u32>(reinterpret_cast<u8*>(v12) + 248)) - 1);
                mem<u32>(reinterpret_cast<u8*>(v12) + 268) = P(v13 + sndStreamAllocLength(P(mem<u32>(reinterpret_cast<u8*>(v12) + 304)), 1));
                mem<s32>(gc<u8>(0x805A4FE8)) = P(mem<u32>(reinterpret_cast<u8*>(v12) + 248));
                v12[376] = 4;
                mem<u32>(reinterpret_cast<u8*>(v12) + 380) = P(a3);
                v14 = mem<u32>(reinterpret_cast<u8*>(v12) + 380) / (u32)(u8)v12[20];
                if ( !v14 )
                  v14 = 2;
                OSCancelAlarm(P(v12 + 336));
                OSCreateAlarm(P(v12 + 336));
                v15 = OSGetTick();
                OSSetPeriodicAlarm(P(v12 + 336), v15, v14 * (OS_BUS_CLOCK / 0xFA0u), reinterpret_cast<u32>(&smgrSSFadeCotrolHandler_MONO2));
                v12[376] = 1;
              }
            }
          }
          else
          {
            a1 = (u32)mem<u8>(gc<u8>(0x805A4820));
            if ( (mem<s32>(gc<u8>(0x805A4E2C)) & 1) != 0 )
            {
              v8 = P(P(gc<u8>(0x805A4820) + 1 * (384 * v4)));
              if ( v8[376] != 1 )
              {
                v9 = (mem<u32>(reinterpret_cast<u8*>(v8) + 248) - mem<u32>(reinterpret_cast<u8*>(v8) + 276)) & ((mem<u32>(reinterpret_cast<u8*>(v8) + 276) >= mem<u32>(reinterpret_cast<u8*>(v8) + 248)) - 1);
                mem<u32>(reinterpret_cast<u8*>(v8) + 268) = P(v9 + sndStreamAllocLength(P(mem<u32>(reinterpret_cast<u8*>(v8) + 304)), 1));
                mem<s32>(gc<u8>(0x805A4F08)) = P(mem<u32>(reinterpret_cast<u8*>(v8) + 248));
                v8[376] = 4;
                mem<u32>(reinterpret_cast<u8*>(v8) + 380) = P(a3);
                v10 = mem<u32>(reinterpret_cast<u8*>(v8) + 380) / (u32)(u8)v8[20];
                if ( !v10 )
                  v10 = 2;
                OSCancelAlarm(P(v8 + 336));
                OSCreateAlarm(P(v8 + 336));
                v11 = OSGetTick();
                OSSetPeriodicAlarm(P(v8 + 336), v11, v10 * (OS_BUS_CLOCK / 0xFA0u), reinterpret_cast<u32>(&smgrSSFadeCotrolHandler_MONO1));
                v8[376] = 1;
              }
            }
          }
        }
      }
      else if ( a2 >= 0 )
      {
        v5 = P(P(gc<u8>(0x805A4820) + 1 * (384 * v4)));
        v5[320] = 1;
        sndStreamDeactivate(P(mem<u32>(reinterpret_cast<u8*>(v5) + 240)));
        *v5 = 5;
        v6 = (mem<u32>(reinterpret_cast<u8*>(v5) + 248) - mem<u32>(reinterpret_cast<u8*>(v5) + 276)) & ((mem<u32>(reinterpret_cast<u8*>(v5) + 276) >= mem<u32>(reinterpret_cast<u8*>(v5) + 248)) - 1);
        mem<u32>(reinterpret_cast<u8*>(v5) + 248) = P(v6 + sndStreamAllocLength(P(mem<u32>(reinterpret_cast<u8*>(v5) + 304)), 1));
        mem<u32>(reinterpret_cast<u8*>(v5) + 268) = P(mem<u32>(reinterpret_cast<u8*>(v5) + 248));
        mem<u32>(reinterpret_cast<u8*>(v5) + 248) = P(mem<u32>(reinterpret_cast<u8*>(v5) + 268));
        v5[284] = 0;
        a1 = smgrStreamData((s32)v5);
        while ( mem<u32>(reinterpret_cast<u8*>(v5) + 296) == 1 )
          ;
      }
    }
  }
  return a1;
}

// 80230910 smgrChangeSlotParam
s32 smgrChangeSlotParam(u32 a1, u8 a2, u8 a3, u8 a4) {
    s32 v9 = 0;
    u8 v10 = 0;
    s32 v11 = 0;
    u8 v12 = 0;
    u8 v13 = 0;
    s32 v14 = 0;
    u8 v15 = 0;
    s32 v16 = 0;
    u8* v17 = nullptr;
    u8 v18 = 0;
    u8 v19 = 0;
    u8 v20 = 0;
    u8 v21 = 0;
    u8 v22 = 0;
    s32 result = 0;

  if ( mem<s32>(gc<u8>(0x805A4E28))++ == 0 )
  {
    mem<u64>(gc<u8>(0x805AC4E0)) = OSGetTime();
    mem<s32>(gc<u8>(0x805A4E24)) = P(OSDisableInterrupts());
  }
  if ( a1 == 2 )
  {
    v14 = mem<s32>(gc<u8>(0x803D48E8));
    if ( mem<s32>(gc<u8>(0x803D48E8)) != 255 )
    {
      if ( a2 == 255 )
        v15 = mem<u8>(gc<u8>(0x805A4820) + 1 * (384 * mem<s32>(gc<u8>(0x803D48E8)) + 20));
      else
        v15 = a2;
      v16 = 384 * mem<s32>(gc<u8>(0x803D48E8));
      v17 = P(P(gc<u8>(0x805A4834) + 1 * (384 * mem<s32>(gc<u8>(0x803D48E8)))));
      *v17 = v15;
      if ( a3 == 255 )
        v18 = mem<u8>(gc<u8>(0x805A4820) + 1 * (v16 + 21));
      else
        v18 = a3;
      mem<u8>(gc<u8>(0x805A4834) + 1 * (384 * v14 + 1)) = P(v18);
      if ( a4 == 255 )
        v19 = mem<u8>(gc<u8>(0x805A4820) + 1 * (v16 + 22));
      else
        v19 = a4;
      mem<u8>(gc<u8>(0x805A4820) + 1 * (v16 + 22)) = P(v19);
      sndStreamMixParameterEx( P(mem<u32>(gc<u8>(0x805A4820) + 1 * (v16 + 240))), *v17, (u8)mem<u8>(gc<u8>(0x805A4834) + 1 * (384 * v14 + 1)), (u8)mem<u8>(gc<u8>(0x805A4820) + 1 * (v16 + 22)), 0, 0);
      if ( a2 == 255 )
        v20 = mem<u8>(gc<u8>(0x805A4820) + 1 * (v16 + 404));
      else
        v20 = a2;
      mem<u8>(gc<u8>(0x805A49B4) + 1 * (v16)) = P(v20);
      if ( a3 == 255 )
        v21 = mem<u8>(gc<u8>(0x805A4820) + 1 * (v16 + 405));
      else
        v21 = a3;
      mem<u8>(gc<u8>(0x805A49B4) + 1 * (v16 + 1)) = P(v21);
      if ( a4 == 255 )
        v22 = mem<u8>(gc<u8>(0x805A4820) + 1 * (v16 + 406));
      else
        v22 = a4;
      mem<u8>(gc<u8>(0x805A4820) + 1 * (v16 + 406)) = P(v22);
      sndStreamMixParameterEx( P(mem<u32>(gc<u8>(0x805A4820) + 1 * (v16 + 624))), (u8)mem<u8>(gc<u8>(0x805A49B4) + 1 * (v16)), (u8)mem<u8>(gc<u8>(0x805A49B4) + 1 * (v16 + 1)), (u8)mem<u8>(gc<u8>(0x805A4820) + 1 * (v16 + 406)), 0, 0);
    }
  }
  else if ( a1 <= 1 )
  {
    v9 = mem<s32>(gc<u8>(0x803D48D0) + 4 * (a1));
    if ( v9 != 255 )
    {
      if ( a2 == 255 )
        v10 = mem<u8>(gc<u8>(0x805A4820) + 1 * (384 * v9 + 20));
      else
        v10 = a2;
      v11 = 384 * v9;
      mem<u8>(gc<u8>(0x805A4834) + 1 * (v11)) = P(v10);
      if ( a3 == 255 )
        v12 = mem<u8>(gc<u8>(0x805A4820) + 1 * (v11 + 21));
      else
        v12 = a3;
      mem<u8>(gc<u8>(0x805A4834) + 1 * (v11 + 1)) = P(v12);
      if ( a4 == 255 )
        v13 = mem<u8>(gc<u8>(0x805A4820) + 1 * (v11 + 22));
      else
        v13 = a4;
      mem<u8>(gc<u8>(0x805A4820) + 1 * (v11 + 22)) = P(v13);
      sndStreamMixParameterEx( P(mem<u32>(gc<u8>(0x805A4820) + 1 * (v11 + 240))), (u8)mem<u8>(gc<u8>(0x805A4834) + 1 * (v11)), (u8)mem<u8>(gc<u8>(0x805A4834) + 1 * (v11 + 1)), (u8)mem<u8>(gc<u8>(0x805A4820) + 1 * (v11 + 22)), 0, 0);
    }
  }
  result = mem<s32>(gc<u8>(0x805A4E28));
  if ( mem<s32>(gc<u8>(0x805A4E28)) )
  {
    --mem<s32>(gc<u8>(0x805A4E28));
    if ( result == 1 )
    {
      OSRestoreInterrupts(mem<s32>(gc<u8>(0x805A4E24)));
      return (u64)OSGetTime() >> 32;
    }
  }
  return result;
}

// 80230C08 nullsub_11
void nullsub_11() {
  ;
}

// 80230C0C _smgrSSFadeCotrolHandler_STEREO
s32 smgrSSFadeCotrolHandler_STEREO() {
    s32 result = 0;
    char* v1 = nullptr;
    char* v2 = nullptr;
    s32 v3 = 0;
    s32 v5 = 0;
    char* v6 = nullptr;
    s32 v7 = 0;
    char* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;

  result = mem<s32>(gc<u8>(0x803D48E8));
  if ( mem<s32>(gc<u8>(0x803D48E8)) != 255 )
  {
    v1 = P(P(gc<u8>(0x805A4820) + 1 * (384 * mem<s32>(gc<u8>(0x803D48E8)))));
    v2 = P(P(gc<u8>(0x805A4820) + 1 * (384 * mem<s32>(gc<u8>(0x803D48E8)) + 384)));
    if ( v1[20] )
    {
      sndStreamMixParameterEx( P(mem<u32>(reinterpret_cast<u8*>(v1) + 240)), (u8)v1[20], (u8)v1[21], (u8)v1[22], 0, 0);
      sndStreamMixParameterEx( P(mem<u32>(reinterpret_cast<u8*>(v2) + 240)), (u8)v2[20], (u8)v2[21], (u8)v2[22], 0, 0);
      --v1[20];
      result = (u8)v2[20];
      v2[20] = result - 1;
    }
    else
    {
      v1[20] = 0;
      v2[20] = 0;
      sndStreamMixParameterEx( P(mem<u32>(reinterpret_cast<u8*>(v1) + 240)), (u8)v1[20], (u8)v1[21], (u8)v1[22], 0, 0);
      sndStreamMixParameterEx( P(mem<u32>(reinterpret_cast<u8*>(v2) + 240)), (u8)v2[20], (u8)v2[21], (u8)v2[22], 0, 0);
      v3 = mem<s32>(gc<u8>(0x805AC494));
      if ( mem<s32>(gc<u8>(0x805A4E28))++ == 0 )
      {
        mem<u64>(gc<u8>(0x805AC4E0)) = OSGetTime();
        mem<s32>(gc<u8>(0x805A4E24)) = P(OSDisableInterrupts());
      }
      if ( v3 == mem<s32>(gc<u8>(0x805A4824)) )
      {
        v5 = 0;
      }
      else if ( v3 == mem<s32>(gc<u8>(0x805A49A4)) )
      {
        v5 = 1;
      }
      else if ( v3 == mem<s32>(gc<u8>(0x805A4B24)) )
      {
        v5 = 2;
      }
      else if ( v3 == mem<s32>(gc<u8>(0x805A4CA4)) )
      {
        v5 = 3;
      }
      else
      {
        v5 = -1;
      }
      if ( v5 != -1 )
      {
        v6 = P(P(gc<u8>(0x805A4820) + 1 * (384 * v5)));
        if ( *v6 )
        {
          if ( !mem<u32>(reinterpret_cast<u8*>(v6) + 292) )
          {
            sndStreamMixParameterEx(P(mem<u32>(reinterpret_cast<u8*>(v6) + 240)), 0, (u8)v6[21], 0, 0, 0);
            mem<u32>(reinterpret_cast<u8*>(v6) + 292) = 1;
            if ( v6[376] == 1 )
              v6[376] = 2;
          }
        }
        if ( mem<s32>(gc<u8>(0x803D48D0) + 4 * (0)) != 255 && v5 == mem<s32>(gc<u8>(0x803D48D0) + 4 * (0)) )
        {
          mem<s32>(gc<u8>(0x805A4E2C)) &= ~1u;
          mem<s32>(gc<u8>(0x803D48D0) + 4 * (0)) = 255;
        }
        if ( mem<s32>(gc<u8>(0x803D48D4)) != 255 && v5 == mem<s32>(gc<u8>(0x803D48D4)) )
        {
          mem<s32>(gc<u8>(0x805A4E2C)) &= ~2u;
          mem<s32>(gc<u8>(0x803D48D4)) = 255;
        }
        if ( mem<s32>(gc<u8>(0x803D48E8)) != 255 )
        {
          if ( v5 == mem<s32>(gc<u8>(0x803D48E8)) || v5 == mem<s32>(gc<u8>(0x803D48EC)) )
          {
            mem<s32>(gc<u8>(0x805A4E2C)) &= ~4u;
            mem<s32>(gc<u8>(0x803D48EC)) = 255;
            mem<s32>(gc<u8>(0x803D48E8)) = 255;
          }
          v7 = mem<u32>((gc<u8>(0x805A4828)) + 4 * (96 * v5));
          if ( v7 )
          {
            if ( mem<u8>(v7) )
            {
              if ( !mem<u32>(v7 + 292) )
              {
                sndStreamMixParameterEx(P(mem<u32>(v7 + 240)), 0, mem<u8>(v7 + 21), 0, 0, 0);
                mem<u32>(v7 + 292) = 1;
                if ( mem<u8>(v7 + 376) == 1 )
                  mem<u8>(v7 + 376) = 2;
              }
            }
            mem<u32>(mem<u32>((gc<u8>(0x805A4828)) + 4 * (96 * v5)) + 12) = 0;
          }
          v8 = P((char*)(gc<u8>(0x805A482C)) + 384 * v5);
          v9 = mem<u32>(v8);
          if ( mem<u32>(v8) )
          {
            if ( mem<u8>(v9) )
            {
              if ( !mem<u32>(v9 + 292) )
              {
                sndStreamMixParameterEx(P(mem<u32>(v9 + 240)), 0, mem<u8>(v9 + 21), 0, 0, 0);
                mem<u32>(v9 + 292) = 1;
                if ( mem<u8>(v9 + 376) == 1 )
                  mem<u8>(v9 + 376) = 2;
              }
            }
            mem<u32>(mem<u32>(v8) + 8) = 0;
          }
        }
      }
      v10 = mem<s32>(gc<u8>(0x805A4E28));
      if ( mem<s32>(gc<u8>(0x805A4E28)) )
      {
        --mem<s32>(gc<u8>(0x805A4E28));
        if ( v10 == 1 )
        {
          OSRestoreInterrupts(mem<s32>(gc<u8>(0x805A4E24)));
          OSGetTime();
        }
      }
      v1[376] = 2;
      mem<s32>(gc<u8>(0x805AC494)) = -1;
      v2[376] = 2;
      return -1;
    }
  }
  return result;
}

// 80231004 _smgrSSFadeCotrolHandler_MONO2
s32* smgrSSFadeCotrolHandler_MONO2() {
    s32* result = nullptr;
    char* v1 = nullptr;
    s32 v2 = 0;
    s32 v4 = 0;
    char* v5 = nullptr;
    s32 v6 = 0;
    char* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;

  result = P(P(gc<u8>(0x803D48D0)));
  if ( mem<s32>(gc<u8>(0x803D48D4)) != 255 )
  {
    v1 = P(P(gc<u8>(0x805A4820) + 1 * (384 * mem<s32>(gc<u8>(0x803D48D4)))));
    if ( v1[20] )
    {
      sndStreamMixParameterEx( P(mem<u32>(reinterpret_cast<u8*>(v1) + 240)), (u8)v1[20], (u8)v1[21], (u8)v1[22], 0, 0);
      result = P((s32*)(u8)v1[20]);
      v1[20] = (u8)result - 1;
    }
    else
    {
      v1[20] = 0;
      sndStreamMixParameterEx( P(mem<u32>(reinterpret_cast<u8*>(v1) + 240)), (u8)v1[20], (u8)v1[21], (u8)v1[22], 0, 0);
      v2 = mem<s32>(gc<u8>(0x805AC490));
      if ( mem<s32>(gc<u8>(0x805A4E28))++ == 0 )
      {
        mem<u64>(gc<u8>(0x805AC4E0)) = OSGetTime();
        mem<s32>(gc<u8>(0x805A4E24)) = P(OSDisableInterrupts());
      }
      if ( v2 == mem<s32>(gc<u8>(0x805A4824)) )
      {
        v4 = 0;
      }
      else if ( v2 == mem<s32>(gc<u8>(0x805A49A4)) )
      {
        v4 = 1;
      }
      else if ( v2 == mem<s32>(gc<u8>(0x805A4B24)) )
      {
        v4 = 2;
      }
      else if ( v2 == mem<s32>(gc<u8>(0x805A4CA4)) )
      {
        v4 = 3;
      }
      else
      {
        v4 = -1;
      }
      if ( v4 != -1 )
      {
        v5 = P(P(gc<u8>(0x805A4820) + 1 * (384 * v4)));
        if ( *v5 )
        {
          if ( !mem<u32>(reinterpret_cast<u8*>(v5) + 292) )
          {
            sndStreamMixParameterEx(P(mem<u32>(reinterpret_cast<u8*>(v5) + 240)), 0, (u8)v5[21], 0, 0, 0);
            mem<u32>(reinterpret_cast<u8*>(v5) + 292) = 1;
            if ( v5[376] == 1 )
              v5[376] = 2;
          }
        }
        if ( mem<s32>(gc<u8>(0x803D48D0) + 4 * (0)) != 255 && v4 == mem<s32>(gc<u8>(0x803D48D0) + 4 * (0)) )
        {
          mem<s32>(gc<u8>(0x805A4E2C)) &= ~1u;
          mem<s32>(gc<u8>(0x803D48D0) + 4 * (0)) = 255;
        }
        if ( mem<s32>(gc<u8>(0x803D48D4)) != 255 && v4 == mem<s32>(gc<u8>(0x803D48D4)) )
        {
          mem<s32>(gc<u8>(0x805A4E2C)) &= ~2u;
          mem<s32>(gc<u8>(0x803D48D4)) = 255;
        }
        if ( mem<s32>(gc<u8>(0x803D48E8)) != 255 )
        {
          if ( v4 == mem<s32>(gc<u8>(0x803D48E8)) || v4 == mem<s32>(gc<u8>(0x803D48EC)) )
          {
            mem<s32>(gc<u8>(0x805A4E2C)) &= ~4u;
            mem<s32>(gc<u8>(0x803D48EC)) = 255;
            mem<s32>(gc<u8>(0x803D48E8)) = 255;
          }
          v6 = mem<u32>((gc<u8>(0x805A4828)) + 4 * (96 * v4));
          if ( v6 )
          {
            if ( mem<u8>(v6) )
            {
              if ( !mem<u32>(v6 + 292) )
              {
                sndStreamMixParameterEx(P(mem<u32>(v6 + 240)), 0, mem<u8>(v6 + 21), 0, 0, 0);
                mem<u32>(v6 + 292) = 1;
                if ( mem<u8>(v6 + 376) == 1 )
                  mem<u8>(v6 + 376) = 2;
              }
            }
            mem<u32>(mem<u32>((gc<u8>(0x805A4828)) + 4 * (96 * v4)) + 12) = 0;
          }
          v7 = P((char*)(gc<u8>(0x805A482C)) + 384 * v4);
          v8 = mem<u32>(v7);
          if ( mem<u32>(v7) )
          {
            if ( mem<u8>(v8) )
            {
              if ( !mem<u32>(v8 + 292) )
              {
                sndStreamMixParameterEx(P(mem<u32>(v8 + 240)), 0, mem<u8>(v8 + 21), 0, 0, 0);
                mem<u32>(v8 + 292) = 1;
                if ( mem<u8>(v8 + 376) == 1 )
                  mem<u8>(v8 + 376) = 2;
              }
            }
            mem<u32>(mem<u32>(v7) + 8) = 0;
          }
        }
      }
      v9 = mem<s32>(gc<u8>(0x805A4E28));
      if ( mem<s32>(gc<u8>(0x805A4E28)) )
      {
        --mem<s32>(gc<u8>(0x805A4E28));
        if ( v9 == 1 )
        {
          OSRestoreInterrupts(mem<s32>(gc<u8>(0x805A4E24)));
          OSGetTime();
        }
      }
      mem<s32>(gc<u8>(0x805AC490)) = -1;
      v1[376] = 2;
      return (s32*)-1;
    }
  }
  return result;
}

// 802313A8 _smgrSSFadeCotrolHandler_MONO1
s32 smgrSSFadeCotrolHandler_MONO1() {
    s32 result = 0;
    char* v1 = nullptr;
    s32 v2 = 0;
    s32 v4 = 0;
    char* v5 = nullptr;
    s32 v6 = 0;
    char* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;

  result = (s32)(gc<u8>(0x803D0000));
  if ( mem<s32>(gc<u8>(0x803D48D0) + 4 * (0)) != 255 )
  {
    v1 = P(P(gc<u8>(0x805A4820) + 1 * (384 * mem<s32>(gc<u8>(0x803D48D0) + 4 * (0)))));
    if ( v1[20] )
    {
      sndStreamMixParameterEx( P(mem<u32>(reinterpret_cast<u8*>(v1) + 240)), (u8)v1[20], (u8)v1[21], (u8)v1[22], 0, 0);
      result = (u8)v1[20];
      v1[20] = result - 1;
    }
    else
    {
      v1[20] = 0;
      sndStreamMixParameterEx( P(mem<u32>(reinterpret_cast<u8*>(v1) + 240)), (u8)v1[20], (u8)v1[21], (u8)v1[22], 0, 0);
      v2 = mem<s32>(gc<u8>(0x805AC48C) + 4 * (0));
      if ( mem<s32>(gc<u8>(0x805A4E28))++ == 0 )
      {
        mem<u64>(gc<u8>(0x805AC4E0)) = OSGetTime();
        mem<s32>(gc<u8>(0x805A4E24)) = P(OSDisableInterrupts());
      }
      if ( v2 == mem<s32>(gc<u8>(0x805A4824)) )
      {
        v4 = 0;
      }
      else if ( v2 == mem<s32>(gc<u8>(0x805A49A4)) )
      {
        v4 = 1;
      }
      else if ( v2 == mem<s32>(gc<u8>(0x805A4B24)) )
      {
        v4 = 2;
      }
      else if ( v2 == mem<s32>(gc<u8>(0x805A4CA4)) )
      {
        v4 = 3;
      }
      else
      {
        v4 = -1;
      }
      if ( v4 != -1 )
      {
        v5 = P(P(gc<u8>(0x805A4820) + 1 * (384 * v4)));
        if ( *v5 )
        {
          if ( !mem<u32>(reinterpret_cast<u8*>(v5) + 292) )
          {
            sndStreamMixParameterEx(P(mem<u32>(reinterpret_cast<u8*>(v5) + 240)), 0, (u8)v5[21], 0, 0, 0);
            mem<u32>(reinterpret_cast<u8*>(v5) + 292) = 1;
            if ( v5[376] == 1 )
              v5[376] = 2;
          }
        }
        if ( mem<s32>(gc<u8>(0x803D48D0) + 4 * (0)) != 255 && v4 == mem<s32>(gc<u8>(0x803D48D0) + 4 * (0)) )
        {
          mem<s32>(gc<u8>(0x805A4E2C)) &= ~1u;
          mem<s32>(gc<u8>(0x803D48D0) + 4 * (0)) = 255;
        }
        if ( mem<s32>(gc<u8>(0x803D48D4)) != 255 && v4 == mem<s32>(gc<u8>(0x803D48D4)) )
        {
          mem<s32>(gc<u8>(0x805A4E2C)) &= ~2u;
          mem<s32>(gc<u8>(0x803D48D4)) = 255;
        }
        if ( mem<s32>(gc<u8>(0x803D48E8)) != 255 )
        {
          if ( v4 == mem<s32>(gc<u8>(0x803D48E8)) || v4 == mem<s32>(gc<u8>(0x803D48EC)) )
          {
            mem<s32>(gc<u8>(0x805A4E2C)) &= ~4u;
            mem<s32>(gc<u8>(0x803D48EC)) = 255;
            mem<s32>(gc<u8>(0x803D48E8)) = 255;
          }
          v6 = mem<u32>((gc<u8>(0x805A4828)) + 4 * (96 * v4));
          if ( v6 )
          {
            if ( mem<u8>(v6) )
            {
              if ( !mem<u32>(v6 + 292) )
              {
                sndStreamMixParameterEx(P(mem<u32>(v6 + 240)), 0, mem<u8>(v6 + 21), 0, 0, 0);
                mem<u32>(v6 + 292) = 1;
                if ( mem<u8>(v6 + 376) == 1 )
                  mem<u8>(v6 + 376) = 2;
              }
            }
            mem<u32>(mem<u32>((gc<u8>(0x805A4828)) + 4 * (96 * v4)) + 12) = 0;
          }
          v7 = P((char*)(gc<u8>(0x805A482C)) + 384 * v4);
          v8 = mem<u32>(v7);
          if ( mem<u32>(v7) )
          {
            if ( mem<u8>(v8) )
            {
              if ( !mem<u32>(v8 + 292) )
              {
                sndStreamMixParameterEx(P(mem<u32>(v8 + 240)), 0, mem<u8>(v8 + 21), 0, 0, 0);
                mem<u32>(v8 + 292) = 1;
                if ( mem<u8>(v8 + 376) == 1 )
                  mem<u8>(v8 + 376) = 2;
              }
            }
            mem<u32>(mem<u32>(v7) + 8) = 0;
          }
        }
      }
      v9 = mem<s32>(gc<u8>(0x805A4E28));
      if ( mem<s32>(gc<u8>(0x805A4E28)) )
      {
        --mem<s32>(gc<u8>(0x805A4E28));
        if ( v9 == 1 )
        {
          OSRestoreInterrupts(mem<s32>(gc<u8>(0x805A4E24)));
          OSGetTime();
        }
      }
      mem<s32>(gc<u8>(0x805AC48C) + 4 * (0)) = -1;
      v1[376] = 2;
      return -1;
    }
  }
  return result;
}

// 80231744 _smgrDvdCallback
s32 smgrDvdCallback(s32 a1, u8* a2) {
    s32 v4 = 0;
    s32 v5 = 0;
    char* v6 = nullptr;
    s32 result = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u32 v15 = 0;
    s32 v16 = 0;

  if ( mem<s32>(gc<u8>(0x805A4E28))++ == 0 )
  {
    mem<u64>(gc<u8>(0x805AC4E0)) = OSGetTime();
    mem<s32>(gc<u8>(0x805A4E24)) = P(OSDisableInterrupts());
  }
  v4 = 0;
  if ( (gc<u8>(0x805A4898)) != a2 )
  {
    v4 = 1;
    if ( (gc<u8>(0x805A4A18)) != a2 )
    {
      v4 = 2;
      if ( (gc<u8>(0x805A4B98)) != a2 )
      {
        v4 = 3;
        if ( (gc<u8>(0x805A4D18)) != a2 )
          v4 = 4;
      }
    }
  }
  v5 = mem<s32>(gc<u8>(0x805A4E28));
  v6 = P(P(gc<u8>(0x805A4820) + 1 * (384 * v4)));
  if ( mem<s32>(gc<u8>(0x805A4E28)) )
  {
    --mem<s32>(gc<u8>(0x805A4E28));
    if ( v5 == 1 )
    {
      OSRestoreInterrupts(mem<s32>(gc<u8>(0x805A4E24)));
      OSGetTime();
    }
  }
  mem<u32>(reinterpret_cast<u8*>(v6) + 296) = 0;
  mem<u32>(reinterpret_cast<u8*>(v6) + 324) = 0;
  if ( mem<u32>(reinterpret_cast<u8*>(v6) + 328) )
  {
    mem<u32>(reinterpret_cast<u8*>(v6) + 328) = 0;
    DVDClose(P((DVDFileInfo *)v6 + 2));
    result = DVDClose(P((DVDFileInfo *)v6 + 3));
    *v6 = 0;
    mem<u32>(reinterpret_cast<u8*>(v6) + 300) = 0;
    return result;
  }
  result = DVDGetCommandBlockStatus(P(a2));
  if ( result )
  {
    if ( *v6 == 4 )
      sndStreamDeactivate(P(mem<u32>(reinterpret_cast<u8*>(v6) + 240)));
    DVDClose(P((DVDFileInfo *)v6 + 2));
    DVDClose(P((DVDFileInfo *)v6 + 3));
    *v6 = 0;
    v16 = mem<u32>(reinterpret_cast<u8*>(v6) + 8);
    if ( v16 )
      mem<u32>(v16 + 12) = 0;
    result = mem<u32>(reinterpret_cast<u8*>(v6) + 12);
    if ( result )
      mem<u32>(result + 8) = 0;
    goto LABEL_54;
  }
  v8 = (u8)*v6;
  if ( v8 == 4 )
  {
    if ( v6[284] )
      v15 = 0;
    else
      v15 = mem<u32>(reinterpret_cast<u8*>(v6) + 280) >> 1;
    result = sndStreamARAMUpdate(P(mem<u32>(reinterpret_cast<u8*>(v6) + 240)), v15, P(mem<u32>(reinterpret_cast<u8*>(v6) + 280) >> 1), 0, 0);
    goto LABEL_54;
  }
  if ( (u8)*v6 < 4u && v8 == 2 )
  {
    v9 = mem<u32>(reinterpret_cast<u8*>(v6) + 8);
    if ( v9 )
    {
      if ( mem<u8>(v9) != 3 )
      {
        *v6 = 3;
        goto LABEL_54;
      }
      if ( !v6[285] )
      {
        sndStreamMixParameterEx( P(mem<u32>(v9 + 240)), mem<u8>(v9 + 20), mem<u8>(v9 + 21), mem<u8>(v9 + 22), 0, 0);
        sndStreamFrq(P(mem<u32>(v9 + 240)), mem<u16>(mem<u32>(v9 + 16) + 128));
        sndStreamADPCMParameter(P(mem<u32>(v9 + 240)), P((u16*)(mem<u32>(v9 + 16) + 140)));
        sndStreamARAMUpdate(P(mem<u32>(v9 + 240)), 0, P(mem<u32>(v9 + 280) >> 1), 0, 0);
        if ( sndStreamActivate(P(mem<u32>(v9 + 240))) )
        {
          mem<u8>(v9) = 4;
          result = smgrStreamData(v9);
          v10 = 1;
        }
        else
        {
          mem<u8>(v9) = 0;
          DVDClose(P((DVDFileInfo *)(v9 + 120)));
          result = DVDClose(P((DVDFileInfo *)(v9 + 180)));
          v10 = 0;
        }
        if ( !v10 )
          mem<u32>(reinterpret_cast<u8*>(v6) + 8) = 0;
      }
    }
    v11 = mem<u32>(reinterpret_cast<u8*>(v6) + 12);
    if ( v11 )
    {
      if ( mem<u8>(v11) != 3 )
      {
        *v6 = 3;
        goto LABEL_54;
      }
      if ( !v6[285] )
      {
        sndStreamMixParameterEx( P(mem<u32>(v11 + 240)), mem<u8>(v11 + 20), mem<u8>(v11 + 21), mem<u8>(v11 + 22), 0, 0);
        sndStreamFrq(P(mem<u32>(v11 + 240)), mem<u16>(mem<u32>(v11 + 16) + 128));
        sndStreamADPCMParameter(P(mem<u32>(v11 + 240)), P((u16*)(mem<u32>(v11 + 16) + 140)));
        sndStreamARAMUpdate(P(mem<u32>(v11 + 240)), 0, P(mem<u32>(v11 + 280) >> 1), 0, 0);
        if ( sndStreamActivate(P(mem<u32>(v11 + 240))) )
        {
          mem<u8>(v11) = 4;
          result = smgrStreamData(v11);
          v12 = 1;
        }
        else
        {
          mem<u8>(v11) = 0;
          DVDClose(P((DVDFileInfo *)(v11 + 120)));
          result = DVDClose(P((DVDFileInfo *)(v11 + 180)));
          v12 = 0;
        }
        if ( !v12 )
          mem<u32>(reinterpret_cast<u8*>(v6) + 12) = 0;
      }
    }
    if ( !v6[285] )
    {
      sndStreamMixParameterEx( P(mem<u32>(reinterpret_cast<u8*>(v6) + 240)), (u8)v6[20], (u8)v6[21], (u8)v6[22], 0, 0);
      sndStreamFrq(P(mem<u32>(reinterpret_cast<u8*>(v6) + 240)), mem<u16>(mem<u32>(reinterpret_cast<u8*>(v6) + 16) + 128));
      sndStreamADPCMParameter(P(mem<u32>(reinterpret_cast<u8*>(v6) + 240)), P((u16*)(mem<u32>(reinterpret_cast<u8*>(v6) + 16) + 140)));
      sndStreamARAMUpdate(P(mem<u32>(reinterpret_cast<u8*>(v6) + 240)), 0, P(mem<u32>(reinterpret_cast<u8*>(v6) + 280) >> 1), 0, 0);
      if ( sndStreamActivate(P(mem<u32>(reinterpret_cast<u8*>(v6) + 240))) )
      {
        *v6 = 4;
        result = smgrStreamData((s32)v6);
        v13 = 1;
      }
      else
      {
        *v6 = 0;
        DVDClose(P((DVDFileInfo *)v6 + 2));
        result = DVDClose(P((DVDFileInfo *)v6 + 3));
        v13 = 0;
      }
      if ( !v13 )
      {
        v14 = mem<u32>(reinterpret_cast<u8*>(v6) + 8);
        if ( v14 )
          mem<u32>(v14 + 12) = 0;
        result = mem<u32>(reinterpret_cast<u8*>(v6) + 12);
        if ( result )
          mem<u32>(result + 8) = 0;
      }
    }
  }
LABEL_54:
  mem<u32>(reinterpret_cast<u8*>(v6) + 300) = 0;
  return result;
}

// 80231BCC smgrStreamUpdateHandler
u32 smgrStreamUpdateHandler(s32 a1, u32 a2, s32 a3, s32 a4, s32 a5) {
    s32 v9 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    u32 v15 = 0;

  if ( mem<s32>(gc<u8>(0x805A4E28))++ == 0 )
  {
    mem<u64>(gc<u8>(0x805AC4E0)) = OSGetTime();
    mem<s32>(gc<u8>(0x805A4E24)) = P(OSDisableInterrupts());
  }
  mem<u32>(a5 + 304) = P(a2);
  mem<u32>(a5 + 308) = P(a4);
  v9 = mem<s32>(gc<u8>(0x805A4E28));
  if ( mem<s32>(gc<u8>(0x805A4E28)) )
  {
    --mem<s32>(gc<u8>(0x805A4E28));
    if ( v9 == 1 )
    {
      OSRestoreInterrupts(mem<s32>(gc<u8>(0x805A4E24)));
      OSGetTime();
    }
  }
  if ( mem<u32>(a5 + 292) )
  {
    sndStreamDeactivate(P(mem<u32>(a5 + 240)));
    if ( mem<u32>(a5 + 324) )
    {
      mem<u32>(a5 + 328) = 1;
    }
    else
    {
      DVDClose(P((DVDFileInfo *)(a5 + 120)));
      DVDClose(P((DVDFileInfo *)(a5 + 180)));
      mem<u8>(a5) = 0;
      if ( mem<u8>(a5 + 376) == 1 )
        mem<u8>(a5 + 376) = 2;
      if ( !mem<s32>(gc<u8>(0x805A4E28))++ )
      {
        mem<u64>(gc<u8>(0x805AC4E0)) = OSGetTime();
        mem<s32>(gc<u8>(0x805A4E24)) = P(OSDisableInterrupts());
      }
      v11 = mem<u32>(a5 + 4);
      if ( v11 == mem<s32>(gc<u8>(0x805A4824)) )
      {
        v12 = 0;
      }
      else if ( v11 == mem<s32>(gc<u8>(0x805A49A4)) )
      {
        v12 = 1;
      }
      else if ( v11 == mem<s32>(gc<u8>(0x805A4B24)) )
      {
        v12 = 2;
      }
      else if ( v11 == mem<s32>(gc<u8>(0x805A4CA4)) )
      {
        v12 = 3;
      }
      else
      {
        v12 = -1;
      }
      if ( v12 != -1 )
      {
        if ( mem<s32>(gc<u8>(0x803D48D0) + 4 * (0)) != 255 && v12 == mem<s32>(gc<u8>(0x803D48D0) + 4 * (0)) )
        {
          mem<s32>(gc<u8>(0x805A4E2C)) &= ~1u;
          mem<s32>(gc<u8>(0x803D48D0) + 4 * (0)) = 255;
        }
        if ( mem<s32>(gc<u8>(0x803D48D4)) != 255 && v12 == mem<s32>(gc<u8>(0x803D48D4)) )
        {
          mem<s32>(gc<u8>(0x805A4E2C)) &= ~2u;
          mem<s32>(gc<u8>(0x803D48D4)) = 255;
        }
        if ( mem<s32>(gc<u8>(0x803D48E8)) != 255 && (v12 == mem<s32>(gc<u8>(0x803D48E8)) || v12 == mem<s32>(gc<u8>(0x803D48EC))) )
        {
          mem<s32>(gc<u8>(0x805A4E2C)) &= ~4u;
          mem<s32>(gc<u8>(0x803D48EC)) = 255;
          mem<s32>(gc<u8>(0x803D48E8)) = 255;
        }
      }
      v13 = mem<s32>(gc<u8>(0x805A4E28));
      if ( mem<s32>(gc<u8>(0x805A4E28)) )
      {
        --mem<s32>(gc<u8>(0x805A4E28));
        if ( v13 == 1 )
        {
          OSRestoreInterrupts(mem<s32>(gc<u8>(0x805A4E24)));
          OSGetTime();
        }
      }
    }
    return 0;
  }
  else if ( a2 >= mem<u32>(a5 + 280) >> 1 )
  {
    smgrStreamData(a5);
    v15 = mem<u32>(a5 + 280);
    ++mem<u32>(a5 + 264);
    return v15 >> 1;
  }
  else
  {
    return 0;
  }
}

// 80231EB0 smgrStreamData
u32 smgrStreamData(s32 a1) {
    u32 v2 = 0;
    s32 v3 = 0;
    char* v4 = nullptr;
    s32 v5 = 0;
    u32 result = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    char* v10 = nullptr;
    s32 v11 = 0;
    char* v12 = nullptr;
    s32 v13 = 0;
    char* v14 = nullptr;
    s32 v15 = 0;
    char* v16 = nullptr;
    s32 v17 = 0;
    char* v18 = nullptr;
    u32 v19 = 0;
    s32 v20 = 0;
    char* v21 = nullptr;
    s32 v22 = 0;
    char* v23 = nullptr;
    s32 v25 = 0;
    s32 v26 = 0;

  v2 = mem<u32>(a1 + 276) >> 1;
  v3 = v2;
  if ( mem<u8>(a1 + 284) )
    v4 = P((char*)(mem<u32>(a1 + 272) + v2));
  else
    v4 = P(mem<u32>(a1 + 272));
  v5 = mem<u32>(a1 + 16);
  if ( mem<u16>(v5 + 44) == 1 )
  {
    result = mem<u32>(a1 + 256);
    if ( mem<u32>(a1 + 248) + v2 > result )
    {
      v7 = mem<u32>(a1 + 248);
      v8 = result - v7;
      if ( result == v7 )
      {
        mem<u32>(a1 + 248) = P(sndStreamAllocLength(P(mem<u32>(v5 + 48)), 1));
      }
      else if ( mem<u32>(a1 + 296) )
      {
        if ( mem<s32>(gc<u8>(0x805AC4DC)) == 1 )
        {
          v9 = 0;
          v10 = P(P(gc<u8>(0x805A4820)));
          do
          {
            sndStreamMixParameterEx(P(mem<u32>(reinterpret_cast<u8*>(v10) + 240)), 0, (u8)v10[21], (u8)v10[22], 0, 0);
            ++v9;
            v10 += 384;
          }
          while ( v9 < 4 );
          mem<s32>(gc<u8>(0x805AC4DC)) = 0;
        }
        mem<s32>(gc<u8>(0x805AC4D8)) = 1;
      }
      else
      {
        DVDReadAsyncPrio((DVDFileInfo *)(a1 + 180), P(v4), v8, P(mem<u32>(v5 + 132) + mem<u32>(a1 + 248)), nullptr, 2);
        mem<u32>(a1 + 324) = 1;
        mem<u32>(a1 + 248) = P(sndStreamAllocLength(P(mem<u32>(mem<u32>(a1 + 16) + 48)), 1));
        mem<s32>(gc<u8>(0x805AC4D8)) = 0;
      }
      if ( mem<u32>(a1 + 296) )
      {
        if ( mem<s32>(gc<u8>(0x805AC4DC)) == 1 )
        {
          v13 = 0;
          v14 = P(P(gc<u8>(0x805A4820)));
          do
          {
            sndStreamMixParameterEx(P(mem<u32>(reinterpret_cast<u8*>(v14) + 240)), 0, (u8)v14[21], (u8)v14[22], 0, 0);
            ++v13;
            v14 += 384;
          }
          while ( v13 < 4 );
          mem<s32>(gc<u8>(0x805AC4DC)) = 0;
        }
        mem<s32>(gc<u8>(0x805AC4D8)) = 1;
      }
      else
      {
        DVDReadAsyncPrio( (DVDFileInfo *)(a1 + 120), P(&v4[v8]), v2 - v8, P(mem<u32>(mem<u32>(a1 + 16) + 132) + mem<u32>(a1 + 248)), reinterpret_cast<u32>(&smgrDvdCallback), 2);
        mem<u32>(a1 + 300) = 1;
        mem<u32>(a1 + 296) = 1;
        mem<u32>(a1 + 324) = 1;
        mem<u32>(a1 + 248) += v2 - v8;
        if ( !mem<s32>(gc<u8>(0x805AC4DC)) )
        {
          v11 = 0;
          v12 = P(P(gc<u8>(0x805A4820)));
          do
          {
            sndStreamMixParameterEx( P(mem<u32>(reinterpret_cast<u8*>(v12) + 240)), (u8)v12[20], (u8)v12[21], (u8)v12[22], 0, 0);
            ++v11;
            v12 += 384;
          }
          while ( v11 < 4 );
          mem<s32>(gc<u8>(0x805AC4DC)) = 1;
        }
        mem<s32>(gc<u8>(0x805AC4D8)) = 0;
      }
      result = mem<u16>(a1 + 260);
      v3 = 0;
      mem<u16>(a1 + 260) = P(result + 1);
      mem<u32>(a1 + 264) = 0;
    }
    if ( v3 )
    {
      if ( mem<u32>(a1 + 296) )
      {
        if ( mem<s32>(gc<u8>(0x805AC4DC)) == 1 )
        {
          v17 = 0;
          v18 = P(P(gc<u8>(0x805A4820)));
          do
          {
            result = sndStreamMixParameterEx( P(mem<u32>(reinterpret_cast<u8*>(v18) + 240)), 0, (u8)v18[21], (u8)v18[22], 0, 0);
            ++v17;
            v18 += 384;
          }
          while ( v17 < 4 );
          mem<s32>(gc<u8>(0x805AC4DC)) = 0;
        }
        mem<s32>(gc<u8>(0x805AC4D8)) = 1;
      }
      else
      {
        result = DVDReadAsyncPrio( (DVDFileInfo *)(a1 + 120), P(v4), v3, P(mem<u32>(mem<u32>(a1 + 16) + 132) + mem<u32>(a1 + 248)), reinterpret_cast<u32>(&smgrDvdCallback), 2);
        mem<u32>(a1 + 300) = 1;
        mem<u32>(a1 + 296) = 1;
        mem<u32>(a1 + 324) = 1;
        mem<u32>(a1 + 248) += v3;
        if ( !mem<s32>(gc<u8>(0x805AC4DC)) )
        {
          v15 = 0;
          v16 = P(P(gc<u8>(0x805A4820)));
          do
          {
            result = sndStreamMixParameterEx( P(mem<u32>(reinterpret_cast<u8*>(v16) + 240)), (u8)v16[20], (u8)v16[21], (u8)v16[22], 0, 0);
            ++v15;
            v16 += 384;
          }
          while ( v15 < 4 );
          mem<s32>(gc<u8>(0x805AC4DC)) = 1;
        }
        mem<s32>(gc<u8>(0x805AC4D8)) = 0;
      }
    }
  }
  else
  {
    result = mem<u32>(a1 + 256);
    if ( mem<u32>(a1 + 248) + v2 > result )
    {
      if ( result <= mem<u32>(a1 + 248) )
      {
        gc_memset((s32)v4, 0, v2);
        if ( mem<u8>(a1 + 284) )
          v19 = mem<u32>(a1 + 280) >> 1;
        else
          v19 = 0;
        result = sndStreamARAMUpdate(P(mem<u32>(a1 + 240)), v19, P(mem<u32>(a1 + 280) >> 1), 0, 0);
        v3 = 0;
      }
      else
      {
        v3 = result - mem<u32>(a1 + 248);
        result = gc_memset((s32)&v4[v3], 0, v2 - v3);
      }
    }
    if ( v3 )
    {
      if ( mem<u32>(a1 + 296) )
      {
        if ( mem<s32>(gc<u8>(0x805AC4DC)) == 1 )
        {
          v22 = 0;
          v23 = P(P(gc<u8>(0x805A4820)));
          do
          {
            result = sndStreamMixParameterEx( P(mem<u32>(reinterpret_cast<u8*>(v23) + 240)), 0, (u8)v23[21], (u8)v23[22], 0, 0);
            ++v22;
            v23 += 384;
          }
          while ( v22 < 4 );
          mem<s32>(gc<u8>(0x805AC4DC)) = 0;
        }
        mem<s32>(gc<u8>(0x805AC4D8)) = 1;
      }
      else
      {
        result = DVDReadAsyncPrio( (DVDFileInfo *)(a1 + 120), P(v4), v3, P(mem<u32>(mem<u32>(a1 + 16) + 132) + mem<u32>(a1 + 248)), reinterpret_cast<u32>(&smgrDvdCallback), 2);
        mem<u32>(a1 + 300) = 1;
        mem<u32>(a1 + 296) = 1;
        mem<u32>(a1 + 324) = 1;
        mem<u32>(a1 + 248) += v3;
        if ( !mem<s32>(gc<u8>(0x805AC4DC)) )
        {
          v20 = 0;
          v21 = P(P(gc<u8>(0x805A4820)));
          do
          {
            result = sndStreamMixParameterEx( P(mem<u32>(reinterpret_cast<u8*>(v21) + 240)), (u8)v21[20], (u8)v21[21], (u8)v21[22], 0, 0);
            ++v20;
            v21 += 384;
          }
          while ( v20 < 4 );
          mem<s32>(gc<u8>(0x805AC4DC)) = 1;
        }
        mem<s32>(gc<u8>(0x805AC4D8)) = 0;
      }
    }
    else if ( mem<u32>(a1 + 288) )
    {
      mem<u32>(a1 + 288) = 0;
    }
    else
    {
      result = sndStreamDeactivate(P(mem<u32>(a1 + 240)));
      if ( mem<u32>(a1 + 324) )
      {
        mem<u32>(a1 + 328) = 1;
      }
      else
      {
        DVDClose(P((DVDFileInfo *)(a1 + 120)));
        DVDClose(P((DVDFileInfo *)(a1 + 180)));
        mem<u8>(a1) = 0;
        if ( mem<u8>(a1 + 376) == 1 )
          mem<u8>(a1 + 376) = 2;
        if ( mem<s32>(gc<u8>(0x805A4E28))++ == 0 )
        {
          mem<u64>(gc<u8>(0x805AC4E0)) = OSGetTime();
          mem<s32>(gc<u8>(0x805A4E24)) = P(OSDisableInterrupts());
        }
        v25 = mem<u32>(a1 + 4);
        if ( v25 == mem<s32>(gc<u8>(0x805A4824)) )
        {
          v26 = 0;
        }
        else if ( v25 == mem<s32>(gc<u8>(0x805A49A4)) )
        {
          v26 = 1;
        }
        else if ( v25 == mem<s32>(gc<u8>(0x805A4B24)) )
        {
          v26 = 2;
        }
        else if ( v25 == mem<s32>(gc<u8>(0x805A4CA4)) )
        {
          v26 = 3;
        }
        else
        {
          v26 = -1;
        }
        if ( v26 != -1 )
        {
          if ( mem<s32>(gc<u8>(0x803D48D0) + 4 * (0)) != 255 && v26 == mem<s32>(gc<u8>(0x803D48D0) + 4 * (0)) )
          {
            mem<s32>(gc<u8>(0x805A4E2C)) &= ~1u;
            mem<s32>(gc<u8>(0x803D48D0) + 4 * (0)) = 255;
          }
          if ( mem<s32>(gc<u8>(0x803D48D4)) != 255 && v26 == mem<s32>(gc<u8>(0x803D48D4)) )
          {
            mem<s32>(gc<u8>(0x805A4E2C)) &= ~2u;
            mem<s32>(gc<u8>(0x803D48D4)) = 255;
          }
          if ( mem<s32>(gc<u8>(0x803D48E8)) != 255 && (v26 == mem<s32>(gc<u8>(0x803D48E8)) || v26 == mem<s32>(gc<u8>(0x803D48EC))) )
          {
            mem<s32>(gc<u8>(0x805A4E2C)) &= ~4u;
            mem<s32>(gc<u8>(0x803D48EC)) = 255;
            mem<s32>(gc<u8>(0x803D48E8)) = 255;
          }
        }
        result = mem<s32>(gc<u8>(0x805A4E28));
        if ( mem<s32>(gc<u8>(0x805A4E28)) )
        {
          --mem<s32>(gc<u8>(0x805A4E28));
          if ( result == 1 )
          {
            OSRestoreInterrupts(mem<s32>(gc<u8>(0x805A4E24)));
            result = (u64)OSGetTime() >> 32;
          }
        }
      }
    }
  }
  mem<u8>(a1 + 284) ^= 1u;
  return result;
}

// 802325B8 smgrIsActive
u32 smgrIsActive(s32 a1) {
    u32 v1 = 0;
    s32 v4 = 0;
    s32 v5 = 0;

  v1 = 0;
  if ( mem<s32>(gc<u8>(0x805A4E28))++ == 0 )
  {
    mem<u64>(gc<u8>(0x805AC4E0)) = OSGetTime();
    mem<s32>(gc<u8>(0x805A4E24)) = P(OSDisableInterrupts());
  }
  if ( a1 == mem<s32>(gc<u8>(0x805A4824)) )
  {
    v4 = 0;
  }
  else if ( a1 == mem<s32>(gc<u8>(0x805A49A4)) )
  {
    v4 = 1;
  }
  else if ( a1 == mem<s32>(gc<u8>(0x805A4B24)) )
  {
    v4 = 2;
  }
  else if ( a1 == mem<s32>(gc<u8>(0x805A4CA4)) )
  {
    v4 = 3;
  }
  else
  {
    v4 = -1;
  }
  if ( v4 != -1 )
    v1 = (-(u8)mem<u8>(gc<u8>(0x805A4820) + 1 * (384 * v4)) | (u32)(u8)mem<u8>(gc<u8>(0x805A4820) + 1 * (384 * v4))) >> 31;
  v5 = mem<s32>(gc<u8>(0x805A4E28));
  if ( mem<s32>(gc<u8>(0x805A4E28)) )
  {
    --mem<s32>(gc<u8>(0x805A4E28));
    if ( v5 == 1 )
    {
      OSRestoreInterrupts(mem<s32>(gc<u8>(0x805A4E24)));
      OSGetTime();
    }
  }
  return v1;
}

// 802326E8 smgrFree
s32 smgrFree(s32 a1) {
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    char* v6 = nullptr;
    s32 v7 = 0;
    s32 result = 0;

  if ( mem<s32>(gc<u8>(0x805A4E28))++ == 0 )
  {
    mem<u64>(gc<u8>(0x805AC4E0)) = OSGetTime();
    mem<s32>(gc<u8>(0x805A4E24)) = P(OSDisableInterrupts());
  }
  if ( a1 == mem<s32>(gc<u8>(0x805A4824)) )
  {
    v3 = 0;
  }
  else if ( a1 == mem<s32>(gc<u8>(0x805A49A4)) )
  {
    v3 = 1;
  }
  else if ( a1 == mem<s32>(gc<u8>(0x805A4B24)) )
  {
    v3 = 2;
  }
  else if ( a1 == mem<s32>(gc<u8>(0x805A4CA4)) )
  {
    v3 = 3;
  }
  else
  {
    v3 = -1;
  }
  if ( v3 != -1 )
  {
    v4 = 384 * v3;
    if ( mem<u8>(gc<u8>(0x805A4820) + 1 * (384 * v3)) )
    {
      if ( !mem<u32>(gc<u8>(0x805A4820) + 1 * (v4 + 292)) )
      {
        sndStreamMixParameterEx( P(mem<u32>(gc<u8>(0x805A4820) + 1 * (v4 + 240))), 0, (u8)mem<u8>(gc<u8>(0x805A4820) + 1 * (v4 + 21)), 0, 0, 0);
        mem<u32>((gc<u8>(0x805A4944)) + 4 * (96 * v3)) = 1;
        if ( mem<u8>((gc<u8>(0x805A4998)) + 1 * (384 * v3)) == 1 )
          mem<u8>((gc<u8>(0x805A4998)) + 1 * (384 * v3)) = 2;
      }
    }
    if ( mem<s32>(gc<u8>(0x803D48D0) + 4 * (0)) != 255 && v3 == mem<s32>(gc<u8>(0x803D48D0) + 4 * (0)) )
    {
      mem<s32>(gc<u8>(0x805A4E2C)) &= ~1u;
      mem<s32>(gc<u8>(0x803D48D0) + 4 * (0)) = 255;
    }
    if ( mem<s32>(gc<u8>(0x803D48D4)) != 255 && v3 == mem<s32>(gc<u8>(0x803D48D4)) )
    {
      mem<s32>(gc<u8>(0x805A4E2C)) &= ~2u;
      mem<s32>(gc<u8>(0x803D48D4)) = 255;
    }
    if ( mem<s32>(gc<u8>(0x803D48E8)) != 255 )
    {
      if ( v3 == mem<s32>(gc<u8>(0x803D48E8)) || v3 == mem<s32>(gc<u8>(0x803D48EC)) )
      {
        mem<s32>(gc<u8>(0x805A4E2C)) &= ~4u;
        mem<s32>(gc<u8>(0x803D48EC)) = 255;
        mem<s32>(gc<u8>(0x803D48E8)) = 255;
      }
      v5 = mem<u32>((gc<u8>(0x805A4828)) + 4 * (96 * v3));
      if ( v5 )
      {
        if ( mem<u8>(v5) )
        {
          if ( !mem<u32>(v5 + 292) )
          {
            sndStreamMixParameterEx(P(mem<u32>(v5 + 240)), 0, mem<u8>(v5 + 21), 0, 0, 0);
            mem<u32>(v5 + 292) = 1;
            if ( mem<u8>(v5 + 376) == 1 )
              mem<u8>(v5 + 376) = 2;
          }
        }
        mem<u32>(mem<u32>((gc<u8>(0x805A4828)) + 4 * (96 * v3)) + 12) = 0;
      }
      v6 = P((char*)(gc<u8>(0x805A482C)) + v4);
      v7 = mem<u32>(v6);
      if ( mem<u32>(v6) )
      {
        if ( mem<u8>(v7) )
        {
          if ( !mem<u32>(v7 + 292) )
          {
            sndStreamMixParameterEx(P(mem<u32>(v7 + 240)), 0, mem<u8>(v7 + 21), 0, 0, 0);
            mem<u32>(v7 + 292) = 1;
            if ( mem<u8>(v7 + 376) == 1 )
              mem<u8>(v7 + 376) = 2;
          }
        }
        mem<u32>(mem<u32>(v6) + 8) = 0;
      }
    }
  }
  result = mem<s32>(gc<u8>(0x805A4E28));
  if ( mem<s32>(gc<u8>(0x805A4E28)) )
  {
    --mem<s32>(gc<u8>(0x805A4E28));
    if ( result == 1 )
    {
      OSRestoreInterrupts(mem<s32>(gc<u8>(0x805A4E24)));
      return (u64)OSGetTime() >> 32;
    }
  }
  return result;
}

// 80232A20 smgrAllocateStereo
s32 smgrAllocateStereo(s32 a1, s32 a2, char a3, char a4, s32 a5, char a6, s32 a7) {
    BeFrame frame_(96);  // original stack layout
    auto v52 = frame_.ref<u32>(8);
    auto v53 = frame_.ref<u32>(12);
    auto v54 = frame_.ref<f64>(16);
    auto v55 = frame_.ref<f64>(24);
    s32 Free = 0;
    char* v16 = nullptr;
    u32 v17 = 0;
    u32 v18 = 0;
    s32 v19 = 0;
    char* v21 = nullptr;
    u32 v22 = 0;
    u32 v23 = 0;
    s32 v24 = 0;
    char* v26 = nullptr;
    u32 v27 = 0;
    s32 v28 = 0;
    char* v30 = nullptr;
    u32 v31 = 0;
    s32 v32 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    s32* v36 = nullptr;
    u32* v37 = nullptr;
    s32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    char* v41 = nullptr;
    u32* v42 = nullptr;
    s32* v43 = nullptr;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    char* v47 = nullptr;
    char* v48 = nullptr;
    u32 v49 = 0;
    s32 v51 = 0;

  if ( mem<s32>(gc<u8>(0x805A4E28))++ == 0 )
  {
    mem<u64>(gc<u8>(0x805AC4E0)) = OSGetTime();
    mem<s32>(gc<u8>(0x805A4E24)) = P(OSDisableInterrupts());
  }
  Free = getFree(P((frame_ + 8)), P(P(gc<u8>(0x803D48E0) + 4 * (a5))));
  if ( Free != -1 )
  {
    if ( getFree(P((frame_ + 12)), P(P(gc<u8>(0x803D48E0) + 4 * (a5 + 1)))) != -1 )
    {
      mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v52))) + 8) = P(v53);
      mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v53))) + 12) = P(v52);
      if ( mem<s32>(gc<u8>(0x805A2564)) )
      {
        v26 = P(v52);
        mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v52))) + 16) = P(a1);
        v26[20] = a3;
        v26[21] = 0;
        v26[22] = a4;
        mem<u32>(reinterpret_cast<u8*>(v26) + 288) = 1;
        mem<u32>(reinterpret_cast<u8*>(v26) + 292) = 0;
        mem<u32>(reinterpret_cast<u8*>(v26) + 328) = 0;
        mem<u32>(reinterpret_cast<u8*>(v26) + 324) = 1;
        v26[284] = 1;
        if ( mem<u16>(mem<u32>(reinterpret_cast<u8*>(v26) + 16) + 128) == 32000 )
        {
          mem<u32>(reinterpret_cast<u8*>(v26) + 276) = 54912;
          mem<u32>(reinterpret_cast<u8*>(v26) + 280) = P(14 * (mem<u32>(reinterpret_cast<u8*>(v26) + 276) >> 3));
          if ( mem<u32>(reinterpret_cast<u8*>(v26) + 276) > 0xD680u )
            mem<u32>(reinterpret_cast<u8*>(v26) + 276) = 54912;
          v27 = mem<u32>(reinterpret_cast<u8*>(v26) + 276) >> 1;
          mem<u32>(reinterpret_cast<u8*>(v26) + 248) = P(v27);
          mem<u32>(reinterpret_cast<u8*>(v26) + 252) = 0;
          mem<u32>(reinterpret_cast<u8*>(v26) + 256) = P(mem<u32>(mem<u32>(reinterpret_cast<u8*>(v26) + 16) + 136));
          mem<u16>(reinterpret_cast<u8*>(v26) + 260) = 0;
          mem<u32>(reinterpret_cast<u8*>(v26) + 264) = 0;
          v17 = mem<u32>(reinterpret_cast<u8*>(v26) + 256);
          if ( v17 >= v27 )
          {
            v17 = v27;
          }
          else
          {
            v28 = mem<s32>(gc<u8>(0x805A4E28));
            if ( mem<s32>(gc<u8>(0x805A4E28)) )
            {
              --mem<s32>(gc<u8>(0x805A4E28));
              if ( v28 == 1 )
              {
                OSRestoreInterrupts(mem<s32>(gc<u8>(0x805A4E24)));
                OSGetTime();
              }
            }
            gc_memset(P(mem<u32>(reinterpret_cast<u8*>(v26) + 272) + mem<u32>(reinterpret_cast<u8*>(v26) + 256)), 0, v27 - mem<u32>(reinterpret_cast<u8*>(v26) + 256));
            if ( !mem<s32>(gc<u8>(0x805A4E28))++ )
            {
              mem<u64>(gc<u8>(0x805AC4E0)) = OSGetTime();
              mem<s32>(gc<u8>(0x805A4E24)) = P(OSDisableInterrupts());
            }
          }
          *v26 = 2;
        }
        else
        {
          v17 = -1;
        }
        v30 = P(v53);
        mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v53))) + 16) = P(a2);
        v30[20] = a3;
        v30[21] = 127;
        v30[22] = a4;
        mem<u32>(reinterpret_cast<u8*>(v30) + 288) = 1;
        mem<u32>(reinterpret_cast<u8*>(v30) + 292) = 0;
        mem<u32>(reinterpret_cast<u8*>(v30) + 328) = 0;
        mem<u32>(reinterpret_cast<u8*>(v30) + 324) = 1;
        v30[284] = 1;
        if ( mem<u16>(mem<u32>(reinterpret_cast<u8*>(v30) + 16) + 128) == 32000 )
        {
          mem<u32>(reinterpret_cast<u8*>(v30) + 276) = 54912;
          mem<u32>(reinterpret_cast<u8*>(v30) + 280) = P(14 * (mem<u32>(reinterpret_cast<u8*>(v30) + 276) >> 3));
          if ( mem<u32>(reinterpret_cast<u8*>(v30) + 276) > 0xD680u )
            mem<u32>(reinterpret_cast<u8*>(v30) + 276) = 54912;
          v31 = mem<u32>(reinterpret_cast<u8*>(v30) + 276) >> 1;
          mem<u32>(reinterpret_cast<u8*>(v30) + 248) = P(v31);
          mem<u32>(reinterpret_cast<u8*>(v30) + 252) = 0;
          mem<u32>(reinterpret_cast<u8*>(v30) + 256) = P(mem<u32>(mem<u32>(reinterpret_cast<u8*>(v30) + 16) + 136));
          mem<u16>(reinterpret_cast<u8*>(v30) + 260) = 0;
          mem<u32>(reinterpret_cast<u8*>(v30) + 264) = 0;
          v22 = mem<u32>(reinterpret_cast<u8*>(v30) + 256);
          if ( v22 >= v31 )
          {
            v22 = v31;
          }
          else
          {
            v32 = mem<s32>(gc<u8>(0x805A4E28));
            if ( mem<s32>(gc<u8>(0x805A4E28)) )
            {
              --mem<s32>(gc<u8>(0x805A4E28));
              if ( v32 == 1 )
              {
                OSRestoreInterrupts(mem<s32>(gc<u8>(0x805A4E24)));
                OSGetTime();
              }
            }
            gc_memset(P(mem<u32>(reinterpret_cast<u8*>(v30) + 272) + mem<u32>(reinterpret_cast<u8*>(v30) + 256)), 0, v31 - mem<u32>(reinterpret_cast<u8*>(v30) + 256));
            if ( !mem<s32>(gc<u8>(0x805A4E28))++ )
            {
              mem<u64>(gc<u8>(0x805AC4E0)) = OSGetTime();
              mem<s32>(gc<u8>(0x805A4E24)) = P(OSDisableInterrupts());
            }
          }
          *v30 = 2;
        }
        else
        {
          v22 = -1;
        }
      }
      else
      {
        v16 = P(v52);
        mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v52))) + 16) = P(a1);
        v16[20] = a3;
        v16[21] = 64;
        v16[22] = a4;
        mem<u32>(reinterpret_cast<u8*>(v16) + 288) = 1;
        mem<u32>(reinterpret_cast<u8*>(v16) + 292) = 0;
        mem<u32>(reinterpret_cast<u8*>(v16) + 328) = 0;
        mem<u32>(reinterpret_cast<u8*>(v16) + 324) = 1;
        v16[284] = 1;
        if ( mem<u16>(mem<u32>(reinterpret_cast<u8*>(v16) + 16) + 128) == 32000 )
        {
          mem<u32>(reinterpret_cast<u8*>(v16) + 276) = 54912;
          mem<u32>(reinterpret_cast<u8*>(v16) + 280) = P(14 * (mem<u32>(reinterpret_cast<u8*>(v16) + 276) >> 3));
          if ( mem<u32>(reinterpret_cast<u8*>(v16) + 276) > 0xD680u )
            mem<u32>(reinterpret_cast<u8*>(v16) + 276) = 54912;
          v18 = mem<u32>(reinterpret_cast<u8*>(v16) + 276) >> 1;
          mem<u32>(reinterpret_cast<u8*>(v16) + 248) = P(v18);
          mem<u32>(reinterpret_cast<u8*>(v16) + 252) = 0;
          mem<u32>(reinterpret_cast<u8*>(v16) + 256) = P(mem<u32>(mem<u32>(reinterpret_cast<u8*>(v16) + 16) + 136));
          mem<u16>(reinterpret_cast<u8*>(v16) + 260) = 0;
          mem<u32>(reinterpret_cast<u8*>(v16) + 264) = 0;
          v17 = mem<u32>(reinterpret_cast<u8*>(v16) + 256);
          if ( v17 >= v18 )
          {
            v17 = v18;
          }
          else
          {
            v19 = mem<s32>(gc<u8>(0x805A4E28));
            if ( mem<s32>(gc<u8>(0x805A4E28)) )
            {
              --mem<s32>(gc<u8>(0x805A4E28));
              if ( v19 == 1 )
              {
                OSRestoreInterrupts(mem<s32>(gc<u8>(0x805A4E24)));
                OSGetTime();
              }
            }
            gc_memset(P(mem<u32>(reinterpret_cast<u8*>(v16) + 272) + mem<u32>(reinterpret_cast<u8*>(v16) + 256)), 0, v18 - mem<u32>(reinterpret_cast<u8*>(v16) + 256));
            if ( !mem<s32>(gc<u8>(0x805A4E28))++ )
            {
              mem<u64>(gc<u8>(0x805AC4E0)) = OSGetTime();
              mem<s32>(gc<u8>(0x805A4E24)) = P(OSDisableInterrupts());
            }
          }
          *v16 = 2;
        }
        else
        {
          v17 = -1;
        }
        v21 = P(v53);
        mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v53))) + 16) = P(a2);
        v21[20] = a3;
        v21[21] = 64;
        v21[22] = a4;
        mem<u32>(reinterpret_cast<u8*>(v21) + 288) = 1;
        mem<u32>(reinterpret_cast<u8*>(v21) + 292) = 0;
        mem<u32>(reinterpret_cast<u8*>(v21) + 328) = 0;
        mem<u32>(reinterpret_cast<u8*>(v21) + 324) = 1;
        v21[284] = 1;
        if ( mem<u16>(mem<u32>(reinterpret_cast<u8*>(v21) + 16) + 128) == 32000 )
        {
          mem<u32>(reinterpret_cast<u8*>(v21) + 276) = 54912;
          mem<u32>(reinterpret_cast<u8*>(v21) + 280) = P(14 * (mem<u32>(reinterpret_cast<u8*>(v21) + 276) >> 3));
          if ( mem<u32>(reinterpret_cast<u8*>(v21) + 276) > 0xD680u )
            mem<u32>(reinterpret_cast<u8*>(v21) + 276) = 54912;
          v23 = mem<u32>(reinterpret_cast<u8*>(v21) + 276) >> 1;
          mem<u32>(reinterpret_cast<u8*>(v21) + 248) = P(v23);
          mem<u32>(reinterpret_cast<u8*>(v21) + 252) = 0;
          mem<u32>(reinterpret_cast<u8*>(v21) + 256) = P(mem<u32>(mem<u32>(reinterpret_cast<u8*>(v21) + 16) + 136));
          mem<u16>(reinterpret_cast<u8*>(v21) + 260) = 0;
          mem<u32>(reinterpret_cast<u8*>(v21) + 264) = 0;
          v22 = mem<u32>(reinterpret_cast<u8*>(v21) + 256);
          if ( v22 >= v23 )
          {
            v22 = v23;
          }
          else
          {
            v24 = mem<s32>(gc<u8>(0x805A4E28));
            if ( mem<s32>(gc<u8>(0x805A4E28)) )
            {
              --mem<s32>(gc<u8>(0x805A4E28));
              if ( v24 == 1 )
              {
                OSRestoreInterrupts(mem<s32>(gc<u8>(0x805A4E24)));
                OSGetTime();
              }
            }
            gc_memset(P(mem<u32>(reinterpret_cast<u8*>(v21) + 272) + mem<u32>(reinterpret_cast<u8*>(v21) + 256)), 0, v23 - mem<u32>(reinterpret_cast<u8*>(v21) + 256));
            if ( !mem<s32>(gc<u8>(0x805A4E28))++ )
            {
              mem<u64>(gc<u8>(0x805AC4E0)) = OSGetTime();
              mem<s32>(gc<u8>(0x805A4E24)) = P(OSDisableInterrupts());
            }
          }
          *v21 = 2;
        }
        else
        {
          v22 = -1;
        }
      }
      v34 = mem<s32>(gc<u8>(0x805A4E28));
      if ( mem<s32>(gc<u8>(0x805A4E28)) )
      {
        --mem<s32>(gc<u8>(0x805A4E28));
        if ( v34 == 1 )
        {
          OSRestoreInterrupts(mem<s32>(gc<u8>(0x805A4E24)));
          OSGetTime();
        }
      }
      v35 = 224 * a5;
      v36 = P((s32*)(a1 - 4));
      v37 = P(P(gc<u8>(0x805A4E30) + (224 * a5 + 12)));
      v38 = 24;
      do
      {
        v39 = mem<s32>(v36 + (1));
        v36 += 2;
        v40 = mem<s32>(v36);
        mem<u32>(v37 + (1)) = P(v39);
        v37 += 2;
        mem<u32>(v37) = P(v40);
        --v38;
      }
      while ( v38 );
      v41 = P(P(gc<u8>(0x805A4820) + 1 * (v35)));
      v41[1760] = a3;
      v42 = P((u32*)((char*)(gc<u8>(0x805A4F1C)) + v35));
      v43 = P((s32*)(a2 - 4));
      v41[1761] = 0;
      v41[1762] = a4;
      v44 = 24;
      do
      {
        v45 = mem<s32>(v43 + (1));
        v43 += 2;
        v46 = mem<s32>(v43);
        mem<u32>(v42 + (1)) = P(v45);
        v42 += 2;
        mem<u32>(v42) = P(v46);
        --v44;
      }
      while ( v44 );
      v47 = P(v52);
      v48 = P(P(gc<u8>(0x805A4820) + 1 * (v35)));
      v48[1984] = a3;
      v48[1985] = 127;
      v48[1986] = a4;
      v47[285] = a6;
      reinterpret_cast<char*>((u32)(v53))[285] = a6;
      DVDOpen(P(mem<u32>(mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v52))) + 16))), P((DVDFileInfo *)v52 + 2));
      DVDOpen(P(mem<u32>(mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v52))) + 16))), P((DVDFileInfo *)v52 + 3));
      mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v52))) + 244) = P(mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v52))) + 168) + 96);
      DVDOpen(P(mem<u32>(mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v53))) + 16))), P((DVDFileInfo *)v53 + 2));
      DVDOpen(P(mem<u32>(mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v53))) + 16))), P((DVDFileInfo *)v53 + 3));
      mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v53))) + 244) = P(mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v53))) + 168) + 96);
      if ( a7 < 0 )
      {
        v49 = mem<u32>(gc<u8>(0x805A4820) + 1 * (v35 + 1768));
      }
      else
      {
        v54 = mem<u16>(mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v52))) + 16) + 128);
        v55 = a7 ^ 0x80000000;
        v49 = (u32)(8.0 * (((f64)(u32)((u32)(s64)(v54))) / 1000.0 * ((f64)(s32)(((u32)(s64)(v55)) ^ 0x80000000)) / 14.0)) & 0xFFFFFFE0;
      }
      if ( mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v52))) + 296) )
      {
        mem<s32>(gc<u8>(0x805AC4D8)) = 1;
      }
      else
      {
        DVDReadAsyncPrio( (DVDFileInfo *)v52 + 2, P(mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v52))) + 272)), v17, P(mem<u32>(mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v52))) + 16) + 132) + v49), reinterpret_cast<u32>(&smgrDvdCallback), 2);
        mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v52))) + 248) += v49;
        mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v52))) + 300) = 1;
        mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v52))) + 296) = 1;
        mem<s32>(gc<u8>(0x805AC4D8)) = 0;
      }
      if ( mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v53))) + 296) )
      {
        mem<s32>(gc<u8>(0x805AC4D8)) = 1;
      }
      else
      {
        DVDReadAsyncPrio( (DVDFileInfo *)v53 + 2, P(mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v53))) + 272)), v22, P(mem<u32>(mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v53))) + 16) + 132) + v49), reinterpret_cast<u32>(&smgrDvdCallback), 2);
        mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v53))) + 248) += v49;
        mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v53))) + 300) = 1;
        mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v53))) + 296) = 1;
      }
      mem<s32>(gc<u8>(0x805A4E2C)) |= 4u;
      return Free;
    }
    Free = -1;
    mem<u32>((u32)(v52)) = 0;
  }
  v51 = mem<s32>(gc<u8>(0x805A4E28));
  if ( mem<s32>(gc<u8>(0x805A4E28)) )
  {
    --mem<s32>(gc<u8>(0x805A4E28));
    if ( v51 == 1 )
    {
      OSRestoreInterrupts(mem<s32>(gc<u8>(0x805A4E24)));
      OSGetTime();
    }
  }
  return Free;
}

// 802332C0 smgrAllocateMonoral
s32 smgrAllocateMonoral(s32 a1, char a2, char a3, char a4, s32 a5, char a6, s32 a7) {
    BeFrame frame_(80);  // original stack layout
    auto v33 = frame_.ref<u32>(8);
    auto v34 = frame_.ref<f64>(16);
    auto v35 = frame_.ref<f64>(24);
    s32 Free = 0;
    char* v16 = nullptr;
    u32 v17 = 0;
    u32 v18 = 0;
    s32 v19 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32* v23 = nullptr;
    u32* v24 = nullptr;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    char* v28 = nullptr;
    char* v29 = nullptr;
    u32 v30 = 0;
    s32 v32 = 0;

  if ( mem<s32>(gc<u8>(0x805A4E28))++ == 0 )
  {
    mem<u64>(gc<u8>(0x805AC4E0)) = OSGetTime();
    mem<s32>(gc<u8>(0x805A4E24)) = P(OSDisableInterrupts());
  }
  Free = getFree(P((frame_ + 8)), P(P(gc<u8>(0x803D48D0) + 4 * (a5))));
  if ( Free == -1 )
  {
    v32 = mem<s32>(gc<u8>(0x805A4E28));
    if ( mem<s32>(gc<u8>(0x805A4E28)) )
    {
      --mem<s32>(gc<u8>(0x805A4E28));
      if ( v32 == 1 )
      {
        OSRestoreInterrupts(mem<s32>(gc<u8>(0x805A4E24)));
        OSGetTime();
      }
    }
    return -1;
  }
  else
  {
    v16 = P(v33);
    mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v33))) + 16) = P(a1);
    v16[20] = a2;
    v16[21] = a3;
    v16[22] = a4;
    mem<u32>(reinterpret_cast<u8*>(v16) + 288) = 1;
    mem<u32>(reinterpret_cast<u8*>(v16) + 292) = 0;
    mem<u32>(reinterpret_cast<u8*>(v16) + 328) = 0;
    mem<u32>(reinterpret_cast<u8*>(v16) + 324) = 1;
    v16[284] = 1;
    if ( mem<u16>(mem<u32>(reinterpret_cast<u8*>(v16) + 16) + 128) == 32000 )
    {
      mem<u32>(reinterpret_cast<u8*>(v16) + 276) = 54912;
      mem<u32>(reinterpret_cast<u8*>(v16) + 280) = P(14 * (mem<u32>(reinterpret_cast<u8*>(v16) + 276) >> 3));
      if ( mem<u32>(reinterpret_cast<u8*>(v16) + 276) > 0xD680u )
        mem<u32>(reinterpret_cast<u8*>(v16) + 276) = 54912;
      v18 = mem<u32>(reinterpret_cast<u8*>(v16) + 276) >> 1;
      mem<u32>(reinterpret_cast<u8*>(v16) + 248) = P(v18);
      mem<u32>(reinterpret_cast<u8*>(v16) + 252) = 0;
      mem<u32>(reinterpret_cast<u8*>(v16) + 256) = P(mem<u32>(mem<u32>(reinterpret_cast<u8*>(v16) + 16) + 136));
      mem<u16>(reinterpret_cast<u8*>(v16) + 260) = 0;
      mem<u32>(reinterpret_cast<u8*>(v16) + 264) = 0;
      v17 = mem<u32>(reinterpret_cast<u8*>(v16) + 256);
      if ( v17 >= v18 )
      {
        v17 = v18;
      }
      else
      {
        v19 = mem<s32>(gc<u8>(0x805A4E28));
        if ( mem<s32>(gc<u8>(0x805A4E28)) )
        {
          --mem<s32>(gc<u8>(0x805A4E28));
          if ( v19 == 1 )
          {
            OSRestoreInterrupts(mem<s32>(gc<u8>(0x805A4E24)));
            OSGetTime();
          }
        }
        gc_memset(P(mem<u32>(reinterpret_cast<u8*>(v16) + 272) + mem<u32>(reinterpret_cast<u8*>(v16) + 256)), 0, v18 - mem<u32>(reinterpret_cast<u8*>(v16) + 256));
        if ( !mem<s32>(gc<u8>(0x805A4E28))++ )
        {
          mem<u64>(gc<u8>(0x805AC4E0)) = OSGetTime();
          mem<s32>(gc<u8>(0x805A4E24)) = P(OSDisableInterrupts());
        }
      }
      *v16 = 2;
    }
    else
    {
      v17 = -1;
    }
    v21 = mem<s32>(gc<u8>(0x805A4E28));
    if ( mem<s32>(gc<u8>(0x805A4E28)) )
    {
      --mem<s32>(gc<u8>(0x805A4E28));
      if ( v21 == 1 )
      {
        OSRestoreInterrupts(mem<s32>(gc<u8>(0x805A4E24)));
        OSGetTime();
      }
    }
    v22 = 224 * a5;
    v23 = P((s32*)(a1 - 4));
    v24 = P(P(gc<u8>(0x805A4E30) + (224 * a5 + 12)));
    v25 = 24;
    do
    {
      v26 = mem<s32>(v23 + (1));
      v23 += 2;
      v27 = mem<s32>(v23);
      mem<u32>(v24 + (1)) = P(v26);
      v24 += 2;
      mem<u32>(v24) = P(v27);
      --v25;
    }
    while ( v25 );
    v28 = P(v33);
    v29 = P(P(gc<u8>(0x805A4820) + 1 * (v22)));
    v29[1760] = a2;
    v29[1761] = a3;
    v29[1762] = a4;
    v28[285] = a6;
    DVDOpen(P(mem<u32>(mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v33))) + 16))), P((DVDFileInfo *)v33 + 2));
    DVDOpen(P(mem<u32>(mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v33))) + 16))), P((DVDFileInfo *)v33 + 3));
    mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v33))) + 244) = P(mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v33))) + 168) + 96);
    if ( a7 < 0 )
    {
      v30 = mem<u32>(gc<u8>(0x805A4820) + 1 * (v22 + 1768));
    }
    else
    {
      v34 = mem<u16>(mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v33))) + 16) + 128);
      v35 = a7 ^ 0x80000000;
      v30 = (u32)(8.0 * (((f64)(u32)((u32)(s64)(v34))) / 1000.0 * ((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)) / 14.0)) & 0xFFFFFFE0;
    }
    if ( mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v33))) + 296) )
    {
      mem<s32>(gc<u8>(0x805AC4D8)) = 1;
    }
    else
    {
      DVDReadAsyncPrio( (DVDFileInfo *)v33 + 2, P(mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v33))) + 272)), v17, P(mem<u32>(mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v33))) + 16) + 132) + v30), reinterpret_cast<u32>(&smgrDvdCallback), 2);
      mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v33))) + 248) += v30;
      mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v33))) + 300) = 1;
      mem<u32>(reinterpret_cast<u8*>(static_cast<std::uintptr_t>((u32)(v33))) + 296) = 1;
      mem<s32>(gc<u8>(0x805AC4D8)) = 0;
    }
    if ( a5 == 1 )
    {
      mem<s32>(gc<u8>(0x805A4E2C)) |= 2u;
    }
    else if ( !a5 )
    {
      mem<s32>(gc<u8>(0x805A4E2C)) |= 1u;
    }
    return Free;
  }
}

// 802336AC smgrInit
char* smgrInit() {
    char* a13 = nullptr;
    u32 i = 0;
    s32 v2 = 0;

  a13 = P(P(gc<u8>(0x805A4820)));
  for ( i = 0; i < 4; ++i )
  {
    v2 = mem<s32>(gc<u8>(0x805A4518));
    *a13 = 0;
    mem<u32>(reinterpret_cast<u8*>(a13) + 272) = P(snd_heap_alloc(v2, 0xD680u));
    mem<u32>(reinterpret_cast<u8*>(a13) + 276) = 54912;
    mem<u32>(reinterpret_cast<u8*>(a13) + 280) = 96096;
    mem<u32>(reinterpret_cast<u8*>(a13) + 240) = P(sndStreamAllocEx( 255, P(mem<u32>(reinterpret_cast<u8*>(a13) + 272)), P(mem<u32>(reinterpret_cast<u8*>(a13) + 280)), 32000, 0, 64, 0, 0, 0, 0, 196609, (s32)reinterpret_cast<u32>(&smgrStreamUpdateHandler), (s32)a13, 0));
    a13 += 384;
  }
  mem<s32>(gc<u8>(0x805A4E20)) = 0;
  mem<s32>(gc<u8>(0x805A4E28)) = 0;
  mem<s32>(gc<u8>(0x805A4E2C)) = 0;
  return P(gc<u8>(0x805A4820));
}

// 8023378C getFree
s32 getFree(u32* a1, u32* a2) {
    s32 v2 = 0;
    char* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    char* v9 = nullptr;

  v2 = 0;
  v3 = P(P(gc<u8>(0x805A4820)));
  v4 = 4;
  while ( *v3 )
  {
    v3 += 384;
    ++v2;
    if ( !--v4 )
      return -1;
  }
  do
  {
    v5 = mem<s32>(gc<u8>(0x805A4E20));
    v6 = mem<s32>(gc<u8>(0x805A4E20)) + 1;
    v7 = mem<s32>(gc<u8>(0x805A4E20))++;
    if ( v5 == -1 )
    {
      v7 = v6;
      mem<s32>(gc<u8>(0x805A4E20)) = P(v6 + 1);
    }
    v8 = 0;
    if ( !mem<u8>(gc<u8>(0x805A4820) + 1 * (0)) || v7 != mem<s32>(gc<u8>(0x805A4824)) )
    {
      v8 = 1;
      if ( !mem<u8>(gc<u8>(0x805A49A0)) || v7 != mem<s32>(gc<u8>(0x805A49A4)) )
      {
        v8 = 2;
        if ( !mem<u8>(gc<u8>(0x805A4B20)) || v7 != mem<s32>(gc<u8>(0x805A4B24)) )
        {
          v8 = 3;
          if ( !mem<u8>(gc<u8>(0x805A4CA0)) || v7 != mem<s32>(gc<u8>(0x805A4CA4)) )
            v8 = 4;
        }
      }
    }
  }
  while ( v8 != 4 );
  v9 = P(P(gc<u8>(0x805A4820) + 1 * (384 * v2)));
  *v9 = 1;
  mem<u32>(reinterpret_cast<u8*>(v9) + 4) = P(v7);
  mem<u32>(reinterpret_cast<u8*>(v9) + 8) = 0;
  mem<u32>(reinterpret_cast<u8*>(v9) + 12) = 0;
  mem<u32>(reinterpret_cast<u8*>(v9) + 296) = 0;
  mem<u32>(reinterpret_cast<u8*>(v9) + 300) = 0;
  mem<u32>(reinterpret_cast<u8*>(v9) + 304) = 0;
  mem<u32>(reinterpret_cast<u8*>(v9) + 308) = 0;
  mem<u32>(reinterpret_cast<u8*>(v9) + 312) = 0;
  mem<u32>(reinterpret_cast<u8*>(v9) + 316) = 0;
  v9[320] = 0;
  v9[376] = 0;
  mem<u32>(reinterpret_cast<u8*>(v9) + 380) = 0;
  mem<u32>(a1) = P(v9);
  mem<u32>(a2) = P(v2);
  return v7;
}

// 802338D4 GetSdtInfo
u8* GetSdtInfo(u8* a1, s32 a2, u32* a3, s32* a4) {
    BeFrame frame_(64);  // original stack layout
    auto v22 = frame_.ref<s16>(8);
    auto v23 = frame_.ref<s16>(10);
    auto v24 = frame_.ref<s16>(12);
    auto v25 = frame_.ref<char>(14);
    auto v26 = frame_.ref<char>(15);
    auto v27 = frame_.ref<char>(16);
    auto v28 = frame_.ref<u8>(17);
    auto v29 = frame_.ref<u8>(18);
    auto v30 = frame_.ref<char>(20);
    auto v31 = frame_.ref<u8>(21);
    auto v32 = frame_.ref<u8>(22);
    u8* v4 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u8* i = nullptr;
    s32 v16 = 0;
    s32 j = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;

  v4 = P(a1);
  if ( a1 )
  {
    v8 = 0;
    v9 = 0;
    v10 = 0;
    while ( v8 < a2 )
    {
      for ( i = &v4[v10]; ; i += 16 )
      {
        gc_memset((s32)(frame_ + 8), 0, 0x12u);
        if ( *i != 2 )
        {
          if ( *i >= 2u )
          {
            if ( *i < 4u )
            {
              v22 = (i[3] << 8) | i[2];
              v23 = (i[5] << 8) | i[4];
            }
          }
          else if ( *i )
          {
            v23 = set_hibyte(v23, i[1]);
            v11 = i[2];
            v26 = v11 & 0x7F;
            v22 |= (v11 >> 7) & 1;
            v12 = i[3];
            v25 = v12 & 0x1F;
            v22 |= (v12 >> 5) & 4 | (v12 >> 3) & 8 | v12 & 0x20;
            v13 = i[4];
            v27 = v13 & 0x7F;
            v22 |= (v13 >> 6) & 2;
            v28 = i[5];
            v29 = i[6];
            v14 = i[7];
            v30 = v14 & 0x3F;
            v22 |= (v14 >> 3) & 0x10;
            v24 = (i[9] << 8) | i[8];
            v31 = i[10];
            v32 = i[11];
          }
        }
        if ( (v22 & 4) == 0 )
          break;
        ++v9;
        v10 += 16;
      }
      ++v9;
      v10 += 16;
      ++v8;
    }
    v16 = 0;
    for ( j = 1; ; ++j )
    {
      gc_memset((s32)(frame_ + 8), 0, 0x12u);
      a1 = P(&v4[16 * v9 + 16 * v16]);
      if ( *a1 != 2 )
      {
        if ( *a1 >= 2u )
        {
          if ( *a1 < 4u )
          {
            v22 = (a1[3] << 8) | a1[2];
            v23 = (a1[5] << 8) | a1[4];
          }
        }
        else if ( *a1 )
        {
          v23 = set_hibyte(v23, a1[1]);
          v18 = a1[2];
          v26 = v18 & 0x7F;
          v22 |= (v18 >> 7) & 1;
          v19 = a1[3];
          v25 = v19 & 0x1F;
          v22 |= (v19 >> 5) & 4 | (v19 >> 3) & 8 | v19 & 0x20;
          v20 = a1[4];
          v27 = v20 & 0x7F;
          v22 |= (v20 >> 6) & 2;
          v28 = a1[5];
          v29 = a1[6];
          v21 = a1[7];
          v30 = v21 & 0x3F;
          v22 |= (v21 >> 3) & 0x10;
          v24 = (a1[9] << 8) | a1[8];
          v31 = a1[10];
          v32 = a1[11];
        }
      }
      if ( (v22 & 4) == 0 )
        break;
      ++v16;
    }
    mem<u32>(a3) = P(v9);
    mem<s32>(a4) = P(j);
  }
  else
  {
    mem<u32>(a3) = -1;
    mem<s32>(a4) = -1;
  }
  return a1;
}

// 80233C10 CpSetSWVoiceKeyOff
s32 CpSetSWVoiceKeyOff(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    u32 v3 = 0;
    s32 v4 = 0;

  sound_key_off(a1);  // port: replacement sounds
  v1 = 0;
  v2 = 0;
  v3 = a1;
  do
  {
    if ( ((v3 >> v2) & 1) != 0 )
    {
      a1 = (s32)(gc<u8>(0x805A0000));
      v4 = mem<s32>(gc<u8>(0x805A2A60)) + v1;
      if ( (mem<u32>(mem<s32>(gc<u8>(0x805A2A60)) + v1 + 8) & 1) == 1 )
      {
        sndFXKeyOff(P(mem<u32>(v4 + 4)));
        mem<u16>(v4) = -1;
        a1 = 127;
        mem<u32>(v4 + 4) = -1;
        mem<u32>(v4 + 8) = 0;
        mem<u16>(v4 + 16) = 1;
        mem<u8>(v4 + 18) = 0;
        mem<u8>(v4 + 19) = 0;
        mem<u8>(v4 + 20) = 0;
        mem<u8>(v4 + 21) = 0;
        mem<u8>(v4 + 22) = 0;
        mem<u8>(v4 + 23) = 0;
        mem<u16>(v4 + 24) = 0;
        mem<u8>(v4 + 26) = 0;
        mem<u16>(v4 + 28) = 0;
        mem<u8>(v4 + 30) = 127;
        mem<u8>(v4 + 31) = 64;
        mem<u8>(v4 + 32) = 64;
      }
    }
    ++v2;
    v1 += 36;
  }
  while ( v2 < 32 );
  return a1;
}

// 80233CF8 CpSetSWVoiceKeyOn
s32 CpSetSWVoiceKeyOn(s32 a1) {
    BeFrame frame_(64);  // original stack layout
    auto v6 = frame_.array<u8>(8);
    auto v7 = frame_.ref<u32>(12);
    auto v8 = frame_.array<u16>(16);
    auto v9 = frame_.ref<char>(22);
    auto v10 = frame_.ref<s16>(24);
    auto v11 = frame_.ref<char>(26);
    auto v12 = frame_.ref<s16>(28);
    auto v13 = frame_.ref<s16>(30);
    auto v14 = frame_.ref<s16>(32);
    auto v15 = frame_.ref<char>(34);
    s32 v1 = 0;
    s32 v2 = 0;
    u32 v3 = 0;
    s32 v4 = 0;
    u32 v5 = 0;

  v1 = 0;
  v2 = 0;
  v3 = a1;
  do
  {
    if ( ((v3 >> v2) & 1) != 0 )
    {
      a1 = (s32)(gc<u8>(0x805A0000));
      v4 = mem<s32>(gc<u8>(0x805A2A60)) + v1;
      if ( (mem<u32>(mem<s32>(gc<u8>(0x805A2A60)) + v1 + 8) & 1) == 0 )
      {
        v8[0] = 128;
        v8[1] = mem<u16>(v4 + 24);
        v8[2] = 91;
        v9 = mem<u8>(v4 + 22) & 0x7F;
        v10 = 93;
        v11 = mem<u8>(v4 + 23) & 0x7F;
        v12 = 10;
        v5 = mem<u8>(v4 + 20);
        v14 = 131;
        v13 = ((u16)v5 << 7) & 0x3F80;
        v15 = mem<u8>(v4 + 21) & 0x7F;
        v6[0] = 5;
        v7 = P(v8);
        if ( v5 >= 0x7F )
        {
          v6[0] = 4;
          a1 = sndFXStartParaInfo(mem<u16>(v4), mem<u8>(v4 + 19), 255, 0, P(v6));
          mem<u32>(v4 + 4) = P(a1);
          if ( a1 != -1 )
          {
            mem<u32>(v4 + 8) |= 1u;
            goto LABEL_11;
          }
        }
        else
        {
          a1 = sndFXStartParaInfo(mem<u16>(v4), mem<u8>(v4 + 19), 64, 0, P(v6));
          mem<u32>(v4 + 4) = P(a1);
          if ( a1 != -1 )
          {
            mem<u32>(v4 + 8) |= 1u;
            goto LABEL_11;
          }
        }
        mem<u16>(v4) = -1;
        a1 = 127;
        mem<u32>(v4 + 4) = -1;
        mem<u32>(v4 + 8) = 0;
        mem<u16>(v4 + 16) = 1;
        mem<u8>(v4 + 18) = 0;
        mem<u8>(v4 + 19) = 0;
        mem<u8>(v4 + 20) = 0;
        mem<u8>(v4 + 21) = 0;
        mem<u8>(v4 + 22) = 0;
        mem<u8>(v4 + 23) = 0;
        mem<u16>(v4 + 24) = 0;
        mem<u8>(v4 + 26) = 0;
        mem<u16>(v4 + 28) = 0;
        mem<u8>(v4 + 30) = 127;
        mem<u8>(v4 + 31) = 64;
        mem<u8>(v4 + 32) = 64;
      }
    }
LABEL_11:
    ++v2;
    v1 += 36;
  }
  while ( v2 < 32 );
  return a1;
}

// 80233F28 TransrateSEPackToSEREQ
s32 TransrateSEPackToSEREQ(u8* a1, s32 a2) {
    s32 result = 0;

  result = gc_memset(a2, 0, 0x12u);
  if ( *a1 != 2 )
  {
    if ( *a1 >= 2u )
    {
      if ( *a1 < 4u )
      {
        mem<u16>(a2) = (a1[3] << 8) | a1[2];
        result = a1[5];
        mem<u16>(a2 + 2) = P(((u16)result << 8) | a1[4]);
      }
    }
    else if ( *a1 )
    {
      mem<u8>(a2 + 2) = P(a1[1]);
      mem<u16>(a2) |= ((s32)a1[2] >> 7) & 1;
      mem<u8>(a2 + 7) = P(a1[2] & 0x7F);
      mem<u16>(a2) |= ((s32)a1[3] >> 5) & 4;
      mem<u16>(a2) |= ((s32)a1[3] >> 3) & 8;
      mem<u16>(a2) |= a1[3] & 0x20;
      mem<u8>(a2 + 6) = P(a1[3] & 0x1F);
      mem<u16>(a2) |= ((s32)a1[4] >> 6) & 2;
      mem<u8>(a2 + 8) = P(a1[4] & 0x7F);
      mem<u8>(a2 + 9) = P(a1[5]);
      mem<u8>(a2 + 10) = P(a1[6]);
      mem<u8>(a2 + 12) = P(a1[7] & 0x3F);
      mem<u16>(a2) |= ((s32)a1[7] >> 3) & 0x10;
      result = a1[9];
      mem<u16>(a2 + 4) = P(((u16)result << 8) | a1[8]);
      mem<u8>(a2 + 13) = P(a1[10]);
      mem<u8>(a2 + 14) = P(a1[11]);
    }
  }
  return result;
}

// 802340AC ClearSlotStatus
s32 ClearSlotStatus(s32 a1) {
  mem<u16>(a1) = -1;
  mem<u32>(a1 + 4) = -1;
  mem<u32>(a1 + 8) = 0;
  mem<u8>(a1 + 16) = 0;
  mem<u8>(a1 + 17) = 1;
  mem<u8>(a1 + 18) = 0;
  mem<u8>(a1 + 19) = 0;
  mem<u8>(a1 + 20) = 0;
  mem<u8>(a1 + 21) = 0;
  mem<u8>(a1 + 22) = 0;
  mem<u8>(a1 + 23) = 0;
  mem<u16>(a1 + 24) = 0;
  mem<u8>(a1 + 26) = 0;
  mem<u16>(a1 + 28) = 0;
  mem<u8>(a1 + 30) = 127;
  mem<u8>(a1 + 31) = 64;
  mem<u8>(a1 + 32) = 64;
  return a1;
}

// 80234110 Sound_OutputMode
s32* Sound_OutputMode(s16 a1) {
  mem<s32>(gc<u8>(0x805A2B9C)) = P(a1);
  return CpCall_SndDriver(3473408, (s32)(gc<u8>(0x805A2B94)));
}

// 80234144 Serch_PushARAM
s32 Serch_PushARAM() {
  return (u8)mem<u8>(gc<u8>(0x805A2568));
}

// 80234154 Stream_Span_Check_Stereo
s32 Stream_Span_Check_Stereo() {
  mem<s32>(gc<u8>(0x805A2BA0)) = 0;
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BA8)) = 0;
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 0;
  mem<s32>(gc<u8>(0x805A2B9C)) = 2;
  return (u8)mem<s32>(CpCall_SndDriver(3997696, (s32)(gc<u8>(0x805A2B94))));
}

// 802341B4 Stream_Pan_Check_Stereo
s32 Stream_Pan_Check_Stereo() {
  mem<s32>(gc<u8>(0x805A2BA0)) = 0;
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BA8)) = 0;
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 0;
  mem<s32>(gc<u8>(0x805A2B9C)) = 2;
  return byte2(mem<s32>(CpCall_SndDriver(3997696, (s32)(gc<u8>(0x805A2B94)))));
}

// 80234218 Stream_Vol_Check_Stereo
s32 Stream_Vol_Check_Stereo() {
  mem<s32>(gc<u8>(0x805A2BA0)) = 0;
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BA8)) = 0;
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 0;
  mem<s32>(gc<u8>(0x805A2B9C)) = 2;
  return (s16)hiword(mem<s32>(CpCall_SndDriver(3997696, (s32)(gc<u8>(0x805A2B94)))));
}

// 8023427C Stream_Vol_Check
s32 Stream_Vol_Check(s16 a1) {
  mem<s32>(gc<u8>(0x805A2BA0)) = 0;
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BA8)) = 0;
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 0;
  mem<s32>(gc<u8>(0x805A2B9C)) = P(a1);
  return (s16)hiword(mem<s32>(CpCall_SndDriver(3997696, (s32)(gc<u8>(0x805A2B94)))));
}

// 802342E0 Stream_Vol_Mono
s32* Stream_Vol_Mono(s32* a1) {
  mem<s32>(gc<u8>(0x805A2B9C)) = 0;
  mem<s32>(gc<u8>(0x805A2BA0)) = 0;
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BA8)) = 0;
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 0;
  if ( mem<s16>(gc<u8>(0x805AC4F8)) < 0 )
  {
    if ( mem<s16>(gc<u8>(0x805AC4F6)) >= 0 )
    {
      mem<s32>(gc<u8>(0x805A2B9C)) = 1;
      mem<s32>(gc<u8>(0x805A2BA0)) = P(((s16)a1 << 8) | 0xFF00FF);
      return CpCall_SndDriver(2686976, (s32)(gc<u8>(0x805A2B94)));
    }
  }
  else
  {
    mem<s32>(gc<u8>(0x805A2B9C)) = 0;
    mem<s32>(gc<u8>(0x805A2BA0)) = P(((s16)a1 << 8) | 0xFF00FF);
    return CpCall_SndDriver(2686976, (s32)(gc<u8>(0x805A2B94)));
  }
  return a1;
}

// 80234388 Stream_Vol_Stereo
s32* Stream_Vol_Stereo(s32* a1) {
  if ( mem<s16>(gc<u8>(0x805AC4FA)) >= 0 )
  {
    mem<s32>(gc<u8>(0x805A2BA4)) = 0;
    mem<s32>(gc<u8>(0x805A2BA8)) = 0;
    mem<s32>(gc<u8>(0x805A2BAC)) = 0;
    mem<s32>(gc<u8>(0x805A2BB0)) = 0;
    mem<s32>(gc<u8>(0x805A2BB4)) = 0;
    mem<s32>(gc<u8>(0x805A2BB8)) = 0;
    mem<s32>(gc<u8>(0x805A2B9C)) = 2;
    mem<s32>(gc<u8>(0x805A2BA0)) = P(((s16)a1 << 8) | 0xFF00FF);
    return CpCall_SndDriver(2686976, (s32)(gc<u8>(0x805A2B94)));
  }
  return a1;
}

// 80234400 Stream_Vol_All
s32* Stream_Vol_All(s16 a1) {
    f64 v2 = 0;

  v2 = a1 ^ 0x80000000;
  mem<s32>(gc<u8>(0x805A2B9C)) = 2;
  mem<s32>(gc<u8>(0x805A2BA0)) = P(((s16)(s32)(f32)(0.8f * (f32)((f64)(s32)(((u32)(s64)(v2)) ^ 0x80000000))) << 8) | 0xFF00FF);
  return CpCall_SndDriver(2686976, (s32)(gc<u8>(0x805A2B94)));
}

// 8023447C Stream_Check
s32 Stream_Check(s16 a1) {
  mem<s32>(gc<u8>(0x805A2BA0)) = 0;
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BA8)) = 0;
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 0;
  mem<s32>(gc<u8>(0x805A2B9C)) = P(a1);
  return mem<s32>(CpCall_SndDriver(3735552, (s32)(gc<u8>(0x805A2B94))));
}

// 802344D8 Stream_Stop_All
s32* Stream_Stop_All() {
  G<s32>(0x805AC4EC) = 0;
  if ( mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) )
  {
    mem<s32>(gc<u8>(0x805A2BA0)) = 0;
    mem<s32>(gc<u8>(0x805A2BA4)) = 0;
    mem<s32>(gc<u8>(0x805A2BA8)) = 0;
    mem<s32>(gc<u8>(0x805A2BAC)) = 0;
    mem<s32>(gc<u8>(0x805A2BB0)) = 0;
    mem<s32>(gc<u8>(0x805A2BB4)) = 0;
    mem<s32>(gc<u8>(0x805A2BB8)) = 0;
    mem<s32>(gc<u8>(0x805A2B9C)) = 0;
    CpCall_SndDriver(2621440, (s32)(gc<u8>(0x805A2B94)));
    while ( 1 )
    {
      mem<s32>(gc<u8>(0x805A2BA0)) = 0;
      mem<s32>(gc<u8>(0x805A2BA4)) = 0;
      mem<s32>(gc<u8>(0x805A2BA8)) = 0;
      mem<s32>(gc<u8>(0x805A2BAC)) = 0;
      mem<s32>(gc<u8>(0x805A2BB0)) = 0;
      mem<s32>(gc<u8>(0x805A2BB4)) = 0;
      mem<s32>(gc<u8>(0x805A2BB8)) = 0;
      mem<s32>(gc<u8>(0x805A2B9C)) = 0;
      if ( !mem<s32>(CpCall_SndDriver(3735552, (s32)(gc<u8>(0x805A2B94)))) )
        break;
      VIWaitForRetrace();
      VIWaitForRetrace();
    }
    mem<s16>(gc<u8>(0x805AC4F8)) = -1;
  }
  G<s32>(0x805AC4EC) = 0;
  if ( mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) )
  {
    mem<s32>(gc<u8>(0x805A2BA0)) = 0;
    mem<s32>(gc<u8>(0x805A2BA4)) = 0;
    mem<s32>(gc<u8>(0x805A2BA8)) = 0;
    mem<s32>(gc<u8>(0x805A2BAC)) = 0;
    mem<s32>(gc<u8>(0x805A2BB0)) = 0;
    mem<s32>(gc<u8>(0x805A2BB4)) = 0;
    mem<s32>(gc<u8>(0x805A2BB8)) = 0;
    mem<s32>(gc<u8>(0x805A2B9C)) = 1;
    CpCall_SndDriver(2621440, (s32)(gc<u8>(0x805A2B94)));
    while ( 1 )
    {
      mem<s32>(gc<u8>(0x805A2BA0)) = 0;
      mem<s32>(gc<u8>(0x805A2BA4)) = 0;
      mem<s32>(gc<u8>(0x805A2BA8)) = 0;
      mem<s32>(gc<u8>(0x805A2BAC)) = 0;
      mem<s32>(gc<u8>(0x805A2BB0)) = 0;
      mem<s32>(gc<u8>(0x805A2BB4)) = 0;
      mem<s32>(gc<u8>(0x805A2BB8)) = 0;
      mem<s32>(gc<u8>(0x805A2B9C)) = 1;
      if ( !mem<s32>(CpCall_SndDriver(3735552, (s32)(gc<u8>(0x805A2B94)))) )
        break;
      VIWaitForRetrace();
      VIWaitForRetrace();
    }
    mem<s16>(gc<u8>(0x805AC4F6)) = -1;
    G<s32>(0x805AC4EC) = P(mem<s32>(gc<u8>(0x804A2060) + 4 * (0)));
  }
  mem<s32>(gc<u8>(0x805A2BA0)) = 0;
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BA8)) = 0;
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 0;
  mem<s32>(gc<u8>(0x805A2B9C)) = 2;
  CpCall_SndDriver(2621440, (s32)(gc<u8>(0x805A2B94)));
  while ( 1 )
  {
    mem<s32>(gc<u8>(0x805A2BA0)) = 0;
    mem<s32>(gc<u8>(0x805A2BA4)) = 0;
    mem<s32>(gc<u8>(0x805A2BA8)) = 0;
    mem<s32>(gc<u8>(0x805A2BAC)) = 0;
    mem<s32>(gc<u8>(0x805A2BB0)) = 0;
    mem<s32>(gc<u8>(0x805A2BB4)) = 0;
    mem<s32>(gc<u8>(0x805A2BB8)) = 0;
    mem<s32>(gc<u8>(0x805A2B9C)) = 2;
    if ( !mem<s32>(CpCall_SndDriver(3735552, (s32)(gc<u8>(0x805A2B94)))) )
      break;
    VIWaitForRetrace();
    VIWaitForRetrace();
    VIWaitForRetrace();
  }
  mem<s16>(gc<u8>(0x805AC4FA)) = -1;
  G<s16>(0x805AC4F0) = 0;
  CpCall_SndDriver(3932160, 0);
  return CpCall_SndDriver(3932160, 0);
}

// 80234744 Stream_Stop_Mono
s32 Stream_Stop_Mono(s32 a1) {
    s16 v1 = 0;
    s32 v2 = 0;

  v1 = a1;
  v2 = a1 & ~(~(((s16)a1 - 2) | (2 - (s16)a1)) >> 31);
  if ( G<s32>(0x805AC4EC) == mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) && (s16)a1 != 2 )
    return 1;
  mem<s32>(gc<u8>(0x805A2BA0)) = 0;
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BA8)) = 0;
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 0;
  mem<s32>(gc<u8>(0x805A2B9C)) = P((s16)v2);
  CpCall_SndDriver(2621440, (s32)(gc<u8>(0x805A2B94)));
  while ( 1 )
  {
    mem<s32>(gc<u8>(0x805A2BA0)) = 0;
    mem<s32>(gc<u8>(0x805A2BA4)) = 0;
    mem<s32>(gc<u8>(0x805A2BA8)) = 0;
    mem<s32>(gc<u8>(0x805A2BAC)) = 0;
    mem<s32>(gc<u8>(0x805A2BB0)) = 0;
    mem<s32>(gc<u8>(0x805A2BB4)) = 0;
    mem<s32>(gc<u8>(0x805A2BB8)) = 0;
    mem<s32>(gc<u8>(0x805A2B9C)) = P((s16)v2);
    if ( !mem<s32>(CpCall_SndDriver(3735552, (s32)(gc<u8>(0x805A2B94)))) )
      break;
    VIWaitForRetrace();
    VIWaitForRetrace();
  }
  if ( (u16)v2 )
    mem<s16>(gc<u8>(0x805AC4F6)) = -1;
  else
    mem<s16>(gc<u8>(0x805AC4F8)) = -1;
  if ( v1 != 2 )
    G<s32>(0x805AC4EC) = P(mem<s32>(gc<u8>(0x804A2060) + 4 * (0)));
  return 0;
}

// 8023487C Stream_FadeOut_Stereo
s32* Stream_FadeOut_Stereo(s32 a1) {
    s32* result = nullptr;

  music_fade_out();  // port: music shuffle
  mem<s32>(gc<u8>(0x805A2BA0)) = 0;
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BA8)) = 0;
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 0;
  mem<s32>(gc<u8>(0x805A2B9C)) = 2;
  result = P(CpCall_SndDriver(3735552, (s32)(gc<u8>(0x805A2B94))));
  if ( mem<s32>(result) )
  {
    mem<s32>(gc<u8>(0x805A2BA8)) = 0;
    mem<s32>(gc<u8>(0x805A2BAC)) = 0;
    mem<s32>(gc<u8>(0x805A2BB0)) = 0;
    mem<s32>(gc<u8>(0x805A2BB4)) = 0;
    mem<s32>(gc<u8>(0x805A2BB8)) = 0;
    mem<s32>(gc<u8>(0x805A2B9C)) = 2;
    mem<s32>(gc<u8>(0x805A2BA0)) = 2;
    mem<s32>(gc<u8>(0x805A2BA4)) = P(a1);
    return CpCall_SndDriver(3080192, (s32)(gc<u8>(0x805A2B94)));
  }
  return result;
}

// 8023493C Stream_Stop_Stereo
s32 Stream_Stop_Stereo() {
  mem<s32>(gc<u8>(0x805A2BA0)) = 0;
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BA8)) = 0;
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 0;
  mem<s32>(gc<u8>(0x805A2B9C)) = 2;
  CpCall_SndDriver(2621440, (s32)(gc<u8>(0x805A2B94)));
  while ( 1 )
  {
    mem<s32>(gc<u8>(0x805A2BA0)) = 0;
    mem<s32>(gc<u8>(0x805A2BA4)) = 0;
    mem<s32>(gc<u8>(0x805A2BA8)) = 0;
    mem<s32>(gc<u8>(0x805A2BAC)) = 0;
    mem<s32>(gc<u8>(0x805A2BB0)) = 0;
    mem<s32>(gc<u8>(0x805A2BB4)) = 0;
    mem<s32>(gc<u8>(0x805A2BB8)) = 0;
    mem<s32>(gc<u8>(0x805A2B9C)) = 2;
    if ( !mem<s32>(CpCall_SndDriver(3735552, (s32)(gc<u8>(0x805A2B94)))) )
      break;
    VIWaitForRetrace();
    VIWaitForRetrace();
    VIWaitForRetrace();
  }
  mem<s16>(gc<u8>(0x805AC4FA)) = -1;
  G<s16>(0x805AC4F0) = 0;
  return -1;
}

// 80234A24 Stream_Start_Stereo
s32* Stream_Start_Stereo() {
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 0;
  mem<s32>(gc<u8>(0x805A2B9C)) = 2;
  mem<s32>(gc<u8>(0x805A2BA0)) = 4214848;
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BA8)) = 0;
  return CpCall_SndDriver(2555904, (s32)(gc<u8>(0x805A2B94)));
}

// 80234A90 Set_Stream_Status
s16 Set_Stream_Status(s16 a1) {
  if ( a1 >= 0 )
  {
    if ( a1 )
    {
      if ( a1 == 1 )
      {
        mem<s16>(gc<u8>(0x805AC4F6)) = -1;
      }
      else if ( a1 == 2 )
      {
        mem<s16>(gc<u8>(0x805AC4FA)) = -1;
      }
    }
    else
    {
      mem<s16>(gc<u8>(0x805AC4F8)) = -1;
    }
  }
  else
  {
    mem<s16>(gc<u8>(0x805AC4F8)) = -1;
    mem<s16>(gc<u8>(0x805AC4F6)) = -1;
    mem<s16>(gc<u8>(0x805AC4FA)) = -1;
  }
  return a1;
}

// 80234AEC Check_Stream_Status
s32 Check_Stream_Status(s16 a1) {
    s32 result = 0;
    bool v2 = 0;

  if ( !a1 )
    return mem<s16>(gc<u8>(0x805AC4F8));
  v2 = a1 == 1;
  result = mem<s16>(gc<u8>(0x805AC4FA));
  if ( v2 )
    return mem<s16>(gc<u8>(0x805AC4F6));
  return result;
}

// 80234B14 Stream_Load_Start_Stereo
s32* Stream_Load_Start_Stereo(s16 a1) {
    s32 v2 = 0;
    s32* result = nullptr;
    f64 v4 = 0;

  mem<s32>(gc<u8>(0x805A2BA0)) = 0;
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BA8)) = 0;
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 0;
  mem<s32>(gc<u8>(0x805A2B9C)) = 2;
  if ( g_gameMode == 4 )
  {
    v4 = g_bgmVolume ^ 0x80000000;
    v2 = ((s16)(s32)(f32)(0.75f * (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000))) << 8) | (sbyte1(mem<s32>(gc<u8>(0x803D48F0) + 4 * (8 * a1 + 1))) << 16) | shibyte(mem<s32>(gc<u8>(0x803D48F0) + 4 * (8 * a1 + 1)));
  }
  else
  {
    v2 = shibyte(mem<s32>(gc<u8>(0x803D48F0) + 4 * (8 * a1 + 1))) | (sbyte1(mem<s32>(gc<u8>(0x803D48F0) + 4 * (8 * a1 + 1))) << 16) | ((s16)(s32)(f32)((f32)((f64)(s32)(g_bgmVolume)) * (f32)((f32)((f64)(s32)((s16)loword(mem<s32>(gc<u8>(0x803D48F0) + 4 * (8 * a1))))) / 100.0f)) << 8);
  }
  mem<s32>(gc<u8>(0x805A2BA0)) = P(v2);
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BA8)) = 0;
  result = P(CpCall_SndDriver(2555904, (s32)(gc<u8>(0x805A2B94))));
  mem<s16>(gc<u8>(0x805AC4FA)) = P(a1);
  mem<s16>(gc<u8>(0x805AC4F4)) = P(a1);
  G<s16>(0x805AC4F0) = 0;
  return result;
}

// 80234CB8 Stream_Start_Task_Mono
s32* Stream_Start_Task_Mono(s16 a1, s16 a2) {
    s32 v2 = 0;

  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2B9C)) = 0;
  v2 = shibyte(mem<s32>(gc<u8>(0x803D48F0) + 4 * (8 * a1 + 1))) | (sbyte1(mem<s32>(gc<u8>(0x803D48F0) + 4 * (8 * a1 + 1))) << 16) | ((s16)loword(mem<s32>(gc<u8>(0x803D48F0) + 4 * (8 * a1))) << 8);
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 0;
  mem<s32>(gc<u8>(0x805A2B9C)) = P(a2);
  mem<s32>(gc<u8>(0x805A2BA0)) = P(v2);
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BA8)) = 0;
  return CpCall_SndDriver(2555904, (s32)(gc<u8>(0x805A2B94)));
}

// 80234D58 Stream_Load_Task_Wait
bool Stream_Load_Task_Wait(s16 a1) {
  mem<s32>(gc<u8>(0x805A2BA0)) = 0;
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BA8)) = 0;
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 0;
  mem<s32>(gc<u8>(0x805A2B9C)) = P(a1);
  return mem<s32>(CpCall_SndDriver(3866624, (s32)(gc<u8>(0x805A2B94)))) == 0;
}

// 80234DC0 Stream_Load_Task_Stereo
s32 Stream_Load_Task_Stereo(s16 a1) {
    u32* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;

  if ( mem<s16>(gc<u8>(0x805AC4FA)) == a1 && !music_other_file(a1) )  // port: music shuffle
    return -1;
  if ( mem<s16>(gc<u8>(0x805AC4FA)) == -1 )
  {
    if ( G<s16>(0x805AC4F0) )
    {
      return -1;
    }
    else if ( G<s32>(0x805AC4EC) == mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) )
    {
      return -2;
    }
    else
    {
      v2 = P(P(gc<u8>(0x803D48F0) + 4 * (8 * music_file(a1))));  // port: music shuffle
      mem<s32>(gc<u8>(0x805A2B9C)) = 0;
      v3 = mem<u32>(v2 + (2));
      mem<s32>(gc<u8>(0x805A2BA0)) = 0;
      v4 = mem<u32>(v2 + (3));
      G<s16>(0x805AC4F0) = 1;
      mem<s32>(gc<u8>(0x805A2BAC)) = 0;
      mem<s32>(gc<u8>(0x805A2BB0)) = 0;
      mem<s32>(gc<u8>(0x805A2BB4)) = 0;
      mem<s32>(gc<u8>(0x805A2BB8)) = 0;
      mem<s32>(gc<u8>(0x805A2B9C)) = 2;
      mem<s32>(gc<u8>(0x805A2BA0)) = P(v3);
      mem<s32>(gc<u8>(0x805A2BA4)) = P(v4);
      mem<s32>(gc<u8>(0x805A2BA8)) = 1;
      CpCall_SndDriver(2424832, (s32)(gc<u8>(0x805A2B94)));
      G<s32>(0x805AC4EC) = P(mem<s32>(gc<u8>(0x804A2060) + 4 * (0)));
      return 0;
    }
  }
  else
  {
    mem<s32>(gc<u8>(0x805A2BA0)) = 0;
    mem<s32>(gc<u8>(0x805A2BA4)) = 0;
    mem<s32>(gc<u8>(0x805A2BA8)) = 0;
    mem<s32>(gc<u8>(0x805A2BAC)) = 0;
    mem<s32>(gc<u8>(0x805A2BB0)) = 0;
    mem<s32>(gc<u8>(0x805A2BB4)) = 0;
    mem<s32>(gc<u8>(0x805A2BB8)) = 0;
    mem<s32>(gc<u8>(0x805A2B9C)) = 2;
    CpCall_SndDriver(2621440, (s32)(gc<u8>(0x805A2B94)));
    while ( 1 )
    {
      mem<s32>(gc<u8>(0x805A2BA0)) = 0;
      mem<s32>(gc<u8>(0x805A2BA4)) = 0;
      mem<s32>(gc<u8>(0x805A2BA8)) = 0;
      mem<s32>(gc<u8>(0x805A2BAC)) = 0;
      mem<s32>(gc<u8>(0x805A2BB0)) = 0;
      mem<s32>(gc<u8>(0x805A2BB4)) = 0;
      mem<s32>(gc<u8>(0x805A2BB8)) = 0;
      mem<s32>(gc<u8>(0x805A2B9C)) = 2;
      if ( !mem<s32>(CpCall_SndDriver(3735552, (s32)(gc<u8>(0x805A2B94)))) )
        break;
      VIWaitForRetrace();
      VIWaitForRetrace();
      VIWaitForRetrace();
    }
    mem<s16>(gc<u8>(0x805AC4FA)) = -1;
    G<s16>(0x805AC4F0) = 0;
    return -2;
  }
}

// 80234F78 Stream_Load_Task_Mono
s32 Stream_Load_Task_Mono(s16 a1) {
    s32 v2 = 0;
    s32 v3 = 0;

  if ( G<s32>(0x805AC4EC) == mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) && g_gameMode != 4 )
    return -1;
  if ( mem<s16>(gc<u8>(0x805AC4F8)) == -1 )
  {
    mem<s16>(gc<u8>(0x805AC4F8)) = P(a1);
    v2 = 0;
  }
  else
  {
    if ( mem<s16>(gc<u8>(0x805AC4F6)) != -1 )
      return -1;
    mem<s16>(gc<u8>(0x805AC4F6)) = P(a1);
    v2 = 1;
  }
  mem<s32>(gc<u8>(0x805A2B9C)) = 0;
  v3 = mem<s32>(gc<u8>(0x803D48F0) + 4 * (8 * a1 + 2));
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 0;
  mem<s32>(gc<u8>(0x805A2B9C)) = P((s16)v2);
  mem<s32>(gc<u8>(0x805A2BA0)) = P(v3);
  mem<s32>(gc<u8>(0x805A2BA8)) = 1;
  CpCall_SndDriver(2424832, (s32)(gc<u8>(0x805A2B94)));
  G<s32>(0x805AC4EC) = P(mem<s32>(gc<u8>(0x804A2060) + 4 * (0)));
  return v2;
}

// 8023506C Se_Master_Vol
s32* Se_Master_Vol(s16 a1) {
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BA8)) = 0;
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 0;
  mem<s32>(gc<u8>(0x805A2B9C)) = P(a1);
  mem<s32>(gc<u8>(0x805A2BA0)) = 4;
  return CpCall_SndDriver(3276800, (s32)(gc<u8>(0x805A2B94)));
}

// 802350CC Se_Pop
s32 Se_Pop() {
  CpCall_SndDriver(589824, 0);
  return (u8)mem<u8>(gc<u8>(0x805A2568));
}

// 80235100 set_samp
s32* set_samp(s32 a1, s32 a2, u8* a3) {
  mem<s32>(gc<u8>(0x805A2B9C)) = 0;
  mem<s32>(gc<u8>(0x805A2BA0)) = 0;
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BA8)) = 0;
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 0;
  strcpy(P(P(gc<u8>(0x805A2BD4))), P(a3));
  mem<s32>(gc<u8>(0x805A2C5C)) = P(a1);
  mem<s32>(gc<u8>(0x805A2C74)) = P(a2);
  mem<s32>(gc<u8>(0x805A2C64)) = 0;
  mem<s32>(gc<u8>(0x805A2C7C)) = 0;
  mem<s16>(gc<u8>(0x805A2C90)) = P(mem<u16>(mem<s32>(gc<u8>(0x805A2C58)) + 4));
  CpCall_SndDriver((u8)mem<u8>(gc<u8>(0x805A2568)) | 0x60000, (s32)(gc<u8>(0x805A2BD4)));
  mem<s32>(gc<u8>(0x805A2B94)) = P((u8)mem<u8>(gc<u8>(0x805A2568)));
  mem<s32>(gc<u8>(0x805A2B9C)) = 0x4000;
  return CpCall_SndDriver(0x80000, (s32)(gc<u8>(0x805A2B94)));
}

// 802351D8 set_sdt
s32 set_sdt(s32 a1, s32 a2) {
  mem<s32>(gc<u8>(0x805A2C68)) = P(a1);
  mem<s32>(gc<u8>(0x805A2C80)) = P(a2);
  return a1;
}

// 802351EC set_sdir
s32 set_sdir(s32 a1, s32 a2) {
  mem<s32>(gc<u8>(0x805A2C60)) = P(a1);
  mem<s32>(gc<u8>(0x805A2C78)) = P(a2);
  return a1;
}

// 80235200 set_proj
s32 set_proj(s32 a1, s32 a2) {
  mem<s32>(gc<u8>(0x805A2C58)) = P(a1);
  mem<s32>(gc<u8>(0x805A2C70)) = P(a2);
  return a1;
}

// 80235214 set_pool
s32 set_pool(s32 a1, s32 a2) {
  mem<s32>(gc<u8>(0x805A2C54)) = P(a1);
  mem<s32>(gc<u8>(0x805A2C6C)) = P(a2);
  return a1;
}

// 80235228 Se_Off_Grp
s32* Se_Off_Grp(s16 a1) {
  mem<s32>(gc<u8>(0x805A2B9C)) = 0;
  mem<s32>(gc<u8>(0x805A2BA0)) = 0;
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BA8)) = 0;
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 0;
  if ( a1 )
  {
    if ( a1 == 1 )
    {
      mem<s32>(gc<u8>(0x805A2B9C)) = 16711680;
    }
    else if ( a1 == 2 )
    {
      mem<s32>(gc<u8>(0x805A2B9C)) = -16777216;
    }
    else
    {
      mem<s32>(gc<u8>(0x805A2B9C)) = -1;
    }
  }
  else
  {
    mem<s32>(gc<u8>(0x805A2B9C)) = 0xFFFF;
  }
  return CpCall_SndDriver(3801088, (s32)(gc<u8>(0x805A2B94)));
}

// 802352CC Se_Off
s32* Se_Off(s16 a1, s16 a2) {
  mem<s32>(gc<u8>(0x805A2BA0)) = 0;
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BA8)) = 0;
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 0;
  mem<s32>(gc<u8>(0x805A2B94)) = P(a1);
  mem<s32>(gc<u8>(0x805A2B9C)) = P(a2);
  return CpCall_SndDriver(2818048, (s32)(gc<u8>(0x805A2B94)));
}

// 80235330 Se_Change
s32* Se_Change(s32 a1, s16 a2, s16 a3, s16 a4, s16 a5) {
  mem<s32>(gc<u8>(0x805A2B94)) = P(a1);
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 0;
  mem<s32>(gc<u8>(0x805A2B9C)) = P(a2 | 0x200B0000);
  mem<s32>(gc<u8>(0x805A2BA0)) = P(a4 | (a3 << 8));
  mem<s32>(gc<u8>(0x805A2BA4)) = 255;
  mem<s32>(gc<u8>(0x805A2BA8)) = P(a5 << 16);
  return CpCall_SndDriver(2752512, (s32)(gc<u8>(0x805A2B94)));
}

// 802353BC Se_PanChange
s32* Se_PanChange(s32* a1, s16 a2, f32* a3) {
    BeFrame frame_(128);  // original stack layout
    auto v14 = frame_.ref<f32>(8);
    Vec& v15 = *reinterpret_cast<Vec*>(frame_ + 12);
    auto v18 = frame_.ref<s32>(76);
    auto v19 = frame_.array<s32>(80);
    s16 v4 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    s16 v10 = 0;
    s16 v11 = 0;
    s16 v12 = 0;
  float v16[3][4]; // [sp+18h] [-68h] BYREF

  mem<s32>(gc<u8>(0x805A2B9C)) = 0;
  v4 = (s16)a1;
  mem<s32>(gc<u8>(0x805A2BA0)) = 0;
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BA8)) = 0;
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 0;
  if ( a3 )
  {
    v15.x = mem<f32>(a3);
    v15.y = mem<f32>(a3 + (1));
    v6 = (f32)ppc_fmadds((f32)(mem<f32>(a3 + (2)) - g_plZ), (f32)(mem<f32>(a3 + (2)) - g_plZ), (f32)ppc_fmadds((f32)(v15.x - g_plX), (f32)(v15.x - g_plX), (f32)((f32)(v15.y - g_plY) * (f32)(v15.y - g_plY))));
    v15.z = mem<f32>(a3 + (2));
    if ( v6 > 0.0f )
    {
      v7 = __frsqrte(v6);
      v8 = 0.5 * v7 * ppc_fnmsub(v6, (v7 * v7), 3.0);
      v9 = 0.5 * v8 * ppc_fnmsub(v6, (v8 * v8), 3.0);
      v14 = v6 * (0.5 * v9 * ppc_fnmsub(v6, (v9 * v9), 3.0));
      v6 = v14;
    }
    PSMTXIdentity(P((Mtx *)v16));
    PSMTXInverse(P((Mtx *)&G<s32>(0x804A40A0)), P((Mtx *)v16));
    PSMTXMultVec(P((Mtx *)v16), P(&v15), P(&v15));
    mem<s32>(gc<u8>(0x805A2B9C)) = P(a2 | 0x200B0000);
    v18 = (s32)(f32)(64.0f + (f32)(v15.x / 100.0f));
    v19[1] = (s32)(f32)(64.0f + (f32)(v15.z / -100.0f));
    v10 = v18;
    v11 = v19[1];
    if ( v6 < 16129.0f )
    {
      if ( v6 >= 2000.0f )
      {
        v19[1] = (s32)(f32)(127.0f - (f32)((f32)((f32)v6 - 2000.0f) / 127.0f));
        v12 = v19[1];
      }
      else
      {
        v12 = 127;
      }
    }
    else
    {
      mem<s32>(gc<u8>(0x805A2B9C)) = P(a2 | 0x20080000);
      v12 = 0;
      v10 = 64;
      v11 = 0;
    }
    if ( v10 < 0 )
      v10 = 0;
    if ( v10 > 126 )
      v10 = 126;
    if ( v11 < 0 )
      v11 = 0;
    if ( v11 > 126 )
      v11 = 126;
    if ( v12 < 0 )
      v12 = 0;
    if ( v12 > 127 )
      v12 = 127;
    mem<s32>(gc<u8>(0x805A2B94)) = P(v4);
    mem<s32>(gc<u8>(0x805A2BA0)) = P(v10 | (v12 << 8));
    mem<s32>(gc<u8>(0x805A2BA4)) = 255;
    mem<s32>(gc<u8>(0x805A2BA8)) = P(v11 << 16);
    a1 = P(CpCall_SndDriver(2752512, (s32)(gc<u8>(0x805A2B94))));
  }
  return a1;
}

// 80235630 Se_On
void Se_On(s16 a1, s16 a2, f32* a3) {
    BeFrame frame_(128);  // original stack layout
    auto v14 = frame_.ref<f32>(8);
    auto v15 = frame_.ref<s32>(12);
    Vec& v16 = *reinterpret_cast<Vec*>(frame_ + 16);
    auto v19 = frame_.ref<s32>(84);
    auto v20 = frame_.array<s32>(88);
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    s16 v10 = 0;
    s16 v11 = 0;
    s16 v12 = 0;
  float v17[3][4]; // [sp+1Ch] [-64h] BYREF

  if ( !G<s32>(0x805AC4E8) )
    goto LABEL_28;
  mem<s32>(gc<u8>(0x805A2B9C)) = 0;
  mem<s32>(gc<u8>(0x805A2BA0)) = 0;
  mem<s32>(gc<u8>(0x805A2BA4)) = 0;
  mem<s32>(gc<u8>(0x805A2BA8)) = 0;
  mem<s32>(gc<u8>(0x805A2BAC)) = 0;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 0;
  if ( !a3 )
  {
    mem<s32>(gc<u8>(0x805A2B94)) = P(a1);
    mem<s32>(gc<u8>(0x805A2B9C)) = P(a2 | 0x80000000);
    mem<s32>(gc<u8>(0x805A2BA4)) = 255;
    mem<s32>(gc<u8>(0x805A2BAC)) = 0;
    CpCall_SndDriver(2752512, (s32)(gc<u8>(0x805A2B94)));
LABEL_23:
    if ( g_gameMode == 4 && ((u16)(a2 - 37) <= 1u || a2 == 71 || a2 == 72) )
    {
      mem<s32>(gc<u8>(0x805A2BAC)) = 0;
      mem<s32>(gc<u8>(0x805A2BB0)) = 0;
      mem<s32>(gc<u8>(0x805A2BB4)) = 0;
      mem<s32>(gc<u8>(0x805A2BB8)) = 0;
      mem<s32>(gc<u8>(0x805A2B94)) = P(a1);
      mem<s32>(gc<u8>(0x805A2B9C)) = P(a2 | 0x200B0000);
      mem<s32>(gc<u8>(0x805A2BA0)) = 30784;
      mem<s32>(gc<u8>(0x805A2BA4)) = 255;
      mem<s32>(gc<u8>(0x805A2BA8)) = 0x400000;
      CpCall_SndDriver(2752512, (s32)(gc<u8>(0x805A2B94)));
    }
    goto LABEL_28;
  }
  v16.x = mem<f32>(a3);
  v16.y = mem<f32>(a3 + (1));
  v6 = (f32)ppc_fmadds((f32)(mem<f32>(a3 + (2)) - g_plZ), (f32)(mem<f32>(a3 + (2)) - g_plZ), (f32)ppc_fmadds((f32)(v16.x - g_plX), (f32)(v16.x - g_plX), (f32)((f32)(v16.y - g_plY) * (f32)(v16.y - g_plY))));
  v16.z = mem<f32>(a3 + (2));
  if ( v6 > 0.0f )
  {
    v7 = __frsqrte(v6);
    v8 = 0.5 * v7 * ppc_fnmsub(v6, (v7 * v7), 3.0);
    v9 = 0.5 * v8 * ppc_fnmsub(v6, (v8 * v8), 3.0);
    v14 = v6 * (0.5 * v9 * ppc_fnmsub(v6, (v9 * v9), 3.0));
    v6 = v14;
  }
  PSMTXIdentity(P((Mtx *)v17));
  PSMTXInverse(P((Mtx *)&G<s32>(0x804A40A0)), P((Mtx *)v17));
  PSMTXMultVec(P((Mtx *)v17), P(&v16), P(&v16));
  v19 = (s32)(f32)(64.0f + (f32)(v16.x / 100.0f));
  v20[1] = (s32)(f32)(64.0f + (f32)(v16.z / -100.0f));
  v10 = v19;
  v11 = v20[1];
  if ( v6 < 16129.0f )
  {
    if ( v6 >= 2000.0f )
    {
      v20[1] = (s32)(f32)(127.0f - (f32)((f32)((f32)v6 - 2000.0f) / 127.0f));
      v12 = v20[1];
    }
    else
    {
      v12 = 127;
    }
    if ( (v19 & 0x8000u) != 0 )
      v10 = 0;
    if ( v10 > 126 )
      v10 = 126;
    if ( v11 < 0 )
      v11 = 0;
    if ( v11 > 126 )
      v11 = 126;
    if ( v12 < 0 )
      v12 = 0;
    if ( v12 > 127 )
      v12 = 127;
    mem<s32>(gc<u8>(0x805A2B94)) = P(a1);
    mem<s32>(gc<u8>(0x805A2B9C)) = P(a2 | 0xA00B0000);
    mem<s32>(gc<u8>(0x805A2BA0)) = P(v10 | (v12 << 8));
    mem<s32>(gc<u8>(0x805A2BA4)) = 255;
    mem<s32>(gc<u8>(0x805A2BA8)) = P(v11 << 16);
    mem<s32>(gc<u8>(0x805A2BAC)) = P((s32)(frame_ + 12));
    CpCall_SndDriver(2752512, (s32)(gc<u8>(0x805A2B94)));
    goto LABEL_23;
  }
LABEL_28:;
}

// 8023596C SoundInit
s32 SoundInit() {
    BeFrame frame_(32);  // original stack layout
    auto v1 = frame_.ref<char>(8);

  OSInitAlarm();
  mem<s32>(gc<u8>(0x805A2B9C)) = 10;
  mem<s32>(gc<u8>(0x805A2BA0)) = 0x800000;
  mem<s32>(gc<u8>(0x805A2BA4)) = P((s32)(frame_ + 8));
  mem<s32>(gc<u8>(0x805A2BA8)) = 3153952;
  mem<s32>(gc<u8>(0x805A2BAC)) = 1;
  mem<s32>(gc<u8>(0x805A2BB0)) = 0;
  mem<s32>(gc<u8>(0x805A2BB4)) = 0;
  mem<s32>(gc<u8>(0x805A2BB8)) = 1;
  CpCall_SndDriver(0x20000, (s32)(gc<u8>(0x805A2B94)));
  mem<u8>(gc<u8>(0x805A4788)) = 0;
  mem<f32>(gc<u8>(0x805A4794)) = 5.0f;
  mem<f32>(gc<u8>(0x805A479C)) = 0.1f;
  mem<f32>(gc<u8>(0x805A4798)) = 0.6f;
  mem<f32>(gc<u8>(0x805A478C)) = 0.9f;
  mem<f32>(gc<u8>(0x805A47A0)) = 0.0f;
  mem<f32>(gc<u8>(0x805A4790)) = 0.5f;
  mem<s32>(gc<u8>(0x805A45B8)) = 15;
  mem<s32>(gc<u8>(0x805A45BC)) = 0;
  mem<s32>(gc<u8>(0x805A45C0)) = 500;
  mem<s32>(gc<u8>(0x805A2B9C)) = P((s32)reinterpret_cast<u32>(&sndAuxCallbackReverbHI));
  mem<s32>(gc<u8>(0x805A2BA0)) = P((s32)reinterpret_cast<u32>(&sndAuxCallbackChorus));
  mem<s32>(gc<u8>(0x805A2BA4)) = P((s32)(gc<u8>(0x805A45C4)));
  mem<s32>(gc<u8>(0x805A2BA8)) = P((s32)(gc<u8>(0x805A4528)));
  mem<s32>(gc<u8>(0x805A2BAC)) = 100;
  CpCall_SndDriver(2949120, (s32)(gc<u8>(0x805A2B94)));
  CpCall_SndDriver(2359296, 0);
  mem<s32>(gc<u8>(0x805A2B9C)) = 127;
  mem<s32>(gc<u8>(0x805A2BA0)) = 4;
  CpCall_SndDriver(3276800, (s32)(gc<u8>(0x805A2B94)));
  mem<s16>(gc<u8>(0x805AC4FA)) = -1;
  mem<s16>(gc<u8>(0x805AC4F4)) = -1;
  mem<s16>(gc<u8>(0x805AC4F8)) = -1;
  mem<s16>(gc<u8>(0x805AC4F6)) = -1;
  G<s16>(0x805AC4F0) = 0;
  return -1;
}

// 80235AC0 sub_80235AC0
char* sub_80235AC0(s32 a1) {
    char* result = nullptr;
    char v2 = 0;

  result = P((char*)(gc<u8>(0x805A52C0)) + 256 * a1);
  if ( !mem<u32>(reinterpret_cast<u8*>(result) + 32) )
  {
    if ( !result[5] && result[6] == 4 )
    {
      v2 = result[7];
      result = P(mem<u32>(reinterpret_cast<u8*>(result) + 20));
      *result = v2 & 0x3A;
    }
    else
    {
      mem<u32>(reinterpret_cast<u8*>(result) + 32) = 1;
    }
  }
  return result;
}
