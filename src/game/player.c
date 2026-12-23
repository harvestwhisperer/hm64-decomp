#include "common.h"

#include "game/player.h"

#include "system/controller.h"
#include "system/entity.h"
#include "system/graphic.h"
#include "system/mapController.h"
#include "system/math.h"

#include "game/animals.h"
#include "game/cutscenes.h"
#include "game/game.h"
#include "game/gameAudio.h"
#include "game/gameStatus.h"
#include "game/items.h"
#include "game/level.h"
#include "game/levelInteractions.h"
#include "game/groundObjects.h"
#include "game/npc.h"
#include "game/shop.h"
#include "game/time.h"
#include "game/transition.h"
#include "game/weather.h"

#include "mainLoop.h"
#include "mainproc.h"

#include "assetIndices/entities.h"
#include "assetIndices/maps.h"
#include "assetIndices/sfxs.h"
#include "assetIndices/sprites.h"

#include "data/animation/entityAnimationScripts/animationLabels/player.h"

// bss
Player gPlayer;
// counter until napping animation
u16 playerIdleCounter;

// shared bss
u8 gAlcoholTolerance;
// u8 gHappiness;
u8 gMaximumStamina;
u8 gPlayerBirthdaySeason;
u8 gToolboxSlots[8 * 4];

// data
// indexed by gSpawnPointIndex
Vec3f spawnPointToPlayerCoordinates[] = {
    { -352.0f, 0.0f, -16.0f },
    { -544.0f, 0.0f, 144.0f },
    { -128.0f, 0.0f, -336.0f },
    { 64.0f, 0.0f, -368.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { -448.0f, 0.0f, -96.0f },
    { -272.0f, 0.0f, 326.0f },
    { -448.0f, 0.0f, -80.0f },
    { -352.0f, 0.0f, 144.0f },
    { -48.0f, 0.0f, 112.0f },
    { -176.0f, 0.0f, 16.0f },
    { -48.0f, 0.0f, -48.0f },
    { 48.0f, 0.0f, 64.0f },
    { 48.0f, 0.0f, 64.0f },
    { 96.0f, 0.0f, 48.0f },
    { 64.0f, 0.0f, -144.0f },
    { -16.0f, 0.0f, 208.0f },
    { -16.0f, 0.0f, 80.0f },
    { 240.0f, 0.0f, -16.0f },
    { 128.0f, 0.0f, -16.0f },
    { 64.0f, 0.0f, 240.0f },
    { -176.0f, 0.0f, -304.0f },
    { -224.0f, 0.0f, -144.0f },
    { -224.0f, 0.0f, 48.0f },
    { 96.0f, 0.0f, -304.0f },
    { -16.0f, 0.0f, 320.0f },
    { -160.0f, 0.0f, 128.0f },
    { 0.0f, 0.0f, -416.0f },
    { 96.0f, 0.0f, 224.0f },
    { -16.0f, 0.0f, -192.0f },
    { -224.0f, 0.0f, 240.0f },
    { -112.0f, 0.0f, 128.0f },
    { -176.0f, 0.0f, -480.0f },
    { 64.0f, 0.0f, -416.0f },
    { -96.0f, 0.0f, 112.0f },
    { -192.0f, 0.0f, 16.0f },
    { -384.0f, 0.0f, 288.0f },
    { 96.0f, 0.0f, -64.0f },
    { 0.0f, 0.0f, 0.0f },
    { -512.0f, 0.0f, -208.0f },
    { 176.0f, 0.0f, -480.0f },
    { 448.0f, 0.0f, -464.0f },
    { 320.0f, 0.0f, -208.0f },
    { 112.0f, 0.0f, -304.0f },
    { -368.0f, 0.0f, -80.0f },
    { 320.0f, 0.0f, 160.0f },
    { 80.0f, 0.0f, -144.0f },
    { 176.0f, 0.0f, 144.0f },
    { 16.0f, 0.0f, 112.0f },
    { 464.0f, 0.0f, -48.0f },
    { 192.0f, 0.0f, 384.0f },
    { 304.0f, 0.0f, -144.0f },
    { 224.0f, 0.0f, 240.0f },
    { -272.0f, 0.0f, 240.0f },
    { -176.0f, 0.0f, 240.0f },
    { -80.0f, 0.0f, -128.0f },
    { -416.0f, 0.0f, -160.0f },
    { -384.0f, 0.0f, -80.0f },
    { -384.0f, 0.0f, 176.0f },
    { -256.0f, 0.0f, 384.0f },
    { 288.0f, 0.0f, 160.0f },
    { 448.0f, 0.0f, 80.0f },
    { -240.0f, 0.0f, -192.0f },
    { -304.0f, 0.0f, -112.0f },
    { -400.0f, 0.0f, 176.0f },
    { 368.0f, 0.0f, -64.0f },
    { -64.0f, 0.0f, 0.0f },
    { 176.0f, 0.0f, -192.0f },
    { 80.0f, 0.0f, 160.0f },
    { -32.0f, 0.0f, -224.0f },
    { -304.0f, 0.0f, -128.0f },
    { 256.0f, 0.0f, -80.0f },
    { -32.0f, 0.0f, 80.0f },
    { -80.0f, 0.0f, -16.0f },
    { -16.0f, 0.0f, 96.0f },
    { 80.0f, 0.0f, -144.0f },
    { 32.0f, 0.0f, 64.0f },
    { 32.0f, 0.0f, -16.0f },
    { -48.0f, 0.0f, 240.0f },
    { -96.0f, 0.0f, -144.0f },
    { -16.0f, 0.0f, 128.0f },
    { -176.0f, 0.0f, -96.0f },
    { 64.0f, 0.0f, -16.0f },
    { -160.0f, 0.0f, 48.0f },
    { -32.0f, 0.0f, 48.0f },
    { -16.0f, 0.0f, 64.0f },
    { -112.0f, 0.0f, 64.0f },
    { 64.0f, 0.0f, 16.0f },
    { 48.0f, 0.0f, 64.0f },
    { -144.0f, 0.0f, 32.0f },
    { 96.0f, 0.0f, 48.0f },
    { 48.0f, 0.0f, 80.0f },
    { -32.0f, 0.0f, 96.0f },
    { -16.0f, 0.0f, 32.0f },
    { -16.0f, 0.0f, 96.0f },
    { -16.0f, 0.0f, 96.0f },
    { 192.0f, 0.0f, -144.0f },
    { -256.0f, 0.0f, 80.0f },
    { 192.0f, 0.0f, 112.0f },
    { 64.0f, 0.0f, -16.0f },
    { -32.0f, 0.0f, 96.0f },
    { -144.0f, 0.0f, 64.0f },
    { 64.0f, 0.0f, 80.0f },
    { 32.0f, 0.0f, -16.0f },
    { -112.0f, 0.0f, 32.0f },
    { 32.0f, 0.0f, 32.0f },
    { -16.0f, 0.0f, 64.0f },
    { 96.0f, 0.0f, -160.0f },
    { -32.0f, 0.0f, 80.0f },
    { 128.0f, 0.0f, 0.0f },
    { -352.0f, 0.0f, -64.0f },
    { 80.0f, 0.0f, -80.0f },
    { 0.0f, 0.0f, 0.0f },
};

// indexed by gSpawnPointIndex
u8 playerDefaultStartingDirections[] = {
    DIRECTION_S, 
    DIRECTION_E, 
    DIRECTION_S, 
    DIRECTION_S, 
    DIRECTION_S, 
    DIRECTION_S, 
    DIRECTION_S, 
    DIRECTION_E, 
    DIRECTION_W, 
    DIRECTION_W, 
    DIRECTION_N, 
    DIRECTION_E, 
    DIRECTION_S, 
    DIRECTION_N, 
    DIRECTION_N, 
    DIRECTION_W, 
    DIRECTION_S, 
    DIRECTION_N, 
    DIRECTION_N, 
    DIRECTION_W, 
    DIRECTION_W, 
    DIRECTION_N, 
    DIRECTION_S, 
    DIRECTION_E, 
    DIRECTION_E, 
    DIRECTION_S, 
    DIRECTION_N, 
    DIRECTION_E, 
    DIRECTION_E, 
    DIRECTION_W, 
    DIRECTION_S, 
    DIRECTION_E, 
    DIRECTION_S, 
    DIRECTION_S, 
    DIRECTION_W, 
    DIRECTION_W, 
    DIRECTION_E, 
    DIRECTION_N, 
    DIRECTION_S, 
    DIRECTION_N, 
    DIRECTION_E, 
    DIRECTION_S, 
    DIRECTION_W, 
    DIRECTION_S, 
    DIRECTION_E, 
    DIRECTION_S, 
    DIRECTION_N, 
    DIRECTION_S, 
    DIRECTION_E, 
    DIRECTION_W, 
    DIRECTION_W, 
    DIRECTION_N, 
    DIRECTION_S, 
    DIRECTION_S, 
    DIRECTION_S, 
    DIRECTION_S, 
    DIRECTION_S, 
    DIRECTION_S, 
    DIRECTION_E, 
    DIRECTION_E, 
    DIRECTION_N, 
    DIRECTION_E, 
    DIRECTION_W, 
    DIRECTION_S, 
    DIRECTION_E, 
    DIRECTION_S, 
    DIRECTION_E, 
    DIRECTION_S, 
    DIRECTION_S, 
    DIRECTION_N, 
    DIRECTION_S, 
    DIRECTION_E, 
    DIRECTION_W, 
    DIRECTION_N, 
    DIRECTION_N, 
    DIRECTION_N, 
    DIRECTION_S, 
    DIRECTION_N, 
    DIRECTION_W, 
    DIRECTION_N, 
    DIRECTION_E, 
    DIRECTION_N, 
    DIRECTION_W, 
    DIRECTION_W, 
    DIRECTION_W, 
    DIRECTION_E, 
    DIRECTION_N, 
    DIRECTION_E, 
    DIRECTION_W, 
    DIRECTION_N, 
    DIRECTION_E, 
    DIRECTION_W, 
    DIRECTION_W, 
    DIRECTION_N, 
    DIRECTION_N, 
    DIRECTION_N, 
    DIRECTION_N, 
    DIRECTION_W, 
    DIRECTION_E, 
    DIRECTION_W, 
    DIRECTION_W, 
    DIRECTION_N, 
    DIRECTION_E, 
    DIRECTION_W, 
    DIRECTION_W, 
    DIRECTION_E, 
    DIRECTION_W, 
    DIRECTION_N, 
    DIRECTION_S, 
    DIRECTION_N, 
    DIRECTION_W, 
    DIRECTION_S, 
    DIRECTION_S, 
    DIRECTION_W, 
    DIRECTION_S, 
    DIRECTION_S
};

u8 toolToFatigueScore[MAX_TOOLS][3] = {
    { 0, 0, 0 },
    { 2, 4, 6 },
    { 2, 4, 6 },
    { 1, 2, 3 },
    { 1, 2, 3 },
    { 1, 2, 6 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 1, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

// rodata
// forward declaration
static const s8 directionToTileDeltaX[12];
static const s8 directionToTileDeltaZ[12]; 
static const u8 toolHeldItemIndices[5][3];

// forward declarations
void handleItemLevelInteraction(u8 arg0); 
u8 checkAndTriggerStaminaExhaustion(u8);                 
bool checkTooFatiguedToUseTool(void);
void handleToolAction(void);
void handleThrowItemAction(void);
void handlePutItemInShippingBinAction(void);
void handlePickUpItemAction(void);
void handlePlaceItemAction(void);
void handleEatAction(void);
void handleGetIntoBedAction(void);
void handleIdleNapAction(void);
void handleTurnOnTVAction(void);
void handleShopItemAction(void);
void handleJumpAction(void);
void handleMountHorseAction(void);
void handleDismountHorseAction(void);
void handleWalkDownStairsAction(void);
void handleToiletAction(void);
void handleBathingAction(void);
void handleHotSpringAction(void);
void handleWhistleForDogAction(void);
void handleWhistleForHorseAction(void);
void handleDrinkAction(void);
void handleUnusedAction21(void);
void handleFishingAction(void);
void handleUnusedAction23(void);
void handleUnusedAction24(void);
void handleStaminaExhaustionAction(void);
void handleUnusedAction25(void);
void handleTreeClimbingAction(void);
void handleToolAcquisitionAction(void);
void handleJumpDownAction(void);
void handleReadLibraryBookAction(void);
void handlePutFoodInDogBowlAction(void);
void handleDropItemInWaterAction(void);
void handleUnusedAction33(void);
void handleAcquireMusicBoxAction(void);
void handleThrowItemAnimation(void);
void handleToolAnimation(void);
void handleShippingAnimation(void);
void handlePickUpAnimation(void);
void handlePlaceItemAnimation(void);
void handleEatAnimation(void);
void handleStaminaExhaustionAnimation(void);
void handleFatigueThresholdAnimation(void);
void handleIdleNapAnimation(void);
void handleUnusedAnimation29(void);
void handleLibraryBookReadAnimation(void);
void handlePutFoodInDogBowlAnimation(void);
void handleDropItemInWaterAnimation(void);
void handleDrinkAlcoholAnimation(void);
void handleAcquireMusicBoxAnimation(void);
void handleGetIntoBedAnimation(void);
void handleTurnOnTVAnimation(void);
void handleShopAnimation(void);
void handleJumpAnimation(void);
void handleMountHorseAnimation(void);
void handleDismountHorseAnimation(void);
void handleUnusedAnimation17(void);
void handleUnusedAnimation18(void);
void handleUnusedAnimation30(void);
void handleWhistleForDogAnimation(void);
void handleWhistleForHorseAnimation(void);
void handleDrinkingAnimation(void);
void handlePutItemInRucksackAnimation(void);
void handleFishingRodAnimation(void);
void handleUnusedAnimation24(void);
void handleUnusedAnimation25(void);
void handleClimbTreeAnimation(void);
void handleToolAcquisitionAnimation(void);
void handleToolUseAnimation(u16, u16);
void handleSickleAnimation();                                  
void handleHoeAnimation();                                  
void handleAxAnimation();                                  
void handleHammerAnimation();                                  
void handleWateringCanAnimation();                                  
void handleMilkerAnimation();                                  
void handleBellAnimation();                                  
void handleBrushAnimation();                                  
void handleClippersAnimation();                                  
void handleTurnipSeedsAnimation();                                  
void handlePotatoSeedsAnimation();                                  
void handleCabbageSeedsAnimation();                                  
void handleTomatoSeedsAnimation();                                  
void handleCornSeedsAnimation();                                  
void handleEggplantSeedsAnimation();                                  
void handleStrawberrySeedsAnimation();                                  
void handleMoonDropSeedsAnimation();                                  
void handlePinkCatMintSeedsAnimation();                                  
void handleBlueMistSeedsAnimation();                                  
void handleChickenFeedAnimation();                                  
void handleBallAnimation();                                  
void handleFeedingBottleAnimation();                                  
void handleUnusedTool23Animation();                                  
void handleFishingPoleAnimation();                                  
void handleMiraclePotionAnimation();                                  
void handleCowMedicineAnimation();                                  
void handleGrassSeedsAnimation();                                  
void handleBlueFeatherAnimation();                                  
void handleEmptyBottleAnimation();      
void dismountHorse(void);    
void handlePlayerInput(void);         
void handleOcarinaAction(void);
void handleOcarinaAnimation(void);                        

static inline void resetAction() {
    gPlayer.actionPhaseFrameCounter = 0;
    gPlayer.actionPhase = 0;
    gPlayer.actionHandler = 0;
    gPlayer.animationHandler = 0;
}

static inline void startAction(u8 action, u8 animationHandler) {
    gPlayer.actionHandler = action;
    gPlayer.actionPhaseFrameCounter = 0;
    gPlayer.actionPhase = 0;
    gPlayer.animationHandler = animationHandler;
}

static inline void resetMovement() {
    gPlayer.movementVector.x = 0.0f;
    gPlayer.movementVector.y = 0.0f;
    gPlayer.movementVector.z = 0.0f;
    gPlayer.actionPhaseFrameCounter = 0;
}

// TODO: improve label
static inline void reset() {
    gPlayer.actionPhaseFrameCounter = 0;
    gPlayer.actionPhase = 0;
}

void setupPlayerEntity(u16 spawnPoint, u8 resetPlayer) {
 
    loadEntity(ENTITY_PLAYER, 0, TRUE);

    setEntityCollidable(ENTITY_PLAYER, TRUE);
    setEntityYMovement(ENTITY_PLAYER, TRUE);
    setCameraTrackingEntity(ENTITY_PLAYER, TRUE);
    setEntityMapSpaceIndependent(ENTITY_PLAYER, TRUE);

    setEntityColor(ENTITY_PLAYER, globalLightingRGBA.r, globalLightingRGBA.g, globalLightingRGBA.b, globalLightingRGBA.a);
    setEntityShadow(ENTITY_PLAYER, 0);

    if (resetPlayer) {
        gPlayer.coordinates.x = spawnPointToPlayerCoordinates[spawnPoint].x;
        gPlayer.coordinates.y = spawnPointToPlayerCoordinates[spawnPoint].y;
        gPlayer.coordinates.z = spawnPointToPlayerCoordinates[spawnPoint].z;
        gPlayer.direction = playerDefaultStartingDirections[spawnPoint];
    }

    setEntityDirection(ENTITY_PLAYER, convertWorldDirectionToScreenDirection(gPlayer.direction, MAIN_MAP_INDEX));
    setEntityCoordinates(ENTITY_PLAYER, gPlayer.coordinates.x, gPlayer.coordinates.y, gPlayer.coordinates.z);

    toolUse.stumpHitCounter = 0;
    toolUse.stumpHitPositionX = 0;
    toolUse.stumpHitPositionZ = 0;
    toolUse.boulderHitCounter = 0;
    toolUse.boulderHitPositionX = 0;
    toolUse.boulderHitPositionZ = 0;

}

void initializePlayerHeldItem(void) {

    if (gPlayer.heldItem) {
        
        switch (gPlayer.heldItem) {

            case DOG_HELD_ITEM ... 0x6F:
            case BABY_HELD_ITEM ... 0xC9:
            case PUPPY_1_HELD_ITEM ... 0xB2:
                gPlayer.itemInfoIndex = initializeHeldItem(0, ITEM_STATE_HELD, gPlayer.heldItem, ITEM_CONTEXT_HAS_DIRECTION_FRAME, ITEM_CONTEXT_USE_ATTACHMENT);
                break;
            default:
                gPlayer.itemInfoIndex = initializeHeldItem(0, ITEM_STATE_HELD, gPlayer.heldItem, 0, ITEM_CONTEXT_USE_ATTACHMENT);
                break;
            
        }
        
        setItemAttachmentOffset(0, 0, 14.0f, 20.0f);
        
    } else {
        gItemBeingHeld = 0xFF;
        clearHeldItemSlot(gPlayer.itemInfoIndex);
    }
    
}

inline u8 addItemToRucksack(u8 item) {

    u8 i;
    u8 found = 0xFF;

    for (i = 0; i < MAX_RUCKSACK_SLOTS && found == 0xFF; i++) {
        if (gPlayer.belongingsSlots[i] == 0) {
            gPlayer.belongingsSlots[i] = item;
            found = 1;
        }
    }

    return found;    
    
}

u8 storeTool(u8 tool) {

    u8 i;
    u8 found = 0xFF;

    for (i = 0; i < MAX_TOOL_SLOTS_RUCKSACK && found == 0xFF; i++) {
        if (gPlayer.toolSlots[i] == tool) {
            found = 1;
        }
    }

    if (found == 0xFF) {
        for (i = 0; i < MAX_TOOLBOX_SLOTS && found == 0xFF; i++) {
            if (gToolboxSlots[i] == tool) {
                found = 2;
            }
        }
    }

    if (found == 0xFF) {
        for (i = 0; i <  MAX_TOOL_SLOTS_RUCKSACK && found == 0xFF; i++) {
            if (gPlayer.toolSlots[i] == 0) {
                gPlayer.toolSlots[i] = tool;
                found = 1;
            }
        }
    }

    if (found == 0xFF) {
        for (i = 0; i < MAX_TOOLBOX_SLOTS && found == 0xFF; i++) {
            if (gToolboxSlots[i] == 0) {
                gToolboxSlots[i] = tool;
                found = 2;
            }
        }
    }
    
    return found;

}

u8 removeTool(u8 tool) {

    u8 i;
    u8 found = 0xFF;

    for (i = 0; i < MAX_TOOL_SLOTS_RUCKSACK && found == 0xFF; i++) {
        if (gPlayer.toolSlots[i] == tool) {
            gPlayer.toolSlots[i] = 0;
            found = 1;
        }
    }

    if (found == 0xFF) {
        for (i = 0; i < MAX_TOOLBOX_SLOTS && found == 0xFF; i++) {
            if (gToolboxSlots[i] == tool) {
                gToolboxSlots[i] = 0;
                found = 2;
            }
        }
    }

    return found;

}

inline u8 acquireKeyItem(u8 item) {

    u8 i;
    u8 found = 0xFF;

    for (i = 0; i < MAX_KEY_ITEMS && found == 0xFF; i++) {
        if (gPlayer.keyItemSlots[i] == 0) {
            gPlayer.keyItemSlots[i] = item;
            found = 1;
        }
    }
    
    return found;

}

u8 removeKeyItem(u8 item) {

    u8 i;
    u8 found = 0xFF;

    for (i = 0; i < MAX_KEY_ITEMS && found == 0xFF; i++) {
        if (gPlayer.keyItemSlots[i] == item) {
            gPlayer.keyItemSlots[i] = 0;
            found = 1;
        }
    }
    
    return found;

}

bool checkHaveTool(u8 tool) {

    u8 i;
    bool found = 0;

    for (i = 0; i < MAX_TOOL_SLOTS_RUCKSACK && !found; i++) {
    
        if (gPlayer.toolSlots[i] == tool) {
            found = 1;
        }
    
    }

    if (!found) {

        for (i = 0; i < MAX_TOOLBOX_SLOTS && !found; i++) {
            if (gToolboxSlots[i] == tool) {
                found = 2;
            }
        }

    }

    return found;

}

inline bool checkHaveKeyItem(u8 item) {

    u8 i;
    bool found = FALSE;
    
    for (i = 0; i < MAX_KEY_ITEMS && !found; i++) {

        if (gPlayer.keyItemSlots[i] == item) {
            found = TRUE;
        }
        
    }

    return found;

}

void syncPlayerCoordinatesFromEntity(void) {
    gPlayer.coordinates.x = entities[ENTITY_PLAYER].coordinates.x;
    gPlayer.coordinates.y = entities[ENTITY_PLAYER].coordinates.y;
    gPlayer.coordinates.z = entities[ENTITY_PLAYER].coordinates.z;
}

static const s8 directionToTileDeltaX[12] = { 0, -1, -1, -1, 0, 1, 1, 1, 0, 0, 0, 0 };
static const s8 directionToTileDeltaZ[12] = { 1, 1, 0, -1, -1, -1, 0, 1, 0, 0, 0, 0 };

Vec3f getOffsetTileCoordinates (f32 range, u8 directionalOffset) {
    
    Vec3f tileCoordinates;

    tileCoordinates = getEntityTileCoordinates(ENTITY_PLAYER);

    if (tileCoordinates.y != 65535.0f) {

        tileCoordinates.x += directionToTileDeltaX[convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, gMainMapIndex)] * range;
        tileCoordinates.z += directionToTileDeltaZ[convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, gMainMapIndex)] * range;

        if (directionalOffset != 8) {
            
            tileCoordinates.x += directionToTileDeltaX[((entities[ENTITY_PLAYER].direction + getCurrentMapRotation(gMainMapIndex) + directionalOffset) % 8)];
            tileCoordinates.z += directionToTileDeltaZ[((entities[ENTITY_PLAYER].direction + getCurrentMapRotation(gMainMapIndex) + directionalOffset) % 8)];
            
        }
    }

    return tileCoordinates;
    
}

/* Action handling */

void setPlayerAction(u16 action, u16 animationHandler) {

    if (action != 0xFF) {
        gPlayer.actionPhaseFrameCounter = 0;
        gPlayer.actionPhase = 0;
        gPlayer.actionHandler = action;
    }

    if (animationHandler != 0xFF) {
        gPlayer.animationHandler = animationHandler;
    }
    
}

void updatePlayerAction(void) {

    if (gPlayer.actionHandler == 0) {
        // handle button input
        handlePlayerInput();
    }
    
    switch (gPlayer.actionHandler - 1) {
        case (TOOL_USE - 1):
            handleToolAction();
            break;
        case (DISCARDING_ITEM - 1):
            handleThrowItemAction();
            break;
        case (SHIPPING_ITEM - 1):
            handlePutItemInShippingBinAction();
            break;
        case (PICKING_UP_ITEM - 1):
            handlePickUpItemAction();
            break;
        case (PLACING_ITEM - 1):
            handlePlaceItemAction();
            break;
        case (EATING - 1):
            handleEatAction();
            break;
        case (GETTING_INTO_BED - 1):
            handleGetIntoBedAction();
            break;
        case (IDLE_NAP - 1):
            handleIdleNapAction();
            break;
        case (WATCHING_TV - 1):
            handleTurnOnTVAction();
            break;
        case (SHOPPING - 1):
            handleShopItemAction();
            break;
        case (JUMPING - 1):
            handleJumpAction();
            break;
        case (MOUNTING_HORSE - 1):
            handleMountHorseAction();
            break;
        case (DISMOUNTING_HORSE - 1):
            handleDismountHorseAction();
            break;
        case (WALKING_DOWN_STAIRS - 1):
            handleWalkDownStairsAction();
            break;
        case (USING_TOILET - 1):
            handleToiletAction();
            break;
        case (BATHING - 1):
            handleBathingAction();
            break;
        case (USING_HOT_SPRINGS - 1):
            handleHotSpringAction();
            break;
        case (WHISTLING_FOR_DOG - 1):
            handleWhistleForDogAction();
            break;
        case (WHISTLING_FOR_HORSE - 1):
            handleWhistleForHorseAction();
            break;
        case (DRINKING - 1):
            handleDrinkAction();
            break;
        case (STORING_ITEM_IN_RUCKSACK - 1):
            handleUnusedAction21();
            break;
        case (FISHING - 1):
            handleFishingAction();
            break;
        case 22:
            handleUnusedAction23();
            break;
        case 23:
            handleUnusedAction24();
            break;
        case (STAMINA_EXHAUSTION - 1):
            handleStaminaExhaustionAction();
            break;
        case (FATIGUE_THRESHOLD - 1):
            handleUnusedAction25();
            break;
        case (CLIMBING_TREE - 1):
            handleTreeClimbingAction();
            break;
        case (ACQUIRING_TOOL - 1):
            handleToolAcquisitionAction();
            break;
        case (JUMPING_DOWN - 1):
            handleJumpDownAction();
            break;
        case (READING_LIBRARY_BOOK - 1):
            handleReadLibraryBookAction();
            break;
        case (PUTTING_FOOD_IN_DOG_BOWL - 1):
            handlePutFoodInDogBowlAction();
            break;
        case (DROPPING_ITEM_IN_WATER - 1):
            handleDropItemInWaterAction();
            break;
        case 32:
            handleUnusedAction33();
            break;
        case (ACQUIRING_MUSIC_BOX - 1):
            handleAcquireMusicBoxAction();
            break;
        case (PLAYING_OCARINA - 1):
            handleOcarinaAction();
            break;
    }
    
    updateHeldItemState();
    processToolUseState();

}

void handlePlayerInput(void) {

    Vec3f vec;
    Vec3f vec3;
    
    u8 temp;
    f32 tempAnalogStickMagnitude;
    
    u8 horseResult;
    u8 npcResult;
    
    u8 direction;
    u8 groundObjectIndex;

    bool set;

    set = FALSE;
    temp = 0;

    gPlayer.groundObjectIndex = getGroundObjectIndexFromPlayerPosition(0.6f, 8);

    if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
        controllers[CONTROLLER_1].button &= BUTTON_A;
        controllers[CONTROLLER_1].buttonPressed &= BUTTON_A;
    }
    
    if (handleLevelInteraction(gBaseMapIndex)) {
        set = TRUE;
        temp = 0xFF;
    }

    checkEntityProximity(ENTITY_PLAYER, 0.0f, 8.0f, BUTTON_A);

    horseResult = handleHorseGrownPlayerInteraction();
    npcResult = checkNPCInteraction();

    if (!set && npcResult == 1) {
        temp = 0xFF;
        pauseGameplay();
        setMainLoopCallbackFunctionIndex(DIALOGUE);
        set = TRUE;
        resetAction();
    }

    // baby
    if (!set && npcResult == 2) {
        temp = 0xFF;
        set = TRUE;
        setPlayerAction(PICKING_UP_ITEM, ANIM_PICKING_UP_ITEM);
    }

    if (!set) {
        if (handlePlayerAnimalInteraction()) {
            set = TRUE;
            temp = 0xFF;
        }
    }

    if (!set) {
        if (!(gPlayer.flags & PLAYER_RIDING_HORSE) && handlePickUpGroundItem()) {
            set = TRUE;
            temp = 0xFF;
            setPlayerAction(PICKING_UP_ITEM, ANIM_PICKING_UP_ITEM);
        }
        
    }

    if (!set) {
        
        // jump over logs
        if (gBaseMapIndex == FARM && gPlayer.groundObjectIndex == LOG) {

            if ((getAnalogStickMagnitude(CONTROLLER_1) / 1.2f) > 4.6) {
                
                if (!checkTerrainCollisionInDirection(ENTITY_PLAYER, 52, convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX))) {

                    vec3 = projectEntityPosition(ENTITY_PLAYER, 52, convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX));

                    groundObjectIndex = getGroundObjectIndexFromCoordinates(vec3.x, vec3.z);

                    if (groundObjectIndex == 0xFF || getGroundObjectPlayerInteractionsFlags(groundObjectIndex) & 8) {
                        
                        setDailyEventBit(SUSPEND_TIME_DURING_ANIMATION);
                        set = TRUE;
                        temp = 0xFF;
                        startAction(JUMPING, ANIM_JUMPING);
                        
                    }
                    
                } 
            }
        }
        
    }

    if (!set) {
        if (checkButtonPressed(CONTROLLER_1, BUTTON_C_DOWN)) {
            if (gPlayer.heldItem && getItemFlags(gPlayer.heldItem) & ITEM_EATABLE) {
                set = TRUE;
                startAction(EATING, ANIM_EATING);
            }
        }
    }

    if (!checkDailyEventBit(EGG_FESTIVAL_HOLDING_EGG)) {

        if (!set) {
        
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                
                if (entities[ENTITY_PLAYER].collision == 0xFFFF || horseResult > 0) {
                   
                    if (!(gPlayer.flags & PLAYER_RIDING_HORSE)) {
                    
                        if (gPlayer.heldItem) {
                            set = TRUE; 
                            handleItemLevelInteraction(horseResult);
                            temp = 0xFF;
                        }
                        
                    } else {
                        dismountHorse();
                        set = TRUE;
                        temp = 0xFF;
                    }
                
                }
                
            }

        }

    }

    if (!set) {

        if (!(gPlayer.flags & PLAYER_RIDING_HORSE) && !checkDailyEventBit(BLOCK_BUTTON_USAGE)) {
        
            if (checkButtonPressed(CONTROLLER_1, BUTTON_B)) {
                
                if (gPlayer.heldItem == 0 && gPlayer.currentTool) {
                        
                    gPlayer.actionPhaseFrameCounter = 0;
                    gPlayer.actionPhase = 0;
                    gPlayer.toolHeldCounter = 0;
                    gPlayer.currentToolLevel = 0;

                    if (!checkAndTriggerStaminaExhaustion(1)) {

                        if (!checkTooFatiguedToUseTool()) {

                            startAction(TOOL_USE, ANIM_TOOL_USE);
                            set = TRUE;
                            temp = 0xFF;
                            
                        } else {
                            temp = 0xFF;
                        }
                        
                    }
                    
                    set = TRUE;
                    temp = 0xFF;
                    
                }
        
            }
        
        }

    }

    if (!set) {
        // show text for item being held
        if (!(gPlayer.flags & PLAYER_RIDING_HORSE) && !checkDailyEventBit(BLOCK_BUTTON_USAGE)) {
            if (checkButtonPressed(CONTROLLER_1, BUTTON_Z)) {
                if (gPlayer.heldItem != 0) {
                    set = TRUE;
                    showHeldItemText(gPlayer.heldItem);
                    temp = 0xFF;
                }
            }
        }
    }

    if (!set) {
        if (!(gPlayer.flags & PLAYER_RIDING_HORSE)) {
            if (checkButtonPressed(CONTROLLER_1, BUTTON_C_RIGHT)) {
                set = TRUE;
                temp = 0xFF;
                // whistle for dog
                startAction(WHISTLING_FOR_DOG, ANIM_WHISTLE_FOR_DOG);
            }
        }
    }

    if (!set) {
        if (!(gPlayer.flags & PLAYER_RIDING_HORSE)) {
            if (checkButtonPressed(CONTROLLER_1, BUTTON_C_LEFT)) {
                set = TRUE;
                temp = 0xFF;
                // whistle for horse
                startAction(WHISTLING_FOR_HORSE, ANIM_WHISTLE_FOR_HORSE);
            }
        }
    }

    if (!set) {
        if (!(gPlayer.flags & PLAYER_RIDING_HORSE)) {
            if (checkButtonPressed(CONTROLLER_1, BUTTON_D_UP) && checkHaveKeyItem(OCARINA)) {
                set = TRUE;
                temp = 0xFF;
                startAction(PLAYING_OCARINA, ANIM_OCARINA);
                gPlayer.actionTimer = 0; // clear delay
                // duck background music while playing
                setAudioSequenceVolume(gCurrentAudioSequenceIndex, gAudioSequenceVolume / OCARINA_MUSIC_DUCK_DIVISOR);
            }
        }
    }

    if (!set) {
        if (!(gPlayer.flags & PLAYER_RIDING_HORSE)) {
            if (checkButtonPressed(CONTROLLER_1, BUTTON_C_UP)) {
                if (gPlayer.heldItem != 0 && getItemFlags(gPlayer.heldItem) & ITEM_RUCKSACK_STORABLE) {
                    if (addItemToRucksack(gPlayer.heldItem) != 0xFF) {
                        set = TRUE;
                        temp = 0xFF;
                        startAction(STORING_ITEM_IN_RUCKSACK, ANIM_PUT_ITEM_IN_RUCKSACK);
                    }
                }
            }
        }
    }

    if (!set) {
        if (!(gPlayer.flags & PLAYER_RIDING_HORSE) && !checkDailyEventBit(BLOCK_PAUSE_SCREEN)) {
            if (checkButtonPressed(CONTROLLER_1, BUTTON_START)) {
                set = TRUE;
                pauseGameplay();
                loadOverlayScreen(1, PAUSE_SCREEN_LOAD);
                playSfx(OPEN_SFX);
                temp = 0xFF;
            }
        }
    }

    if (gBaseMapIndex == FARM) {

        if (!set) {

            if (checkButtonPressed(CONTROLLER_1, BUTTON_R)) {

                resetAction();
                pauseGameplay();
                startMapRotation(MAIN_MAP_INDEX, 0, 0xFF);

                setMainLoopCallbackFunctionIndex(ROTATING);

                gCameraRotationOffset = (gCameraRotationOffset + 7) % 8;

                set = TRUE;
                temp = 0xFF;
                
            }

            if (!set) {
                
                if (checkButtonPressed(CONTROLLER_1, BUTTON_L)) {

                    resetAction();
                    pauseGameplay();
                    startMapRotation(MAIN_MAP_INDEX, 1, 0xFF);
    
                    setMainLoopCallbackFunctionIndex(ROTATING);
    
                    gCameraRotationOffset = (gCameraRotationOffset + 1) % 8;
    
                    set = TRUE;
                    temp = 0xFF;
                    
                }
                
            }
            
        }
        
    }

    if (!set) {
        if (checkButtonPressed(CONTROLLER_1, BUTTON_A) && entities[ENTITY_PLAYER].collision != 0xFFFF) {
            gPlayer.animationHandler = ANIM_DEFAULT;
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_DIRECTIONAL);
            set = TRUE;
            temp = 0xFF;
        }
    }

    tempAnalogStickMagnitude = 0.0f;

    if (!set) {

        if (!temp) {

            temp = getAnalogStickDirection(CONTROLLER_1);
            tempAnalogStickMagnitude = getAnalogStickMagnitude(CONTROLLER_1);
            
        }

        if (temp != 0xFF) {

            temp = convertScreenDirectionToWorldDirection(temp, MAIN_MAP_INDEX);
            
            // running
            if (tempAnalogStickMagnitude >= 4.0f) {
                gPlayer.actionPhaseFrameCounter = 0;
                gPlayer.actionPhase = 0;
                gPlayer.actionHandler = CONTROLLER_INPUT;
                gPlayer.animationHandler = ANIM_RUNNING;
            // walking
            } else {
                gPlayer.actionPhaseFrameCounter = 0;
                gPlayer.actionPhase = 0;
                gPlayer.actionHandler = CONTROLLER_INPUT;
                gPlayer.animationHandler = ANIM_WALKING;
            }

            direction = convertWorldDirectionToScreenDirection(temp, MAIN_MAP_INDEX);
            setEntityDirection(ENTITY_PLAYER, direction);

        } else {
            
            tempAnalogStickMagnitude = 0.0f;
            resetAction();
            
        }
        
        tempAnalogStickMagnitude = (s8)tempAnalogStickMagnitude;

        vec = getMovementVectorFromDirection(tempAnalogStickMagnitude, temp, 0);
        
        setEntityMovementVector(ENTITY_PLAYER, vec.x, vec.y, vec.z, tempAnalogStickMagnitude);
        
    }

    gPlayer.direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
    gPlayer.velocity = tempAnalogStickMagnitude;
    
}

