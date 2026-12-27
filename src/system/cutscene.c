#include "common.h"

#include "cutscene.h"

#include "system/audio.h"
#include "system/controller.h"
#include "system/dialogue.h"
#include "system/entity.h"
#include "system/globalSprites.h"
#include "system/graphic.h"
#include "system/map.h"
#include "system/mapController.h"
#include "system/math.h"
#include "system/message.h"

#include "mainproc.h"

// forward declarations
void updateCutsceneSpriteAnimation(u16);                               
void endCutsceneSpriteAnimationSequence(u16 index);
void updateCutsceneEntityMovement(u16);                               
void updateCutsceneMapViewPosition(u16);        
void cutsceneHandlerAdjustAnimationDataPtr(u16 index);
void cutsceneHandlerSetAnimationDataPtrWithFlag(u16);
void cutsceneHandlerSetAnimationDataPtr(u16);
void cutsceneHandlerSetCoordinates(u16);
void cutsceneHandlerSetFrameDelta(u16);
void cutsceneHandlerSetWaitFrames(u16);
void cutsceneHandlerDeactivateSelf(u16);
void cutsceneHandlerExecuteSubroutine(u16);
void cutsceneHandlerReturnFromSubroutine(u16);
void cutsceneHandlerBranchOnCurrentButton(u16);
void cutsceneHandlerBranchOnButtonPressed(u16);
void cutsceneHandlerBranchOnButtonRepeat(u16);
void cutsceneHandlerSpawnExecutor(u16);
void cutsceneHandlerSetOtherExecutorBytecodePtr(u16);
void cutsceneHandlerDeactivateExecutor(u16);
void cutsceneHandlerDMASprite(u16);
void cutsceneHandlerSetEntityAnimations(u16);
void cutsceneHandlerDoDMA(u16);
void cutsceneHandlerSetU8Value(u16);
void cutsceneHandlerSetU16Value(u16);
void cutsceneHandlerSetU32Value(u16);
void cutsceneHandlerBranchU8VarInRange(u16);
void cutsceneHandlerBranchU16VarInRange(u16);
void cutsceneHandlerBranchU32VarInRange(u16);
void cutsceneHandlerSetSpecialBit(u16);
void cutsceneHandlerClearSpecialBit(u16);
void cutsceneHandlerBranchOnSpecialBit(u16);
void cutsceneHandlerSetAssetRotation(u16);
void cutsceneHandlerSetupMapAsset(u16);
void cutsceneHandlerEntityWalk(u16);
void cutsceneHandlerSetMapRotation(u16);
void cutsceneHandlerSetBehaviorFlags(u16);
void cutsceneHandlerSetEntityWander(u16);
void cutsceneHandlerInitializeMessageBoxType1(u16);
void cutsceneHandlerWaitMessageBoxClosed(u16);
void cutsceneHandlerSetMessageBoxViewSpacePosition(u16);
void cutsceneHandlerResetMessageBoxAvatar(u16);
void cutsceneHandlerEntityRun(u16);
void cutsceneHandlerSetEntityAnimation(u16);
void cutsceneHandlerSetEntityDirectionalAnimation(u16);
void cutsceneHandlerSetCallbackBytecodePtr(u16);
void cutsceneHandlerPauseEntity(u16);
void cutsceneHandlerUnpauseEntity(u16);
void cutsceneHandlerFlipEntityDirection(u16);
void cutsceneHandlerPauseEntities(u16);
void cutsceneHandlerUnpauseEntities(u16);
void cutsceneHandlerSetEntityIdleAnimation(u16);
void cutsceneHandlerSetEntityNonCollidable(u16);
void cutsceneHandlerSetupEntity(u16);
void cutsceneHandlerSetEntityMapSpaceIndependentFlag(u16);
void cutsceneHandlerLoadMap(u16);
void cutsceneHandlerSetEntityMapSpaceIndependent(u16);
void cutsceneHandlerSetRGBA(u16);
void cutsceneHandlerUpdateRGBA(u16);
void cutsceneHandlerUpdateU8Value(u16);
void cutsceneHandlerUpdateU16Value(u16);
void cutsceneHandlerUpdateU32Value(u16);
void cutsceneHandlerDeactivateMapObjects(u16);
void cutsceneHandlerUpdateGlobalRGBA(u16);
void cutsceneHandlerDeactivateSprites(u16);
void cutsceneHandlerDeactivateMapControllers(u16);
void cutsceneHandlerWaitRgbaFinished(u16);
void cutsceneHandlerCheckEntityCollision(u16);
void cutsceneHandlerInitializeDialogueSession(u16);
void cutsceneHandlerWaitForDialogueInput(u16);
void cutsceneHandlerBranchOnDialogue(u16);
void cutsceneHandlerWaitEntityAnimation(u16);
void cutsceneHandlerSetMessageBoxAssetIndices(u16);
void cutsceneHandlerSetEntityTrackingTarget(u16);
void cutsceneHandlerSetHoldingAnimationFlag(u16);
void cutsceneHandlerWaitMapRotation(u16);
void cutsceneHandlerBranchOnEntityDirection(u16);
void cutsceneHandlerSetEntityPhysicsFlags(u16);
void cutsceneHandlerSetEntityPalette(u16);
void cutsceneHandlerSetEntitySpriteDimensions(u16);
void cutsceneHandlerSetShadowSpriteIndex(u16);
void cutsceneHandlerSetSpriteScale(u16);
void cutsceneHandlerSetSpriteBlendMode(u16);
void cutsceneHandlerInitializeMessageBoxType2(u16);
void cutsceneHandlerInitMapAddition(u16);
void cutsceneHandlerBranchOnRandom(u16);
void cutsceneHandlerBranchIfU16PtrInRange(u16);
void cutsceneHandlerPauseExecutor(u16);
void cutsceneHandlerUnpauseExecutor(u16);
void cutsceneHandlerPauseAllChildExecutors(u16);
void cutsceneHandlerUnpauseAllChildExecutors(u16);
void cutsceneHandlerSetSpritePalette(u16);
void cutsceneHandlerBranchIfU8PtrInRange(u16);
void cutsceneHandlerSetAudioSequence(u16);
void cutsceneHandlerStopAudioSequenceWithFadeOut(u16);
void cutsceneHandlerSetAudioSequenceVolume(u16);
void cutsceneHandlerSetSfx(u16);
void cutsceneHandlerIdleWhileAudioSequencePlaying(u16);
void cutsceneHandlerUpdateMessageBoxRGBA(u16);
void cutsceneHandlerWaitMessageBoxReady(u16);
void cutsceneHandlerSetSpriteBilinearFiltering(u16);
void cutsceneHandlerSetMapAddition(u16);
void cutsceneHandlerSetMapGroundObject(u16);
void cutsceneHandlerSetMessageInterpolation(u16);

// data
void (*cutsceneCommandHandlers[])(u16) = {
    cutsceneHandlerSetAnimationDataPtrWithFlag,
    cutsceneHandlerSetAnimationDataPtr,
    cutsceneHandlerSetCoordinates,
    cutsceneHandlerSetFrameDelta,
    cutsceneHandlerSetWaitFrames,
    cutsceneHandlerDeactivateSelf,
    cutsceneHandlerExecuteSubroutine,
    cutsceneHandlerReturnFromSubroutine,
    cutsceneHandlerBranchOnCurrentButton,
    cutsceneHandlerBranchOnButtonPressed,
    cutsceneHandlerBranchOnButtonRepeat,
    cutsceneHandlerSpawnExecutor,
    cutsceneHandlerSetOtherExecutorBytecodePtr,
    cutsceneHandlerDeactivateExecutor,
    cutsceneHandlerDMASprite,
    cutsceneHandlerSetEntityAnimations,
    cutsceneHandlerDoDMA,
    cutsceneHandlerSetU8Value,
    cutsceneHandlerSetU16Value,
    cutsceneHandlerSetU32Value,
    cutsceneHandlerBranchU8VarInRange,
    cutsceneHandlerBranchU16VarInRange,
    cutsceneHandlerBranchU32VarInRange,
    cutsceneHandlerSetSpecialBit,
    cutsceneHandlerClearSpecialBit,
    cutsceneHandlerBranchOnSpecialBit,
    cutsceneHandlerSetAssetRotation,
    cutsceneHandlerSetupMapAsset,
    cutsceneHandlerEntityWalk,
    cutsceneHandlerSetMapRotation,
    cutsceneHandlerSetBehaviorFlags,
    cutsceneHandlerSetEntityWander,
    cutsceneHandlerInitializeMessageBoxType1,
    cutsceneHandlerWaitMessageBoxClosed,
    cutsceneHandlerSetMessageBoxViewSpacePosition,
    cutsceneHandlerResetMessageBoxAvatar,
    cutsceneHandlerEntityRun,
    cutsceneHandlerSetEntityAnimation,
    cutsceneHandlerSetEntityDirectionalAnimation,
    cutsceneHandlerSetCallbackBytecodePtr,
    cutsceneHandlerPauseEntity,
    cutsceneHandlerUnpauseEntity,
    cutsceneHandlerFlipEntityDirection,
    cutsceneHandlerPauseEntities,
    cutsceneHandlerUnpauseEntities,
    cutsceneHandlerSetEntityIdleAnimation,
    cutsceneHandlerSetEntityNonCollidable,
    cutsceneHandlerSetupEntity,
    cutsceneHandlerSetEntityMapSpaceIndependentFlag,
    cutsceneHandlerLoadMap,
    cutsceneHandlerSetEntityMapSpaceIndependent,
    cutsceneHandlerSetRGBA,
    cutsceneHandlerUpdateRGBA,
    cutsceneHandlerUpdateU8Value,
    cutsceneHandlerUpdateU16Value,
    cutsceneHandlerUpdateU32Value,
    cutsceneHandlerDeactivateMapObjects,
    cutsceneHandlerUpdateGlobalRGBA,
    cutsceneHandlerDeactivateSprites,
    cutsceneHandlerDeactivateMapControllers,
    cutsceneHandlerWaitRgbaFinished,
    cutsceneHandlerCheckEntityCollision,
    cutsceneHandlerInitializeDialogueSession,
    cutsceneHandlerWaitForDialogueInput,
    cutsceneHandlerBranchOnDialogue,
    cutsceneHandlerWaitEntityAnimation,
    cutsceneHandlerSetMessageBoxAssetIndices,
    cutsceneHandlerSetEntityTrackingTarget,
    cutsceneHandlerSetHoldingAnimationFlag,
    cutsceneHandlerWaitMapRotation,
    cutsceneHandlerBranchOnEntityDirection,
    cutsceneHandlerSetEntityPhysicsFlags,
    cutsceneHandlerSetEntityPalette,
    cutsceneHandlerSetEntitySpriteDimensions,
    cutsceneHandlerSetShadowSpriteIndex,
    cutsceneHandlerSetSpriteScale,
    cutsceneHandlerSetSpriteBlendMode,
    cutsceneHandlerInitializeMessageBoxType2,
    cutsceneHandlerInitMapAddition,
    cutsceneHandlerBranchOnRandom,
    cutsceneHandlerBranchIfU16PtrInRange,
    cutsceneHandlerPauseExecutor,
    cutsceneHandlerUnpauseExecutor,
    cutsceneHandlerPauseAllChildExecutors,
    cutsceneHandlerUnpauseAllChildExecutors,
    cutsceneHandlerSetSpritePalette,
    cutsceneHandlerBranchIfU8PtrInRange,
    cutsceneHandlerSetAudioSequence,
    cutsceneHandlerStopAudioSequenceWithFadeOut,
    cutsceneHandlerSetAudioSequenceVolume,
    cutsceneHandlerSetSfx,
    cutsceneHandlerIdleWhileAudioSequencePlaying,
    cutsceneHandlerUpdateMessageBoxRGBA,
    cutsceneHandlerWaitMessageBoxReady,
    cutsceneHandlerSetSpriteBilinearFiltering,
    cutsceneHandlerSetMapAddition,
    cutsceneHandlerSetMapGroundObject,
    cutsceneHandlerSetMessageInterpolation
};

