#ifndef _MAIN_PROC_H_
#define _MAIN_PROC_H_

#include "common.h"

/* engineStateFlags */
#define ENGINE_MAIN_LOOP_ACTIVE 1
#define ENGINE_60_VBLANKS_ELAPSED 2

extern volatile u8 previousLoopStepsPerCycle;
extern volatile u16 engineStateFlags;
extern volatile u8 drawnFrameCount;
extern volatile u8 retraceCount;
extern volatile u8 loopStepsPerCycle;
extern volatile u8 framebufferCount;
extern volatile u8 previousDrawnFrameCount;
extern volatile u8 currentFramebufferIndex;
extern u16 gMainMapIndex;
extern volatile u8 stepMainLoop;
extern volatile u32 pendingGfxNum;
extern volatile u8 mainLoopUpdateInterval;
extern volatile u8 vblanksPerDraw;
extern volatile u8 vblankCounter;

extern volatile u32 gGraphicsBufferIndex;
extern volatile u8 gfxTaskNo;

extern volatile u8 D_80204B38;
extern volatile u8 D_80222730;
extern volatile u8 D_80237A04;

#endif