inline void mountHorse(void) {

    deactivateEntity(horseInfo.entityIndex);

    horseInfo.flags &= ~4;
    horseInfo.flags |= 8;
    gPlayer.flags |= PLAYER_RIDING_HORSE;

    setDailyEventBit(RIDING_HORSE);
 
    setEntityDirection(ENTITY_PLAYER, convertWorldDirectionToScreenDirection(horseInfo.direction, MAIN_MAP_INDEX));
    
}

void dismountHorse(void) {

    Vec3f vec1;
    Vec3f vec2;
    u8 direction = 0; // bug: not initialized in the original, where the register happens to hold 0
    bool set = FALSE;
    int groundObjectIndex;
    
    while (direction < 8 && !set) {
    
        if (!checkTerrainCollisionInDirection(ENTITY_PLAYER, 8, convertScreenDirectionToWorldDirection(direction, gMainMapIndex))) {

            if (!checkTerrainCollisionInDirection(ENTITY_PLAYER, 32, convertScreenDirectionToWorldDirection(direction, gMainMapIndex))) {

                vec1 = projectEntityPosition(ENTITY_PLAYER, 32, convertScreenDirectionToWorldDirection(direction, MAIN_MAP_INDEX));
                
                groundObjectIndex = getGroundObjectIndexFromCoordinates(vec1.x, vec1.z);
                
                if (groundObjectIndex == 0xFF || (getGroundObjectPlayerInteractionsFlags(groundObjectIndex) & 8)) {
                    set = TRUE;
                }

            }

        }

        if (!set) {
            direction++;
        }

    }

    if (set) {

        vec2 = projectEntityPosition(ENTITY_PLAYER, 0, direction);
        
        horseInfo.coordinates = vec2;
        horseInfo.direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
        horseInfo.location = gBaseMapIndex;
        horseInfo.flags &= ~HORSE_BEING_RODE;     

        gPlayer.flags &= ~PLAYER_RIDING_HORSE;
        
        clearDailyEventBit(RIDING_HORSE);
        
        initializeHorseEntity();
        
        entities[ENTITY_PLAYER].direction = direction;

        startAction(DISMOUNTING_HORSE, ANIM_DISMOUNT_HORSE);

        gPlayer.actionPhase = 0;
        gPlayer.actionPhaseFrameCounter = 0;

    }

}