// bss
CutsceneExecutor cutsceneExecutors[MAX_BYTECODE_EXECUTORS];

void initializeCutsceneExecutors(void) {

    u16 i;

    for (i = 0; i < MAX_BYTECODE_EXECUTORS; i++) {
        
        cutsceneExecutors[i].assetIndex = 0;
        cutsceneExecutors[i].waitFrames = 0;
        cutsceneExecutors[i].animationFrameCounter = 0;
        cutsceneExecutors[i].entityDirectionOrMapRotation = 0;
        cutsceneExecutors[i].movementDistance = 0;

        cutsceneExecutors[i].frameDelta.x = 0;
        cutsceneExecutors[i].frameDelta.y = 0;
        cutsceneExecutors[i].frameDelta.z = 0;

        cutsceneExecutors[i].movementVector.x = 0;
        cutsceneExecutors[i].movementVector.y = 0;
        cutsceneExecutors[i].movementVector.z = 0;

        cutsceneExecutors[i].flags = 0;

        cutsceneExecutors[i].idleAnimation = 0;
        cutsceneExecutors[i].walkingAnimation = 0;
        cutsceneExecutors[i].runningAnimation = 0;
        cutsceneExecutors[i].idleHoldingAnimation = 0;
        cutsceneExecutors[i].walkingHoldingAnimation = 0;
        cutsceneExecutors[i].runningHoldingAnimation = 0;

        cutsceneExecutors[i].entityCollidedWithIndex = 0xFFFF;

        cutsceneExecutors[i].targetPosition.x = 0;
        cutsceneExecutors[i].targetPosition.y = 0;
        cutsceneExecutors[i].targetPosition.z = 0;

        cutsceneExecutors[i].behaviorFlags = 0;
    }

}

bool spawnCutsceneExecutor(u16 index, void *bytecodePtr) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    bool result = FALSE;
    
    if (index < MAX_BYTECODE_EXECUTORS) {

        if (!(exec->flags & CUTSCENE_ASSET_ACTIVE)) {
            
            exec->bytecodePtr = bytecodePtr;
            
            exec->waitFrames = 0;
            
            exec->frameDelta.x = 0;
            exec->frameDelta.y = 0;
            exec->frameDelta.z = 0;

            exec->movementVector.x = 0;
            exec->movementVector.y = 0;
            exec->movementVector.z = 0;

            exec->flags = CUTSCENE_ASSET_ACTIVE;
            
            result = TRUE;
            
        }
    }

    return result;
    
}

// unused
// bool setCutsceneExecutorBytecodePtr(u16 index, void* bytecodePtr) {

//     bool result = FALSE;

//     if (index < MAX_BYTECODE_EXECUTORS) {
        
//         if (cutsceneExecutors[index].flags & CUTSCENE_ASSET_ACTIVE) {
            
//             cutsceneExecutors[index].waitFrames = 0;
//             cutsceneExecutors[index].bytecodePtr = bytecodePtr;
            
//             result = TRUE;

//         }
//     }

//     return result;

// }

bool deactivateCutsceneExecutor(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    bool result = FALSE;

    if (index < MAX_BYTECODE_EXECUTORS && (exec->flags & CUTSCENE_ASSET_ACTIVE)) {

        if (exec->flags & CUTSCENE_SPRITE_ASSET) {
            deactivateSprite(exec->assetIndex);
        }

        if (exec->flags & CUTSCENE_ENTITY_ASSET) {
            deactivateEntity(exec->assetIndex);
        }

        if (exec->flags & CUTSCENE_MAP_ASSET) {
            unloadMapAssets(exec->assetIndex);
        }
        
        result = TRUE;

    }

    exec->entityCollidedWithIndex = 0xFFFF;
    exec->flags = 0;

    return result;

}

void deactivateCutsceneExecutors(void) {

    u16 i;

    for (i = 0; i < MAX_BYTECODE_EXECUTORS; i++) {
        deactivateCutsceneExecutor(i);
    }

}

bool pauseCutsceneExecutor(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    bool result = FALSE;
    
    if (index < MAX_BYTECODE_EXECUTORS && (exec->flags & CUTSCENE_ASSET_ACTIVE)) {
        exec->flags |= CUTSCENE_PAUSE_EXECUTION;
        result = TRUE;
    }

    return result;
    
}

bool resumeCutsceneExecutor(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    bool result = FALSE;
    
    if (index < MAX_BYTECODE_EXECUTORS && (exec->flags & CUTSCENE_ASSET_ACTIVE)) {
        exec->flags &= ~CUTSCENE_PAUSE_EXECUTION;
        result = TRUE;
    }

    return result;
    
}

void pauseAllCutsceneExecutors(void) {

    u16 i = 0;
    u16 j;
    
    // ??
    for (; ;) {
        j = i;
        if (j < MAX_BYTECODE_EXECUTORS) {
            if (cutsceneExecutors[j].flags & CUTSCENE_ASSET_ACTIVE) {
                cutsceneExecutors[j].flags |= CUTSCENE_PAUSE_EXECUTION;
            }
        }
        i++;
        if (i > (MAX_BYTECODE_EXECUTORS - 1)) break;
    }
    
}

void resumeCutsceneExecutors(void) {

    u16 i = 0;
    u16 j;
    
    for (; ;) {
        j = i;
        if (j < MAX_BYTECODE_EXECUTORS) {
            if (cutsceneExecutors[j].flags & CUTSCENE_ASSET_ACTIVE) {
                cutsceneExecutors[j].flags &= ~CUTSCENE_PAUSE_EXECUTION;
            }
        }
        i++;
        if (i > (MAX_BYTECODE_EXECUTORS - 1)) break;
    }

}

// same as adjustValue
inline s32 cutsceneUpdateValue(s32 initial, s32 value, s32 max) {

    initial += value;

    if (max < initial) {
        value -= initial - max;
        initial = max;
    }

    if (initial < 0) {
        value -= initial;
    } 

    return value;

}

void updateCutsceneExecutors(void) {

    u16 i;
    CutsceneExecutor *exec;

    for (i = 0; i < MAX_BYTECODE_EXECUTORS; i++) {

        exec = &cutsceneExecutors[i];

        if (exec->flags & CUTSCENE_ASSET_ACTIVE && !(exec->flags & CUTSCENE_PAUSE_EXECUTION)) {

            if (exec->flags & CUTSCENE_ENTITY_ASSET) {

                Entity *ent = &entities[exec->assetIndex];

                exec->coordinates.x = ent->coordinates.x;
                exec->coordinates.y = ent->coordinates.y;
                exec->coordinates.z = ent->coordinates.z;

                if (exec->entityCollidedWithIndex != NO_ENTITY && ent->entityCollidedWithIndex == exec->entityCollidedWithIndex && exec->targetButtonMask == ent->buttonPressed) {
                    exec->entityCollidedWithIndex = 0xFFFF;
                    exec->waitFrames = 0;
                    exec->bytecodePtr = exec->callbackBytecodePtr;
                }

            }

            if (exec->flags & CUTSCENE_MAP_ASSET) {
                MapController *mc = &mapControllers[exec->assetIndex];
                exec->coordinates.x = mc->viewPosition.x;
                exec->coordinates.y = mc->viewPosition.y;
                exec->coordinates.z = mc->viewPosition.z;
            }

            do {

                if (exec->waitFrames != 0) {
                    exec->waitFrames--;
                }

                if (cutsceneExecutors[i].waitFrames == 0) {

                exec->frameDelta.x = 0;
                exec->frameDelta.y = 0;
                exec->frameDelta.z = 0;

                    cutsceneCommandHandlers[*(u16*)(exec->bytecodePtr)](i);

                }

                exec->coordinates.x += exec->frameDelta.x;
                exec->coordinates.y += exec->frameDelta.y;
                exec->coordinates.z += exec->frameDelta.z;

            } while (exec->waitFrames == 0);

            if (exec->flags & CUTSCENE_MAP_ASSET) {
                updateCutsceneMapViewPosition(i);
            }

            if (exec->flags & CUTSCENE_SPRITE_ASSET) {
                updateCutsceneSpriteAnimation(i);
            }

            if (exec->flags & CUTSCENE_ENTITY_ASSET) {
                updateCutsceneEntityMovement(i);
            }

        }

    }

}

void updateCutsceneSpriteAnimation(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    u16 animation;
    u8 animationModeOrFrameIndex;
    u8 flipFlags;

    do {

        if (exec->animationFrameCounter == 0) {

            resetAnimationState(exec->assetIndex);

            animation = *(u16*)exec->animationDataPtr;

            switch (animation) {

                case CUTSCENE_ANIM_SEQUENCE_END:
                    endCutsceneSpriteAnimationSequence(index);
                    break;

                case CUTSCENE_ANIM_SEQUENCE_LOOP:
                    cutsceneHandlerAdjustAnimationDataPtr(index);
                    break;

                default:
                    exec->animationDataPtr += 2;

                    animationModeOrFrameIndex = *(u8*)exec->animationDataPtr;

                    exec->animationDataPtr++;

                    exec->movementVector.x = *(s8*)exec->animationDataPtr;

                    exec->animationDataPtr++;

                    exec->movementVector.y = *(s8*)exec->animationDataPtr;

                    exec->animationDataPtr++;

                    exec->movementVector.z = *(s8*)exec->animationDataPtr;

                    exec->animationDataPtr++;

                    startSpriteAnimation(exec->assetIndex, animation, animationModeOrFrameIndex);

                    exec->animationFrameCounter = *(u8*)exec->animationDataPtr;

                    exec->animationDataPtr++;

                    flipFlags = *(u8*)exec->animationDataPtr;

                    exec->animationDataPtr++;

                    setSpriteFlip(exec->assetIndex, flipFlags & 1, flipFlags & 2);

                    setSpriteViewSpacePosition(exec->assetIndex,
                        exec->coordinates.x + exec->movementVector.x,
                        exec->coordinates.y + exec->movementVector.y,
                        exec->coordinates.z + exec->movementVector.z);

                    if (animationModeOrFrameIndex == 0xFE) {
                        exec->flags |= CUTSCENE_ANIMATION_LOOP;
                    } else {
                        exec->flags &= ~CUTSCENE_ANIMATION_LOOP;
                    }

                    break;

            }
        } else {

            setSpriteViewSpacePosition(exec->assetIndex,
                exec->coordinates.x + exec->movementVector.x,
                exec->coordinates.y + exec->movementVector.y,
                exec->coordinates.z + exec->movementVector.z);

            if (exec->animationFrameCounter == 0xFF) {

                if (getSpriteAnimationStateChangedFlag(exec->assetIndex) && !(exec->flags & CUTSCENE_ANIMATION_LOOP)) {
                    exec->animationFrameCounter = 0;
                }

            } else {
                exec->animationFrameCounter--;
            }

        }

    } while (exec->animationFrameCounter == 0);

}

void endCutsceneSpriteAnimationSequence(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];

    exec->animationFrameCounter = 1;
    exec->flags &= ~CUTSCENE_SPRITE_ASSET;
}

void cutsceneHandlerAdjustAnimationDataPtr(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    exec->animationDataPtr += 2;
    exec->animationDataPtr += *(s16*)(exec->animationDataPtr);

}

