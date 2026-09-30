// Native replacements for the Dolphin SDK libraries used by the game
// (os, mtx, vi, pad, dvd, ar/arq). Names follow the SDK.
#pragma once

#include "common/types.h"
#include "platform/gx/gx.h"

struct Vec {
    f32 x, y, z;
};
typedef Vec* VecPtr;
struct Quaternion {
    f32 x, y, z, w;
};

// ---------------------------------------------------------------- mtx
void PSMTXIdentity(Mtx m);
void PSMTXCopy(const Mtx src, Mtx dst);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
u32 PSMTXInverse(const Mtx src, Mtx inv);
u32 PSMTXInvXpose(const Mtx src, Mtx invX);
void PSMTXTranspose(const Mtx src, Mtx xpose);
void PSMTXRotRad(Mtx m, char axis, f32 rad);
void PSMTXRotTrig(Mtx m, char axis, f32 sinA, f32 cosA);
void PSMTXRotAxisRad(Mtx m, const Vec* axis, f32 rad);
void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void PSMTXTransApply(const Mtx src, Mtx dst, f32 x, f32 y, f32 z);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void PSMTXScaleApply(const Mtx src, Mtx dst, f32 x, f32 y, f32 z);
void PSMTXQuat(Mtx m, const Quaternion* q);
void PSMTXMultVec(const Mtx m, const Vec* src, Vec* dst);
void PSMTXMultVecSR(const Mtx m, const Vec* src, Vec* dst);
void PSMTXMultVecArray(const Mtx m, const Vec* src, Vec* dst, u32 count);
void PSMTXMultVecArraySR(const Mtx m, const Vec* src, Vec* dst, u32 count);
void C_MTXLookAt(Mtx m, const Vec* camPos, const Vec* camUp, const Vec* target);
void C_MTXFrustum(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void C_MTXPerspective(Mtx44 m, f32 fovY, f32 aspect, f32 n, f32 f);
void C_MTXOrtho(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void C_MTXLightFrustum(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
void C_MTXLightPerspective(Mtx m, f32 fovY, f32 aspect, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
void C_MTXLightOrtho(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
void PSVECAdd(const Vec* a, const Vec* b, Vec* ab);
void PSVECSubtract(const Vec* a, const Vec* b, Vec* a_b);
void PSVECScale(const Vec* src, Vec* dst, f32 scale);
void PSVECNormalize(const Vec* src, Vec* unit);
f32 PSVECMag(const Vec* v);
f32 PSVECSquareMag(const Vec* v);
f32 PSVECDotProduct(const Vec* a, const Vec* b);
void PSVECCrossProduct(const Vec* a, const Vec* b, Vec* axb);
f32 PSVECDistance(const Vec* a, const Vec* b);
f32 PSVECSquareDistance(const Vec* a, const Vec* b);

// ----------------------------------------------------------------- os
constexpr u32 OS_BUS_CLOCK = 162000000u;
constexpr u32 OS_TIMER_CLOCK = OS_BUS_CLOCK / 4;
typedef s64 OSTime;
typedef u32 OSTick;
struct OSCalendarTime {
    int sec, min, hour, mday, mon, year, wday, yday, msec, usec;
};
void OSInit();
OSTime OSGetTime();
OSTick OSGetTick();
void OSTicksToCalendarTime(OSTime ticks, OSCalendarTime* td);
void OSReport(const char* fmt, ...);
void OSPanic(const char* file, int line, const char* fmt, ...);
int OSDisableInterrupts();
int OSRestoreInterrupts(int level);
u32 OSGetSoundMode();
void OSSetSoundMode(u32 mode);
u32 OSGetLanguage();
u32 OSGetEuRgb60Mode();
void OSSetEuRgb60Mode(u32 on);
u32 OSGetResetButtonState();
void OSResetSystem(int reset, u32 resetCode, int forceMenu);
void* OSAllocFromHeap(int heap, u32 size);
void OSFreeToHeap(int heap, void* ptr);
void DCFlushRange(void*, u32);
void DCStoreRange(void*, u32);
void DCInvalidateRange(void*, u32);

// ----------------------------------------------------------------- vi
void VIInit();
void VIWaitForRetrace();
void VIFlush();
void VISetNextFrameBuffer(void* fb);
void VISetBlack(int black);
void VIConfigure(const void* renderMode);
u32 VIGetRetraceCount();

// ---------------------------------------------------------------- pad
enum : u16 {
    PAD_BUTTON_LEFT = 0x0001,
    PAD_BUTTON_RIGHT = 0x0002,
    PAD_BUTTON_DOWN = 0x0004,
    PAD_BUTTON_UP = 0x0008,
    PAD_TRIGGER_Z = 0x0010,
    PAD_TRIGGER_R = 0x0020,
    PAD_TRIGGER_L = 0x0040,
    PAD_BUTTON_A = 0x0100,
    PAD_BUTTON_B = 0x0200,
    PAD_BUTTON_X = 0x0400,
    PAD_BUTTON_Y = 0x0800,
    PAD_BUTTON_START = 0x1000,
};
struct PADStatus {
    u16 button;
    s8 stickX, stickY;
    s8 substickX, substickY;
    u8 triggerL, triggerR;
    u8 analogA, analogB;
    s8 err;
};
static_assert(sizeof(PADStatus) == 12);
u32 PADInit();
u32 PADRead(PADStatus* status);
void PADClamp(PADStatus* status);
int PADReset(u32 mask);
int PADRecalibrate(u32 mask);
void PADControlMotor(int chan, u32 command);

// ---------------------------------------------------------------- dvd
struct DVDCommandBlock {
    u32 data[12];
};
struct DVDFileInfo;
typedef void (*DVDCallback)(s32 result, DVDFileInfo* fileInfo);
struct DVDFileInfo {
    DVDCommandBlock cb;     // 0x00 (host file index in data[0])
    u32 startAddr;          // 0x30
    u32 length;             // 0x34
    DVDCallback callback;   // 0x38
};
static_assert(sizeof(DVDFileInfo) == 0x3C);
void DVDInit();
int DVDOpen(const char* fileName, DVDFileInfo* fileInfo);
int DVDClose(DVDFileInfo* fileInfo);
int DVDReadAsyncPrio(DVDFileInfo* fileInfo, void* addr, s32 length, s32 offset, DVDCallback callback, s32 prio);
int DVDReadPrio(DVDFileInfo* fileInfo, void* addr, s32 length, s32 offset, s32 prio);
int DVDGetDriveStatus();
int DVDCancelAll();
int DVDCheckDisk();
// Port: completes queued asynchronous reads (called once per retrace).
void dvd_process();

// ------------------------------------------------------------ ar / arq
u32 ARInit(u32* stackIndexAddr, u32 numEntries);
u32 ARAlloc(u32 length);
u32 ARGetSize();
struct ARQRequest;
typedef void (*ARQCallback)(u32 request);
void ARQInit();
void ARQPostRequest(ARQRequest* task, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length,
                    ARQCallback callback);
// Port: host memory backing the 16 MB auxiliary RAM (ARAM addresses are offsets).
u8* aram_base();