// item <-> level interaction 
void handleItemLevelInteraction(u8 arg0) {

    bool set = FALSE;
    Vec3f vec;
    u8 groundObjectIndex;
    
    if (arg0 == 0) {

        if ((getItemFlags(gPlayer.heldItem) & ITEM_INCUBATOR_PLACEABLE) && (getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 32.0f) == 17) && gBaseMapIndex == COOP && getIncubatingEggCount() == 0) {
            set = TRUE;
            startAction(PLACING_ITEM, ANIM_PLACING_ITEM);
        }

        if ((getItemFlags(gPlayer.heldItem) & ITEM_LUMBER_STORABLE) && !set && (getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 32.0f) == 17) && gBaseMapIndex == FARM) {
            set = TRUE;
            startAction(PLACING_ITEM, ANIM_PLACING_ITEM);
        }

        if (checkFarmDogBowlInteraction(gBaseMapIndex) != 0xFF) {
            
            if ((getItemFlags(gPlayer.heldItem) & ITEM_EATABLE) && !set) {    
                startAction(PUTTING_FOOD_IN_DOG_BOWL, ANIM_PUT_FOOD_IN_DOG_BOWL);
            }
            
            set = TRUE;

        }

        // drop item in water
        if ((getItemFlags(gPlayer.heldItem) & ITEM_RUCKSACK_STORABLE) && !set && checkWaterSourceInteraction(gBaseMapIndex) != 0xFF) {
            set = TRUE;
            startAction(DROPPING_ITEM_IN_WATER, ANIM_DROP_ITEM_IN_WATER);
        }
        
    }

    if ((getItemFlags(gPlayer.heldItem) & ITEM_SHIPPABLE) && !set) {

        if (checkShippingBinInteraction(gBaseMapIndex) != 0xFF || arg0) {
            // shipping item
            startAction(SHIPPING_ITEM, ANIM_SHIPPING);
        } else {
            startAction(DISCARDING_ITEM, ANIM_THROWING);
        }

        set = TRUE;
        
    }    

    if (arg0 == 0) {

        if ((getItemFlags(gPlayer.heldItem) & ITEM_ANIMAL_FEED) && !set) {

            if (checkBarnAnimalFeedInteraction(gBaseMapIndex) != 0xFF) {
                startAction(PLACING_ITEM, ANIM_PLACING_ITEM);
            } else {
                startAction(DISCARDING_ITEM, ANIM_THROWING);
            }

            set = TRUE;
            
        }

        if ((getItemFlags(gPlayer.heldItem) & ITEM_SMALL_ANIMAL) && !set) {

            if (!checkTerrainCollisionInDirection(ENTITY_PLAYER, 32, convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, gMainMapIndex))) {

                vec = projectEntityPosition(ENTITY_PLAYER, 32, convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX));

                groundObjectIndex = getGroundObjectIndexFromCoordinates(vec.x, vec.z);
    
                if (groundObjectIndex == 0xFF || getGroundObjectPlayerInteractionsFlags(groundObjectIndex) & 8) {
                    startAction(PLACING_ITEM, ANIM_PLACING_ITEM);
                }
            
            }

            set = TRUE;
            
        }

        if ((getItemFlags(gPlayer.heldItem) & ITEM_BABY) && !set) {
            startAction(PLACING_ITEM, ANIM_PLACING_ITEM);
            set = TRUE;
        }
        
        if ((getItemFlags(gPlayer.heldItem) & ITEM_CRIB_PLACEABLE) && !set) {
            
            if (gBaseMapIndex == HOUSE) {

                // baby
                if (getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 32.0f) == 0x16) {
                    startAction(PLACING_ITEM, ANIM_PLACING_ITEM);
                }
                
            } 
            
            set = TRUE;
            
        }

        if ((getItemFlags(gPlayer.heldItem) & ITEM_TOOL) && !set) {

            if (!checkTerrainCollisionInDirection(ENTITY_PLAYER, 32, convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, gMainMapIndex))) {

                vec = projectEntityPosition(ENTITY_PLAYER, 32, convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX));
    
                groundObjectIndex = getGroundObjectIndexFromCoordinates(vec.x, vec.z);
    
                if (groundObjectIndex == 0xFF || getGroundObjectPlayerInteractionsFlags(groundObjectIndex) & 8) {
                    startAction(PLACING_ITEM, ANIM_PLACING_ITEM);
                }
            
            }

            set = TRUE;
            
        }

        if ((getItemFlags(gPlayer.heldItem) & ITEM_PLACEABLE_ON_GROUND) && !set) {

            groundObjectIndex = getGroundObjectIndexFromPlayerPosition(1.0f, 8);

            if (groundObjectIndex && groundObjectIndex < 4 && groundObjectIndex != 0xFF) {
                startAction(PLACING_ITEM, ANIM_PLACING_ITEM);
            }  
            
            set = TRUE;
            
        }
    
        if (!set) {    
            startAction(DISCARDING_ITEM, ANIM_THROWING);
        }
        
    }
    
}

/* Stamina/fatigue helpers */

inline u8 checkStaminaExhaustionLevel(void) {

    s32 temp;
    u8 temp2;
    u8 result;

    result = 0;
    temp = gMaximumStamina;
    
    temp2 = temp / 4;

    if (toolToFatigueScore[gPlayer.currentTool][gPlayer.currentToolLevel] > gPlayer.currentStamina) {
        result = 4;
    } else {
        
        if (temp2 >= gPlayer.currentStamina) {
            result = 3;
        } else if ((temp2 * 2) >= gPlayer.currentStamina) {
            result = 2;
        } else {
            if ((temp2 * 3) >= gPlayer.currentStamina) {
                result = 1;
            }
        }
        
    }
    
    return result;
    
}

inline u8 checkFatigueLevel(void) {

    u8 result;
     
    if (gPlayer.fatigueCounter == MAX_FATIGUE_POINTS) {
        result = 3;
    } else if (gPlayer.fatigueCounter >= 75) {
        result = 2;
    }  else {
        result = (gPlayer.fatigueCounter < 50) == 0;  
    }

    return result;

}

bool checkAndTriggerStaminaExhaustion(u8 arg0) {

    bool result = FALSE;
    u8 staminaExhaustionLevel;

    staminaExhaustionLevel = checkStaminaExhaustionLevel();

    if (staminaExhaustionLevel && staminaExhaustionLevel != gPlayer.staminaExhaustionLevel && arg0 == 0 || staminaExhaustionLevel == 4)  {
        result = TRUE;
        startAction(STAMINA_EXHAUSTION, ANIM_STAMINA_EXHAUSTION);
        gPlayer.staminaExhaustionLevel = staminaExhaustionLevel;
    }

    return result; 
    
}

bool checkTooFatiguedToUseTool(void) {

    bool tooFatigued = FALSE;
    
    u32 fatigueThreshold = checkFatigueLevel();

    if (fatigueThreshold != 0 && fatigueThreshold != gPlayer.fatigueThreshold) {
        tooFatigued = TRUE;
        startAction(FATIGUE_THRESHOLD, ANIM_FATIGUE_THRESHOLD);
        gPlayer.fatigueThreshold = fatigueThreshold;
    }

    return tooFatigued;

}

/* Action handlers */

void handleToolAction(void) {

    s32 temp;

    if (checkEntityAnimationStateChanged(ENTITY_PLAYER)) {

        if (gPlayer.actionPhase == 0) {

            if (gPlayer.actionPhaseFrameCounter == 0) {
                gPlayer.toolHeldCounter = 0;
                gPlayer.currentToolLevel = 0;
                clearDailyEventBit(SUCCESSFULLY_USED_CONSUMABLE_TOOL);
                gPlayer.actionPhaseFrameCounter++;
            }

            if (!checkButtonHeld(CONTROLLER_1, BUTTON_B)) {

                gPlayer.actionPhase++;
                gPlayer.currentStamina += adjustValue(gPlayer.currentStamina, -toolToFatigueScore[gPlayer.currentTool][gPlayer.currentToolLevel], gMaximumStamina);

                if (((SUNNY < gWeather && gWeather < 4) || !(5 < gHour && gHour < 18)) && gBaseMapIndex != GREENHOUSE) {

                    if (checkLifeEventBit(KAPPA_POWER_NUT_GIFT)) {
                        gPlayer.fatigueCounter += adjustValue(gPlayer.fatigueCounter, toolToFatigueScore[gPlayer.currentTool][gPlayer.currentToolLevel] / 2, MAX_FATIGUE_POINTS);
                    } else {
                        gPlayer.fatigueCounter += adjustValue(gPlayer.fatigueCounter, toolToFatigueScore[gPlayer.currentTool][gPlayer.currentToolLevel], MAX_FATIGUE_POINTS);
                    }

                }
                
            } else if (gPlayer.toolHeldCounter >= 16 && gPlayer.currentToolLevel < getToolLevel(gPlayer.currentTool)) {

                if (toolToFatigueScore[gPlayer.currentTool][gPlayer.currentToolLevel] && !(toolToFatigueScore[gPlayer.currentTool][gPlayer.currentToolLevel+1] > gPlayer.currentStamina)) {
                    gPlayer.toolHeldCounter = 0;
                    gPlayer.currentToolLevel++;
                }

} else {
                gPlayer.toolHeldCounter++;
            }

        } else {
            
            gPlayer.actionHandler = 254;
            gPlayer.actionPhase++;
            
        }
        
    }
    
}

void handleThrowItemAction(void) {

    if (gPlayer.actionPhaseFrameCounter == 0 && gPlayer.actionPhase == 0) {
        playSfx(THROW_SFX);
        clearHeldItemSlot(gPlayer.itemInfoIndex);
        allocateThrownItemSlot(1, ITEM_STATE_THROW_START, gPlayer.heldItem, 0, 8);
        gPlayer.heldItem = 0;
        gPlayer.actionPhaseFrameCounter = 1;
    }

}

void handlePutItemInShippingBinAction(void) {

    if (gPlayer.actionPhaseFrameCounter == 3) {
        setItemState(gPlayer.itemInfoIndex, ITEM_STATE_SHIP);
        gPlayer.heldItem = 0;
        gPlayer.actionPhase++;
    }

    gPlayer.actionPhaseFrameCounter++;

}

void handlePickUpItemAction(void) {

    if (gPlayer.actionPhaseFrameCounter == 0 && gPlayer.actionPhase == 0) {
        
        playSfx(PICKING_UP_SFX);
        startAction(PICKING_UP_ITEM, ANIM_PICKING_UP_ITEM);

        switch (gPlayer.heldItem) {

            case DOG_HELD_ITEM ... 0x6F:
            case BABY_HELD_ITEM ... 0xC9:
            case PUPPY_1_HELD_ITEM ... 0xB2:
                gPlayer.itemInfoIndex = initializeHeldItem(0, ITEM_STATE_PICKUP, gPlayer.heldItem, ITEM_CONTEXT_HAS_DIRECTION_FRAME, ITEM_CONTEXT_USE_ATTACHMENT);
                break;
            default:
                gPlayer.itemInfoIndex = initializeHeldItem(0, ITEM_STATE_PICKUP, gPlayer.heldItem, 0, ITEM_CONTEXT_USE_ATTACHMENT);
                break;
        
            }
            
    }
    
    if (gPlayer.actionPhaseFrameCounter == 4) {
        setItemState(gPlayer.itemInfoIndex, ITEM_STATE_PICKUP_DONE);
        gPlayer.actionPhase++;
    }
    
    gPlayer.actionPhaseFrameCounter++;

}

void handlePlaceItemAction(void) {

    if (checkEntityAnimationStateChanged(ENTITY_PLAYER)) {
     
        if (gPlayer.actionPhase == 0) {
            setItemState(gPlayer.itemInfoIndex, ITEM_STATE_PUT_DOWN);
            gPlayer.heldItem = 0;
            playSfx(PICKING_UP_SFX);
        }

        if (gPlayer.actionPhase != 1 || (gPlayer.actionPhaseFrameCounter++, gPlayer.actionPhaseFrameCounter == 2)) {
            gPlayer.actionPhase++;
        }

    }   

}

void handleEatAction(void) {

    if (gPlayer.actionPhase == 2) {

        if (gPlayer.actionPhaseFrameCounter == 10) {
            setItemState(gPlayer.itemInfoIndex, ITEM_STATE_CLEANUP);
            gPlayer.heldItem = 0;
            gPlayer.actionPhase++;
            playSfx(PUTTING_DOWN_SFX); 
        }

        gPlayer.actionPhaseFrameCounter++;

    }

    if (gPlayer.actionPhase == 0) {

        if (gPlayer.actionPhaseFrameCounter == 0) {
            gPlayer.currentStamina += adjustValue(gPlayer.currentStamina, getItemStaminaIncreaseValue(gPlayer.heldItem), gMaximumStamina);
            gPlayer.fatigueCounter += adjustValue(gPlayer.fatigueCounter, -getItemFatigueReductionValue(gPlayer.heldItem), 100);
        }

        if (gPlayer.actionPhaseFrameCounter == 30) {
            gPlayer.actionPhase++;
        }

        gPlayer.actionPhaseFrameCounter++;

    }

}

void handleGetIntoBedAction(void) {

    if (gPlayer.actionPhase == 0) {
    
        setEntityCoordinates(ENTITY_PLAYER, -140.0f, 0.0f, -152.0f);
        setEntityCollidable(ENTITY_PLAYER, FALSE);
        setEntityYMovement(ENTITY_PLAYER, FALSE);
        setCameraTrackingEntity(ENTITY_PLAYER, FALSE);
    
        gPlayer.actionPhase++;

        setMapObjectAnimation(MAIN_MAP_INDEX, 0, 7);
    
    }

    if (gPlayer.actionPhase == 3) {
        setMapObjectAnimation(MAIN_MAP_INDEX, 0, 8);
    }

}

void handleIdleNapAction(void) {
    if (checkButtonHeld(CONTROLLER_1, 0xFFFFFFFF) && gPlayer.actionPhase < 4) {
        gPlayer.actionPhase = 4;
    }
}

void handleTurnOnTVAction(void) {

    if (gPlayer.actionPhase == 0) {

        gPlayer.actionPhaseFrameCounter++;
        
        if (gPlayer.actionPhaseFrameCounter == 2) {
            gPlayer.actionPhase++;
        }
        
    }

    if (gPlayer.actionPhase == 3) {

        gPlayer.actionPhaseFrameCounter++;
        
        if (gPlayer.actionPhaseFrameCounter == 2) {
            gPlayer.actionPhase++;
        }
        
    }

    if (gPlayer.actionPhase == 2) {
        setMainLoopCallbackFunctionIndex(TV);
        gPlayer.actionPhaseFrameCounter = 0;
        gPlayer.actionPhase++;
    }
    
}

