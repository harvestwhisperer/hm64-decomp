#include "common.h"

#include "mainLoop.h"

#include "stdlib.h"

#include "system/audio.h"
#include "system/controller.h"
#include "system/cutscene.h"
#include "system/entity.h"
#include "system/flags.h"
#include "system/globalSprites.h"
#include "system/graphic.h"
#include "system/message.h"
#include "system/numberSprites.h"
#include "system/sprite.h"
#include "system/mapController.h"
#include "system/sceneGraph.h"
#include "system/spriteDMAManager.h"

#include "mainproc.h"

// bss
volatile u16 mainLoopCallbackCurrentIndex;
void (* volatile mainLoopCallbacksTable[MAIN_LOOP_CALLBACK_FUNCTION_TABLE_SIZE])();

void *currentGfxTaskPtr;

volatile u16 mainLoopCallbackInterval;
volatile u16 mainLoopCallbackCountdown;

void waitForStartup(void);
void func_8004DF00(void);
void handleGraphicsUpdate(int pendingGfx);
void updateMainLoopTimer(int pendingGfx);

extern s32 __osSpSetPc(u32 pc);

  
//INCLUDE_ASM("asm/nonmatchings/mainLoop", mainLoop)

void mainLoop(void) {

    stepMainLoop = FALSE;
    engineStateFlags = ENGINE_MAIN_LOOP_ACTIVE;
    
    // wait 60 frames until ENGINE_60_VBLANKS_ELAPSED is set
    waitForStartup();

    // toggle flags
    func_8004DEC8();

    // could be inline setMainLoopCallbackInterval
    mainLoopCallbackInterval = 1;
    mainLoopCallbackCountdown = 0;

    while (TRUE) {

        nuGfxDisplayOn();

        while (engineStateFlags & ENGINE_MAIN_LOOP_ACTIVE) {

            while (stepMainLoop == FALSE);

            if (!mainLoopCallbackCountdown) {

              mainLoopCallbackInterval = 1;

              // handle specific logic depending on game mode/screen
              mainLoopCallbacksTable[mainLoopCallbackCurrentIndex]();

              mainLoopCallbackCountdown = mainLoopCallbackInterval;

            }

            mainLoopCallbackCountdown -= 1;

            // dead code
            if (mainLoopCallbackCountdown) {

            }
            
            resetBitmaps();
            updateAudio(); 
            resetSceneNodeCounter();
            updateCutsceneExecutors();
            updateEntities();
            updateMapController();
            updateMapGraphics();
            updateNumberSprites();
            updateSprites(); 
            dmaSprites(); 
            updateBitmaps(); 
            updateMessageBox(); 
            updateDialogues();

            // no op
            // shelved or debug code
            func_800293B8();
            stepMainLoop = FALSE;

            // unused
            D_80237A04 = retraceCount;
              
            // update RNG seed
            rand();
            
        }
    
        nuGfxDisplayOff();
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/mainLoop", registerMainLoopCallback);

bool registerMainLoopCallback(u16 index, void *(func)()) {

    bool result = FALSE;

    if (index < MAIN_LOOP_CALLBACK_FUNCTION_TABLE_SIZE) {
        if (mainLoopCallbacksTable[index] == NULL) {
            mainLoopCallbacksTable[index] = func;
            result = TRUE;
        }
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/mainLoop", setMainLoopCallbackFunctionIndex);

inline bool setMainLoopCallbackFunctionIndex(u16 index) {
    
    bool result = FALSE;

    if (index < MAIN_LOOP_CALLBACK_FUNCTION_TABLE_SIZE) {

        if (mainLoopCallbacksTable[index]) {
            mainLoopCallbackCurrentIndex = index;
            result = TRUE;
        }
    } 
    
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/mainLoop", func_8002620C);

// unused
void func_8002620C(void) {
    D_80204B38 = 1;
}

//INCLUDE_ASM("asm/nonmatchings/mainLoop", func_80026220);

// unused
void func_80026220(void) {
    D_80204B38 = 0;
}

//INCLUDE_ASM("asm/nonmatchings/mainLoop", setMainLoopCallbackInterval);

// unused
void setMainLoopCallbackInterval(u16 num) {
    mainLoopCallbackInterval = num;
}

void noOpCallback(void) {}

//INCLUDE_ASM("asm/nonmatchings/mainLoop", waitMainLoopSteps);

inline void waitMainLoopSteps(u16 count)
{

  u16 counter = 1;
  u16 currentCount;

  if (count != 0) {
    
    do {
      
      stepMainLoop = FALSE;
      
      while (stepMainLoop == FALSE);

      currentCount = counter;
      counter++;

    } while (currentCount < count);

  }

}

//INCLUDE_ASM("asm/nonmatchings/mainLoop", waitForStartup);

// start up before main loop
void waitForStartup(void)
{

    // first 60 frames
    while (!(engineStateFlags & ENGINE_60_VBLANKS_ELAPSED)) {
        waitMainLoopSteps(1);
    }

}


// gfx retrace funcs

//INCLUDE_ASM("asm/nonmatchings/mainLoop", gfxRetraceCallback);

// NUGfxFunc
u8 gfxRetraceCallback(int pendingGfx) {
  
    pendingGfxNum = pendingGfx;

    engineStateFlags &= ~ENGINE_60_VBLANKS_ELAPSED;
    
    readControllerData();

    handleGraphicsUpdate(pendingGfx);
    updateMainLoopTimer(pendingGfx);
    
    if (vblankCounter > 59) {
        vblankCounter = 0;
        engineStateFlags |= ENGINE_60_VBLANKS_ELAPSED;
    }
    
    // no op
    func_8004DF00();
    
    vblankCounter++;
    retraceCount++;

    // reset to 0 when pendingGfx < 3
    return ++framebufferCount;
    
}

//INCLUDE_ASM("asm/nonmatchings/mainLoop", handleGraphicsUpdate);

void handleGraphicsUpdate(int pendingGfx) {

  if ((vblankCounter % vblanksPerDraw) == 0) {
      
    if (vblankCounter > 59) {

      previousDrawnFrameCount = drawnFrameCount;
      drawnFrameCount = 0;

      // < hz
      if (previousDrawnFrameCount < (60 / vblanksPerDraw)) {
        // unused
        D_80222730 = 2;
      }

    }
      
    if (pendingGfx < 3) { 

      if (stepMainLoop == FALSE) {
        
        drawFrame();

        drawnFrameCount++;

        framebufferCount = 0;
        
      }
    
    }

  }

}

//INCLUDE_ASM("asm/nonmatchings/mainLoop", updateMainLoopTimer);

void updateMainLoopTimer(int pendingGfx) {
    
    if ((vblankCounter % mainLoopUpdateInterval) == 0) {
        
        if (vblankCounter > 59) {

          previousLoopStepsPerCycle = loopStepsPerCycle;
          loopStepsPerCycle = 0;

          // < hz
          if (previousLoopStepsPerCycle < (60 / mainLoopUpdateInterval)) {
            // unused
            D_80222730 = 1;
          }

        }
      
        if (stepMainLoop == FALSE) {

          stepMainLoop = TRUE;

          retraceCount = 0;
          loopStepsPerCycle++;

        }
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/mainLoop", gfxBufferSwap);

void gfxBufferSwap(void *gfxTask) {
    
    currentGfxTaskPtr = gfxTask;
    nuGfxSwapCfb(gfxTask);
    
    // unused
    currentFramebufferIndex = framebufferCount;
    
}

#ifndef _JP
// manual copy of library func
s32 osAfterPreNMI(void) {
    return __osSpSetPc(0);
}
#endif

//INCLUDE_ASM("asm/nonmatchings/mainLoop", gfxPreNMICallback);

void gfxPreNMICallback(void) {
    
    setMainLoopCallbackFunctionIndex(NO_OP);

    nuGfxFuncSet(NULL);
    
#ifdef _JP
    osViSetYScale(1.0f);
#else
    nuGfxTaskAllEndWait();
#endif

    nuGfxDisplayOff();

#ifndef _JP
    osStopThread(&nusched.graphicsThread);
    osStopThread(&nusched.audioThread);

    osViSetYScale(1.0f);

    while (__osSpSetPc(0));

    while (TRUE);
#endif

}