void updateCutsceneEntityMovement(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    Vec3f vec;

    u32 randomValue;

    if ((exec->behaviorFlags & (CUTSCENE_ASSET_BEHAVIOR_MOVING_DEFAULT | CUTSCENE_ASSET_BEHAVIOR_RUNNING))) {

        if (!(entities[exec->assetIndex].flags & ENTITY_PAUSED)) {

            if (exec->behaviorFlags & CUTSCENE_ASSET_BEHAVIOR_WANDER) {
                
                if (!getRandomNumberInRange(0, 16)) {

                    randomValue = getRandomNumberInRange(0, 16);

                    if (randomValue < 8) {

                        exec->entityDirectionOrMapRotation = ((s32)randomValue & 0xFFFE);

                        setEntityDirection(exec->assetIndex, convertWorldDirectionToScreenDirection(exec->entityDirectionOrMapRotation, gMainMapIndex));

                        if (exec->entityDirectionOrMapRotation) {
                            vec = getMovementVectorFromDirection(exec->movementDistance, convertScreenDirectionToWorldDirection(entities[exec->assetIndex].direction, gMainMapIndex), 0.0f);    
                        } else {
                            vec = getMovementVectorFromDirection(exec->movementDistance, convertScreenDirectionToWorldDirection(entities[exec->assetIndex].direction, gMainMapIndex), 0.0f);
                        }
                        
                        exec->movementVector.x = vec.x;
                        exec->movementVector.y = vec.y;
                        exec->movementVector.z = vec.z;

                        if (exec->behaviorFlags & CUTSCENE_ASSET_BEHAVIOR_MOVING_DEFAULT) {

                            if (exec->behaviorFlags & CUTSCENE_ASSET_BEHAVIOR_HOLDING_ANIMATIONS) {
                                setEntityDirectionalAnimation(exec->assetIndex, exec->walkingHoldingAnimation);
                            } else {
                                setEntityDirectionalAnimation(exec->assetIndex, exec->walkingAnimation);
                            }
                            
                        } else if (exec->behaviorFlags & CUTSCENE_ASSET_BEHAVIOR_HOLDING_ANIMATIONS) {
                            setEntityDirectionalAnimation(exec->assetIndex, exec->runningHoldingAnimation);
                        } else {
                            setEntityDirectionalAnimation(exec->assetIndex, exec->runningAnimation);
                        }
                        
                    } else {
    
                        exec->movementVector.x = 0.0f;
                        exec->movementVector.y = 0.0f;
                        exec->movementVector.z = 0.0f;
    
                        if (exec->behaviorFlags & CUTSCENE_ASSET_BEHAVIOR_HOLDING_ANIMATIONS) {
                            setEntityDirectionalAnimation(exec->assetIndex, exec->idleHoldingAnimation);
                        } else {
                            setEntityDirectionalAnimation(exec->assetIndex, exec->idleAnimation);
                        }
                        
                    }
                    
                }
                
            } else {
                
                if (exec->frameDelta.x == 0.0f && exec->frameDelta.y == 0.0f && exec->frameDelta.z == 0.0f) {
    
                    if (exec->behaviorFlags & CUTSCENE_ASSET_BEHAVIOR_HOLDING_ANIMATIONS) {    
                        setEntityDirectionalAnimation(exec->assetIndex, exec->idleHoldingAnimation);
                    } else {
                        setEntityDirectionalAnimation(exec->assetIndex, exec->idleAnimation);
                    }

                    exec->movementVector.x = 0.0f;
                    exec->movementVector.y = 0.0f;
                    exec->movementVector.z = 0.0f;
                        
                } else {

                    exec->movementVector.x = exec->frameDelta.x;
                    exec->movementVector.y = exec->frameDelta.y;
                    exec->movementVector.z = exec->frameDelta.z;
                    
                }
            
            }
            
        } else {
            
            if (exec->behaviorFlags & CUTSCENE_ASSET_BEHAVIOR_HOLDING_ANIMATIONS) {    
                setEntityDirectionalAnimation(exec->assetIndex, exec->idleHoldingAnimation);
            } else {
                setEntityDirectionalAnimation(exec->assetIndex, exec->idleAnimation);
            }
    
            exec->movementVector.x = 0.0f;
            exec->movementVector.y = 0.0f;
            exec->movementVector.z = 0.0f;
                
        }
        
    } else {
        exec->movementVector.x = exec->frameDelta.x;
        exec->movementVector.y = exec->frameDelta.y;
        exec->movementVector.z = exec->frameDelta.z;
    }

    if (!(detectEntityOverlap(&entities[exec->assetIndex], 
            exec->entityCollidedWithIndex, 
            exec->movementVector.x, 
            exec->movementVector.z,             
            entityAssetDescriptors[entities[exec->assetIndex].entityAssetIndex].spriteWidth,
            entityAssetDescriptors[entities[exec->assetIndex].entityAssetIndex].spriteHeight)) 
        
        || entities[exec->assetIndex].flags & ENTITY_Y_MOVEMENT) {

        if (!(exec->behaviorFlags & CUTSCENE_ASSET_BEHAVIOR_WANDER) ||
            (exec->targetPosition.x + exec->collisionWidth > exec->coordinates.x + exec->movementVector.x &&
             exec->targetPosition.x - exec->collisionWidth < exec->coordinates.x + exec->movementVector.x &&
             exec->targetPosition.z + exec->collisionHeight > exec->coordinates.z + exec->movementVector.z &&
             exec->targetPosition.z - exec->collisionHeight < exec->coordinates.z + exec->movementVector.z)) {

            setEntityMovementVector(exec->assetIndex,
                exec->movementVector.x,
                exec->movementVector.y,
                exec->movementVector.z,
                exec->movementDistance);

        } else {
            setEntityMovementVector(exec->assetIndex, 0.0f, 0.0f, 0.0f, 0.0f);
        }     

    }

    if (exec->behaviorFlags & CUTSCENE_ASSET_BEHAVIOR_TRACK_ENTITY) {
        setCameraTrackingEntity(exec->assetIndex, TRUE);
    } else {
        setCameraTrackingEntity(exec->assetIndex, FALSE);
    }

}

void updateCutsceneMapViewPosition(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];

    adjustMapControllerViewPosition(exec->assetIndex, exec->frameDelta.x, exec->frameDelta.y, exec->frameDelta.z);
}

void cutsceneHandlerSetAnimationDataPtrWithFlag(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];

     
    s16 offset;
    
    exec->bytecodePtr += 2;

    offset = *(s16*)exec->bytecodePtr;
    
    exec->animationDataPtr = exec->bytecodePtr + offset;
    
    exec->bytecodePtr += 2;
    
    exec->animationFrameCounter = 0;
    exec->flags |= CUTSCENE_SPRITE_ASSET;

}