void handleShopItemAction(void) {

    if (gPlayer.actionPhase == 0) {
        if (gPlayer.actionPhaseFrameCounter == 4) {
            if (checkCanPickUpShopItem(gPlayer.shopItemIndex)) {
                setItemState(gPlayer.itemInfoIndex, ITEM_STATE_PICKUP_DONE);
            }
            gPlayer.actionPhase++;
        }
        gPlayer.actionPhaseFrameCounter++;
    }
    
    if (gPlayer.actionPhase == 2) {
        if (checkCanPickUpShopItem(gPlayer.shopItemIndex)) {
            setItemState(gPlayer.itemInfoIndex, ITEM_STATE_CLEANUP);
        }
        loadShopItemSprite(gPlayer.shopItemIndex);
        gPlayer.actionPhase = 5;
    }
    
    if (gPlayer.actionPhase == 3) {
        if (checkCanPickUpShopItem(gPlayer.shopItemIndex)) {
            setItemState(gPlayer.itemInfoIndex, ITEM_STATE_CLEANUP);
        }
        deactivateShopItemMapObject(gPlayer.shopItemIndex);
        gPlayer.actionPhase = 5;
    }

}

void handleJumpAction(void) {

    Vec3f vec;
    Vec3f vec2;
    
    if (gPlayer.actionPhase) {
        if (checkEntityAnimationStateChanged(ENTITY_PLAYER)) {
            gPlayer.actionPhase++;
        }
    }

    if (gPlayer.actionPhase == 0) {

        if (gPlayer.actionPhaseFrameCounter == 0) {

            playSfx(ITEM_PLUCK_SFX);
            
            setEntityCollidable(ENTITY_PLAYER, FALSE);
            setEntityTracksCollisions(ENTITY_PLAYER, FALSE);
            enableEntityMovement(ENTITY_PLAYER, FALSE);
            setEntityYMovement(ENTITY_PLAYER, FALSE);
            
            vec2 = getMovementVectorFromDirection(4.0f, gPlayer.direction, 0.0f);
            
            gPlayer.movementVector = vec2;
            
            gPlayer.movementVector.y = entities[ENTITY_PLAYER].coordinates.y;
            
        }

        if (gPlayer.actionPhaseFrameCounter < 15) {

            setEntityMovementVector(ENTITY_PLAYER, gPlayer.movementVector.x, 0.0f, gPlayer.movementVector.z, 4.0f);
            
            // parabolic equation: y = initial_y - gravity * (time - peak_time)²
            entities[ENTITY_PLAYER].coordinates.y = 
                ((gPlayer.movementVector.y 
                     + (((gPlayer.actionPhaseFrameCounter - 7) * (gPlayer.actionPhaseFrameCounter - 7)) * -0.4f)) 
                     + 19.6);
            
        } else {
            
            setEntityMovementVector(ENTITY_PLAYER, 0.0f, 0.0f, 0.0f, 0.0f);
            gPlayer.actionPhase++;
            gPlayer.actionPhaseFrameCounter = 0;
            clearDailyEventBit(SUSPEND_TIME_DURING_ANIMATION);
            
        }

        gPlayer.actionPhaseFrameCounter++;
        
    }
    
}

void handleJumpDownAction(void) {

    Vec3f vec;
    Vec3f vec2;
    
    if (gPlayer.actionPhase) {
        if (checkEntityAnimationStateChanged(ENTITY_PLAYER)) {
            gPlayer.actionPhase++;
        }
    }

    if (gPlayer.actionPhase == 0) {

        if (gPlayer.actionPhaseFrameCounter == 0) {

            playSfx(ITEM_PLUCK_SFX);
            
            setEntityCollidable(ENTITY_PLAYER, FALSE);
            setEntityTracksCollisions(ENTITY_PLAYER, FALSE);
            enableEntityMovement(ENTITY_PLAYER, FALSE);
            setEntityYMovement(ENTITY_PLAYER, FALSE);
            
            vec2 = getMovementVectorFromDirection(4.0f, gPlayer.direction, 0.0f);
            
            gPlayer.movementVector = vec2;
            
            gPlayer.movementVector.y = entities[ENTITY_PLAYER].coordinates.y;
            
        }

        if (gPlayer.actionPhaseFrameCounter < 27) {

            setEntityMovementVector(ENTITY_PLAYER, gPlayer.movementVector.x, 0.0f, gPlayer.movementVector.z, 4.0f);
            
            // parabolic equation: y = initial_y - gravity * (time - peak_time)²
            entities[ENTITY_PLAYER].coordinates.y = 
                ((gPlayer.movementVector.y 
                     + (((gPlayer.actionPhaseFrameCounter - 7) * (gPlayer.actionPhaseFrameCounter - 7)) * -0.4f)) 
                     + 19.6);
            
        } else {
            
            setEntityMovementVector(ENTITY_PLAYER, 0.0f, 0.0f, 0.0f, 0.0f);
            gPlayer.actionPhase++;
            gPlayer.actionPhaseFrameCounter = 0;
            clearDailyEventBit(SUSPEND_TIME_DURING_ANIMATION);
            
        }

        gPlayer.actionPhaseFrameCounter++;
        
    }
    
}

// empty function
void handleReadLibraryBookAction(void) {}

// put food in dog bowl
void handlePutFoodInDogBowlAction(void) {
 
    if (gPlayer.actionPhaseFrameCounter == 3) {
        setItemState(gPlayer.itemInfoIndex, ITEM_STATE_FEED_DOG);
        gPlayer.heldItem = 0;
        gPlayer.actionPhase++;
    }

    gPlayer.actionPhaseFrameCounter++;
    
}

void handleDropItemInWaterAction(void) {

    if (gPlayer.actionPhaseFrameCounter == 3) {
        setItemState(gPlayer.itemInfoIndex, ITEM_STATE_DROP_IN_WATER);
        gPlayer.heldItem = 0;
        gPlayer.actionPhase++;
    }

    gPlayer.actionPhaseFrameCounter++;

}

// empty function
void handleUnusedAction33(void) {}

void handleAcquireMusicBoxAction(void) {

    if (gPlayer.actionPhase == 0) {
        
        if (gPlayer.actionPhaseFrameCounter == 0) {
            gPlayer.itemInfoIndex = initializeHeldItem(0, ITEM_STATE_HELD, gPlayer.heldItem, 0, ITEM_CONTEXT_USE_ATTACHMENT);
        }
        
        if (gPlayer.actionPhaseFrameCounter >= 30) {
            gPlayer.actionPhase = 1;
        } else {
            gPlayer.actionPhaseFrameCounter++;
        }
    }

}

void handleMountHorseAction(void) {

    Vec3f vec;

    if (gPlayer.actionPhase == 0) {

        if (gPlayer.actionPhaseFrameCounter == 0) {

            playSfx(ITEM_PLUCK_SFX);
            setEntityCollidable(ENTITY_PLAYER, FALSE);
            setEntityYMovement(ENTITY_PLAYER, FALSE);
            vec = getMovementVectorFromDirection(4.0f, gPlayer.direction, 0.0f);
            gPlayer.movementVector = vec;
            gPlayer.movementVector.y = entities[ENTITY_PLAYER].coordinates.y;
            
        }

        if (gPlayer.actionPhaseFrameCounter < 6) {
            setEntityMovementVector(ENTITY_PLAYER, gPlayer.movementVector.x, 0.0f, gPlayer.movementVector.z, 4.0f);
        } else {
            setEntityMovementVector(ENTITY_PLAYER, 0.0f, 0.0f, 0.0f, 0.0f);
            gPlayer.actionPhase++;
            gPlayer.actionPhaseFrameCounter = 0;
        }

        gPlayer.actionPhaseFrameCounter++;
        
    }

    if (gPlayer.actionPhase) {
        
        setEntityCollidable(ENTITY_PLAYER, TRUE);
        setEntityYMovement(ENTITY_PLAYER, TRUE);
        
        resetAction();

        mountHorse();
        
    }
    
}

void handleDismountHorseAction(void) {

    Vec3f vec;

    if (gPlayer.actionPhase == 0) {

        if (gPlayer.actionPhaseFrameCounter == 0) {

            playSfx(ITEM_PLUCK_SFX);
            setEntityCollidable(ENTITY_PLAYER, FALSE);
            setEntityYMovement(ENTITY_PLAYER, FALSE);
            vec = getMovementVectorFromDirection(4.0f, gPlayer.direction, 0.0f);
            gPlayer.movementVector = vec;
            gPlayer.movementVector.y = entities[ENTITY_PLAYER].coordinates.y;
             
        }

        if (gPlayer.actionPhaseFrameCounter < 8) {
            setEntityMovementVector(ENTITY_PLAYER, gPlayer.movementVector.x, 0.0f, gPlayer.movementVector.z, 4.0f);
        } else {
            setEntityMovementVector(ENTITY_PLAYER, 0.0f, 0.0f, 0.0f, 0.0f);
            gPlayer.actionPhase++;
            gPlayer.actionPhaseFrameCounter = 0;
        }

        gPlayer.actionPhaseFrameCounter++;
        
    }

    if (gPlayer.actionPhase) {
        setEntityCollidable(ENTITY_PLAYER, TRUE);
        setEntityYMovement(ENTITY_PLAYER, TRUE);
        resetAction();
    }
    
}

void handleWalkDownStairsAction(void) {

    Vec3f vec;

    switch (gPlayer.actionPhase) {
        
        case 0:

            gPlayer.animationHandler = ANIM_DEFAULT;
            gPlayer.actionPhase++;
            
            break;
        
        case 1:

            gPlayer.animationHandler = ANIM_WALKING;
            gPlayer.direction = gPlayer.savedDirection;

            setEntityDirection(ENTITY_PLAYER, convertWorldDirectionToScreenDirection(gPlayer.direction, MAIN_MAP_INDEX));

            vec = getMovementVectorFromDirection(1.0f, gPlayer.direction, 0.0f);

            gPlayer.movementVector = vec;

            gPlayer.actionPhase++;
            
            break;
        
        case 2:
                
            if (gPlayer.actionTimer == 0) {
                
                gPlayer.actionPhase++;
                
                gPlayer.movementVector.x = 0.0f;
                gPlayer.movementVector.y = 0.0f;
                gPlayer.movementVector.z = 0.0f;

            } else {
                gPlayer.actionTimer--;
            }
            
            break;
        
        case 3:
            resetAction();
            break;
    }

    setEntityMovementVector(ENTITY_PLAYER, gPlayer.movementVector.x, 0.0f, gPlayer.movementVector.z, 1.0f);
   
}

void handleToiletAction(void) {

    Vec3f vec;
    Vec3f vec2;

    switch (gPlayer.actionPhase) {

        case 0:

            setEntityCollidable(ENTITY_PLAYER, FALSE);
            setEntityYMovement(ENTITY_PLAYER, FALSE);
            
            activateMapAddition(MAIN_MAP_INDEX, 0, 0);
            
            gPlayer.direction = DIRECTION_N;
            gPlayer.actionTimer = 16;
            gPlayer.actionPhase++;
            
            vec = getMovementVectorFromDirection(4.0f, 4, 0.0f);
            gPlayer.movementVector = vec;
            
            setEntityDirection(ENTITY_PLAYER, convertWorldDirectionToScreenDirection(gPlayer.direction, MAIN_MAP_INDEX));
            gPlayer.animationHandler = ANIM_RUNNING;
            
            break;

case 1:

            if (gPlayer.actionTimer == 0) {

                gPlayer.movementVector.x = 0.0f;
                gPlayer.movementVector.y = 0.0f;
                gPlayer.movementVector.z = 0.0f;

                activateMapAddition(MAIN_MAP_INDEX, 2, 0);
                             
                gPlayer.actionPhaseFrameCounter = 0;
                gPlayer.animationHandler = ANIM_DEFAULT;
                gPlayer.actionPhase++;
                
            } else {
                gPlayer.actionTimer--;
            }
            
            break;

case 2:

            if (gPlayer.actionPhaseFrameCounter == 90) {
                
                activateMapAddition(MAIN_MAP_INDEX, 0, 0);

                playSfx(DOOR_OPEN_SFX);
                
                gPlayer.direction = DIRECTION_S;
                gPlayer.actionTimer = 16;
                gPlayer.actionPhase++;
                
                vec2 = getMovementVectorFromDirection(4.0f, 0, 0.0f);
                gPlayer.movementVector = vec2;
                
                setEntityDirection(ENTITY_PLAYER, convertWorldDirectionToScreenDirection(gPlayer.direction, MAIN_MAP_INDEX));
                gPlayer.animationHandler = ANIM_RUNNING;
                
            } else {
                
                gPlayer.actionPhaseFrameCounter++;
                
                if (gPlayer.actionPhaseFrameCounter == 10) {
                    playSfx(FLUSH_SFX);
                }
                
            }

            break;
        
        case 3:

            if (gPlayer.actionTimer == 0) {

                gPlayer.movementVector.x = 0.0f;
                gPlayer.movementVector.y = 0.0f;
                gPlayer.movementVector.z = 0.0f;
                
                setEntityCollidable(ENTITY_PLAYER, TRUE);
                setEntityYMovement(ENTITY_PLAYER, TRUE);
    
                activateMapAddition(MAIN_MAP_INDEX, 2, 0);
    
                resetAction();
    
                clearDailyEventBit(SUSPEND_TIME_DURING_ANIMATION);
    
                if (!checkDailyEventBit(USED_BATHROOM_DAILY)) {
                    gPlayer.fatigueCounter += adjustValue(gPlayer.fatigueCounter, -10, MAX_FATIGUE_POINTS);
                } 
                
                setDailyEventBit(USED_BATHROOM_DAILY);
                
            } else {
                gPlayer.actionTimer--;
            }

            break;
        
    }

    setEntityMovementVector(ENTITY_PLAYER, gPlayer.movementVector.x, 0.0f, gPlayer.movementVector.z, 1.0f);
    
}

// bathing
void handleBathingAction(void) {

    Vec3f vec;
    Vec3f vec2;
    Vec3f vec3;

    switch (gPlayer.actionPhase) {

        case 0:

            setEntityCollidable(ENTITY_PLAYER, FALSE);
            setEntityTracksCollisions(ENTITY_PLAYER, FALSE);
            enableEntityMovement(ENTITY_PLAYER, FALSE);
            setEntityYMovement(ENTITY_PLAYER, FALSE);
            activateMapAddition(MAIN_MAP_INDEX, 1, 0);
            
            gPlayer.direction = DIRECTION_W;
            gPlayer.actionTimer = 16;
            gPlayer.actionPhase++;
            
            vec = getMovementVectorFromDirection(4.0f, 2, 0.0f);
            gPlayer.movementVector = vec;
            
            setEntityDirection(ENTITY_PLAYER, convertWorldDirectionToScreenDirection(gPlayer.direction, MAIN_MAP_INDEX));
            gPlayer.animationHandler = ANIM_RUNNING;
            
            break;
        
        case 1:

            if (gPlayer.actionTimer == 0) {
                
                activateMapAddition(MAIN_MAP_INDEX, 3, 0);
                
                gPlayer.direction = DIRECTION_N;
                gPlayer.actionTimer = 20;
                
                vec2 = getMovementVectorFromDirection(4.0f, 4, 0.0f);
                gPlayer.movementVector = vec2;
                
                setEntityDirection(ENTITY_PLAYER, convertWorldDirectionToScreenDirection(gPlayer.direction, MAIN_MAP_INDEX));
                gPlayer.actionPhase++;
                
            } else {
                gPlayer.actionTimer--;
            }
            
            break;
        
        case 2:

            if (gPlayer.actionTimer == 0) {
                
                gPlayer.direction = DIRECTION_W;
                
                resetMovement();
                startAction(JUMPING, ANIM_JUMPING);
                
                gPlayer.flags |= PLAYER_BATH_POSE_1;
            
            } else {
                gPlayer.actionTimer--;
            }

            break;

        case 3:

            if (gPlayer.actionPhaseFrameCounter == 60) {
                
                gPlayer.direction = DIRECTION_E;
                startAction(JUMPING, ANIM_JUMPING);
                gPlayer.flags |= PLAYER_BATH_POSE_3;

            } else {
                gPlayer.actionPhaseFrameCounter++;
            }

            break;

        case 4:

            gPlayer.direction = DIRECTION_S;
            
            gPlayer.actionTimer = 20;
            gPlayer.actionPhase++;
            
            vec2 = getMovementVectorFromDirection(4.0f, 0, 0.0f);
            gPlayer.movementVector = vec2;

            setEntityDirection(ENTITY_PLAYER, convertWorldDirectionToScreenDirection(gPlayer.direction, MAIN_MAP_INDEX));
            gPlayer.animationHandler = ANIM_RUNNING;
            
            break;

        case 5:

            if (gPlayer.actionTimer == 0) {

                activateMapAddition(MAIN_MAP_INDEX, 1, 0);
                playSfx(DOOR_OPEN_SFX);
                gPlayer.direction = DIRECTION_E;
                gPlayer.actionTimer = 16;
                vec3 = getMovementVectorFromDirection(4.0f, 6, 0.0f);

                gPlayer.movementVector = vec3;
                
                setEntityDirection(ENTITY_PLAYER, convertWorldDirectionToScreenDirection(gPlayer.direction, MAIN_MAP_INDEX));
                gPlayer.actionPhase++;
                
            } else {
                gPlayer.actionTimer--;
            }

            break;
        
        case 6:

            if (gPlayer.actionTimer == 0) {
    
                gPlayer.movementVector.x = 0.0f;
                gPlayer.movementVector.y = 0.0f;
                gPlayer.movementVector.z = 0.0f;
                
                setEntityCollidable(ENTITY_PLAYER, TRUE);
                setEntityTracksCollisions(ENTITY_PLAYER, TRUE);
                enableEntityMovement(ENTITY_PLAYER, TRUE);
                setEntityYMovement(ENTITY_PLAYER, TRUE);
    
                activateMapAddition(MAIN_MAP_INDEX, 3, 0);
    
                resetAction();
    
                clearDailyEventBit(SUSPEND_TIME_DURING_ANIMATION);
    
                if (!checkDailyEventBit(TAKEN_BATH_DAILY)) {
    
                    if (checkHaveKeyItem(FLOWER_BATH_CRYSTALS)) {
                        gPlayer.fatigueCounter += adjustValue(gPlayer.fatigueCounter, -20, MAX_FATIGUE_POINTS);
                    } else {
                        gPlayer.fatigueCounter += adjustValue(gPlayer.fatigueCounter, -10, MAX_FATIGUE_POINTS);
                    }
                    
                } 
                
                setDailyEventBit(TAKEN_BATH_DAILY);
                
            } else {
                gPlayer.actionTimer--;
            }
        
        break;
        
    }

    setEntityMovementVector(ENTITY_PLAYER, gPlayer.movementVector.x, 0.0f, gPlayer.movementVector.z, 1.0f);

}

void handleHotSpringAction(void) {

    // needing separate vecs implies these case statements are static inlines that have their own vecs
    Vec3f vec;
    Vec3f vec2;

    switch (gPlayer.actionPhase) {

        case 0:

            setEntityCollidable(ENTITY_PLAYER, FALSE);
            setEntityTracksCollisions(ENTITY_PLAYER, FALSE);
            enableEntityMovement(ENTITY_PLAYER, FALSE);
            setEntityYMovement(ENTITY_PLAYER, FALSE);
            activateMapAddition(MAIN_MAP_INDEX, 1, 0);
            
            gPlayer.direction = DIRECTION_N;
            gPlayer.actionTimer = 0x12;
            gPlayer.actionPhase++;

            vec = getMovementVectorFromDirection(4.0f, 4, 0.0f);
            gPlayer.movementVector = vec;
            
            setEntityDirection(ENTITY_PLAYER, convertWorldDirectionToScreenDirection(gPlayer.direction, MAIN_MAP_INDEX));
            gPlayer.animationHandler = ANIM_RUNNING;
            
            break;

        case 1:

            if (gPlayer.actionTimer == 0) {
                activateMapAddition(MAIN_MAP_INDEX, 0, 0);
                gPlayer.direction = DIRECTION_NE;
                resetMovement();
                startAction(JUMPING, ANIM_JUMPING);
                gPlayer.flags |= PLAYER_HOT_SPRING_POSE_1;
            } else {
                gPlayer.actionTimer--;
            }

            break;

        case 2:

            if (gPlayer.actionPhaseFrameCounter == 60) {
                gPlayer.direction = DIRECTION_SW;
                startAction(JUMPING, ANIM_JUMPING);
                gPlayer.flags |= PLAYER_HOT_SPRING_POSE_3;
            } else {
                gPlayer.actionPhaseFrameCounter++;
            }

            break;

        case 3:

            if (gPlayer.actionTimer == 0) {
                
                activateMapAddition(MAIN_MAP_INDEX, 1, 0);
                
                playSfx(DOOR_OPEN_SFX);
                
                gPlayer.direction = DIRECTION_S;
                gPlayer.actionTimer = 18;
                
                vec2 = getMovementVectorFromDirection(4.0f, 0, 0.0f);
                
                gPlayer.movementVector = vec2;
                
                setEntityDirection(ENTITY_PLAYER, convertWorldDirectionToScreenDirection(gPlayer.direction, MAIN_MAP_INDEX));
                
                gPlayer.animationHandler = ANIM_RUNNING;
                gPlayer.actionPhase++;

            } else {
                gPlayer.actionTimer--;
            }

            break;

        case 4:

            if (gPlayer.actionTimer == 0) {

                gPlayer.movementVector.x = 0;
                gPlayer.movementVector.y = 0;
                gPlayer.movementVector.z = 0;

                setEntityCollidable(ENTITY_PLAYER, TRUE);
                setEntityTracksCollisions(ENTITY_PLAYER, TRUE);
                enableEntityMovement(ENTITY_PLAYER, 1);
                setEntityYMovement(ENTITY_PLAYER, TRUE);
                activateMapAddition(MAIN_MAP_INDEX, 0, 0);

                resetAction();

                clearDailyEventBit(SUSPEND_TIME_DURING_ANIMATION);

                if (!checkDailyEventBit(USED_HOT_SPRINGS_DAILY)) {
                    gPlayer.fatigueCounter += adjustValue(gPlayer.fatigueCounter, -10, MAX_FATIGUE_POINTS);
                }

                setDailyEventBit(USED_HOT_SPRINGS_DAILY);

            } else {
                gPlayer.actionTimer--;
            }

            break;

    }

    setEntityMovementVector(ENTITY_PLAYER, gPlayer.movementVector.x, 0.0f, gPlayer.movementVector.z, 1.0f);
    
}

void handleWhistleForDogAction(void) {
    
    if (checkEntityShouldPlaySoundEffect(ENTITY_PLAYER)) {
        playSfx(WHISTLE_SFX);
    }

}

static inline u8 getOcarinaNoteForButton(void) {
    if (checkButtonPressed(CONTROLLER_1, BUTTON_C_LEFT))  return OCARINA_NOTE_1;
    if (checkButtonPressed(CONTROLLER_1, BUTTON_C_DOWN))  return OCARINA_NOTE_2;
    if (checkButtonPressed(CONTROLLER_1, BUTTON_C_UP))    return OCARINA_NOTE_3;
    if (checkButtonPressed(CONTROLLER_1, BUTTON_C_RIGHT)) return OCARINA_NOTE_4;
    if (checkButtonPressed(CONTROLLER_1, BUTTON_D_LEFT))  return OCARINA_NOTE_5;
    if (checkButtonPressed(CONTROLLER_1, BUTTON_D_DOWN))  return OCARINA_NOTE_6;
    if (checkButtonPressed(CONTROLLER_1, BUTTON_D_UP))    return OCARINA_NOTE_7;
    if (checkButtonPressed(CONTROLLER_1, BUTTON_D_RIGHT)) return OCARINA_NOTE_8;
    return 0xFF;
}

void handleOcarinaAction(void) {

    if (gPlayer.actionPhase >= 2 && checkButtonPressed(CONTROLLER_1, BUTTON_B)) {
        setAudioSequenceVolume(gCurrentAudioSequenceIndex, gAudioSequenceVolume);
        resetAction();
        return;
    }

    // tick down the delay since the last note
    if (gPlayer.actionTimer) {
        gPlayer.actionTimer--;
    }

    // accept notes while holding (phase 2) or already playing (phase 4),
    // but only once the per-note delay has elapsed
    if ((gPlayer.actionPhase == 2 || gPlayer.actionPhase == 4) && !gPlayer.actionTimer) {
        u8 note = getOcarinaNoteForButton();
        if (note != 0xFF) {
            playSfx(note);
            gPlayer.actionPhase = 3; // request the head-bob (re-triggers if already playing)
        }
    }

}

void handleWhistleForHorseAction(void) {

    if (checkEntityShouldPlaySoundEffect(ENTITY_PLAYER)) {
        playSfx(WHISTLE_SFX);
    }

}

void handleDrinkAction(void) {

    if (gPlayer.actionPhase == 0) {

        if (gPlayer.actionPhaseFrameCounter == 0) {
            gPlayer.currentStamina += adjustValue(gPlayer.currentStamina, getItemStaminaIncreaseValue(gPlayer.heldItem), gMaximumStamina);
            gPlayer.fatigueCounter += adjustValue(gPlayer.fatigueCounter, -getItemFatigueReductionValue(gPlayer.heldItem), MAX_FATIGUE_POINTS);
        }
        
        if (gPlayer.actionPhaseFrameCounter == 30) {
            setItemState(gPlayer.itemInfoIndex, ITEM_STATE_CLEANUP);
            gPlayer.actionPhase++;
        }
        
        gPlayer.actionPhaseFrameCounter++;
        
    }
}

// empty function
void handleUnusedAction21(void) {}

void handleFishingAction(void) {

    if (gPlayer.actionPhase == 2) {

        if (!getRandomNumberInRange(0, 400)) {
            gPlayer.actionPhase = 3;
        }
    
    }
    
    if (gPlayer.actionPhase && checkButtonReleased(CONTROLLER_1, BUTTON_B)) {

        switch (gPlayer.actionPhase) {
            
            case 3 ... 5:
                gPlayer.actionPhase = 6;
                break;
            default:
                gPlayer.actionPhase = 8;
                break;

        }

    }
    
}

// empty function
void handleUnusedAction23(void) {}

// empty function
void handleUnusedAction24(void) {}

// empty function
void handleStaminaExhaustionAction(void) {} 

// empty function
void handleUnusedAction25(void) {}

void handleTreeClimbingAction(void) {

    Vec3f vec;

    if (gPlayer.actionPhase == 0) {
        
        if (gPlayer.actionPhaseFrameCounter == 0) {
            
            playSfx(ITEM_PLUCK_SFX);

            setEntityCollidable(ENTITY_PLAYER, FALSE);
            setEntityYMovement(ENTITY_PLAYER, FALSE);
            setEntityTracksCollisions(ENTITY_PLAYER, FALSE);
            enableEntityMovement(ENTITY_PLAYER, FALSE);
            
            vec = getMovementVectorFromDirection(2.0f, gPlayer.direction, 0.0f);
            
            gPlayer.movementVector = vec;
            gPlayer.movementVector.y = entities[ENTITY_PLAYER].coordinates.y;
            
        }

        if (gPlayer.actionPhaseFrameCounter < 6) {
            
            setEntityMovementVector(ENTITY_PLAYER, gPlayer.movementVector.x, 0.0f, gPlayer.movementVector.z, 2.0f);
            
            // parabolic equation: y = initial_y - gravity * (time - peak_time)²
            entities->coordinates.y = 
                ((gPlayer.movementVector.y 
                     + (((gPlayer.actionPhaseFrameCounter - 7) * (gPlayer.actionPhaseFrameCounter - 7)) * -0.8f)) 
                     + 39.2);
            
        } else {
            
            setEntityMovementVector(ENTITY_PLAYER, 0.0f, 0.0f, 0.0f, 0.0f);
            gPlayer.actionPhaseFrameCounter = 0;
            gPlayer.actionPhase++;
            gPlayer.movementVector.y = entities[ENTITY_PLAYER].coordinates.y;
            setEntityShadow(ENTITY_PLAYER, 0xFF);
            
        }

         gPlayer.actionPhaseFrameCounter++;
        
    } 
    
    if (gPlayer.actionPhase == 1) {
        
        if (gPlayer.actionPhaseFrameCounter < 0x80) {
            
            gPlayer.movementVector.y += 1.0f;
            entities[ENTITY_PLAYER].coordinates.y = gPlayer.movementVector.y;
            
        } else {
            
            setEntityMovementVector(ENTITY_PLAYER, 0.0f, 0.0f, 0.0f, 0.0f);
            
            gPlayer.actionPhaseFrameCounter = 0;
            gPlayer.actionPhase++;
            
            vec = getMovementVectorFromDirection(10.0f, DIRECTION_N, 0.0f);
            
            gPlayer.movementVector = vec;
            gPlayer.movementVector.y = entities[ENTITY_PLAYER].coordinates.y;

            setEntityDirection(ENTITY_PLAYER, convertWorldDirectionToScreenDirection(DIRECTION_N, MAIN_MAP_INDEX));
            
        }

        gPlayer.actionPhaseFrameCounter++;
        
    }

    if (gPlayer.actionPhase == 2) {
        
        if (gPlayer.actionPhaseFrameCounter < 15) {
            
            setEntityMovementVector(ENTITY_PLAYER, gPlayer.movementVector.x, 0.0f, gPlayer.movementVector.z, 10.0f);

            // parabolic equation: y = initial_y - gravity * (time - peak_time)²
            entities->coordinates.y = 
                ((gPlayer.movementVector.y 
                     + (((gPlayer.actionPhaseFrameCounter - 7) * (gPlayer.actionPhaseFrameCounter - 7)) * -1.2f)) 
                     + 58.5);
            
        } else {
            setEntityMovementVector(ENTITY_PLAYER, 0.0f, 0.0f, 0.0f, 0.0f);
            gPlayer.actionPhaseFrameCounter = 0;
            gPlayer.actionPhase++;
            gPlayer.movementVector.y = entities[ENTITY_PLAYER].coordinates.y;
        }
        
        gPlayer.actionPhaseFrameCounter++;
        
    }

    if (gPlayer.actionPhase == 3) {
        
        setEntityCollidable(ENTITY_PLAYER, TRUE);
        setEntityYMovement(ENTITY_PLAYER, TRUE);
        resetAction();
        setEntityTracksCollisions(ENTITY_PLAYER, TRUE);
        enableEntityMovement(ENTITY_PLAYER, TRUE);
        setEntityShadow(ENTITY_PLAYER, 0);
        clearDailyEventBit(SUSPEND_TIME_DURING_ANIMATION);
        
    }
    
}

// empty function
void handleToolAcquisitionAction(void) {} 

/* Animation handlers */

void handlePlayerAnimation(void) {

    switch (gPlayer.animationHandler) {

        case ANIM_DEFAULT:
            if (!gPlayer.heldItem && !checkDailyEventBit(EGG_FESTIVAL_HOLDING_EGG)) {
                if ((gPlayer.flags & PLAYER_RIDING_HORSE)) {
                    setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_HORSE_STANDING_DIRECTIONAL);
                } else if (gPlayer.flags & PLAYER_BATH_POSE_2) {
                    setEntityDirectionalAnimation(ENTITY_PLAYER, 580);
                } else if (gPlayer.flags & PLAYER_HOT_SPRING_POSE_2) {
                    setEntityDirectionalAnimation(ENTITY_PLAYER, 580);
                } else {
                    setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_DIRECTIONAL);
                }
            } else {
                setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_HOLDING_DIRECTIONAL);
            }
            if (!(gPlayer.flags & PLAYER_RIDING_HORSE)) {
                if (playerIdleCounter == 1200) {
                    startAction(IDLE_NAP, ANIM_IDLE_NAP);
                } else {
                    playerIdleCounter++;
                }
            }
            break;

        default:
            break;

        case ANIM_WALKING:
            if (!gPlayer.heldItem && !checkDailyEventBit(EGG_FESTIVAL_HOLDING_EGG)) {
                if (gPlayer.flags & PLAYER_RIDING_HORSE) {
                   setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_HORSE_WALKING_DIRECTIONAL);
                } else {
                    setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_WALKING_DIRECTIONAL);
                }
            } else {
                setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_HOLDING_WALKING_DIRECTIONAL);
            }
            playerIdleCounter = 0;
            break;

        case ANIM_RUNNING:
            if (!gPlayer.heldItem && !checkDailyEventBit(EGG_FESTIVAL_HOLDING_EGG)) {
                if (gPlayer.flags & PLAYER_RIDING_HORSE) {
                    if (checkEntityShouldPlaySoundEffect(ENTITY_PLAYER)) {
                        playSfx(9);
                    }
                    setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_HORSE_RUNNING_DIRECTIONAL);
                } else {
                    if (checkEntityShouldPlaySoundEffect(ENTITY_PLAYER)) {
                        playSfx(WALKING_SFX);
                    }
                    setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_RUNNING_DIRECTIONAL);
                }
            } else {
                if (checkEntityShouldPlaySoundEffect(ENTITY_PLAYER)) {
                    playSfx(WALKING_SFX);
                }
                setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_HOLDING_RUNNING_DIRECTIONAL);
            }
            playerIdleCounter = 0;
            break;

        case ANIM_TOOL_USE:
            handleToolAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_THROWING:
            handleThrowItemAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_SHIPPING:
            handleShippingAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_PICKING_UP_ITEM:
            handlePickUpAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_PLACING_ITEM:
            handlePlaceItemAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_EATING:
            handleEatAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_STAMINA_EXHAUSTION:
            handleStaminaExhaustionAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_GET_INTO_BED:
            handleGetIntoBedAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_IDLE_NAP:
            handleIdleNapAnimation();
            break;
        case ANIM_WATCHING_TV:
            handleTurnOnTVAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_SHOPPING:
            handleShopAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_JUMPING:
            handleJumpAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_MOUNT_HORSE:
            handleMountHorseAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_DISMOUNT_HORSE:
            handleDismountHorseAnimation();
            playerIdleCounter = 0;
            break;
        case 17:
            handleUnusedAnimation17();
            playerIdleCounter = 0;
            break;
        case 18:
            handleUnusedAnimation18();
            playerIdleCounter = 0;
            break;
        case 30:
            handleUnusedAnimation30();
            playerIdleCounter = 0;
            break;
        case ANIM_WHISTLE_FOR_DOG:
            handleWhistleForDogAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_WHISTLE_FOR_HORSE:
            handleWhistleForHorseAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_DRINKING:
            handleDrinkingAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_PUT_ITEM_IN_RUCKSACK:
            handlePutItemInRucksackAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_FISHING:
            handleFishingRodAnimation();
            playerIdleCounter = 0;
            break;
        case 24:
            handleUnusedAnimation24();
            playerIdleCounter = 0;
            break;
        case 25:
            handleUnusedAnimation25();
            playerIdleCounter = 0;
            break;
        case ANIM_FATIGUE_THRESHOLD:
            handleFatigueThresholdAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_CLIMBING_TREE:
            handleClimbTreeAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_TOOL_ACQUISITION:
            handleToolAcquisitionAnimation();
            playerIdleCounter = 0;
            break;
        case 29:
            handleUnusedAnimation29();
            playerIdleCounter = 0;
            break;
        case ANIM_READ_LIBRARY_BOOK:
            handleLibraryBookReadAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_PUT_FOOD_IN_DOG_BOWL:
            handlePutFoodInDogBowlAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_DROP_ITEM_IN_WATER:
            handleDropItemInWaterAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_DRINK_ALCOHOL:
            handleDrinkAlcoholAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_ACQUIRE_MUSIC_BOX:
            handleAcquireMusicBoxAnimation();
            playerIdleCounter = 0;
            break;
        case ANIM_OCARINA:
            handleOcarinaAnimation();
            playerIdleCounter = 0;
            break;
    }
    
}

// probably not necessary
static inline void handleStopHolding() {
    resetAction();
    gItemBeingHeld = 0xFF;
}

void handleThrowItemAnimation(void) {
    
    if (checkEntityAnimationStateChanged(ENTITY_PLAYER) || gPlayer.actionPhase == 0) {
        
        if (gPlayer.actionPhase == 0) {
        
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_THROWING_DIRECTIONAL);
            gPlayer.actionPhase++;
        
        } else {

            handleStopHolding();

        }
    }
}

void handleShippingAnimation(void) {
    
    if (checkEntityAnimationStateChanged(ENTITY_PLAYER) || gPlayer.actionPhase == 0) {
        if (gPlayer.actionPhase == 0) {
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_THROWING_DIRECTIONAL);
            setItemState(gPlayer.itemInfoIndex, ITEM_STATE_RAISED);
        } else {
            handleStopHolding();
        }
    }

}