void cutsceneHandlerSetAnimationDataPtr(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    u32 offset;

    CutsceneSetAnimDataPtrCmd *cmd = (CutsceneSetAnimDataPtrCmd*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    offset = cmd->offset;

    exec->animationDataPtr = exec->bytecodePtr + offset;
    exec->animationFrameCounter = 0;
    
    exec->bytecodePtr += 2;

}

// alternate
/*
void cutsceneHandlerSetAnimationDataPtr(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];

    
    u32 offset;
    
    exec->bytecodePtr += 2;
    
    offset = ((UnknownCutsceneMapUpdate*)exec->bytecodePtr)->unk_0;
    
    exec->animationDataPtr = exec->bytecodePtr + offset;
    exec->animationFrameCounter = 0;
    
    exec->bytecodePtr += 2;
}
*/

// alternate
/*
void cutsceneHandlerSetAnimationDataPtr(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];

    
    u32 offset;
    
    exec->bytecodePtr += 2;
    
    offset = *(s16*)exec->bytecodePtr;
    
    exec->animationDataPtr = exec->bytecodePtr + offset;
    exec->animationFrameCounter = 0;
    
    exec->bytecodePtr += 2;
}
*/

void cutsceneHandlerSetCoordinates(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    exec->bytecodePtr += 2;

    exec->coordinates.x = *(s16*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    exec->coordinates.y = *(s16*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    exec->coordinates.z = *(s16*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    if (exec->flags & CUTSCENE_MAP_ASSET) {
        setMapControllerViewPosition(exec->assetIndex, exec->coordinates.x, exec->coordinates.y, exec->coordinates.z);
    }

    if (exec->flags & CUTSCENE_ENTITY_ASSET) {
        setEntityCoordinates(exec->assetIndex, exec->coordinates.x, exec->coordinates.y, exec->coordinates.z);
    }
    
}

void cutsceneHandlerSetFrameDelta(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    exec->bytecodePtr += 2;

    exec->frameDelta.x = (f32)*(s8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    exec->frameDelta.y = (f32)*(s8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    exec->frameDelta.z = (f32)*(s8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    exec->waitFrames = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;
    
    exec->bytecodePtr += 2;
    
}

// idle
void cutsceneHandlerSetWaitFrames(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneWaitFramesCmd* cmd = (CutsceneWaitFramesCmd*)exec->bytecodePtr;
    u16 waitFrames;

    exec->bytecodePtr += 2;

    waitFrames = cmd->frames;

    exec->waitFrames = waitFrames;
    
    exec->bytecodePtr += 2;

}

// alternate
/*
void cutsceneHandlerSetWaitFrames(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];

    
    exec->bytecodePtr += 2;
    exec->waitFrames = *(u16*)exec->bytecodePtr;
    exec->bytecodePtr += 2;

}
*/

void cutsceneHandlerDeactivateSelf(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    exec->waitFrames = 1;
    deactivateCutsceneExecutor(index);

}

void cutsceneHandlerExecuteSubroutine(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    exec->bytecodePtr += 2;

    exec->returnPtr = exec->bytecodePtr + 2;

    exec->bytecodePtr += *(s16*)exec->bytecodePtr;
    
}

void cutsceneHandlerReturnFromSubroutine(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];

    exec->bytecodePtr = exec->returnPtr;
}

void cutsceneHandlerBranchOnCurrentButton(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneBranchOnCurrentButtonCmd* cmd = (CutsceneBranchOnCurrentButtonCmd*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    if (controllers[cmd->controllerIndex].button & cmd->buttonMask) {

        exec->bytecodePtr += 6;
        exec->returnPtr = exec->bytecodePtr + 4;
        exec->bytecodePtr += *(s16*)exec->bytecodePtr; 
        
    } else {
        exec->bytecodePtr += 10;
    }

}

void cutsceneHandlerBranchOnButtonPressed(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneBranchOnButtonPressedCmd* cmd = exec->bytecodePtr;

    exec->bytecodePtr += 2;

    if (controllers[cmd->controllerIndex].buttonPressed & cmd->buttonMask) {

        exec->bytecodePtr += 6;
        exec->returnPtr = exec->bytecodePtr + 4;
        exec->bytecodePtr += *(s16*)exec->bytecodePtr; 
        
    } else {
        exec->bytecodePtr += 10;
    }

}

void cutsceneHandlerBranchOnButtonRepeat(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneBranchOnButtonRepeatCmd* cmd = (CutsceneBranchOnButtonRepeatCmd*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    if (controllers[cmd->controllerIndex].buttonRepeat & cmd->buttonMask) {

        exec->bytecodePtr += 6;
        exec->returnPtr = exec->bytecodePtr + 4;
        exec->bytecodePtr += *(s16*)exec->bytecodePtr; 
        
    } else {
        exec->bytecodePtr += 10;
    }
    
}

void cutsceneHandlerSpawnExecutor(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneSpawnExecutorCmd* cmd = (CutsceneSpawnExecutorCmd*)exec->bytecodePtr;

    u16 executorIndex;
    s32 offset;
    u32 spawnedPtr;
    
    exec->bytecodePtr += 2;

    executorIndex = cmd->executorIndex;

    exec->bytecodePtr += 2;

    offset = cmd->offset;
    spawnedPtr = exec->bytecodePtr;

    exec->bytecodePtr += 4;

    spawnedPtr += offset;
    
    spawnCutsceneExecutor(executorIndex, spawnedPtr);
    
}

void cutsceneHandlerSetOtherExecutorBytecodePtr(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneSetOtherExecutorPtrCmd* cmd = (CutsceneSetOtherExecutorPtrCmd*)exec->bytecodePtr;
    u16 executorIndex;
    u32 offset;
    u32 spawnedPtr;

    exec->bytecodePtr += 2;

    executorIndex = cmd->executorIndex;

    exec->bytecodePtr += 2; 

    spawnedPtr = exec->bytecodePtr;

    offset = cmd->offset;

    exec->bytecodePtr += 4;

    spawnedPtr += offset;
    
    if (executorIndex < MAX_BYTECODE_EXECUTORS) {
        
        if (cutsceneExecutors[executorIndex].flags & CUTSCENE_ASSET_ACTIVE) {
            cutsceneExecutors[executorIndex].waitFrames = 0;
            cutsceneExecutors[executorIndex].bytecodePtr = spawnedPtr;
        }

    }
    
}

void cutsceneHandlerDeactivateExecutor(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneDeactivateExecutorCmd* cmd = (CutsceneDeactivateExecutorCmd*)exec->bytecodePtr;
    u16 executorIndex;

    exec->bytecodePtr += 2;

    executorIndex = cmd->executorIndex;

    exec->bytecodePtr += 2;
    
    deactivateCutsceneExecutor(executorIndex);
    
}

void cutsceneHandlerDMASprite(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    u32 romTextureStart;
    u32 romTextureEnd;
    u32 romAssetsIndexStart;
    u32 romAssetsIndexEnd;
    u32 romSpritesheetIndexStart;
    u32 romSpritesheetIndexEnd;
    u8* texture1Vaddr;
    u8* texture2Vaddr;
    u16* paletteVaddr;
    u16* animationVaddr;
    u8* spriteToPaletteVaddr;
    u32* spritesheetIndexVaddr;
    u16 assetType;

    CutsceneDmaSpriteIndexCmd* cmd;
    CutsceneSpriteDMAManagerCmd* dmaCmd;

    cmd = (CutsceneDmaSpriteIndexCmd*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    exec->assetIndex = cmd->spriteIndex;

    exec->bytecodePtr += 2;

    dmaCmd = (CutsceneSpriteDMAManagerCmd*)exec->bytecodePtr;

    assetType = dmaCmd->assetType;

    exec->bytecodePtr += 4;

    romTextureStart = dmaCmd->romTextureStart;

    exec->bytecodePtr += 4;

    romTextureEnd = dmaCmd->romTextureEnd;

    exec->bytecodePtr += 4;

    romAssetsIndexStart = dmaCmd->romAssetsIndexStart;

    exec->bytecodePtr += 4;

    romAssetsIndexEnd = dmaCmd->romAssetsIndexEnd;

    exec->bytecodePtr += 4;

    romSpritesheetIndexStart = dmaCmd->romSpritesheetIndexStart;

    exec->bytecodePtr += 4;

    romSpritesheetIndexEnd = dmaCmd->romSpritesheetIndexEnd;

    exec->bytecodePtr += 4;

    texture1Vaddr = dmaCmd->texture1Vaddr;

    exec->bytecodePtr += 4;

    texture2Vaddr = dmaCmd->texture2Vaddr;

    exec->bytecodePtr += 4;

    paletteVaddr = dmaCmd->paletteVaddr;

    exec->bytecodePtr += 4;

    animationVaddr = dmaCmd->animationVaddr;

    exec->bytecodePtr += 4;

    spriteToPaletteVaddr = dmaCmd->spriteToPaletteVaddr;

    exec->bytecodePtr += 4;

    spritesheetIndexVaddr = dmaCmd->spritesheetIndexVaddr;

    exec->bytecodePtr += 4;

    dmaSprite(exec->assetIndex, romTextureStart, romTextureEnd, romAssetsIndexStart, 
        romAssetsIndexEnd, romSpritesheetIndexStart, romSpritesheetIndexEnd, texture1Vaddr, texture2Vaddr, 
        paletteVaddr, animationVaddr, spriteToPaletteVaddr, spritesheetIndexVaddr, assetType, 0);
   
    setBilinearFiltering(exec->assetIndex, TRUE);
    
}

// alternate
/*
void cutsceneHandlerDMASprite(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    u32 romTextureStart;
    u32 romTextureEnd;
    u32 romAssetsIndexStart;
    u32 romAssetsIndexEnd;
    u32 romSpritesheetIndexStart;
    u32 romSpritesheetIndexEnd;
    u8* texture1Vaddr;
    u8* texture2Vaddr;
    u16* paletteVaddr;
    u16* animationVaddr;
    u8* spriteToPaletteVaddr;
    u32* spritesheetIndexVaddr;
    u16 assetType;

    CutsceneSpriteDMAManagerCmd* ptr = (CutsceneSpriteDMAManagerCmd*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    exec->assetIndex = ptr->spriteIndex;
    
    exec->bytecodePtr += 2;

    assetType = *(u16*)exec->bytecodePtr;

    exec->bytecodePtr += 4;

    romTextureStart = *(u32*)exec->bytecodePtr;

    exec->bytecodePtr += 4;

    romTextureEnd = *(u32*)exec->bytecodePtr;

    exec->bytecodePtr += 4;

    romAssetsIndexStart = *(u32*)exec->bytecodePtr;
    
    exec->bytecodePtr += 4;

    romAssetsIndexEnd = *(u32*)exec->bytecodePtr;

    exec->bytecodePtr += 4;

    romSpritesheetIndexStart = *(u32*)exec->bytecodePtr;

    exec->bytecodePtr += 4;

    romSpritesheetIndexEnd = *(u32*)exec->bytecodePtr;

    exec->bytecodePtr += 4;

    texture1Vaddr = *(u8**)exec->bytecodePtr;

    exec->bytecodePtr += 4;

    texture2Vaddr = *(u8**)exec->bytecodePtr;

    exec->bytecodePtr += 4;

    paletteVaddr = *(u16**)exec->bytecodePtr;

    exec->bytecodePtr += 4;

    animationVaddr = *(u16**)exec->bytecodePtr;

    exec->bytecodePtr += 4;

    spriteToPaletteVaddr = *(u8**)exec->bytecodePtr;

    exec->bytecodePtr += 4;

    spritesheetIndexVaddr = *(u32**)exec->bytecodePtr;

    exec->bytecodePtr += 4;
    
    dmaSprite(exec->assetIndex, romTextureStart, romTextureEnd, romAssetsIndexStart, 
        romAssetsIndexEnd, romSpritesheetIndexStart, romSpritesheetIndexEnd, texture1Vaddr, texture2Vaddr, 
        paletteVaddr, animationVaddr, spriteToPaletteVaddr, spritesheetIndexVaddr, assetType, 0);

setBilinearFiltering(exec->assetIndex, TRUE);
    
}
*/

void cutsceneHandlerSetEntityAnimations(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    exec->bytecodePtr += 2;

    exec->assetIndex = *(u16*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    exec->idleAnimation = *(u16*)exec->bytecodePtr;

    exec->bytecodePtr += 2;
    
    exec->walkingAnimation = *(u16*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    exec->runningAnimation = *(u16*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    exec->idleHoldingAnimation = *(u16*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    exec->walkingHoldingAnimation = *(u16*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    exec->runningHoldingAnimation = *(u16*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    if (exec->behaviorFlags & CUTSCENE_ASSET_BEHAVIOR_HOLDING_ANIMATIONS) {
        setEntityDirectionalAnimation(exec->assetIndex, exec->idleHoldingAnimation);
    } else {
        setEntityDirectionalAnimation(exec->assetIndex, exec->idleAnimation);
    }

    setEntityMapSpaceIndependent(exec->assetIndex, FALSE);

    exec->flags |= CUTSCENE_ENTITY_ASSET;
    
    exec->behaviorFlags |= CUTSCENE_ASSET_BEHAVIOR_TRACK_ENTITY;
    exec->behaviorFlags &= ~(CUTSCENE_ASSET_BEHAVIOR_WANDER | CUTSCENE_ASSET_BEHAVIOR_MOVING_DEFAULT);
    
}

// unused
void cutsceneHandlerDoDMA(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneDMACmd* cmd = (CutsceneDMACmd*)exec->bytecodePtr;

    u32 romAddrStart;
    u32 romAddrEnd; 
    void* vaddr;
    
    exec->bytecodePtr += 4;

    romAddrStart = cmd->romAddrStart;

    exec->bytecodePtr += 4;

    romAddrEnd = cmd->romAddrEnd;

    exec->bytecodePtr += 4;

    vaddr = cmd->vaddr;

    exec->bytecodePtr += 4;
    
    nuPiReadRom(romAddrStart, vaddr, romAddrEnd - romAddrStart);

}

// set u8 value
void cutsceneHandlerSetU8Value(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneSetU8ValueCmd* cmd = (CutsceneSetU8ValueCmd*)exec->bytecodePtr;

    u8 value;
    u8* variablePtr;

    exec->bytecodePtr += 2;

    value = cmd->value;

    exec->bytecodePtr += 2;

    variablePtr = cmd->variablePtr;

    exec->bytecodePtr += 4;

    *variablePtr = value;

}

// set u16 value
// sets gCutsceneVariable1
void cutsceneHandlerSetU16Value(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneSetU16ValueCmd* cmd = (CutsceneSetU16ValueCmd*)exec->bytecodePtr;

    u16 value;
    u16* variablePtr;

    exec->bytecodePtr += 2;

    value = cmd->value;

    exec->bytecodePtr += 2;

    variablePtr = cmd->variablePtr;

    exec->bytecodePtr += 4;

    *variablePtr = value;

}

void cutsceneHandlerSetU32Value(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneSetU32ValueCmd* cmd = (CutsceneSetU32ValueCmd*)exec->bytecodePtr;

    u32 value;
    u32* address;

    exec->bytecodePtr += 4;

    value = cmd->value;

    exec->bytecodePtr += 4;

    address = cmd->address;

    exec->bytecodePtr += 4;

    *address = value;

}

// branch if u8 variable outside range
// i.e., gHour
void cutsceneHandlerBranchU8VarInRange(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    u8* variablePtr;
    u16 min;
    u16 max;

    exec->bytecodePtr += 2;

    min = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;
 
    max = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;
    
    variablePtr = *(u32*)exec->bytecodePtr;

    exec->bytecodePtr += 4;    

    if (*variablePtr >= min && max >= *variablePtr) {
        exec->returnPtr = exec->bytecodePtr + 4;
        exec->bytecodePtr += *(s16*)exec->bytecodePtr;
    } else {
        exec->bytecodePtr += 4;
    }

}

// Branch if u16 variable outside range
void cutsceneHandlerBranchU16VarInRange(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];

    
    u16* variablePtr;
    u16 min;
    u16 max;

    CutsceneBranchU16VariableWithinRange* cmd = (CutsceneBranchU16VariableWithinRange*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    min = cmd->min;

    exec->bytecodePtr += 2;

    max = cmd->max;

    exec->bytecodePtr += 4;    

    variablePtr = cmd->variablePtr;

    exec->bytecodePtr += 4;    

    if (*variablePtr >= min && max >= *variablePtr) {
        exec->returnPtr = exec->bytecodePtr + 4;
        exec->bytecodePtr += *(s16*)exec->bytecodePtr;
    } else {
        exec->bytecodePtr += 4;
    }

}

// branch if u32 value outside range
void cutsceneHandlerBranchU32VarInRange(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneBranchU32VariableWithinRange* cmd = (CutsceneBranchU32VariableWithinRange*)exec->bytecodePtr;

    u16 padding;
    u32 min;
    u32 max;
    u32* variablePtr;

    exec->bytecodePtr += 2;

    padding = cmd->padding;

    exec->bytecodePtr += 2;

    min = cmd->min;

    exec->bytecodePtr += 4;

    max = cmd->max;

    exec->bytecodePtr += 4;

    variablePtr = cmd->variablePtr;

    exec->bytecodePtr += 4;
 
    if (*variablePtr >= min && max >= *variablePtr) {

        exec->returnPtr = exec->bytecodePtr + 4;
        exec->bytecodePtr += *(s16*)exec->bytecodePtr;
        
    } else {
        exec->bytecodePtr += 4;
    }

}

// sets gCutsceneCompletionFlags
void cutsceneHandlerSetSpecialBit(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneSetSpecialBitCmd* cmd = (CutsceneSetSpecialBitCmd*)exec->bytecodePtr;

    u16 bit;
    s32* bitfield;

    exec->bytecodePtr += 2;

    bit = cmd->bit;

    exec->bytecodePtr += 2;

    bitfield = cmd->bitfield;

    exec->bytecodePtr += 4;

    *bitfield |= 1 << bit;

}

void cutsceneHandlerClearSpecialBit(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneClearSpecialBitCmd* cmd = (CutsceneClearSpecialBitCmd*)exec->bytecodePtr;

    u16 bit;
    u32* bitfield;
    
    exec->bytecodePtr += 2;

    bit = cmd->bit;

    exec->bytecodePtr += 2;

    bitfield = cmd->bitfield;

    exec->bytecodePtr += 4;

    *bitfield &= ~(1 << bit);
    
}

void cutsceneHandlerBranchOnSpecialBit(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneBranchOnSpecialBitCmd* cmd = (CutsceneBranchOnSpecialBitCmd*)exec->bytecodePtr;

    u16 bit;
    u32* bitfield;

    exec->bytecodePtr += 2;
    
    bit = *(u16*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    bitfield= *(u32**)exec->bytecodePtr;

    exec->bytecodePtr += 4;

    if (*bitfield & (1 << bit)) {
        exec->returnPtr = exec->bytecodePtr + 4;
        exec->bytecodePtr += *(s16*)exec->bytecodePtr;
    } else {
        exec->bytecodePtr += 4;
    }
    
}

void cutsceneHandlerSetAssetRotation(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneSetAssetRotationCmd* cmd = (CutsceneSetAssetRotationCmd*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    exec->entityDirectionOrMapRotation = cmd->direction;

    exec->bytecodePtr += 2;

    if (exec->flags & CUTSCENE_MAP_ASSET) {
        setInitialMapRotation(exec->assetIndex, exec->entityDirectionOrMapRotation);
    }

    if (exec->flags & CUTSCENE_ENTITY_ASSET) {
        setEntityDirection(exec->assetIndex, convertWorldDirectionToScreenDirection(exec->entityDirectionOrMapRotation, gMainMapIndex));
    } 
    
}

// set up cutscene object as map asset
void cutsceneHandlerSetupMapAsset(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneMapControllerIndexCmd *cmd = (CutsceneMapControllerIndexCmd*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    exec->assetIndex = cmd->index;

    exec->bytecodePtr += 2;

    setMapViewPositionAndExtent(exec->assetIndex, mapControllers[exec->assetIndex].viewPosition.x, mapControllers[exec->assetIndex].viewPosition.y, mapControllers[exec->assetIndex].viewPosition.z, 8, 8);
    enableMapController(exec->assetIndex);
    setMainMapIndex(exec->assetIndex);

    exec->flags |= CUTSCENE_MAP_ASSET;
    
} 

void cutsceneHandlerEntityWalk(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    Vec3f vec;
    
    exec->bytecodePtr += 2;    

    exec->waitFrames = *(u16*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    exec->entityDirectionOrMapRotation = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    exec->movementDistance = *(u8*)exec->bytecodePtr;
    
    exec->bytecodePtr++;
    exec->bytecodePtr += 2;
    
    if (exec->behaviorFlags & CUTSCENE_ASSET_BEHAVIOR_HOLDING_ANIMATIONS) {
        setEntityDirectionalAnimation(exec->assetIndex, exec->walkingHoldingAnimation);
    } else {
        setEntityDirectionalAnimation(exec->assetIndex, exec->walkingAnimation);
    }

    setEntityDirection(exec->assetIndex, convertWorldDirectionToScreenDirection(exec->entityDirectionOrMapRotation, gMainMapIndex));
    
    vec = getMovementVectorFromDirection(exec->movementDistance, convertScreenDirectionToWorldDirection(entities[exec->assetIndex].direction, gMainMapIndex), 0.0f);

    exec->frameDelta.x = vec.x;
    exec->frameDelta.y = vec.y;
    exec->frameDelta.z = vec.z;
    
    exec->behaviorFlags |= CUTSCENE_ASSET_BEHAVIOR_MOVING_DEFAULT;
    
}

void cutsceneHandlerSetMapRotation(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneSetMapRotationCmd* cmd = (CutsceneSetMapRotationCmd*)exec->bytecodePtr;

    u16 mapIndex;
    u8 direction, rotation;

    exec->bytecodePtr += 2;

    mapIndex = cmd->mapIndex;

    exec->bytecodePtr += 2;

    direction = cmd->direction;

    exec->bytecodePtr++;

    rotation = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;
    
    exec->bytecodePtr += 2;

    startMapRotation(mapIndex, direction, rotation);

}

// set behavior flags
void cutsceneHandlerSetBehaviorFlags(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneSetBehaviorFlagsCmd* cmd = (CutsceneSetBehaviorFlagsCmd*)exec->bytecodePtr;

    u8 behaviorFlags;

    exec->bytecodePtr += 2;

    behaviorFlags = cmd->behaviorFlags;

    exec->bytecodePtr += 2;
    
    exec->behaviorFlags &= ~CUTSCENE_ASSET_BEHAVIOR_TRACK_ENTITY;
    exec->behaviorFlags |= behaviorFlags;  
    exec->behaviorFlags |= CUTSCENE_ASSET_BEHAVIOR_MOVING_DEFAULT;
    
}

void cutsceneHandlerSetEntityWander(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    u16 temp1, temp2;

    exec->bytecodePtr += 2;

    exec->movementDistance = *(u8*)exec->bytecodePtr;
    
    exec->bytecodePtr++;
    exec->bytecodePtr++;

    exec->collisionWidth = *(u16*)exec->bytecodePtr;
    
    exec->bytecodePtr += 2;

    exec->collisionHeight = *(u16*)(exec->bytecodePtr);

    exec->bytecodePtr += 2;
    
    exec->targetPosition = exec->coordinates;
    
    exec->behaviorFlags |= (CUTSCENE_ASSET_BEHAVIOR_WANDER | CUTSCENE_ASSET_BEHAVIOR_MOVING_DEFAULT);
    
}

void cutsceneHandlerInitializeMessageBoxType1(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneInitMessageBoxType1Cmd* cmd = (CutsceneInitMessageBoxType1Cmd*)exec->bytecodePtr;

    u16 messageBoxIndex;
    u16 textAddressesIndex;
    u16 textIndex;

    exec->bytecodePtr += 2;

    messageBoxIndex = cmd->messageBoxIndex;

    exec->bytecodePtr += 2;

    textAddressesIndex = cmd->textAddressesIndex;

    exec->bytecodePtr += 2;

    textIndex = cmd->textIndex;

    exec->bytecodePtr += 2;

    initializeMessageBox(messageBoxIndex, textAddressesIndex, textIndex, MESSAGE_BOX_MODE_NO_AUTO_RESET);

}

void cutsceneHandlerWaitMessageBoxClosed(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneWaitMessageBoxClosedCmd* cmd = (CutsceneWaitMessageBoxClosedCmd*)exec->bytecodePtr;

    u16 messageBoxIndex;

    exec->bytecodePtr += 2;

    messageBoxIndex = cmd->messageBoxIndex;

    exec->bytecodePtr += 2;

    if (!(messageBoxes[messageBoxIndex].flags & MESSAGE_BOX_TEXT_COMPLETE)) {

        exec->waitFrames = 1;
        exec->bytecodePtr -= 4;
        
    }
    
}

void cutsceneHandlerSetMessageBoxViewSpacePosition(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneSetMessageBoxPositionCmd* cmd = (CutsceneSetMessageBoxPositionCmd*)exec->bytecodePtr;

    u16 messageBoxIndex;
    f32 x, y, z;

    exec->bytecodePtr += 2;

    messageBoxIndex = cmd->messageBoxIndex;

    exec->bytecodePtr += 2;

    x = cmd->x;

    exec->bytecodePtr += 2;

    y = cmd->y;

    exec->bytecodePtr += 2;

    z = cmd->z;

    exec->bytecodePtr += 4;

    setMessageBoxViewSpacePosition(messageBoxIndex, x, y, z);
    
}

// reset message box avatar
void cutsceneHandlerResetMessageBoxAvatar(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneResetMessageBoxAvatarCmd* cmd = (CutsceneResetMessageBoxAvatarCmd*)exec->bytecodePtr;

    u16 messageBoxIndex;
    
    exec->bytecodePtr += 2;

    messageBoxIndex = cmd->messageBoxIndex;

    exec->bytecodePtr += 2;

    messageBoxes[messageBoxIndex].flags &= ~MESSAGE_BOX_MODE_NO_AUTO_RESET;

    resetMessageBoxAnimation(messageBoxIndex);
    
}

void cutsceneHandlerEntityRun(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];

        
    Vec3f vec;
    
    exec->bytecodePtr += 2;    

    exec->waitFrames = *(u16*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    exec->entityDirectionOrMapRotation = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    exec->movementDistance = *(u8*)exec->bytecodePtr;
    
    exec->bytecodePtr++;
    exec->bytecodePtr += 2;
    
    if (exec->behaviorFlags & CUTSCENE_ASSET_BEHAVIOR_HOLDING_ANIMATIONS) {
        setEntityDirectionalAnimation(exec->assetIndex, exec->runningHoldingAnimation);
    } else {
        setEntityDirectionalAnimation(exec->assetIndex, exec->runningAnimation);
    }

    setEntityDirection(exec->assetIndex, convertWorldDirectionToScreenDirection(exec->entityDirectionOrMapRotation, gMainMapIndex));
    
    vec = getMovementVectorFromDirection(exec->movementDistance, convertScreenDirectionToWorldDirection(entities[exec->assetIndex].direction, gMainMapIndex), 0.0f);

    exec->frameDelta.x = vec.x;
    exec->frameDelta.y = vec.y;
    exec->frameDelta.z = vec.z;
    
    exec->behaviorFlags |= CUTSCENE_ASSET_BEHAVIOR_RUNNING;
    
}

void cutsceneHandlerSetEntityAnimation(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneEntitySetAnimationCmd* cmd = (CutsceneEntitySetAnimationCmd*)exec->bytecodePtr;

    u16 animation;
    
    exec->bytecodePtr += 2;

    animation = cmd->animation;

    exec->bytecodePtr += 2;
    
    setEntityAnimation(exec->assetIndex, animation);
    
    exec->behaviorFlags &= ~(CUTSCENE_ASSET_BEHAVIOR_MOVING_DEFAULT | CUTSCENE_ASSET_BEHAVIOR_RUNNING);
    
}

void cutsceneHandlerSetEntityDirectionalAnimation(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneEntitySetAnimationWithDirectionCmd* cmd = (CutsceneEntitySetAnimationWithDirectionCmd*)exec->bytecodePtr;

    u16 animation;
    
    exec->bytecodePtr += 2;

    animation = cmd->animation;

    exec->bytecodePtr += 2;
    
    setEntityDirectionalAnimation(exec->assetIndex, animation);
    
    exec->behaviorFlags &= ~(CUTSCENE_ASSET_BEHAVIOR_MOVING_DEFAULT | CUTSCENE_ASSET_BEHAVIOR_RUNNING);
    
}

void cutsceneHandlerSetCallbackBytecodePtr(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];

        
    exec->bytecodePtr += 2;

    exec->entityCollidedWithIndex = *(u16*)exec->bytecodePtr; 
        
    exec->bytecodePtr += 2;

    exec->targetButtonMask = *(u16*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    exec->callbackBytecodePtr = exec->bytecodePtr + *(s16*)exec->bytecodePtr;
    
    exec->bytecodePtr += 2;
    
}

void cutsceneHandlerPauseEntity(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutscenePauseEntityCmd* cmd = (CutscenePauseEntityCmd*)exec->bytecodePtr;

    u16 entityIndex;

    exec->bytecodePtr += 2;

    entityIndex = cmd->entityIndex;

    exec->bytecodePtr += 2;

    pauseEntity(entityIndex);
    
}

void cutsceneHandlerUnpauseEntity(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneUnpauseEntityCmd* cmd = (CutsceneUnpauseEntityCmd*)exec->bytecodePtr;

    u16 entityIndex;

    exec->bytecodePtr += 2;

    entityIndex = cmd->entityIndex;

    exec->bytecodePtr += 2;
    
    unpauseEntity(entityIndex);
    
}

void cutsceneHandlerFlipEntityDirection(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    u16 entityIndex;

    CutsceneFlipEntityDirectionCmd* cmd = (CutsceneFlipEntityDirectionCmd*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    entityIndex = cmd->entityIndex;

    exec->bytecodePtr += 2;
    
    setEntityDirection(exec->assetIndex, (entities[entityIndex].direction + 4) % 8);

}

// set flags on all active sprites, rendered and global
void cutsceneHandlerPauseEntities(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    exec->bytecodePtr += 4;
    
    pauseEntities();
    
}

void cutsceneHandlerUnpauseEntities(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    exec->bytecodePtr += 4;

    unpauseEntities(index);

}

void cutsceneHandlerSetEntityIdleAnimation(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    exec->bytecodePtr = exec->bytecodePtr + 4;

    if (exec->behaviorFlags & CUTSCENE_ASSET_BEHAVIOR_HOLDING_ANIMATIONS) {
        setEntityDirectionalAnimation(exec->assetIndex, exec->idleHoldingAnimation);
    } else {
        setEntityDirectionalAnimation(exec->assetIndex, exec->idleAnimation);
    }
    
}

void cutsceneHandlerSetEntityNonCollidable(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];

    
    exec->bytecodePtr += 4;
    
    setEntityCollidable(exec->assetIndex, FALSE);
    
}

void cutsceneHandlerSetupEntity(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneSetupEntityCmd* cmd = (CutsceneSetupEntityCmd*)exec->bytecodePtr;

    u16 entityIndex;
    u16 entityAssetIndex;
    u16 flag;

    exec->bytecodePtr += 2;

    entityIndex = cmd->entityIndex;

    exec->bytecodePtr += 2;

    entityAssetIndex = cmd->entityAssetIndex;

    exec->bytecodePtr += 2;

    flag = cmd->flag;

    exec->bytecodePtr += 2;

    loadEntity(entityIndex, entityAssetIndex, flag);
    setEntityTrackingTarget(entityIndex, NO_ENTITY, 0xFF);
    setEntityAttachmentOffset(entityIndex, 0, 0, 0);
    setEntityCollidable(entityIndex, TRUE);
    setEntityYMovement(entityIndex, TRUE);
    setEntityTracksCollisions(entityIndex, TRUE);
    enableEntityMovement(entityIndex, TRUE);
    
}

// unused handler
void cutsceneHandlerSetEntityMapSpaceIndependentFlag(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneSetEntityMapSpaceIndependentFlagCmd* cmd = (CutsceneSetEntityMapSpaceIndependentFlagCmd*)exec->bytecodePtr;

    u16 flag;

    exec->bytecodePtr +=  2;

    flag = cmd->flag;

    exec->bytecodePtr += 2;

    setEntityMapSpaceIndependent(exec->assetIndex, flag);

}

void cutsceneHandlerLoadMap(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneLoadMapCmd* cmd = (CutsceneLoadMapCmd*)exec->bytecodePtr;

    u16 mapDataIndex;
    u16 mapIndex;

    exec->bytecodePtr += 2;

    mapDataIndex = cmd->mapDataIndex;

    exec->bytecodePtr += 2;

    mapIndex = cmd->mainMapIndex;

    exec->bytecodePtr += 4;
    
    loadMap(mapDataIndex, mapIndex);

}

void cutsceneHandlerSetEntityMapSpaceIndependent(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    exec->bytecodePtr += 4;

    setEntityMapSpaceIndependent(exec->assetIndex, TRUE);
    
    exec->flags &= ~CUTSCENE_ENTITY_ASSET;
    
}

void cutsceneHandlerSetRGBA(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    u8 r, g, b, a;

    exec->bytecodePtr += 2;

    r = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    g = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    b = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    a = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    exec->bytecodePtr += 2;

    if (r == CUTSCENE_RGBA_USE_MAP_LIGHTING && g == CUTSCENE_RGBA_USE_MAP_LIGHTING && b == CUTSCENE_RGBA_USE_MAP_LIGHTING && a == CUTSCENE_RGBA_USE_MAP_LIGHTING) {

        r = currentMapLightingRGBA.r;
        g = currentMapLightingRGBA.g;
        b = currentMapLightingRGBA.b;
        a = currentMapLightingRGBA.a;

    }

    if (exec->flags & CUTSCENE_SPRITE_ASSET) {
        setSpriteColor(exec->assetIndex, r, g, b, a);
    }
    if (exec->flags & CUTSCENE_ENTITY_ASSET) {
        setEntityColor(exec->assetIndex, r, g, b, a);
    }
    if (exec->flags & CUTSCENE_MAP_ASSET) {
        setMapControllerRGBA(exec->assetIndex, r, g, b, a);
    }
    
}

void cutsceneHandlerUpdateRGBA(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];

    
    u8 r, g, b, a;
    s16 rate;

    exec->bytecodePtr += 2;

    r = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    g = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    b = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    a = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    rate = *(u16*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    if (r == CUTSCENE_RGBA_USE_MAP_LIGHTING && g == CUTSCENE_RGBA_USE_MAP_LIGHTING && b == CUTSCENE_RGBA_USE_MAP_LIGHTING && a == CUTSCENE_RGBA_USE_MAP_LIGHTING) {

        r = targetMapLightingRGBA.r;
        g = targetMapLightingRGBA.g;
        b = targetMapLightingRGBA.b;
        a = targetMapLightingRGBA.a;

        rate = currentMapLightingRGBARate;
        
    }

    if (exec->flags & CUTSCENE_SPRITE_ASSET) {
        updateSpriteRGBA(exec->assetIndex, r, g, b, a, rate);
    }
    if (exec->flags & CUTSCENE_ENTITY_ASSET) {
        updateEntityRGBA(exec->assetIndex, r, g, b, a, rate);
    }
    if (exec->flags & CUTSCENE_MAP_ASSET) {
        setMapControllerRGBAWithTransition(exec->assetIndex, r, g, b, a, rate);
    }
    
}

void cutsceneHandlerUpdateU8Value(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneU8UpdateCmd* cmd = (CutsceneU8UpdateCmd*)exec->bytecodePtr;

    u8* valuePtr;
    s8 value;
    u8 max;
    u8 initial;

    exec->bytecodePtr += 2;

    value = cmd->value;

    exec->bytecodePtr += 2;

    max = cmd->max;

    exec->bytecodePtr += 4;

    valuePtr = cmd->valuePtr;

    exec->bytecodePtr += 4;

    *valuePtr += cutsceneUpdateValue(*valuePtr, value, max);
    
}

void cutsceneHandlerUpdateU16Value(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneU16UpdateCmd* cmd = (CutsceneU16UpdateCmd*)exec->bytecodePtr;

    u16* valuePtr;
    s16 value;
    u16 max;

    exec->bytecodePtr += 2;

    value = cmd->value;

    exec->bytecodePtr += 2;

    max = cmd->max;

    exec->bytecodePtr += 4;

    valuePtr = cmd->valuePtr;

    exec->bytecodePtr += 4;

    *valuePtr += cutsceneUpdateValue(*valuePtr, value, max);
    
}

void cutsceneHandlerUpdateU32Value(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneU32UpdateCmd* cmd = (CutsceneU32UpdateCmd*)exec->bytecodePtr;

    u32* valuePtr;
    s32 value;
    s32 max;

    exec->bytecodePtr += 4;

    value = cmd->value;

    exec->bytecodePtr += 4;

    max = cmd->max;

    exec->bytecodePtr += 4;

    valuePtr = cmd->valuePtr;

    exec->bytecodePtr += 4;

    *valuePtr += cutsceneUpdateValue(*valuePtr, value, max);
    
}

// deactivate map auxillary objects (map objects and weather sprites)
void cutsceneHandlerDeactivateMapObjects(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneDeactivateMapObjectsCmd* cmd = (CutsceneDeactivateMapObjectsCmd*)exec->bytecodePtr;

    u16 mapIndex;
    
    exec->bytecodePtr += 2;

    mapIndex = cmd->mapIndex;

    exec->bytecodePtr += 2;

    unloadMapAssets(mapIndex);

}

void cutsceneHandlerUpdateGlobalRGBA(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    u8 r, g, b, a;
    s16 rate;

    u16 i;

    exec->bytecodePtr += 2;

    r = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    g = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    b = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    a = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    rate = *(u16*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    if (r == CUTSCENE_RGBA_USE_MAP_LIGHTING && g == CUTSCENE_RGBA_USE_MAP_LIGHTING && b == CUTSCENE_RGBA_USE_MAP_LIGHTING && a == CUTSCENE_RGBA_USE_MAP_LIGHTING) {

        r = targetMapLightingRGBA.r;
        g = targetMapLightingRGBA.g;
        b = targetMapLightingRGBA.b;
        a = targetMapLightingRGBA.a;

        rate = currentMapLightingRGBARate;
        
    }

   for (i = 0; i < MAX_ENTITIES; i++) {
       updateEntityRGBA(i, r, g, b, a, rate);
   }

    for (i = 0; i < MAX_MAPS; i++) {
        setMapControllerRGBAWithTransition(i, r, g, b, a, rate);
    }
    
}

void cutsceneHandlerDeactivateSprites(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];

    
    exec->bytecodePtr += 4;
    deactivateSprites();

}

void cutsceneHandlerDeactivateMapControllers(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];

    
    exec->bytecodePtr += 4;
    // deactivate all map controllers
    deactivateAllMapControllers();

}

void cutsceneHandlerWaitRgbaFinished(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    exec->bytecodePtr += 2;
    
    if (exec->flags & CUTSCENE_SPRITE_ASSET) {

        if (checkSpriteRGBAUpdateFinished(exec->assetIndex)) {
            exec->bytecodePtr += 2;
        } else {
            exec->waitFrames = 1;
            exec->bytecodePtr -= 2; 
        }
        
    }

    if (exec->flags & CUTSCENE_ENTITY_ASSET) {
        if (checkSpriteRGBAUpdateFinished(entities[exec->assetIndex].globalSpriteIndex)) {
            exec->bytecodePtr += 2;
        } else {
            exec->waitFrames = 1;
            exec->bytecodePtr -= 2; 
        }
    }

    if (exec->flags & CUTSCENE_MAP_ASSET) {
        if (checkMapRGBADone(mapControllers[exec->assetIndex].mainMapIndex)) {
            exec->bytecodePtr += 2;
        } else {
            exec->waitFrames = 1;
            exec->bytecodePtr -= 2; 
        }
    }
    
}

void cutsceneHandlerCheckEntityCollision(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    u16 entityIndex;
    u16 collisionWidth;
    u16 collisionHeight;

    CutsceneCheckEntityCollisionCmd *cmd = (CutsceneCheckEntityCollisionCmd*)exec->bytecodePtr;

    exec->bytecodePtr += 2;   

    entityIndex = cmd->entityIndex;

    exec->bytecodePtr += 2;

    collisionWidth = cmd->collisionWidth;

    exec->bytecodePtr += 2;

    collisionHeight = cmd->collisionHeight;

    exec->bytecodePtr += 2;

    if (detectEntityOverlap(&entities[exec->assetIndex], entityIndex, 0.0f, 0.0f, collisionWidth, collisionHeight)) {
        exec->bytecodePtr += *(s16*)exec->bytecodePtr;
    } else {
        exec->bytecodePtr += 4;
    }
    
}

void cutsceneHandlerInitializeDialogueSession(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneInitDialogueSessionCmd* cmd = (CutsceneInitDialogueSessionCmd*)exec->bytecodePtr;

    u16 dialoguesIndex;
    u16 dialogueBytecodeAddressIndex;
    u16 dialogueIndex;

    exec->bytecodePtr += 2;

    dialoguesIndex = cmd->dialoguesIndex;

    exec->bytecodePtr += 2;

    dialogueBytecodeAddressIndex = cmd->dialogueBytecodeAddressIndex;

    exec->bytecodePtr += 2;

    dialogueIndex = cmd->dialogueIndex;

    exec->bytecodePtr += 2;

    initializeDialogueSession(dialoguesIndex, dialogueBytecodeAddressIndex, dialogueIndex, 0);
        
}

void cutsceneHandlerWaitForDialogueInput(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneWaitForDialogueInputCmd* cmd = (CutsceneWaitForDialogueInputCmd*)exec->bytecodePtr;

    u16 dialoguesIndex;

    exec->bytecodePtr += 2;

    dialoguesIndex = cmd->dialoguesIndex;

    exec->bytecodePtr += 2;

    if (!(dialogues[dialoguesIndex].sessionManager.flags & DIALOGUE_COMPLETED)) {
        exec->waitFrames = 1;
        exec->bytecodePtr -= 4;
    }
    
}

// branch on dialogue (selected menu row)
void cutsceneHandlerBranchOnDialogue(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneBranchOnDialogueCmd* cmd = (CutsceneBranchOnDialogueCmd*)exec->bytecodePtr;

    u16 dialoguesIndex;
    u16 targetMenuRow;

    exec->bytecodePtr += 2;

    dialoguesIndex = cmd->dialoguesIndex;

    exec->bytecodePtr += 2;

    targetMenuRow = cmd->targetMenuRow;

    exec->bytecodePtr += 4;

    if (dialogues[dialoguesIndex].sessionManager.selectedMenuRow == targetMenuRow) {

        exec->returnPtr = exec->bytecodePtr + 4;
        exec->bytecodePtr += *(s16*)exec->bytecodePtr;
        
    } else {
        exec->bytecodePtr += 4;    
    }
    
}

void cutsceneHandlerWaitEntityAnimation(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    u16* base = exec->bytecodePtr; 
    
    exec->bytecodePtr += 2;

    if (exec->flags & CUTSCENE_ENTITY_ASSET) {

        if (checkSpriteAnimationCycleEnded(entities[exec->assetIndex].globalSpriteIndex)) {
            exec->bytecodePtr += 2;
        } else {
            exec->waitFrames = 1;
            exec->bytecodePtr -= 2;
        }
                
    } else if (exec->flags & CUTSCENE_SPRITE_ASSET) {
    
        exec->bytecodePtr = base;
        exec->waitFrames = 1;

    } else {
    
        exec->bytecodePtr += 2;
    
    }

}

void cutsceneHandlerSetMessageBoxAssetIndices(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneSetMessageBoxAssetsCmd* cmd = (CutsceneSetMessageBoxAssetsCmd*)exec->bytecodePtr;

    u16 messageBoxIndex;
    u8 dialogueWindowIndex;
    u8 overlayIconIndex;
    u8 characterAvatarIndex;

    exec->bytecodePtr += 2;    

    messageBoxIndex = cmd->messageBoxIndex;

    exec->bytecodePtr += 2;

    dialogueWindowIndex = cmd->dialogueWindowIndex;

    exec->bytecodePtr++;

    overlayIconIndex = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    characterAvatarIndex = *(u8*)exec->bytecodePtr;
    
    exec->bytecodePtr++;
    exec->bytecodePtr++;

    setMessageBoxSpriteIndices(messageBoxIndex, dialogueWindowIndex, overlayIconIndex, characterAvatarIndex);

}

void cutsceneHandlerSetEntityTrackingTarget(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneSetEntityTrackingTargetCmd* cmd = (CutsceneSetEntityTrackingTargetCmd*)exec->bytecodePtr;

    u16 targetEntityIndex;
    s16 x, y, z;
    u16 trackingMode;

    exec->bytecodePtr += 2;

    targetEntityIndex = cmd->targetEntityIndex;

    exec->bytecodePtr += 2;

    x = cmd->x;

    exec->bytecodePtr += 2;

    y = cmd->y;

    exec->bytecodePtr += 2;

    z = cmd->z;

    exec->bytecodePtr += 2;

    trackingMode = cmd->trackingMode;

    exec->bytecodePtr++;

    exec->bytecodePtr++;

    setEntityTrackingTarget(exec->assetIndex, targetEntityIndex, trackingMode);
    setEntityAttachmentOffset(exec->assetIndex, x, y, z);
    setEntityCollidable(exec->assetIndex, FALSE);
    setEntityYMovement(exec->assetIndex, FALSE);
    setEntityTracksCollisions(exec->assetIndex, FALSE);
    enableEntityMovement(exec->assetIndex, FALSE);
    
}

void cutsceneHandlerSetHoldingAnimationFlag(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneSetHoldingAnimationFlagCmd* cmd = (CutsceneSetHoldingAnimationFlagCmd*)exec->bytecodePtr;

    u16 useCarryingAnimation;

    exec->bytecodePtr += 2;

    useCarryingAnimation = cmd->useCarryingAnimations;

    exec->bytecodePtr += 2;

    if (useCarryingAnimation) {
        exec->behaviorFlags |= CUTSCENE_ASSET_BEHAVIOR_HOLDING_ANIMATIONS;
    } else {
        exec->behaviorFlags &= ~CUTSCENE_ASSET_BEHAVIOR_HOLDING_ANIMATIONS;
    }
    
}

void cutsceneHandlerWaitMapRotation(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneMapControllerIndexCmd* cmd = (CutsceneMapControllerIndexCmd*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    if (!(mapControllers[cmd->index].flags & (MAP_CONTROLLER_ROTATING_COUNTERCLOCKWISE | MAP_CONTROLLER_ROTATING_CLOCKWISE))) {
        exec->bytecodePtr += 2;
    } else {
        exec->bytecodePtr = cmd;
        exec->waitFrames = 1;
    }

}

void cutsceneHandlerBranchOnEntityDirection(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneBranchOnEntityDirectionCmd* cmd = (CutsceneBranchOnEntityDirectionCmd*)exec->bytecodePtr;

    u16 entityIndex;
    u8 targetDirection;

    exec->bytecodePtr += 2;

    entityIndex = cmd->entityIndex;

    exec->bytecodePtr += 2;

    targetDirection = cmd->targetDirection;

    exec->bytecodePtr++;
    exec->bytecodePtr++;

    if (convertScreenDirectionToWorldDirection(entities[entityIndex].direction, gMainMapIndex) == targetDirection) {

        exec->returnPtr = exec->bytecodePtr + 2;
        exec->bytecodePtr += *(s16*)exec->bytecodePtr;
        return;
        
    }

    exec->bytecodePtr += 2;
    
}

void cutsceneHandlerSetEntityPhysicsFlags(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneSetEntityPhysicsFlagsCmd* cmd = (CutsceneSetEntityPhysicsFlagsCmd*)exec->bytecodePtr;

    u16 mode;

    exec->bytecodePtr += 2;

    mode = cmd->mode;

    exec->bytecodePtr += 2;

    switch (mode) {

        case 0:
            setEntityCollidable(exec->assetIndex, FALSE);
            setEntityTracksCollisions(exec->assetIndex, FALSE);
            enableEntityMovement(exec->assetIndex, FALSE);
            setEntityYMovement(exec->assetIndex, FALSE);
            break;
        case 1:
            setEntityCollidable(exec->assetIndex, FALSE);
            setEntityTracksCollisions(exec->assetIndex, TRUE);
            enableEntityMovement(exec->assetIndex, FALSE);
            setEntityYMovement(exec->assetIndex, TRUE);
            break;
        case 2:
            setEntityCollidable(exec->assetIndex, TRUE);
            setEntityTracksCollisions(exec->assetIndex, TRUE);
            enableEntityMovement(exec->assetIndex, TRUE);
            setEntityYMovement(exec->assetIndex, TRUE);
            break;
        
    }
    
}

void cutsceneHandlerSetEntityPalette(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneSetEntityPaletteCmd* cmd = (CutsceneSetEntityPaletteCmd*)exec->bytecodePtr;

    u16 paletteIndex;

    exec->bytecodePtr += 2;

    paletteIndex = cmd->paletteIndex;

    exec->bytecodePtr += 2;
    
    setEntityPaletteIndex(exec->assetIndex, paletteIndex);

}

void cutsceneHandlerSetEntitySpriteDimensions(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    u8 spriteWidth, spriteHeight;

    exec->bytecodePtr += 2;
    
    spriteWidth = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    spriteHeight = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    setEntitySpriteDimensions(entities[exec->assetIndex].entityAssetIndex, spriteWidth, spriteHeight);
    
}

void cutsceneHandlerSetShadowSpriteIndex(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    u16 entityAssetIndex;
    u16 shadowSpriteIndex;

    CutsceneSetShadowFlagsCmd* cmd = (CutsceneSetShadowFlagsCmd*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    entityAssetIndex = cmd->entityAssetIndex;

    exec->bytecodePtr += 2;

    shadowSpriteIndex = cmd->shadowSpriteIndex;

    exec->bytecodePtr += 4;

    entityAssetDescriptors[entityAssetIndex].shadowSpriteIndex = shadowSpriteIndex;

}

void cutsceneHandlerSetSpriteScale(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    exec->bytecodePtr += 2;

    exec->scale.x = *(s16*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    exec->scale.y = *(s16*)exec->bytecodePtr;
    
    exec->bytecodePtr += 2;
        
    exec->scale.z = *(s16*)exec->bytecodePtr;
    
    exec->bytecodePtr += 2;

    if (exec->flags & CUTSCENE_SPRITE_ASSET) {
        setSpriteScale(exec->assetIndex, exec->scale.x, exec->scale.y, exec->scale.z);
    }
    
}

void cutsceneHandlerSetSpriteBlendMode(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneSetSpriteRenderingLayerCmd* cmd = (CutsceneSetSpriteRenderingLayerCmd*)exec->bytecodePtr;

    u16 blendMode;

    exec->bytecodePtr += 2;

    blendMode = cmd->blendMode;

    exec->bytecodePtr += 2;

    if (exec->flags & CUTSCENE_SPRITE_ASSET) {
        setSpriteBlendMode(exec->assetIndex, blendMode);
    }
    
}

void cutsceneHandlerInitializeMessageBoxType2(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneInitMessageBoxType2Cmd* cmd = (CutsceneInitMessageBoxType2Cmd*)exec->bytecodePtr;

    u16 messageBoxIndex;
    u16 textAddressesIndex;
    u16 textIndex;

    exec->bytecodePtr += 2;

    messageBoxIndex = cmd->messageBoxIndex;

    exec->bytecodePtr += 2;

    textAddressesIndex = cmd->textAddressesIndex;

    exec->bytecodePtr += 2;

    textIndex = cmd->textIndex;

    exec->bytecodePtr += 2;

    initializeMessageBox(messageBoxIndex, textAddressesIndex, textIndex, MESSAGE_BOX_SILENT);

}

void cutsceneHandlerInitMapAddition(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    u16 mapAdditionIndex;
    u16 flag;

    CutsceneInitMapAdditionCmd* cmd = (CutsceneInitMapAdditionCmd*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    mapAdditionIndex = cmd->mapAdditionIndex;

    exec->bytecodePtr += 2;

    flag = cmd->flag;

    exec->bytecodePtr += 4;

    // initialize mapAdditions struct
    activateMapAddition(MAIN_MAP_INDEX, mapAdditionIndex, flag);

}

// branch on random value
void cutsceneHandlerBranchOnRandom(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneBranchOnRandomCmd* cmd= (CutsceneBranchOnRandomCmd*)exec->bytecodePtr;

    u16 min;
    u16 max;
    u16 randomValue;

    exec->bytecodePtr += 2;

    min = cmd->min;

    exec->bytecodePtr += 2;

    max = cmd->max;

    exec->bytecodePtr += 2;

    randomValue = getRandomNumberInRange(0, 100);

    if ((randomValue < min) ^ 1 && (max < randomValue) ^ 1) {

        exec->returnPtr = exec->bytecodePtr + 2;
        exec->bytecodePtr += *(s16*)exec->bytecodePtr;
        
    } else {
        exec->bytecodePtr += 2;
    }

}

void cutsceneHandlerBranchIfU16PtrInRange(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneBranchIfU16PtrInRangeCmd* cmd = (CutsceneBranchIfU16PtrInRangeCmd*)exec->bytecodePtr;

    u16* variablePtr;
    u16* minPtr;
    u16* maxPtr;

    exec->bytecodePtr += 4;

    variablePtr = cmd->variablePtr;

    exec->bytecodePtr += 4;

    minPtr = cmd->minPtr;

    exec->bytecodePtr += 4;

    maxPtr = cmd->maxPtr;

    exec->bytecodePtr += 4;

    if (*variablePtr >= *minPtr && *maxPtr >= *variablePtr) {

        exec->returnPtr = exec->bytecodePtr + 4;
        exec->bytecodePtr += *(s16*)exec->bytecodePtr;
        
    } else {
        exec->bytecodePtr += 4;
    }

}

void cutsceneHandlerPauseExecutor(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutscenePauseExecutorCmd* cmd = (CutscenePauseExecutorCmd*)exec->bytecodePtr;
    u16 executorIndex;
    
    exec->bytecodePtr += 2;

    executorIndex = cmd->executorIndex;

    exec->bytecodePtr += 2;

    if (executorIndex < MAX_BYTECODE_EXECUTORS && (cutsceneExecutors[executorIndex].flags & CUTSCENE_ASSET_ACTIVE)) {
        cutsceneExecutors[executorIndex].flags |= CUTSCENE_PAUSE_EXECUTION;
    }
}

void cutsceneHandlerUnpauseExecutor(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneUnpauseExecutorCmd* cmd = (CutsceneUnpauseExecutorCmd*)exec->bytecodePtr;
    u16 executorIndex;
    
    exec->bytecodePtr += 2;

    executorIndex = cmd->executorIndex;

    exec->bytecodePtr += 2;

    if (executorIndex < MAX_BYTECODE_EXECUTORS && (cutsceneExecutors[executorIndex].flags & CUTSCENE_ASSET_ACTIVE)) {
        cutsceneExecutors[executorIndex].flags &= ~CUTSCENE_PAUSE_EXECUTION;
    }

}

void cutsceneHandlerPauseAllChildExecutors(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    u16 i;

    exec->bytecodePtr += 4;

    for (i = 0; i < MAX_BYTECODE_EXECUTORS; i++) {

        if (i == index) continue;
        // why?
        if (i >= MAX_BYTECODE_EXECUTORS) continue;

        if (cutsceneExecutors[i].flags & CUTSCENE_ASSET_ACTIVE) {
            cutsceneExecutors[i].flags |= CUTSCENE_PAUSE_EXECUTION;
        }

    }

}

void cutsceneHandlerUnpauseAllChildExecutors(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    u16 i;

    exec->bytecodePtr += 4;

    for (i = 0; i < MAX_BYTECODE_EXECUTORS; i++) {

        if (i == index) continue;
        // why?
        if (i >= MAX_BYTECODE_EXECUTORS) continue;

        if (cutsceneExecutors[i].flags & CUTSCENE_ASSET_ACTIVE) {
            cutsceneExecutors[i].flags &= ~CUTSCENE_PAUSE_EXECUTION;
        }

    }
    
}

void cutsceneHandlerSetSpritePalette(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    u16 paletteIndex;

    CutsceneSetSpritePaletteCmd* cmd = (CutsceneSetSpritePaletteCmd*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    paletteIndex = cmd->paletteIndex;

    exec->bytecodePtr += 2;
    
    setSpritePaletteIndex(exec->assetIndex, paletteIndex);
    
}

void cutsceneHandlerBranchIfU8PtrInRange(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneBranchIfU8PtrInRangeCmd* cmd = (CutsceneBranchIfU8PtrInRangeCmd*)exec->bytecodePtr;

    u8* variablePtr;
    u8* minPtr;
    u8* maxPtr;

    exec->bytecodePtr += 4;

    variablePtr = cmd->variablePtr;

    exec->bytecodePtr += 4;

    minPtr = cmd->minPtr;

    exec->bytecodePtr += 4;

    maxPtr = cmd->maxPtr;

    exec->bytecodePtr += 4;

    if (*variablePtr >= *minPtr) {

        if (*maxPtr >= *variablePtr) {
            exec->returnPtr = (u16*)cmd + 10;
            exec->bytecodePtr += *(s16*)exec->bytecodePtr;
            return;
        }
        
    }

    exec->bytecodePtr += 4;
    
}

void cutsceneHandlerSetAudioSequence(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    u16 sequenceIndex;
    u8 *sequenceStart;
    u8 *sequenceEnd;

    CutsceneSetAudioSequenceCmd* cmd = (CutsceneSetAudioSequenceCmd*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    sequenceIndex = cmd->sequenceIndex;

    exec->bytecodePtr += 2;

    sequenceStart = cmd->sequenceStart;

    exec->bytecodePtr += 4;

    sequenceEnd = cmd->sequenceEnd;

    exec->bytecodePtr += 4;    

    setAudioSequence(sequenceIndex, sequenceStart, sequenceEnd);
    setAudioSequenceVolumes(sequenceIndex, 0, 0);
    
}

/*
void cutsceneHandlerSetAudioSequence(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];

 
    u16 index;
    u8 *sequenceStart;
    u8 *sequenceEnd;

    exec->bytecodePtr += 2;

    index = *(s16*)exec->bytecodePtr;
    
    exec->bytecodePtr += 2;
    
    sequenceStart = *(u8**)exec->bytecodePtr;
    
    exec->bytecodePtr += 4;
    
    sequenceEnd = *(u8**)exec->bytecodePtr;
    
    exec->bytecodePtr += 4;    

    setAudioSequence(index, sequenceStart, sequenceEnd);
    setAudioSequenceVolumes(index, 0, 0);
    
}
*/

void cutsceneHandlerStopAudioSequenceWithFadeOut(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneStopSequenceWithFadeCmd* cmd = (CutsceneStopSequenceWithFadeCmd*)exec->bytecodePtr;

    u16 sequenceIndex;
    u32 speed;

    exec->bytecodePtr += 2;

    sequenceIndex = cmd->sequenceIndex;

    exec->bytecodePtr += 2;

    speed = cmd->speed;

    exec->bytecodePtr += 4;

    stopAudioSequenceWithFadeOut(sequenceIndex, speed);
    
}

void cutsceneHandlerSetAudioSequenceVolume(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneSetAudioSequenceVolumeCmd* cmd = (CutsceneSetAudioSequenceVolumeCmd*)exec->bytecodePtr;

    u16 sequenceIndex;
    s32 targetVolume;
    s16 volume;

    exec->bytecodePtr += 2;

    sequenceIndex = cmd->sequenceIndex;

    exec->bytecodePtr += 2;

    targetVolume = cmd->targetVolume;

    exec->bytecodePtr += 2;

    volume = cmd->volume;

    exec->bytecodePtr += 2;    

    setAudioSequenceVolumes(sequenceIndex, targetVolume, volume);
    
}

void cutsceneHandlerSetSfx(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneSetSfxCmd* cmd = (CutsceneSetSfxCmd*)exec->bytecodePtr;

    u32 sfxIndex;
    u16 volume;

    exec->bytecodePtr += 2;

    sfxIndex = cmd->sfxIndex;

    exec->bytecodePtr += 2;

    volume = cmd->volume;

    exec->bytecodePtr += 4;

    sfxIndex++;
    
    setSfx(sfxIndex);
    setSfxVolume(sfxIndex, volume);
    
} 

void cutsceneHandlerIdleWhileAudioSequencePlaying(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneIdleWhileSequencePlayingCmd* cmd = (CutsceneIdleWhileSequencePlayingCmd*)exec->bytecodePtr;

    u16 sequenceIndex;

    exec->bytecodePtr += 2;

    sequenceIndex = cmd->sequenceIndex;

    if (!gAudioSequences[sequenceIndex].flags) {
        exec->bytecodePtr += 2;
    } else {
        exec->bytecodePtr = cmd;
        exec->waitFrames = 1;
    }

}

void cutsceneHandlerUpdateMessageBoxRGBA(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    u16 messageBoxIndex;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    s16 rate;

    CutsceneUpdateMessageBoxRgbaCmd* cmd = (CutsceneUpdateMessageBoxRgbaCmd*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    messageBoxIndex = cmd->messageBoxIndex;

    exec->bytecodePtr += 2;

    r = *(u8*)exec->bytecodePtr;
    
    exec->bytecodePtr++;

    g = *(u8*)exec->bytecodePtr;
    
    exec->bytecodePtr++;

    b = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    a = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    rate = *(u16*)exec->bytecodePtr;

    exec->bytecodePtr += 4;

    setMessageBoxRGBAWithTransition(messageBoxIndex, r, g, b, a, rate);

}

void cutsceneHandlerWaitMessageBoxReady(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    u16 messageBoxIndex;

    CutsceneWaitMessageBoxReadyCmd* cmd = (CutsceneWaitMessageBoxReadyCmd*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    messageBoxIndex = cmd->messageBoxIndex;

    exec->bytecodePtr += 2;

    if (!checkMessageBoxRGBAComplete(messageBoxIndex)) {
        exec->waitFrames = 1;
        exec->bytecodePtr -= 4;
    }
    
}

void cutsceneHandlerSetSpriteBilinearFiltering(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneSetSpriteBilinearCmd* cmd = (CutsceneSetSpriteBilinearCmd*)exec->bytecodePtr;
    u16 useBilinearFiltering;

    exec->bytecodePtr += 2;

    useBilinearFiltering = cmd->useBilinearFiltering;

    exec->bytecodePtr += 2;

    setBilinearFiltering(exec->assetIndex, useBilinearFiltering);
    
}

void cutsceneHandlerSetMapAddition(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    CutsceneSetMapAdditionCmd* cmd = (CutsceneSetMapAdditionCmd*)exec->bytecodePtr;

    u16 mapAdditionIndex;
    u8 x;
    u8 z;

    exec->bytecodePtr += 2;

    mapAdditionIndex = cmd->mapAdditionIndex;

    exec->bytecodePtr += 2;

    x = cmd->x;

    exec->bytecodePtr++;

    z = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    exec->bytecodePtr += 2;
    
    setMapAdditionIndexFromCoordinates(MAIN_MAP_INDEX, mapAdditionIndex, x, z);
    setGridToTileTextureMappings(MAIN_MAP_INDEX);
    
}

void cutsceneHandlerSetMapGroundObject(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];


    u16 spriteIndex;
    u8 x;
    u8 z;

    CutsceneSetMapGroundObjectCmd* cmd = (CutsceneSetMapGroundObjectCmd*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    spriteIndex = cmd->spriteIndex;

    exec->bytecodePtr += 2;

    x = cmd->x;

    exec->bytecodePtr++;
    
    z = *(u8*)exec->bytecodePtr;
    
    exec->bytecodePtr++;
    
    exec->bytecodePtr += 2;
    
    setMapGroundObjectSpriteIndex(MAIN_MAP_INDEX, spriteIndex, x, z);
    setGroundObjects(MAIN_MAP_INDEX);
    
}

void cutsceneHandlerSetMessageInterpolation(u16 index) {
    CutsceneExecutor *exec = &cutsceneExecutors[index];

    
    s16 messageBoxIndex;
    s16 rate;
    u8 flag;

    exec->bytecodePtr += 2;

    rate = *(s16*)exec->bytecodePtr;

    exec->bytecodePtr += 2;

    messageBoxIndex = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    flag = *(u8*)exec->bytecodePtr;

    exec->bytecodePtr++;

    exec->bytecodePtr += 2;
    
    setMessageBoxInterpolationWithFlags(messageBoxIndex, rate, flag);
    
}