void handlePickUpAnimation(void) {
    
    if (checkEntityAnimationStateChanged(ENTITY_PLAYER) || gPlayer.actionPhase == 0) {
    
        if (gPlayer.actionPhase == 0) {
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_PICKING_UP_DIRECTIONAL);
        } else {
            resetAction();

        }
    }
}

void handlePlaceItemAnimation(void) {
    
    if (checkEntityAnimationStateChanged(ENTITY_PLAYER) || gPlayer.actionPhase == 0) {

        switch (gPlayer.actionPhase) {     

            case 0:
                setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_CROUCHING_1_DIRECTIONAL);
                setItemState(gPlayer.itemInfoIndex, ITEM_STATE_PLACE);
                break;
            case 1:
                setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_CROUCHING_2_DIRECTIONAL);
                break;
            case 2:
                setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_CROUCHING_1_DIRECTIONAL);
                break;
            default:
                handleStopHolding();
                break;

            }

    }

}

void handleEatAnimation(void) {
    
    if (checkEntityAnimationStateChanged(ENTITY_PLAYER) || gPlayer.actionPhase == 0) {

        switch (gPlayer.actionPhase) {       

            case 0:
                // holding
                setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_HOLDING_DIRECTIONAL);
                break;
            case 1:
                setItemState(gPlayer.itemInfoIndex, ITEM_STATE_EATING);
                gPlayer.actionPhaseFrameCounter = 0;
                gPlayer.actionPhase++;
                break;
            case 2:
                // chewing and swallowing
                setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_EATING);
                break;
            default:
                handleStopHolding();
                break;

            }

    }
}

void handleStaminaExhaustionAnimation(void) {

    if (checkEntityAnimationStateChanged(ENTITY_PLAYER) || gPlayer.actionPhase == 0) {
        
        if (gPlayer.actionPhase == 0) {
            
            switch (gPlayer.staminaExhaustionLevel) {       
                case 1:
                    setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_FATIGUED_1_S);
                    break;
                case 2:
                    setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_FATIGUED_2_S);
                    break;
                case 3:
                    setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_FATIGUED_3_S);
                    break;
                case 4:
                    setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_FATIGUED_4_SW);
                    break;
            }
    
            gPlayer.actionPhase++;

        } else {
            resetAction();
        }

    }

}

// fatigue levels 1 and 2
void handleFatigueThresholdAnimation(void) {

    if (checkEntityAnimationStateChanged(ENTITY_PLAYER) || gPlayer.actionPhase == 0) {
        
        if (gPlayer.actionPhase == 0) {

            switch (gPlayer.fatigueThreshold) {                   
                case 1:
                    setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_FATIGUED_SW_4);
                    break;
                case 2:
                    setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_FATIGUED_SW_5);
                    break;
                case 3:
                    break;
                }
            
            gPlayer.actionPhase++;
        
        } else {
            resetAction();
        }

    }

}

void handleGetIntoBedAnimation(void) {

    if (checkEntityAnimationStateChanged(ENTITY_PLAYER) || gPlayer.actionPhase == 0) {

        switch (gPlayer.actionPhase) {         

            case 1:

                setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_GETTING_INTO_BED);
                gPlayer.actionPhase++;

                if (checkLifeEventBit(MARRIED) && (19 < gHour && gHour < 22)) {

                    switch (gWife) {
                        case MARIA:
                            npcs[MARIA].animationMode = NPC_ANIMATION_SLEEPING;
                            break;
                        case POPURI:
                            npcs[POPURI].animationMode = NPC_ANIMATION_SLEEPING;
                            break;
                        case ELLI:
                            npcs[ELLI].animationMode = NPC_ANIMATION_SLEEPING;
                            break;
                        case ANN:
                            npcs[ANN].animationMode = NPC_ANIMATION_SLEEPING;
                            break;
                        case KAREN:
                            npcs[KAREN].animationMode = NPC_ANIMATION_SLEEPING;
                            break;
                    }

                }

                break;

            case 2:
                setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_SLEEPING_1);
                gPlayer.actionPhase++;
                break;

            case 3:
                setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_SLEEPING_2);
                gPlayer.actionPhase++;
                break;             

            default:
                if (gPlayer.actionPhase >= 10) {
                    handleExitLevel(8, END_OF_DAY_1);    
                } else {
                    gPlayer.actionPhase++;
                }
                
                break;

         }

    }

}

// napping/idle animation
void handleIdleNapAnimation(void) {

    if (checkEntityAnimationStateChanged(ENTITY_PLAYER) || gPlayer.actionPhase == 0) {

        switch (gPlayer.actionPhase) { 

            case 0:
                setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_NAPPING_1);
                gPlayer.actionPhase++;
                break;
            case 1:
                setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_NAPPING_2);
                gPlayer.actionPhase++;
                break;
            case 2:
                playerIdleCounter++;
                if (playerIdleCounter == 1800) {
                    setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_NAPPING_3);
                    gPlayer.actionPhase++;
                }
                break;
            case 4:
                setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_NAPPING_WAKE_UP);
                gPlayer.actionPhase++;
                break;
            default:
                resetAction();
                playerIdleCounter = 0;
                break;
            case 3:
                break;

        } 
    }
}

// turn on TV
void handleTurnOnTVAnimation(void) {
    
    if (checkEntityAnimationStateChanged(ENTITY_PLAYER) || gPlayer.actionPhase == 0) {

        switch (gPlayer.actionPhase) { 
            case 0:
                setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_CROUCHING_1_DIRECTIONAL);
                break;
            case 1:
                setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_CROUCHING_2_DIRECTIONAL);
                gPlayer.actionPhase++;
                break;
            case 3:
                setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_CROUCHING_2_DIRECTIONAL);
                break;            
            case 4:
                setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_CROUCHING_1_DIRECTIONAL);
                gPlayer.actionPhase++;
                break;           
            default:
                resetAction();
        }

    }

}

void handleShopAnimation(void) {
    
    if (checkEntityAnimationStateChanged(ENTITY_PLAYER) || gPlayer.actionPhase == 0) {

        switch (gPlayer.actionPhase) {  
            case 0:
                if (!checkCanPickUpShopItem(gPlayer.shopItemIndex)) {
                    setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_DIRECTIONAL);
                } else {
                    setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_PICKING_UP_DIRECTIONAL);
                }
                break;
            case 1:
                intializeShopDialogue(gPlayer.shopItemIndex);
                gPlayer.actionPhaseFrameCounter = 0;
                pauseGameplay();
                break;
            case 2:
                if (checkCanPickUpShopItem(gPlayer.shopItemIndex)) {
                    setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_PICKING_UP_DIRECTIONAL);
                }
                break;
            case 3:
                if (checkCanPickUpShopItem(gPlayer.shopItemIndex)) {
                    setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_PICKING_UP_DIRECTIONAL);
                }
                break;
            default:
                resetAction();
        }
    }
}

void handleJumpAnimation(void) {

    if (checkEntityAnimationStateChanged(ENTITY_PLAYER) || (gPlayer.actionPhase == 0)) {
        
        switch (gPlayer.actionPhase) {                          
        
            case 0:
                
                if (gPlayer.heldItem != 0) {
                    setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_JUMPING_DIRECTIONAL);
                } else if (gPlayer.flags & PLAYER_RIDING_HORSE) {
                    setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_HORSE_JUMPING_DIRECTIONAL);
                } else if (gPlayer.flags & PLAYER_BATH_POSE_1) {
                    setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_JUMP_INTO_BATH_2_NW);
                } else if (gPlayer.flags & PLAYER_BATH_POSE_3) {
                    setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_JUMP_OUT_OF_BATH_1_SE);
                } else if (gPlayer.flags & PLAYER_HOT_SPRING_POSE_1) {
                    setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_JUMP_INTO_BATH_2_NE);
                } else if (gPlayer.flags & PLAYER_HOT_SPRING_POSE_3) {
                    setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_JUMP_OUT_OF_BATH_1_SW);
                } else {
                    setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_IN_AIR_DIRECTIONAL);
                }
                
                break;
                
            case 1:
                
                if (gPlayer.heldItem != 0) {
                    setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_JUMP_LANDING_DIRECTIONAL);
                } else if (gPlayer.flags & PLAYER_RIDING_HORSE) {
                    setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_HORSE_LANDING_DIRECTIONAL);
                } else if (gPlayer.flags & PLAYER_BATH_POSE_1) {
                    setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_JUMP_INTO_BATH_1_NW);
                } else if (gPlayer.flags & PLAYER_BATH_POSE_3) {
                    setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_JUMP_OUT_OF_BATH_2_SE);
                } else if (gPlayer.flags & PLAYER_HOT_SPRING_POSE_1) {
                    setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_JUMP_INTO_BATH_1_NE);
                } else if (gPlayer.flags & PLAYER_HOT_SPRING_POSE_3) {
                    setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_JUMP_OUT_OF_BATH_2_SW);
                } else {
                    setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_LANDING_DIRECTIONAL);
                }

                break;
            
            default:
                
                if (gPlayer.flags & PLAYER_BATH_POSE_1) {
                    
                    startAction(BATHING, ANIM_DEFAULT);

                    gPlayer.direction = DIRECTION_S;
                    
                    gPlayer.flags &= ~PLAYER_BATH_POSE_1; 
                    gPlayer.flags |= PLAYER_BATH_POSE_2;
                    
                    gPlayer.movementVector.x = 0.0f;
                    gPlayer.movementVector.y = 0.0f;
                    gPlayer.movementVector.z = 0.0f;
                    gPlayer.actionPhase = 3;

                    setEntityDirection(ENTITY_PLAYER, convertWorldDirectionToScreenDirection(gPlayer.direction, MAIN_MAP_INDEX));
                    playSfx(PLOP_SFX);
                      
                } else if (gPlayer.flags & PLAYER_BATH_POSE_3) {
                    
                    startAction(BATHING, ANIM_DEFAULT);
                    
                    gPlayer.flags &= ~(PLAYER_BATH_POSE_2 | PLAYER_BATH_POSE_3);
                                        
                    gPlayer.movementVector.x = 0.0f;
                    gPlayer.movementVector.y = 0.0f;
                    gPlayer.movementVector.z = 0.0f;
                    gPlayer.actionPhase = 4;
                    
                } else if (gPlayer.flags & PLAYER_HOT_SPRING_POSE_1) {
                    
                    startAction(USING_HOT_SPRINGS, ANIM_DEFAULT);

                    gPlayer.direction = DIRECTION_S;
                    
                    gPlayer.flags &= ~PLAYER_HOT_SPRING_POSE_1;
                    gPlayer.flags |= PLAYER_HOT_SPRING_POSE_2;
                    
                    gPlayer.movementVector.x = 0.0f;
                    gPlayer.movementVector.y = 0.0f;
                    gPlayer.movementVector.z = 0.0f;
                    gPlayer.actionPhase = 2;
                    
                    setEntityDirection(ENTITY_PLAYER, convertWorldDirectionToScreenDirection(gPlayer.direction, MAIN_MAP_INDEX));
                    playSfx(PLOP_SFX);
                                        
                } else if (gPlayer.flags & PLAYER_HOT_SPRING_POSE_3) {
                
                    startAction(USING_HOT_SPRINGS, ANIM_DEFAULT);
                    
                    gPlayer.flags &= ~(PLAYER_HOT_SPRING_POSE_2 | PLAYER_HOT_SPRING_POSE_3); 
    
                    gPlayer.movementVector.x = 0.0f;
                    gPlayer.movementVector.y = 0.0f;
                    gPlayer.movementVector.z = 0.0f;
                    gPlayer.actionPhase = 3;
                
            } else {
                
                setEntityCollidable(ENTITY_PLAYER, TRUE);
                setEntityTracksCollisions(ENTITY_PLAYER, TRUE);
                enableEntityMovement(ENTITY_PLAYER, TRUE);
                setEntityYMovement(ENTITY_PLAYER, TRUE);
                
                resetAction();
                
            }

        }

    }
    
}

// empty function
void handleUnusedAnimation29(void) {}

void handleLibraryBookReadAnimation(void) {

    if (checkEntityAnimationStateChanged(ENTITY_PLAYER) || (gPlayer.actionPhase == 0)) {
        
        if (gPlayer.actionPhase == 0) {
            
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_HOLDING_NOD_SW);
            
            gPlayer.actionPhase = 1;
            gPlayer.heldItem = LIBRARY_BOOK_HELD_ITEM;
            gPlayer.itemInfoIndex = initializeHeldItem(0, ITEM_STATE_DIALOGUE_SELECTION, LIBRARY_BOOK_HELD_ITEM, 0, ITEM_CONTEXT_USE_ATTACHMENT);
            
        } else {
            setMainLoopCallbackFunctionIndex(DIALOGUE_SELECTION);
        }

    }   

}

void handlePutFoodInDogBowlAnimation(void) {
    
    if ((checkEntityAnimationStateChanged(ENTITY_PLAYER)) || (gPlayer.actionPhase == 0)) {
        
        if (gPlayer.actionPhase == 0) {
            
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_CROUCHING_1_DIRECTIONAL);
            setItemState(gPlayer.itemInfoIndex, ITEM_STATE_DOG_BOWL);
            
        } else {
            resetAction();
            gItemBeingHeld = 0xFF;
        }

    }

}

void handleDropItemInWaterAnimation(void) {

    if ((checkEntityAnimationStateChanged(ENTITY_PLAYER)) || (gPlayer.actionPhase == 0)) {
        
        if (gPlayer.actionPhase == 0) {
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_THROWING_DIRECTIONAL);
            setItemState(gPlayer.itemInfoIndex, ITEM_STATE_RAISED);
        } else {

            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_DIRECTIONAL);
            gItemBeingHeld = 0xFF;

            if (!checkDailyEventBit(HARVEST_GODDESS_OFFERING) && !checkDailyEventBit(KAPPA_FISH_OFFERING_DAILY) && !checkDailyEventBit(KAPPA_LARGE_FISH_OFFERING_DAILY)) {
                resetAction();
            }

        }

    }

}

void handleDrinkAlcoholAnimation(void) {

    if ((checkEntityAnimationStateChanged(ENTITY_PLAYER)) || (gPlayer.actionPhase == 0)) {

        if (gPlayer.actionPhase == 0) {
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_DRINK_ALCOHOL);
            gPlayer.actionPhase++;
        } else {
            resetAction();
        }
        
    }
}

void handleAcquireMusicBoxAnimation(void) {

    if ((checkEntityAnimationStateChanged(ENTITY_PLAYER)) || (gPlayer.actionPhase == 0)) {

        switch (gPlayer.actionPhase) {

            case 0:
                setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_HOLDING_DIRECTIONAL);
                break;
            
            case 1:
                setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_PUT_IN_RUCKSACK_DIRECTIONAL);
                setItemState(gPlayer.itemInfoIndex, ITEM_STATE_CLEANUP);
                gPlayer.actionPhase++;
                break;
            
            default:
                if (gPlayer.heldItem == BROKEN_MUSIC_BOX_HELD_ITEM) {
                    acquireKeyItem(BROKEN_MUSIC_BOX);
                    setSpecialDialogueBit(HAVE_BROKEN_MUSIC_BOX_DIALOGUE);
                }
    
                gPlayer.heldItem = 0;
                resetAction();
                gItemBeingHeld = 0xFF;
    
        }

    }

}

void handleMountHorseAnimation(void) {

    if ((checkEntityAnimationStateChanged(ENTITY_PLAYER)) || (gPlayer.actionPhase == 0)) {
        
        if (gPlayer.actionPhase == 0) {
             setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_MOUNTING_HORSE_DIRECTIONAL);
        }

    }
    
}

void handleDismountHorseAnimation(void) {

    if ((checkEntityAnimationStateChanged(ENTITY_PLAYER)) || (gPlayer.actionPhase == 0)) {
        
        if (gPlayer.actionPhase == 0) {
             setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_DISMOUNTING_HORSE_DIRECTIONAL);
        }

    }
    
}

// empty function
void handleUnusedAnimation17(void) {}

// empty function
void handleUnusedAnimation18(void) {}

// empty function
void handleUnusedAnimation30(void) {}

void handleWhistleForDogAnimation(void) {
    
    if ((checkEntityAnimationStateChanged(ENTITY_PLAYER)) || (gPlayer.actionPhase == 0)) {

        if (gPlayer.actionPhase == 0) {
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_WHISTLE_1_S);
            gPlayer.actionPhase++;
        } else {
            resetAction();
            handleWhistleForDog();
        }

    }

}

void handleOcarinaAnimation(void) {

    switch (gPlayer.actionPhase) {

        case 0: // take out ocarina
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_OCARINA_1);
            gPlayer.actionPhase = 1;
            break;

        case 1: // raise finished
            if (checkEntityAnimationStateChanged(ENTITY_PLAYER)) {
                setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_OCARINA_2);
                gPlayer.actionPhase = 2;
            }
            break;

        case 2: // holding, idle
            break;

        case 3: // note played
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_OCARINA_3);
            gPlayer.actionPhase = 4;
            break;

        case 4: // return to default
            if (checkEntityAnimationStateChanged(ENTITY_PLAYER)) {
                setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_OCARINA_2);
                gPlayer.actionPhase = 2;
            }
            break;

    }

}

void handleWhistleForHorseAnimation(void) {
    
    if ((checkEntityAnimationStateChanged(ENTITY_PLAYER)) || (gPlayer.actionPhase == 0)) {

        if (gPlayer.actionPhase == 0) {
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_WHISTLE_1_S);
            gPlayer.actionPhase++;
        } else {
            resetAction();
            handleWhistleForHorse();
        }
    }

}

void handleDrinkingAnimation(void) {

    if ((checkEntityAnimationStateChanged(ENTITY_PLAYER)) || (gPlayer.actionPhase == 0)) {

        switch (gPlayer.actionPhase) {

            case 0:
                // carrying
                setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_HOLDING_DIRECTIONAL);
                break;
            
            case 1:

                if (getItemFlags(gPlayer.heldItem) & ITEM_HAS_ALCOHOL) {
                    setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_DRINK_ALCOHOL);
                    gAlcoholTolerance += adjustValue(gAlcoholTolerance, 1, MAX_ALCOHOL_TOLERANCE);
                } else {
                    setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_DRINKING);
                }
                
                gPlayer.heldItem = 0;
                gPlayer.actionPhase++;
                break;
            
            default:
                resetAction();
                gItemBeingHeld = 0xFF;
                break;
            
        }

    }

}

void handlePutItemInRucksackAnimation(void) {
    
    if ((checkEntityAnimationStateChanged(ENTITY_PLAYER)) || (gPlayer.actionPhase == 0)) {
        
        if (gPlayer.actionPhase == 0) {
            
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_PUT_IN_RUCKSACK_DIRECTIONAL);
            setItemState(gPlayer.itemInfoIndex, ITEM_STATE_CLEANUP);
            gPlayer.heldItem = 0;
            gPlayer.actionPhase++;
            playSfx(PICKING_UP_SFX);
            
        } else {
            resetAction();
            gItemBeingHeld = 0xFF;
        }
        
    }

}

void handleFishingRodAnimation(void) {

    Vec3f vec;
    u16 temp;
    s32 temp2;
    int max;

    if (checkEntityAnimationStateChanged(ENTITY_PLAYER) || gPlayer.actionPhase == 0) {
        
        switch (gPlayer.actionPhase) {
            
            // cast
            case 0:
                setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_FISHING_CAST_DIRECTIONAL);
                gPlayer.actionPhase++;
                break;
            
            // fishing
            case 1:
                
                if (checkFishingSpotInteraction(gBaseMapIndex)) {
                
                    vec = getOffsetTileCoordinates (2.0f, 8);
                    vec = getGroundObjectWorldPosition(0, vec.x, vec.z);

                    switch (gPlayer.fishingSpotType) {
                        case 0:
                            vec.y = 36.0f;
                            break;
                        case 1:
                            vec.y = 4.0f;
                            break;
                        case 2:
                            vec.y = 4.0f;
                            break;
                        case 3:
                            vec.y = 128.0f;
                            break; 
                    } 

                    spawnFishingRodEntity(0, 157, vec.x, vec.y, vec.z);
                    playSfx(PLOP_SFX);
                    setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_FISHING_DIRECTIONAL);
                    gPlayer.actionPhase = 2;
                
                } else {
                    // end
                    gPlayer.actionPhase = 8;
                }
                
                break;
            
            // fish bite/reel in
            case 3:
                setItemEntityAnimation(0, 158);
                setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_FISHING_CATCH_FISH_DIRECTIONAL);
                gPlayer.actionPhase = 4;
                break;
            
            case 4:
                gPlayer.actionPhase = 5;
                break;
            
            // reset to fishing
            case 5:
                gPlayer.actionPhase = 1;
                break;
            
            // catch fish
            case 7:

                switch (gPlayer.fishingSpotType) {
                    case 0:
                        temp = 1;
                        break;
                    case 1 ... 4:
                        temp = 2;
                        break;
                }
                
                // randomize fish type
                switch (getRandomNumberInRange(0, temp)) {
                    case 0:
                        gPlayer.heldItem = SMALL_FISH_HELD_ITEM;
                        break;
                    case 1:
                        gPlayer.heldItem = MEDIUM_FISH_HELD_ITEM;
                        break;
                    case 2:
                        gPlayer.heldItem = LARGE_FISH_HELD_ITEM;
                        break;                    
                }

                gPlayer.actionPhase = 9;

                gHappiness += adjustValue(gHappiness, 1, MAX_HAPPINESS);

                // get power nut 
                if (gPlayer.fishingSpotType == 3 && !(acquiredPowerNutBits & FISHING_POWER_NUT) && !getRandomNumberInRange(0, 50)) {
                    
                    gPlayer.heldItem = POWER_NUT_HELD_ITEM;

                    startAction(EATING, ANIM_EATING);
                    
                    acquiredPowerNutBits |= FISHING_POWER_NUT;
                    
                    gMaximumStamina += adjustValue(gMaximumStamina, 15, MAX_STAMINA);
                    gHappiness += adjustValue(gHappiness, 4, MAX_HAPPINESS);

}

                totalFishCaught += adjustValue(totalFishCaught, 1, MAX_FISH_CAUGHT);

                initializePlayerHeldItem();
                
                break;
            
            case 6:
            case 8:
                deactivateItemEntity(0);
                setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_FISHING_LOSE_FISH_DIRECTIONAL);
                // catch fish if phase 6, otherwise end
                gPlayer.actionPhase++;
                break;
              
            default:            
                resetAction();
            case 2:
                break;
        }
    }

    if (checkEntityShouldPlaySoundEffect(ENTITY_PLAYER)) {
        // reuse sickle sfx
        playSfx(SICKLE_SFX);
    }
    
}

// empty function
void handleUnusedAnimation24(void) {}

// empty function
void handleUnusedAnimation25(void) {}

void handleClimbTreeAnimation(void) {

    if (checkEntityAnimationStateChanged(ENTITY_PLAYER) || gPlayer.actionPhase == 0 || gPlayer.actionPhase == 2) {
        switch (gPlayer.actionPhase) {
            case 1:
                setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_TREE_CLIMBING_1_N);
                break;
            case 0:
            case 2:
                setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_IN_AIR_DIRECTIONAL);
                break;
        }
    }
    
}

void handleToolAcquisitionAnimation(void) {

    u8 temp;

    if (checkEntityAnimationStateChanged(ENTITY_PLAYER) || gPlayer.actionPhase == 0) {

        switch (gPlayer.actionPhase) {

            case 0:
                setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_TOOL_ACQUISTION_POSE);
                gPlayer.actionPhase = 1;
                temp = toolHeldItemIndices[upgradedToolIndex][upgradedToolLevelIndex - 3];
                gPlayer.heldItem = temp;
                gPlayer.itemInfoIndex = initializeHeldItem(0, ITEM_STATE_TOOL_ACQUIRED, temp, 0, ITEM_CONTEXT_USE_ATTACHMENT);
                break;
            
            case 1:
                gPlayer.actionPhase = 2;
                break;
            
            case 2:
                gPlayer.actionPhase = 3;
                playSfx(FANFARE_SFX);
                setMainLoopCallbackFunctionIndex(END_CUTSCENE);
                pauseGameplay();
                break;

            default:
                setItemState(gPlayer.itemInfoIndex, ITEM_STATE_CLEANUP);
                gPlayer.heldItem = 0;
                resetAction();
                break;
            
        }
        
    }
    
}

//INCLUDE_RODATA("asm/nonmatchings/game/player", D_8011F5D4);

// for displaying upgraded tool
static const u8 toolHeldItemIndices[5][3] = {
    { SICKLE_HELD_ITEM, SILVER_SICKLE_HELD_ITEM, GOLDEN_SICKLE_HELD_ITEM },
    { HOE_HELD_ITEM, SILVER_HOE_HELD_ITEM, GOLDEN_HOE_HELD_ITEM },
    { AX_HELD_ITEM, SILVER_AX_HELD_ITEM, GOLDEN_AX_HELD_ITEM },
    { HAMMER_HELD_ITEM, SILVER_HAMMER_HELD_ITEM, GOLDEN_HAMMER_HELD_ITEM },
    { WATERING_CAN_HELD_ITEM, SILVER_WATERING_CAN_HELD_ITEM, GOLDEN_WATERING_CAN_HELD_ITEM }
};

void handleToolAnimation(void) {
    
    if (checkEntityAnimationStateChanged(ENTITY_PLAYER) || (gPlayer.actionPhase == 0)) {
        
        switch (gPlayer.currentTool) {                          
            case SICKLE:                                     
                handleSickleAnimation();
                break;
            case HOE:                                     
                handleHoeAnimation();
                break;
            case AX:                                     
                handleAxAnimation();
                break;
            case HAMMER:                                     
                handleHammerAnimation();
                break;
            case WATERING_CAN:                                     
                handleWateringCanAnimation();
                break;
            case MILKER:                                     
                handleMilkerAnimation();
                break;
            case BELL:                                     
                handleBellAnimation();
                break;
            case BRUSH:                                     
                handleBrushAnimation();
                break;
            case CLIPPERS:                                     
                handleClippersAnimation();
                break;
            case TURNIP_SEEDS:                                    
                handleTurnipSeedsAnimation();
                break;
            case POTATO_SEEDS:                                    
                handlePotatoSeedsAnimation();
                break;
            case CABBAGE_SEEDS:                                    
                handleCabbageSeedsAnimation();
                break;
            case TOMATO_SEEDS:                                    
                handleTomatoSeedsAnimation();
                break;
            case CORN_SEEDS:                                    
                handleCornSeedsAnimation();
                break;
            case EGGPLANT_SEEDS:                                    
                handleEggplantSeedsAnimation();
                break;
            case STRAWBERRY_SEEDS:                                    
                handleStrawberrySeedsAnimation();
                break;
            case MOON_DROP_SEEDS:                                    
                handleMoonDropSeedsAnimation();
                break;
            case PINK_CAT_MINT_SEEDS:                                    
                handlePinkCatMintSeedsAnimation();
                break;
            case BLUE_MIST_SEEDS:                                    
                handleBlueMistSeedsAnimation();
                break;
            case CHICKEN_FEED:                                    
                handleChickenFeedAnimation();
                break;
            case BALL:                                    
                handleBallAnimation();
                break;
            case FEEDING_BOTTLE:                                    
                handleFeedingBottleAnimation();
                break;
            case 23:                                    
                handleUnusedTool23Animation();
                break;
            case FISHING_POLE:                                    
                handleFishingPoleAnimation();
                break;
            case MIRACLE_POTION:                                    
                handleMiraclePotionAnimation();
                break;
            case COW_MEDICINE:                                    
                handleCowMedicineAnimation();
                break;
            case GRASS_SEEDS:                                    
                handleGrassSeedsAnimation();
                break;
            case BLUE_FEATHER:                                    
                handleBlueFeatherAnimation();
                break;
            case EMPTY_BOTTLE:                                    
                handleEmptyBottleAnimation();
                break;
        }
    }
    
    if (checkEntityShouldPlaySoundEffect(ENTITY_PLAYER)) {
        
        switch (gPlayer.currentTool) {         

            case SICKLE:
            case HOE:
            case AX:
            case HAMMER:
            case WATERING_CAN:
                break;
            case MILKER:                                     
                playSfx(MILKER_SFX);
                break;
            case BELL:                                     
                playSfx(BELL_SFX);
                break;
            case BRUSH:                                     
                playSfx(BRUSH_SFX);
                break;
            case CLIPPERS:                                     
                playSfx(CLIPPERS_SFX);
                break;
            case CHICKEN_FEED:                                    
                playSfx(SEEDS_SFX);
                break;
            case MIRACLE_POTION:                                    
            case COW_MEDICINE:                                    
            case BLUE_FEATHER:                                    
                playSfx(SHIMMER_SFX);
                break;
            case EMPTY_BOTTLE:
            default:
                break;

        }
        
    }
    
}

void handleToolUseAnimation(u16 chargedAnimationIndex, u16 useToolAnimationIndex) {

    u8 found;
    u8 found2;

    switch (gPlayer.actionPhase) {

        // charge/prepare tool
        case 0:

            clearDailyEventBit(POWER_NUT_ELIGIBLE_TOOL_USE);
            setEntityDirectionalAnimation(ENTITY_PLAYER, chargedAnimationIndex);

            switch (gPlayer.currentTool) {
                case SICKLE:
                case HOE:
                case AX:
                case HAMMER:
                    handleFarmAnimalPlayerCollision();
                    handleChickenPlayerCollision();
                    handleDogPlayerCollision();
                    handleHorsePlayerInteraction();
                    break;
            }

            break;
        
        // use tool
        case 1:                                         
            setEntityDirectionalAnimation(ENTITY_PLAYER, useToolAnimationIndex);
            resetToolUseState();
            break;

        // post use
        case 2:

            if (toolUse.toolUseState == 0) {
                
                if (!(checkAndTriggerStaminaExhaustion(0))) {
                    resetAction();
                }

                switch (gPlayer.currentTool) {

                    case SICKLE:
                        
                        if (!(gCutsceneFlags & CUTSCENE_ACTIVE)) {
                            
                            if (gPlayer.toolUseCounters[0] != 400) {
                                
                                gPlayer.toolUseCounters[0]++;
                                
                                if (gPlayer.toolUseCounters[0] == 200) {
                                    
                                    gPlayer.toolLevels[0] = 1;
                                    // tool acquisition
                                    startAction(ACQUIRING_TOOL, ANIM_TOOL_ACQUISITION);
                                    upgradedToolIndex = 1;
                                    upgradedToolLevelIndex = 1;
                                    
                                }
                                
                                if (gPlayer.toolUseCounters[0] == 400) {
                                    
                                    gPlayer.toolLevels[0] = 2;
                                    // tool acquisition
                                    startAction(ACQUIRING_TOOL, ANIM_TOOL_ACQUISITION);
                                    upgradedToolIndex = 1;
                                    upgradedToolLevelIndex = 2;
                                    
                                }
                                
                            }
                            
                        }
                        
                        break;

                    case HOE:
                        
                        if (!(gCutsceneFlags & CUTSCENE_ACTIVE)) {

                            if (gPlayer.toolUseCounters[1] != 500) {
                                
                                gPlayer.toolUseCounters[1]++;

                                if (gPlayer.toolUseCounters[1] == 250) {
                                    
                                    gPlayer.toolLevels[1] = 1;
                                    // tool acquisition
                                    startAction(ACQUIRING_TOOL, ANIM_TOOL_ACQUISITION);
                                    upgradedToolIndex = 2;
                                    upgradedToolLevelIndex = 1;
                                    
                                }
                                
                                if (gPlayer.toolUseCounters[1] == 500) {
                                    
                                    gPlayer.toolLevels[1] = 2;
                                    // tool acquisition
                                    startAction(ACQUIRING_TOOL, ANIM_TOOL_ACQUISITION);
                                    upgradedToolIndex = 2;
                                    upgradedToolLevelIndex = 2;
                                    
                                }

                            } 
                            
                            if (toolUse.musicBoxTileDigCounter == 10) {

                                if (checkHaveKeyItem(TREASURE_MAP) && !checkHaveKeyItem(BROKEN_MUSIC_BOX)) {
                                    gPlayer.heldItem = BROKEN_MUSIC_BOX_HELD_ITEM;
                                    startAction(ACQUIRING_MUSIC_BOX, ANIM_ACQUIRE_MUSIC_BOX);
                                }
                                
                                toolUse.musicBoxTileDigCounter = 0;

                            } else if (checkDailyEventBit(POWER_NUT_ELIGIBLE_TOOL_USE ) && !(acquiredPowerNutBits & FARM_POWER_NUT) && !(getRandomNumberInRange(0, 479))) {
                            
                                gPlayer.heldItem = POWER_NUT_HELD_ITEM;
                                startAction(EATING, ANIM_EATING);
                                initializePlayerHeldItem();
                                acquiredPowerNutBits |= FARM_POWER_NUT;
                                gMaximumStamina += adjustValue(gMaximumStamina, 15, MAX_STAMINA);
                                
                            }

                        }
    
                        clearDailyEventBit(POWER_NUT_ELIGIBLE_TOOL_USE );
                        break;

                    case AX:

                        if (!(gCutsceneFlags & CUTSCENE_ACTIVE)) {
                            
                            if (gPlayer.toolUseCounters[2] != 900) {

                                gPlayer.toolUseCounters[2]++;
                                
                                if (gPlayer.toolUseCounters[2] == 450) {
                                
                                    gPlayer.toolLevels[2] = 1;
                                    // tool acquisition
                                    startAction(ACQUIRING_TOOL, ANIM_TOOL_ACQUISITION);
                                    upgradedToolIndex = 3;
                                    upgradedToolLevelIndex = 1;
                                
                                }
                                
                                if (gPlayer.toolUseCounters[2] == 900) {
                                    
                                    gPlayer.toolLevels[2] = 2;
                                    // tool acquisition
                                    startAction(ACQUIRING_TOOL, ANIM_TOOL_ACQUISITION);
                                    upgradedToolIndex = 3;
                                    upgradedToolLevelIndex = 2;
                                    
                                }
                                
                            }
                       
                        }
                        
                        break;

                    case HAMMER:

                        if (!(gCutsceneFlags & CUTSCENE_ACTIVE)) {
                            
                            if (gPlayer.toolUseCounters[3] != 200) {

                                gPlayer.toolUseCounters[3]++;
                                
                                if (gPlayer.toolUseCounters[3] == 100) {
                                
                                    gPlayer.toolLevels[3] = 1;
                                    // tool acquisition
                                    startAction(ACQUIRING_TOOL, ANIM_TOOL_ACQUISITION);
                                    upgradedToolIndex = 4;
                                    upgradedToolLevelIndex = 1;
                                
                                }
                                
                                if (gPlayer.toolUseCounters[3] == 200) {
                                    
                                    gPlayer.toolLevels[3] = 2;
                                    // tool acquisition
                                    startAction(ACQUIRING_TOOL, ANIM_TOOL_ACQUISITION);
                                    upgradedToolIndex = 4;
                                    upgradedToolLevelIndex = 2;
                                    
                                }
                            
                            }
                            
                            if (checkDailyEventBit(POWER_NUT_ELIGIBLE_TOOL_USE) && !(acquiredPowerNutBits & MOUNTAIN_BOULDER_POWER_NUT)) {
                                
                                gPlayer.heldItem = POWER_NUT_HELD_ITEM;
                                startAction(EATING, ANIM_EATING);
                                initializePlayerHeldItem();
                                acquiredPowerNutBits |= MOUNTAIN_BOULDER_POWER_NUT;
                                
                                gMaximumStamina += adjustValue(gMaximumStamina, 15, 250);
                                setLifeEventBit(SMASHED_MOUNTAIN_BOULDER);
                                
                            }
                        
                        }
                        
                        clearDailyEventBit(POWER_NUT_ELIGIBLE_TOOL_USE);
                        break;
                    
                    case WATERING_CAN:

                        if (!(gCutsceneFlags & CUTSCENE_ACTIVE)) {

                            if (gPlayer.toolUseCounters[4] != 1200) {

                                gPlayer.toolUseCounters[4]++;
                                
                                if (gPlayer.toolUseCounters[4] == 600) {
                                
                                    gPlayer.toolLevels[4] = 1;
                                    // tool acquisition
                                    startAction(ACQUIRING_TOOL, ANIM_TOOL_ACQUISITION);
                                    upgradedToolIndex = 5;
                                    upgradedToolLevelIndex = 1;
                                
                                }
                                
                                if (gPlayer.toolUseCounters[4] == 1200) {
                                    
                                    gPlayer.toolLevels[4] = 2;
                                    // tool acquisition
                                    startAction(ACQUIRING_TOOL, ANIM_TOOL_ACQUISITION);
                                    upgradedToolIndex = 5;
                                    upgradedToolLevelIndex = 2;
                                    
                                }
                                
                            }
                       
                        }

                        break;
                    
                }
                
            }
            
        break;
        
    }
    
}

// tool animations

void handleSickleAnimation(void) {
    
    switch(gPlayer.currentToolLevel) {

        case 0:
            handleToolUseAnimation(80, 104);
            break;
        case 1:
            handleToolUseAnimation(88, 112);
            break;
        case 2:
            handleToolUseAnimation(96, 120);
            break;
        
    }
    
}

void handleHoeAnimation(void) {
    
    switch(gPlayer.currentToolLevel) {

        case 0:
            handleToolUseAnimation(128, 152);
            break;
        case 1:
            handleToolUseAnimation(136, 160);
            break;
        case 2:
            handleToolUseAnimation(144, 168);
            break;
        
    }

}

void handleAxAnimation(void) {

    switch(gPlayer.currentToolLevel) {

        case 0:
            handleToolUseAnimation(176, 200);
            break;
        case 1:
            handleToolUseAnimation(184, 208);
            break;
        case 2:
            handleToolUseAnimation(192, 216);
            break;
        
    }
    
}

void handleHammerAnimation(void) {

    switch (gPlayer.currentToolLevel) {
        
        case 0:
            handleToolUseAnimation(224, 248);
            break;      
        case 1:
            handleToolUseAnimation(232, 256);
            break;
        case 2:
            handleToolUseAnimation(240, 264);
            break;        
        default:
            break;
    }
    
}

static inline void handleSuccessfulWateringCanAction() {

    u8 temp;
    
    switch (gPlayer.actionPhase) {
                    
        case 0:
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_WATERING_CAN_FILL_DIRECTIONAL);
            break;
        
        case 1:

            if (toolUse.toolUseState == 0) {

                temp = gPlayer.toolLevels[4];

                if (temp != 1) {
                    
                    switch (temp) {

                        case 0:
                            wateringCanUses = 30;
                            break;
                        
                        case 1:
                            break;
                        
                        case 2:
                            wateringCanUses = 80;
                            break;

                    }
                    
                } else {
                    wateringCanUses = 50;
                }

                if (!(checkAndTriggerStaminaExhaustion(0))) {
                    resetAction();
                }
                
            }
            
            break;
    
    }
    
}

void handleWateringCanAnimation(void) {

    u8 temp;
    
    switch (gPlayer.currentToolLevel) {                              
        
        case 0:

            if (checkWaterableSoilInteraction(gBaseMapIndex)) {
                handleSuccessfulWateringCanAction();
            } else {
                handleToolUseAnimation(272, 296);
                break;
            }
            
            break;
        
        case 1:
            handleToolUseAnimation(280, 304);
            break;

        case 2:
            handleToolUseAnimation(288, 312);
            break;
        
        default:
            break;
        
    }
    
}

void handleMilkerAnimation(void) {

    switch (gPlayer.actionPhase) {                              
        
        case 0:
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_DIRECTIONAL);
            handleFarmAnimalPlayerCollision();
            break;
        
        case 1:
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_MILKER_DIRECTIONAL);
            break;
        
        case 2:
            // reset tool use struct
            resetToolUseState();
            gPlayer.actionPhase++;
            break;
        
        case 3:
            
            if (toolUse.toolUseState == 0) {

                if (gPlayer.heldItem == 0) {

                    if (!(checkAndTriggerStaminaExhaustion(0))) {
                        resetAction();
                    }
                    
                } else {

                    if (!(checkAndTriggerStaminaExhaustion(0))) {
                        startAction(PICKING_UP_ITEM, ANIM_PICKING_UP_ITEM);
                    } else {
                        gPlayer.itemInfoIndex = initializeHeldItem(0, ITEM_STATE_PICKUP, gPlayer.heldItem, 0, ITEM_CONTEXT_USE_ATTACHMENT);
                    }
                    
                }
                
            }
        
            break;
        
    }
    
}

void handleBellAnimation(void) {
    
    switch (gPlayer.actionPhase) {                              
        
        case 0:
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_DIRECTIONAL);
            break;
        
        case 1:
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_COW_BELL_DIRECTIONAL);
            break;
        
        case 2:
            resetToolUseState();
            gPlayer.actionPhase++;
            break;
        
        case 3:
            
            if ((toolUse.toolUseState == 0) && !(checkAndTriggerStaminaExhaustion(0))) {
                resetAction();
            }
        
            break;
        
    }
    
}

void handleBrushAnimation(void) {

    switch (gPlayer.actionPhase) {                              
        
        case 0:
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_DIRECTIONAL);
            handleFarmAnimalPlayerCollision();
            handleHorsePlayerInteraction();
            break;
        
        case 1:
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_BRUSH_DIRECTIONAL);
            break;
        
        case 2:
            resetToolUseState();
            gPlayer.actionPhase++;
            break;
        
        case 3:
            
            if ((toolUse.toolUseState == 0) && !(checkAndTriggerStaminaExhaustion(0))) {
                resetAction();
            }
        
            break;
        
    }
    
}

void handleClippersAnimation(void) {

    switch (gPlayer.actionPhase) {                              
        
        case 0:
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_DIRECTIONAL);
            handleFarmAnimalPlayerCollision();
            break;

        case 1:
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_CLIPPERS_DIRECTIONAL);
            break;
    
        case 2:
            resetToolUseState();
            gPlayer.actionPhase++;
            break;
        
        case 3:
            
            if (toolUse.toolUseState == 0) {
                
                if (gPlayer.heldItem == 0) {
                    
                    if (!(checkAndTriggerStaminaExhaustion(0))) {
                        resetAction();
                    }
                    
                } else {
                    
                    if (!(checkAndTriggerStaminaExhaustion(0))) {
                        startAction(PICKING_UP_ITEM, ANIM_PICKING_UP_ITEM);
                    } else {
                        gPlayer.itemInfoIndex = initializeHeldItem(0, ITEM_STATE_PICKUP, gPlayer.heldItem, 0, ITEM_CONTEXT_USE_ATTACHMENT);
                    }

}
                
            } 
            
            break;
        
    }
    
}

void handleTurnipSeedsAnimation(void) {
    
    switch (gPlayer.actionPhase) {

        case 0:
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_S);
            break;
        
        case 1:
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_SEEDS);
            break;
        
        case 2:
            resetToolUseState();
            gPlayer.actionPhase++;
            break;
        
        case 3:

            if (toolUse.toolUseState == 0) {
                
                if (!(checkAndTriggerStaminaExhaustion(0))) {
                    resetAction();
                }

                turnipSeedsQuantity += adjustValue(turnipSeedsQuantity, -1, 20);

                if (!turnipSeedsQuantity) {
                    gPlayer.currentTool = 0;
                }
                
            }
            
            break;
        
    }
    
}

void handlePotatoSeedsAnimation(void) {
    
    switch (gPlayer.actionPhase) {

        case 0:
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_S);
            break;
        
        case 1:
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_SEEDS);
            break;
        
        case 2:
            resetToolUseState();
            gPlayer.actionPhase++;
            break;
        
        case 3:

            if (toolUse.toolUseState == 0) {
                
                if (!(checkAndTriggerStaminaExhaustion(0))) {
                    resetAction();
                }

                potatoSeedsQuantity += adjustValue(potatoSeedsQuantity, -1, 20);

                if (!potatoSeedsQuantity) {
                    gPlayer.currentTool = 0;
                }
                
            }
            
            break;
        
    }
    
}

void handleCabbageSeedsAnimation(void) {
    
    switch (gPlayer.actionPhase) {

        case 0:
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_S);
            break;
        
        case 1:
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_SEEDS);
            break;
        
        case 2:
            resetToolUseState();
            gPlayer.actionPhase++;
            break;
        
        case 3:

            if (toolUse.toolUseState == 0) {
                
                if (!(checkAndTriggerStaminaExhaustion(0))) {
                    resetAction();
                }

                cabbageSeedsQuantity += adjustValue(cabbageSeedsQuantity, -1, 20);

                if (!cabbageSeedsQuantity) {
                    gPlayer.currentTool = 0;
                }

            }
            
            break;
        
    }
    
}

void handleTomatoSeedsAnimation(void) {
    
    switch (gPlayer.actionPhase) {

        case 0:
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_S);
            break;
        
        case 1:
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_SEEDS);
            break;
        
        case 2:
            resetToolUseState();
            gPlayer.actionPhase++;
            break;
        
        case 3:

            if (toolUse.toolUseState == 0) {
                
                if (!(checkAndTriggerStaminaExhaustion(0))) {
                    resetAction();
                }

                tomatoSeedsQuantity += adjustValue(tomatoSeedsQuantity, -1, 20);

                if (!tomatoSeedsQuantity) {
                    gPlayer.currentTool = 0;
                }
            }
            
            break;
        
    }
    
}

void handleCornSeedsAnimation(void) {
    
    switch (gPlayer.actionPhase) {

        case 0:
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_S);
            break;
        
        case 1:
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_SEEDS);
            break;
        
        case 2:
            resetToolUseState();
            gPlayer.actionPhase++;
            break;
        
        case 3:

            if (toolUse.toolUseState == 0) {
                
                if (!(checkAndTriggerStaminaExhaustion(0))) {
                    resetAction();
                }

                cornSeedsQuantity += adjustValue(cornSeedsQuantity, -1, 20);

                if (!cornSeedsQuantity) {
                    gPlayer.currentTool = 0;
                }
                
            }
            
            break;
        
    }
    
}

void handleEggplantSeedsAnimation(void) {
    
    switch (gPlayer.actionPhase) {

        case 0:
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_S);
            break;
        
        case 1:
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_SEEDS);
            break;
        
        case 2:
            resetToolUseState();
            gPlayer.actionPhase++;
            break;
        
        case 3:

            if (toolUse.toolUseState == 0) {
                
                if (!(checkAndTriggerStaminaExhaustion(0))) {
                    resetAction();
                }

                eggplantSeedsQuantity += adjustValue(eggplantSeedsQuantity, -1, 20);

                if (!eggplantSeedsQuantity) {
                    gPlayer.currentTool = 0;
                }
                
            }
            
            break;
        
    }
    
}

void handleStrawberrySeedsAnimation(void) {
    
    switch (gPlayer.actionPhase) {

        case 0:
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_S);
            break;
        
        case 1:
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_SEEDS);
            break;
        
        case 2:
            resetToolUseState();
            gPlayer.actionPhase++;
            break;
        
        case 3:

            if (toolUse.toolUseState == 0) {
                
                if (!(checkAndTriggerStaminaExhaustion(0))) {
                    resetAction();
                }

                strawberrySeedsQuantity += adjustValue(strawberrySeedsQuantity, -1, 20);

                if (!strawberrySeedsQuantity) {
                    gPlayer.currentTool = 0;
                }
                
            }
            
            break;
        
    }
    
}

void handleMoonDropSeedsAnimation(void) {

    switch (gPlayer.actionPhase) {

        case 0:
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_S);
            break;
        
        case 1:
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_SEEDS);
            break;
        
        case 2:
            resetToolUseState();
            gPlayer.actionPhase++;
            break;
        
        case 3:

            if (toolUse.toolUseState == 0) {
                
                if (!(checkAndTriggerStaminaExhaustion(0))) {
                    resetAction();
                }

                moondropSeedsQuantity += adjustValue(moondropSeedsQuantity, -1, 20);

                if (!moondropSeedsQuantity) {
                    gPlayer.currentTool = 0;
                }
                
            }
            
            break;
        
    }
    
}

void handlePinkCatMintSeedsAnimation(void) {

        switch (gPlayer.actionPhase) {

        case 0:
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_S);
            break;
        
        case 1:
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_SEEDS);
            break;
        
        case 2:
            resetToolUseState();
            gPlayer.actionPhase++;
            break;

        case 3:

            if (toolUse.toolUseState == 0) {
                
                if (!(checkAndTriggerStaminaExhaustion(0))) {
                    resetAction();
                }

                pinkCatMintSeedsQuantity += adjustValue(pinkCatMintSeedsQuantity, -1, 20);

                if (!pinkCatMintSeedsQuantity) {
                    gPlayer.currentTool = 0;
                }
                
            }
            
            break;
        
    }

}

void handleBlueMistSeedsAnimation(void) {

    switch (gPlayer.actionPhase) {
        case 0:
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_S);
            break;
        case 1:
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_SEEDS);
            break;
        case 2:
            resetToolUseState();
            gPlayer.actionPhase++;
            break;
        case 3:            
            if (toolUse.toolUseState == 0) {
                if (!checkAndTriggerStaminaExhaustion(0)) {
                    resetAction();
                }

                blueMistSeedsQuantity += adjustValue(blueMistSeedsQuantity, -1, 1);

                if (!blueMistSeedsQuantity) {
                    gPlayer.currentTool = 0;
                }
            }
            break;
        default:
            break;
    }
}

void handleChickenFeedAnimation(void) {

    switch (gPlayer.actionPhase) {

        case 0:
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_DIRECTIONAL);
            break;

        case 1:
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_CHICKEN_FEED_DIRECTIONAL);
            break;

        case 2:
            resetToolUseState();
            gPlayer.actionPhase++;
            break;

        case 3:

            if (toolUse.toolUseState == 0) {

                if (!checkAndTriggerStaminaExhaustion(0)) {
                    resetAction();
                }

                chickenFeedQuantity += adjustValue(chickenFeedQuantity, -1, 999);
                
                if (!chickenFeedQuantity) {
                    gPlayer.currentTool = 0;
                }

            }

            break;

        default:
            break;
    }
}

// empty function
void handleBallAnimation(void) {}

// empty function
void handleFeedingBottleAnimation(void) {}

// empty function
void handleUnusedTool23Animation(void) {}

void handleFishingPoleAnimation(void) {
    startAction(FISHING, ANIM_FISHING);
}

void handleMiraclePotionAnimation(void) {

    switch (gPlayer.actionPhase) {                           
        case 0:
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_DIRECTIONAL);
            handleFarmAnimalPlayerCollision();
            break;
        case 1:
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_BLUE_FEATHER_DIRECTIONAL);
            break;
        case 2:
            resetToolUseState();
            gPlayer.actionPhase++;
            break;
        case 3:
            if (toolUse.toolUseState == 0) {
                if (!checkAndTriggerStaminaExhaustion(0)) {
                    resetAction();
                }
                if (checkDailyEventBit(SUCCESSFULLY_USED_CONSUMABLE_TOOL)) {
                    gPlayer.currentTool = 0;
                }
            }
            break;
        default:
            break;
    }

}

void handleCowMedicineAnimation(void) {

    switch (gPlayer.actionPhase) {

        case 0:
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_DIRECTIONAL);
            handleFarmAnimalPlayerCollision();
            break;
        
        case 1:
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_BLUE_FEATHER_DIRECTIONAL);
            break;
        
        case 2:
            resetToolUseState();
            gPlayer.actionPhase++;
            break;

        case 3:

            if (toolUse.toolUseState == 0) {
                
                if (!(checkAndTriggerStaminaExhaustion(0))) {
                    resetAction();
                }

                if (checkDailyEventBit(SUCCESSFULLY_USED_CONSUMABLE_TOOL)) {
                    gPlayer.currentTool = 0;
                }
                
            }
            
            break;
        
    }
    
}

void handleGrassSeedsAnimation(void) {

    switch (gPlayer.actionPhase) {

        case 0:
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_S);
            break;
        
        case 1:
            setEntityAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_SEEDS);
            break;
        
        case 2:
            resetToolUseState();
            gPlayer.actionPhase++;
            break;

        case 3:

            if (toolUse.toolUseState == 0) {
                
                if (!(checkAndTriggerStaminaExhaustion(0))) {
                    resetAction();
                }

                grassSeedsQuantity += adjustValue(grassSeedsQuantity, -1, 20);

                if (!grassSeedsQuantity) {
                    gPlayer.currentTool = 0;
                }
                
            }
            
            break;
        
    }
    
}

void handleBlueFeatherAnimation(void) {

    switch (gPlayer.actionPhase) {
        case 0:
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_DIRECTIONAL);
            checkEntityProximity(ENTITY_PLAYER, 0.0f, 8.0f, 0);
            findNPCToTalkTo();
            break;
        case 1:
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_BLUE_FEATHER_DIRECTIONAL);
            break;
        case 2:
            resetToolUseState();
            gPlayer.actionPhase++;
            break;
        case 3:
            if (toolUse.toolUseState == 0 && !checkAndTriggerStaminaExhaustion(0)) {
                resetAction();
            }
            break;
        default:
            break;
    }
    
}

void handleEmptyBottleAnimation(void) {

    switch (gPlayer.actionPhase) {

        // handle start fill up or drink
        case 0:

            if (gPlayer.bottleContents == 0) {
                
                setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_STANDING_DIRECTIONAL);
                handleFarmAnimalPlayerCollision();
                
            } else {

                // drink
                startAction(DRINKING, ANIM_DRINKING);
                
                switch (gPlayer.bottleContents) {
                    
                    case 1:
                        gPlayer.heldItem = BOTTLE_WITH_WATER_HELD_ITEM;
                        break;
                    case 2:
                        gPlayer.heldItem = BOTTLE_WITH_WINE_HELD_ITEM;
                        break;
                    case 3:
                        gPlayer.heldItem = 115;
                        break;
                    case 4:
                        gPlayer.heldItem = 116;
                        break;
                    case 5:
                        gPlayer.heldItem = 117;
                        break;
                    case 6:
                        gPlayer.heldItem = 118;
                        break;
                    case 7:
                        gPlayer.heldItem = 119;
                        break;
                    case 0:
                    default:
                        break;
                    
                }
                
                initializePlayerHeldItem();

                gPlayer.bottleContents = BOTTLE_CONTENTS_EMPTY;       

            }
            
            break;

        // fill up bottle
        case 1:
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_BOTTLE_FILL_UP_DIRECTIONAL);
            break;

        case 2:
            resetToolUseState();
            gPlayer.actionPhase++;
            break;

        case 3:
            if (toolUse.toolUseState == 0 && !checkAndTriggerStaminaExhaustion(0)) {
                resetAction();
            }    
            break;

        default:
            break;
    
    }

}