#include "common.h"

#include "game/levelInteractions.h"

#include "system/controller.h"
#include "system/cutscene.h"
#include "system/dialogue.h"
#include "system/entity.h"
#include "system/globalSprites.h"
#include "system/graphic.h"
#include "system/map.h"
#include "system/mapController.h"
#include "system/math.h"
#include "system/message.h"

#include "game/animals.h"
#include "game/cutscenes.h"
#include "game/game.h"
#include "game/gameAudio.h"
#include "game/gameStatus.h"
#include "game/items.h"
#include "game/level.h"
#include "game/overlayScreens.h"
#include "game/npc.h"
#include "game/player.h"
#include "game/shop.h"
#include "game/time.h"
#include "game/tv.h"
#include "game/transition.h"
#include "game/weather.h"

#include "mainLoop.h"

#include "assetIndices/dialogueMenus.h"
#include "assetIndices/dialogues.h"
#include "assetIndices/entities.h"
#include "assetIndices/maps.h"
#include "assetIndices/sfxs.h"
#include "assetIndices/sprites.h"

// bss
static LevelInteractionsInfo levelInteractionsInfo;

// forward declarations
bool handleFarmLevelInteractions(u16, u8);
bool handleHouseLevelInteractions(u16, u8);
bool handleBarnLevelInteractions(u16, u8);
bool handleCoopLevelInteractions(u16, u8);
bool handleKitchenLevelInteractions(u16, u8);
bool handleBathroomLevelInteractions(u16, u8);
bool handleGreenhouseLevelInteractions(u16, u8);
bool handleVillage1LevelInteractions(u16, u8);
bool handleFlowerShopLevelInteractions(u16, u8);
bool handlePopuriRoomLevelInteractions(u16, u8);
bool handleBakeryLevelInteractions(u16, u8);
bool handleElliRoomLevelInteractions(u16, u8);
bool handleRickStoreLevelInteractions(u16, u8);
bool handleSouvenirShopLevelInteractions(u16, u8);
bool handleChurchLevelInteractions(u16, u8);
bool handleTavernLevelInteractions(u16, u8);
bool handleVillage2LevelInteractions(u16, u8);
bool handleLibraryLevelInteractions(u16, u8);
bool handleMidwifeHouseLevelInteractions(u16, u8);
bool handleMayorHouseLevelInteractions(u16, u8);
bool handleMariaRoomLevelInteractions(u16, u8);
bool handlePotionShopLevelInteractions(u16, u8);
bool handlePotionShopBedroomLevelInteractions(u16, u8);
bool handleSquareLevelInteractions(u16, u8);
bool handleMountain1LevelInteractions(u16, u8);
bool handleMountain2LevelInteractions(u16, u8);
bool handleTopOfMountain1LevelInteractions(u16, u8);
bool handleMoonMountainLevelInteractions(u16, u8);
bool handleRoadLevelInteractions(u16, u8);
bool handleCarpenterHutLevelInteractions(u16, u8);
bool handleDumplingHouseLevelInteractions(u16, u8);
bool handleCaveLevelInteractions(u16, u8);
bool handlePondLevelInteractions(u16, u8);
bool handleVineyardLevelInteractions(u16, u8);
bool handleVineyardHouseLevelInteractions(u16, u8);
bool handleKarenRoomLevelInteractions(u16, u8);
bool handleVineyardCellarLevelInteractions(u16, u8);
bool handleVineyardCellarBasementLevelInteractions(u16, u8);
bool handleRaceTrackLevelInteractions(u16, u8);
bool handleRanchLevelInteractions(u16, u8);
bool handleRanchHouseLevelInteractions(u16, u8);
bool handleRanchStoreLevelInteractions(u16, u8);
bool handleAnnRoomLevelInteractions(u16, u8);
bool handleRanchBarnLevelInteractions(u16, u8);
bool handleBeachLevelInteractions(u16, u8);
bool handleHarvestSpriteCaveLevelInteractions(u16, u8);
bool handleMineLevelInteractions(u16, u8);

                                                                  
//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", checkShippingBinInteraction);

u8 checkShippingBinInteraction(u16 mapIndex) {

    u8 result = 0xFF;
    
    u8 levelInteractionIndex;
    
    if ((mapIndex == FARM || mapIndex == COOP || mapIndex == BARN || mapIndex == GREENHOUSE)) {

        levelInteractionIndex = getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 32.0f);

        if (levelInteractionIndex == 16) {
            result = levelInteractionIndex;
        }
    }

    return result;
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", checkBarnAnimalFeedInteraction);

u8 checkBarnAnimalFeedInteraction(u16 mapIndex) {

    u8 result = 0xFF;
    
    u8 levelInteractionIndex;
    u8 temp2;
    
    if (mapIndex == BARN) {

        levelInteractionIndex = getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 32.0f);
        
        if (17 < levelInteractionIndex && levelInteractionIndex < 27) {
            result = levelInteractionIndex;
        }
    }

    return result;
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", checkChickenFeedInteraction);

bool checkChickenFeedInteraction(u16 mapIndex) {

    u8 levelInteractionIndex;
    u8 result = 0xFF;
    
    if (mapIndex == COOP) {
        
        levelInteractionIndex = getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 32.0f);

        if (18 < levelInteractionIndex && levelInteractionIndex < 25) {
            result = levelInteractionIndex;
        }

    }
    
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", checkFarmDogBowlInteraction);

u8 checkFarmDogBowlInteraction(u16 mapIndex) {

    u8 result = 0xFF;
    
    if (mapIndex == FARM) {

        // autodecomp of ternany for reference
        // -(cVar1 != '\x17') | 1;
        //result = -(getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 32.0f) != 0x17) | 1;
        //result = -((getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 32.0f) != 0x17) ? 1 : 0) | 1;        

        result = getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 32.0f) == 23 ? 1 : 0xFF;

    }

    return result;
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", checkWaterSourceInteraction);

u8 checkWaterSourceInteraction(u16 mapIndex) {
    
    u8 result;
    u8 levelInteractionIndex;
     
    result = 0xFF;
    
    if (mapIndex == FARM) {
        levelInteractionIndex = getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 32.0f);
        result = ((26 < levelInteractionIndex && levelInteractionIndex < 29) || levelInteractionIndex == 29) == FALSE ? 0xFF : 1;
    }
    
    if (mapIndex == MOUNTAIN_1) {
        levelInteractionIndex = getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 32.0f);
        if (levelInteractionIndex == 16 || levelInteractionIndex == 20) {
            result = TRUE;
        }
    }
    
    if (mapIndex == POND) {
        if (getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 32.0f) == 16) {
            result = TRUE;
        }
    }
    
    return result;
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", checkWaterableSoilInteraction);

bool checkWaterableSoilInteraction(u16 mapIndex) {

    bool result = FALSE;
    u8 levelInteractionIndex;
    
    if (mapIndex == FARM) {
        levelInteractionIndex = getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 32.0f);
        result = ((26 < levelInteractionIndex && levelInteractionIndex < 29) || levelInteractionIndex == 29);
    }

    if (mapIndex == GREENHOUSE) {
        if (getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 32.0f) == 18) { 
            result = TRUE;
        }
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", checkWineBarrelInteraction);

bool checkWineBarrelInteraction(u16 mapIndex) {

    bool result = FALSE;
    
    if (mapIndex == VINEYARD_CELLAR_BASEMENT) {
        result = getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 32.0f) == 17;
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", checkFishingSpotInteraction);

bool checkFishingSpotInteraction(u16 mapIndex) {

    bool result = FALSE;
    u8 levelInteractionIndex;
    
    if (mapIndex == MOUNTAIN_1) {

        levelInteractionIndex = getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 64.0f);

        if (levelInteractionIndex == 16 || levelInteractionIndex == 20) {
            gPlayer.fishingSpotType = FISHING_SPOT_MOUNTAIN_1_UPPER;
            result = TRUE;
        }
        
        if (levelInteractionIndex == 18) {
            gPlayer.fishingSpotType = FISHING_SPOT_MOUNTAIN_1_LOWER;
            result = TRUE;
        }

    }
    
    if (mapIndex == MOUNTAIN_2) {
        if (getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 64.0f) == 16) {
            gPlayer.fishingSpotType = FISHING_SPOT_MOUNTAIN_2;
            result = TRUE;
        }
    }
    
    if (mapIndex == BEACH) {
        if (getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 64.0f) == 16) {
            gPlayer.fishingSpotType = FISHING_SPOT_BEACH;
            result = TRUE;
        }
    }
    
    return result;
    
} 

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleLevelInteraction);

bool handleLevelInteraction(u16 mapIndex) {

    bool canEnter;
    s32 tempSpawnPoint;
    u8 levelInteractionIndex;
    u16 textIndex;

    tempSpawnPoint = gSpawnPointIndex;
    
    levelInteractionsInfo.mapAdditionsIndex = 0xFF;
    levelInteractionsInfo.interactionSfxIndex = 0xFF;

    levelInteractionIndex = getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 32.0f);

    // checked by cutscene bytecode for triggering cutscene flows based on player position
    cutsceneLevelInteractionIndex = levelInteractionIndex;
    
    if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
        // checked by cutscene bytecode
        // i.e., cutscene executor will idle until this value is set to a particular value 
        interactedWithLevelInteractionIndex = cutsceneLevelInteractionIndex;
    } else {
        interactedWithLevelInteractionIndex = 0xFF;
    }

    canEnter = FALSE;
    
    if (levelInteractionIndex) {

        switch (mapIndex) {

            case FARM:
                canEnter = handleFarmLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case HOUSE:
                canEnter = handleHouseLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case BARN:
                canEnter = handleBarnLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case COOP:
                canEnter = handleCoopLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case KITCHEN:
                canEnter = handleKitchenLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case BATHROOM:
                canEnter = handleBathroomLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case GREENHOUSE:
                canEnter = handleGreenhouseLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case VILLAGE_1:
                canEnter = handleVillage1LevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case FLOWER_SHOP:
                canEnter = handleFlowerShopLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case POPURI_ROOM:
                canEnter = handlePopuriRoomLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case BAKERY:
                canEnter = handleBakeryLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case ELLI_ROOM:
                canEnter = handleElliRoomLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case RICK_STORE:
                canEnter = handleRickStoreLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case SOUVENIR_SHOP:
                canEnter = handleSouvenirShopLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case CHURCH:
                canEnter = handleChurchLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case TAVERN:
                canEnter = handleTavernLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case VILLAGE_2:
                canEnter = handleVillage2LevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case LIBRARY:
                canEnter = handleLibraryLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case MIDWIFE_HOUSE:
                canEnter = handleMidwifeHouseLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case MAYOR_HOUSE:
                canEnter = handleMayorHouseLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case MARIA_ROOM:
                canEnter = handleMariaRoomLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case POTION_SHOP:
                canEnter = handlePotionShopLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case POTION_SHOP_BEDROOM:
                canEnter = handlePotionShopBedroomLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case SQUARE:
                canEnter = handleSquareLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case MOUNTAIN_1:
                canEnter = handleMountain1LevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case MOUNTAIN_2:
                canEnter = handleMountain2LevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case TOP_OF_MOUNTAIN_1:
                canEnter = handleTopOfMountain1LevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case MOON_MOUNTAIN:
                canEnter = handleMoonMountainLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case ROAD:
                canEnter = handleRoadLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case CARPENTER_HUT:
                canEnter = handleCarpenterHutLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case DUMPLING_HOUSE:
                canEnter = handleDumplingHouseLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case CAVE:
                canEnter = handleCaveLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case POND:
                canEnter = handlePondLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case VINEYARD:
                canEnter = handleVineyardLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case VINEYARD_HOUSE:
                canEnter = handleVineyardHouseLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case KAREN_ROOM:
                canEnter = handleKarenRoomLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case VINEYARD_CELLAR:
                canEnter = handleVineyardCellarLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case VINEYARD_CELLAR_BASEMENT:
                canEnter = handleVineyardCellarBasementLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case RACE_TRACK:
                canEnter = handleRaceTrackLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case RANCH:
                canEnter = handleRanchLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case RANCH_HOUSE:
                canEnter = handleRanchHouseLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case RANCH_STORE:
                canEnter = handleRanchStoreLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case ANN_ROOM:
                canEnter = handleAnnRoomLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case RANCH_BARN:
                canEnter = handleRanchBarnLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case BEACH:
                canEnter = handleBeachLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case HARVEST_SPRITE_CAVE:
                canEnter = handleHarvestSpriteCaveLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            case MINE:
                canEnter = handleMineLevelInteractions(mapIndex, levelInteractionIndex);
                break;
            default:
                break;

        }
    }

    if (canEnter == 1) {
        setPlayerAction(CONTROLLER_INPUT, ANIM_DEFAULT);
    }

    if (levelInteractionsInfo.interactionSfxIndex != 0xFF) {
        playSfx(levelInteractionsInfo.interactionSfxIndex);
    }

    if (tempSpawnPoint != gSpawnPointIndex) {
        
        if (!(gPlayer.flags & PLAYER_RIDING_HORSE)) {
            
            textIndex = getCantEnterTextIndex(gSpawnPointIndex);
         
            if (gSpawnPointIndex == CHURCH_SPAWN_POINT_1) {

                if (!checkLifeEventBit(MARRIED)) {

                    if (gSeason == WINTER) {
                        if (gDayOfMonth == 24 && (18 < gHour && gHour < 21)) {
                            textIndex = 0xFFFF;
                        }
                        if (gSeason == WINTER && gDayOfMonth == 30 && NIGHTTIME) {
                            textIndex = 0xFFFF;
                        }
                    }

                } else {

                    if (gSeason == WINTER && gDayOfMonth == 30 && NIGHTTIME) {
                        textIndex = 0xFFFF;
                    }

                }

            }

            if ((gSpawnPointIndex == BAKERY_SPAWN_POINT_1 || gSpawnPointIndex == BAKERY_SPAWN_POINT_3) && !checkLifeEventBit(MARRIED) && gSeason == SUMMER && gDayOfMonth == 1 && (18 < gHour && gHour < 21)) {
                textIndex = 0xFFFF;
            }
    
            if (textIndex == 0xFFFF) {

                if (levelInteractionsInfo.mapAdditionsIndex != 0xFF) {
                    activateMapAddition(MAIN_MAP_INDEX, levelInteractionsInfo.mapAdditionsIndex, 0);
                }
                
                handleExitLevel(8, MAP_LOAD);
                return canEnter;
                
            } else {

                switch (getMapForSpawnPoint(gSpawnPointIndex)) {
                    case KAREN_ROOM:
                        showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, textIndex, 0, TEXT_RENDER_MODE_CHARACTER); // "can't enter"-style message selected by getCantEnterTextIndex(gSpawnPointIndex)
                        setPlayerAction(WALKING_DOWN_STAIRS, ANIM_DEFAULT);
                        gPlayer.actionTimer = 32;
                        gPlayer.savedDirection = DIRECTION_E;
                        break;
                    case POPURI_ROOM:
                    case MARIA_ROOM:
                    case ANN_ROOM:
                    case ELLI_ROOM:
                        showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, textIndex, 0, TEXT_RENDER_MODE_CHARACTER); // "can't enter"-style message selected by getCantEnterTextIndex(gSpawnPointIndex)
                        break;
                    default:
                        showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, textIndex, 0, TEXT_RENDER_MODE_INSTANT); // "can't enter"-style message selected by getCantEnterTextIndex(gSpawnPointIndex)
                        break;
                    }
                    
                gSpawnPointIndex = tempSpawnPoint;

            }

        } else {
            canEnter = FALSE;
        }
        
        gSpawnPointIndex = tempSpawnPoint;
        
    } 
    
    return canEnter;

}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleFarmLevelInteractions);

bool handleFarmLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;
    u8 letterIndex;
    
    switch (levelInteractionIndex) {

        case 1:
        case 2:
            break;
            break;
         
        // exit to road
        case 3:        
        
        if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(ROAD_SPAWN_POINT_1);
            }
            
            return result;
        
        // house entry
        case 4:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                if (gPlayer.direction == DIRECTION_N) {
                    result = TRUE;
                    levelInteractionsInfo.mapAdditionsIndex = 9;
                    levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                    setSpawnPoint(HOUSE_SPAWN_POINT_1);
                }
            }

            break;
        
        // bathroom/back door
        case 5:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                if (gPlayer.direction == DIRECTION_N) {
                    result = TRUE;
                    levelInteractionsInfo.mapAdditionsIndex = 13;
                    levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                    setSpawnPoint(BATHROOM_SPAWN_POINT_2);
                }
            }

            break;
        
        // barn entry
        case 6:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                result = TRUE;
                levelInteractionsInfo.mapAdditionsIndex = 10;
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                setSpawnPoint(BARN_SPAWN_POINT_1);
            }

            break;
        
        // coop entry
        case 7:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                result = TRUE;
                levelInteractionsInfo.mapAdditionsIndex = 11;
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                setSpawnPoint(COOP_SPAWN_POINT_1);
            }

            break;

        // greenhouse door
        case 8:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                result = TRUE;
                levelInteractionsInfo.mapAdditionsIndex = 20;
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                setSpawnPoint(GREENHOUSE_SPAWN_POINT_1);
            }

            break;

        case 9:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                if (gPlayer.direction == DIRECTION_E) {
                    result = TRUE;
                    levelInteractionsInfo.mapAdditionsIndex = 12;
                    levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                    setSpawnPoint(HOUSE_SPAWN_POINT_2);
                }
            }

            break;
        
        // roof
        case 26:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(HOUSE_SPAWN_POINT_4);
            }

            break;
        
        // lumber storage
        case 17:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

                if (gPlayer.heldItem == 0) {
                
                    if (!(gPlayer.flags & PLAYER_RIDING_HORSE)) {
                    
                        if (gLumber != 0) {
                            gPlayer.heldItem = LOG_HELD_ITEM;
                            setPlayerAction(PICKING_UP_ITEM, ANIM_PICKING_UP_ITEM);
                            gLumber += adjustValue(gLumber, -1, MAX_LUMBER);
                            result = 2;
                        }

                    }

                }
            }

            break;

        // mailbox
        case 18:
        
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                
                // check if receive photo or item in mail 
                letterIndex = readMail(); 
 
                if (letterIndex != 0xFF) {

                    setAlbumPictureFromLetter(letterIndex);
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LETTERS_TEXT_INDEX, getTextIndexFromLetterIndex(letterIndex), 0, TEXT_RENDER_MODE_INSTANT); // letter body, chosen by letter index

                    if (letterIndex == 35) {
                        acquireKeyItem(GOLD_PENDANT);
                        setSpecialDialogueBit(HAVE_GOLD_PENDANT_DIALOGUE);
                    }

                // no mail
                } else {
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LETTERS_TEXT_INDEX, 58, 0, TEXT_RENDER_MODE_INSTANT);
                }

                result = TRUE;
            }
            
            break;
        
        // lumber ledger
        case 19:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                
                if (gPlayer.direction == DIRECTION_W) {
                    convertNumberToGameVariableString(24, gLumber, INLINE_TEXT);
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 163, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                }
            }

            break;

        // fodder ledger
        case 20:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                convertNumberToGameVariableString(23, fodderQuantity, INLINE_TEXT);
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 162, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;
            }

            break;
        
        // shipping crate
        case 21:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 161, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;
            }

            break;
        
        // back of tree
        case 25:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

                if (!checkHaveKeyItem(TREASURE_MAP)) {
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 167, 0, TEXT_RENDER_MODE_INSTANT);
                    acquireKeyItem(TREASURE_MAP);
                    result = TRUE;
                    toolUse.musicBoxTileDigCounter = 0;
                }

            }

            break;

        case 30:
            break;

    }

    return result;
   
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleHouseLevelInteractions);

bool handleHouseLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;
    
    switch (levelInteractionIndex) {

        // door to farm
        case 1:
            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                if (gWeather != TYPHOON) {
                    result = TRUE;
                    setSpawnPoint(FARM_SPAWN_POINT_1);
                }
            }
            break;     

        // kitchen door
        case 2:
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A) && gWeather != TYPHOON) {
                levelInteractionsInfo.mapAdditionsIndex = 2;
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                result = TRUE;
                if (checkLifeEventBit(HAVE_KITCHEN)) {                   
                    setSpawnPoint(KITCHEN_SPAWN_POINT_1);
                } else {
                    setSpawnPoint(FARM_SPAWN_POINT_9);
                }
            }            
            break;

        // roof
        case 3:
            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                if (gWeather != TYPHOON) {
                    result = TRUE;
                    setSpawnPoint(FARM_SPAWN_POINT_11);
                }
            }
            break;

        // diary
        case 16:
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A) && gPlayer.heldItem == 0 && checkLifeEventBit(MAYOR_TOUR) && !checkDailyEventBit(DIARY_BLOCKED)) {
                showDialogueTextBox(DIALOGUE_MENU_DIARY_ROOT);
                result = TRUE; 
            }
            break;

        // TV
        case 18:
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A) && gPlayer.direction == DIRECTION_N) {
                loadTVCButtonIcons();
                initializeTVAssets();
                setPlayerAction(WATCHING_TV, ANIM_WATCHING_TV);
                levelInteractionsInfo.interactionSfxIndex = 47;
                result = 2;
            }
            break;

        // toolbox
        case 19:
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                activateMapAddition(MAIN_MAP_INDEX, 3, 1);
                loadOverlayScreen(10, TOOLBOX_LOAD);
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                result = TRUE;
            }
            break;

        // calendar
        case 20:
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                setMainLoopCallbackFunctionIndex(CALENDAR_LOAD);
                levelInteractionsInfo.interactionSfxIndex = OPEN_SFX;
                result = TRUE;
            }
            break;

        // cabinet
        case 21:
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A) != 0) {
                activateMapAddition(MAIN_MAP_INDEX, 10, 1);
                loadOverlayScreen(10, CABINET_LOAD);
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                result = TRUE;
            }
            break;

        // crib
        case 22:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A) && gPlayer.heldItem == 0) {

                if (checkDailyEventBit(PICKED_UP_BABY)) {

                    if (gBabyAge < BABY_CRAWLING_AGE) {

                        gPlayer.heldItem = BABY_HELD_ITEM;
                        
                        deactivateEntity(npcs[BABY].entityIndex);
                        npcs[BABY].flags &= ~NPC_ANIMATION_SLEEPING;

                        setPlayerAction(PICKING_UP_ITEM, ANIM_PICKING_UP_ITEM);

                        if (!checkDailyEventBit(HELD_BABY)) {
                            npcAffection[BABY] += adjustValue(npcAffection[BABY], 2, MAX_AFFECTION);
                            setDailyEventBit(HELD_BABY);
                        }
                        
                        clearDailyEventBit(PICKED_UP_BABY);
                        result = 2;

                    }

                }
            }    

            break;

        // unused
        case 33:
        default:
            break;
            
    }

    return result;
    
}

// INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleBarnLevelInteractions);

u8 handleBarnLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    u8 result = 0;
    u16 temp2;

    switch (levelInteractionIndex) {
        
        // exit to farm
        case 1:
            
            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = 1;
                setSpawnPoint(FARM_SPAWN_POINT_3);
            }
            
            break;

        // fodder
        case 17:
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                if (gPlayer.heldItem == 0 && fodderQuantity != 0) {
                        gPlayer.heldItem = FODDER_HELD_ITEM;
                        setPlayerAction(PICKING_UP_ITEM, ANIM_PICKING_UP_ITEM);
                        fodderQuantity += adjustValue((s32) fodderQuantity, -1, MAX_FODDER);
                        result = 2;
                }
            }
            
            break;

        // unused
        case 18:
            
            // dead code
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
            }
            break;

        // stall 1
        case 19:
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                
                if (gPlayer.heldItem != FODDER_HELD_ITEM && (gFarmAnimals[0].flags & FARM_ANIMAL_ACTIVE)) {

                    switch (gFarmAnimals[0].type) {

                        case BABY_COW ... PREGNANT_COW:

#ifdef _JP
                            gCurrentSeasonName[0] = setGlobalSeasonName(gFarmAnimals[0].birthdaySeason);
#else
                            setGlobalSeasonName(gFarmAnimals[0].birthdaySeason);
                        
                            gCurrentSeasonName[0] = gGlobalSeasonName[0];
                            gCurrentSeasonName[1] = gGlobalSeasonName[1];
                            gCurrentSeasonName[2] = gGlobalSeasonName[2];
                            gCurrentSeasonName[3] = gGlobalSeasonName[3];
                            gCurrentSeasonName[4] = gGlobalSeasonName[4];
                            gCurrentSeasonName[5] = gGlobalSeasonName[5];
#endif

                            convertNumberToGameVariableString(21, gFarmAnimals[0].birthdayDayOfMonth, STANDALONE);
                            generateMilkTypeString(0);
                            setGameVariableString(38, gFarmAnimals[0].motherName, 6);
                            setCowFestivalPlacementString(gFarmAnimals[0].cowFestivalPlacement);
                            showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 229, 0, TEXT_RENDER_MODE_INSTANT); // cow/sheep info: "[FARM_ANIMAL_1_NAME] / Milk: [MILK_TYPE] / Born: ... / Parent: [ANIMAL_MOTHER_NAME]"

                            break;

                        case BABY_SHEEP ... SHEARED_SHEEP:
                            showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 237, 0, TEXT_RENDER_MODE_INSTANT); // just the animal name: "[FARM_ANIMAL_1_NAME]"
                            break;

                    }
                    
                    result = 1;

                }
            }
            
            break;

        // stall 2
        case 20:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                
                if (gPlayer.heldItem != FODDER_HELD_ITEM && gFarmAnimals[1].flags & FARM_ANIMAL_ACTIVE) {

                    switch (gFarmAnimals[1].type) {

                        case BABY_COW ... PREGNANT_COW:

#ifdef _JP
                            gCurrentSeasonName[0] = setGlobalSeasonName(gFarmAnimals[1].birthdaySeason);
#else
                            setGlobalSeasonName(gFarmAnimals[1].birthdaySeason);
                        
                            gCurrentSeasonName[0] = gGlobalSeasonName[0];
                            gCurrentSeasonName[1] = gGlobalSeasonName[1];
                            gCurrentSeasonName[2] = gGlobalSeasonName[2];
                            gCurrentSeasonName[3] = gGlobalSeasonName[3];
                            gCurrentSeasonName[4] = gGlobalSeasonName[4];
                            gCurrentSeasonName[5] = gGlobalSeasonName[5];
#endif

                        
                            convertNumberToGameVariableString(21, gFarmAnimals[1].birthdayDayOfMonth, STANDALONE);
                            generateMilkTypeString(1);
                            setGameVariableString(38, gFarmAnimals[1].motherName, 6);
                            setCowFestivalPlacementString(gFarmAnimals[1].cowFestivalPlacement);
                            showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 230, 0, TEXT_RENDER_MODE_INSTANT); // cow/sheep info: "[FARM_ANIMAL_2_NAME] / Milk: [MILK_TYPE] / Born: ... / Parents: [ANIMAL_MOTHER_NAME]"

                            break;

                        case BABY_SHEEP ... SHEARED_SHEEP:
                            showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 238, 0, TEXT_RENDER_MODE_INSTANT); // just the animal name: "[FARM_ANIMAL_2_NAME]"
                            break;

                    }

                    result = 1;
                
                }
            }
            
            break;

        // stall 3
        case 21:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                
                if (gPlayer.heldItem != FODDER_HELD_ITEM && gFarmAnimals[2].flags & FARM_ANIMAL_ACTIVE) {

                    switch (gFarmAnimals[2].type) {

                        case BABY_COW ... PREGNANT_COW:

#ifdef _JP
                            gCurrentSeasonName[0] = setGlobalSeasonName(gFarmAnimals[2].birthdaySeason);
#else
                            setGlobalSeasonName(gFarmAnimals[2].birthdaySeason);
                        
                            gCurrentSeasonName[0] = gGlobalSeasonName[0];
                            gCurrentSeasonName[1] = gGlobalSeasonName[1];
                            gCurrentSeasonName[2] = gGlobalSeasonName[2];
                            gCurrentSeasonName[3] = gGlobalSeasonName[3];
                            gCurrentSeasonName[4] = gGlobalSeasonName[4];
                            gCurrentSeasonName[5] = gGlobalSeasonName[5];
#endif
                        
                            convertNumberToGameVariableString(21, gFarmAnimals[2].birthdayDayOfMonth, STANDALONE);
                            
                            generateMilkTypeString(2);
                            
                            setGameVariableString(38, gFarmAnimals[2].motherName, 6);
                            setCowFestivalPlacementString(gFarmAnimals[2].cowFestivalPlacement);

                            showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 231, 0, TEXT_RENDER_MODE_INSTANT); // cow/sheep info: "[FARM_ANIMAL_3_NAME] / Milk: [MILK_TYPE] / Born: ... / Parents: [ANIMAL_MOTHER_NAME]"

                            break;

                        case BABY_SHEEP ... SHEARED_SHEEP:
                            showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 239, 0, TEXT_RENDER_MODE_INSTANT); // just the animal name: "[FARM_ANIMAL_3_NAME]"
                            break;

                    }

                    result = 1;
                    
                }
            }
            
            break;

        // stall 4
        case 22:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                
                if (gPlayer.heldItem != FODDER_HELD_ITEM && gFarmAnimals[3].flags & FARM_ANIMAL_ACTIVE) {

                    switch (gFarmAnimals[3].type) {

                        case BABY_COW ... PREGNANT_COW:

#ifdef _JP
                            gCurrentSeasonName[0] = setGlobalSeasonName(gFarmAnimals[3].birthdaySeason);
#else
                            setGlobalSeasonName(gFarmAnimals[3].birthdaySeason);
                        
                            gCurrentSeasonName[0] = gGlobalSeasonName[0];
                            gCurrentSeasonName[1] = gGlobalSeasonName[1];
                            gCurrentSeasonName[2] = gGlobalSeasonName[2];
                            gCurrentSeasonName[3] = gGlobalSeasonName[3];
                            gCurrentSeasonName[4] = gGlobalSeasonName[4];
                            gCurrentSeasonName[5] = gGlobalSeasonName[5];
#endif
                        
                            convertNumberToGameVariableString(21, gFarmAnimals[3].birthdayDayOfMonth, STANDALONE);
                            generateMilkTypeString(3);
                            setGameVariableString(38, gFarmAnimals[3].motherName, 6);
                            setCowFestivalPlacementString(gFarmAnimals[3].cowFestivalPlacement);
                            showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 232, 0, TEXT_RENDER_MODE_INSTANT); // cow/sheep info: "[FARM_ANIMAL_4_NAME] / Milk: [MILK_TYPE] / Born: ... / Parents: [ANIMAL_MOTHER_NAME]"

                            break;

                        case BABY_SHEEP ... SHEARED_SHEEP:
                            showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 240, 0, TEXT_RENDER_MODE_INSTANT); // just the animal name: "[FARM_ANIMAL_4_NAME]"
                            break;

                    }

                    result = 1;
        
                }
            }
            
            break;

        // stall 5
        case 23:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                
                if (gPlayer.heldItem != FODDER_HELD_ITEM && gFarmAnimals[4].flags & FARM_ANIMAL_ACTIVE) {

                    switch (gFarmAnimals[4].type) {

                        case BABY_COW ... PREGNANT_COW:

#ifdef _JP
                            gCurrentSeasonName[0] = setGlobalSeasonName(gFarmAnimals[4].birthdaySeason);
#else
                            setGlobalSeasonName(gFarmAnimals[4].birthdaySeason);
                        
                            gCurrentSeasonName[0] = gGlobalSeasonName[0];
                            gCurrentSeasonName[1] = gGlobalSeasonName[1];
                            gCurrentSeasonName[2] = gGlobalSeasonName[2];
                            gCurrentSeasonName[3] = gGlobalSeasonName[3];
                            gCurrentSeasonName[4] = gGlobalSeasonName[4];
                            gCurrentSeasonName[5] = gGlobalSeasonName[5];
#endif
                        
                            convertNumberToGameVariableString(21, gFarmAnimals[4].birthdayDayOfMonth, STANDALONE);
                            generateMilkTypeString(4);
                            setGameVariableString(38, gFarmAnimals[4].motherName, 6);
                            setCowFestivalPlacementString(gFarmAnimals[4].cowFestivalPlacement);
                            showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 233, 0, TEXT_RENDER_MODE_INSTANT); // cow/sheep info: "[FARM_ANIMAL_5_NAME] / Milk: [MILK_TYPE] / Born: ... / Parents: [ANIMAL_MOTHER_NAME]"

                            break;

                        case BABY_SHEEP ... SHEARED_SHEEP:
                            showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 241, 0, TEXT_RENDER_MODE_INSTANT); // just the animal name: "[FARM_ANIMAL_5_NAME]"
                            break;

                    }

                    result = 1;
                    
                }
            }
            
            break;

        // stall 6
        case 24:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                
                if (gPlayer.heldItem != FODDER_HELD_ITEM && gFarmAnimals[5].flags & FARM_ANIMAL_ACTIVE) {

                    switch (gFarmAnimals[5].type) {

                        case BABY_COW ... PREGNANT_COW:

#ifdef _JP
                            gCurrentSeasonName[0] = setGlobalSeasonName(gFarmAnimals[5].birthdaySeason);
#else
                            setGlobalSeasonName(gFarmAnimals[5].birthdaySeason);
                        
                            gCurrentSeasonName[0] = gGlobalSeasonName[0];
                            gCurrentSeasonName[1] = gGlobalSeasonName[1];
                            gCurrentSeasonName[2] = gGlobalSeasonName[2];
                            gCurrentSeasonName[3] = gGlobalSeasonName[3];
                            gCurrentSeasonName[4] = gGlobalSeasonName[4];
                            gCurrentSeasonName[5] = gGlobalSeasonName[5];
#endif
                        
                            convertNumberToGameVariableString(21, gFarmAnimals[5].birthdayDayOfMonth, STANDALONE);
                            generateMilkTypeString(5);
                            setGameVariableString(38, gFarmAnimals[5].motherName, 6);
                            setCowFestivalPlacementString(gFarmAnimals[5].cowFestivalPlacement);
                            showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 234, 0, TEXT_RENDER_MODE_INSTANT); // cow/sheep info: "[FARM_ANIMAL_6_NAME] / Milk: [MILK_TYPE] / Born: ... / Parents: [ANIMAL_MOTHER_NAME]"

                            break;

                        case BABY_SHEEP ... SHEARED_SHEEP:
                            showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 242, 0, TEXT_RENDER_MODE_INSTANT); // just the animal name: "[FARM_ANIMAL_6_NAME]"
                            break;

                    }

                    result = 1;
                    
                }
            }
            
            break;

        // stall 7
        case 25:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                
                if (gPlayer.heldItem != FODDER_HELD_ITEM && gFarmAnimals[6].flags & FARM_ANIMAL_ACTIVE) {

                    switch (gFarmAnimals[6].type) {

                        case BABY_COW ... PREGNANT_COW:

#ifdef _JP
                            gCurrentSeasonName[0] = setGlobalSeasonName(gFarmAnimals[6].birthdaySeason);
#else
                            setGlobalSeasonName(gFarmAnimals[6].birthdaySeason);
                        
                            gCurrentSeasonName[0] = gGlobalSeasonName[0];
                            gCurrentSeasonName[1] = gGlobalSeasonName[1];
                            gCurrentSeasonName[2] = gGlobalSeasonName[2];
                            gCurrentSeasonName[3] = gGlobalSeasonName[3];
                            gCurrentSeasonName[4] = gGlobalSeasonName[4];
                            gCurrentSeasonName[5] = gGlobalSeasonName[5];
#endif
                        
                            convertNumberToGameVariableString(21, gFarmAnimals[6].birthdayDayOfMonth, STANDALONE);
                            generateMilkTypeString(6);
                            setGameVariableString(38, gFarmAnimals[6].motherName, 6);
                            setCowFestivalPlacementString(gFarmAnimals[6].cowFestivalPlacement);
                            showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 235, 0, TEXT_RENDER_MODE_INSTANT); // cow/sheep info: "[FARM_ANIMAL_7_NAME] / Milk: [MILK_TYPE] / Born: ... / Parents: [ANIMAL_MOTHER_NAME]"

                            break;

                        case BABY_SHEEP ... SHEARED_SHEEP:
                            showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 243, 0, TEXT_RENDER_MODE_INSTANT); // just the animal name: "[FARM_ANIMAL_7_NAME]"
                            break;

                    }

                    result = 1; 

                }
            }
            
            break;

        // stall 8
        case 26:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                
                if (gPlayer.heldItem != FODDER_HELD_ITEM && gFarmAnimals[7].flags & FARM_ANIMAL_ACTIVE) {

                    switch (gFarmAnimals[7].type) {

                        case BABY_COW ... PREGNANT_COW:

#ifdef _JP
                            gCurrentSeasonName[0] = setGlobalSeasonName(gFarmAnimals[7].birthdaySeason);
#else
                            setGlobalSeasonName(gFarmAnimals[7].birthdaySeason);
                        
                            gCurrentSeasonName[0] = gGlobalSeasonName[0];
                            gCurrentSeasonName[1] = gGlobalSeasonName[1];
                            gCurrentSeasonName[2] = gGlobalSeasonName[2];
                            gCurrentSeasonName[3] = gGlobalSeasonName[3];
                            gCurrentSeasonName[4] = gGlobalSeasonName[4];
                            gCurrentSeasonName[5] = gGlobalSeasonName[5];
#endif
                        
                            convertNumberToGameVariableString(21, gFarmAnimals[7].birthdayDayOfMonth, STANDALONE);
                            generateMilkTypeString(7);
                            setGameVariableString(38, gFarmAnimals[7].motherName, 6);
                            setCowFestivalPlacementString(gFarmAnimals[7].cowFestivalPlacement);
                            showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 236, 0, TEXT_RENDER_MODE_INSTANT); // cow/sheep info: "[FARM_ANIMAL_8_NAME] / Milk: [MILK_TYPE] / Born: ... / Parents: [ANIMAL_MOTHER_NAME]"

                            break;

                        case BABY_SHEEP ... SHEARED_SHEEP:
                            showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 244, 0, TEXT_RENDER_MODE_INSTANT); // just the animal name: "[FARM_ANIMAL_8_NAME]"
                            break;

                    }

                    result = 1;
                    
                }
            }
            
            break;

        // fodder ledger
        case 27:
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                convertNumberToGameVariableString(23, fodderQuantity, INLINE_TEXT);
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 168, 0, TEXT_RENDER_MODE_INSTANT);
                result = 1;
            }

            break;

        // birthing place
        case 28:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 169, 0, TEXT_RENDER_MODE_INSTANT);
                result = 1;
            }
            
            break;

        default:
            break;
        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleCoopLevelInteractions);

bool handleCoopLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    switch (levelInteractionIndex) {
        
        // exit to farm
        case 1:
            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(FARM_SPAWN_POINT_4);
            }
            break;
        
        // incubator
        case 18:
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 170, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;
            }
            break;

        // stall 1
        case 19:
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                if (gChickens[0].flags & CHICKEN_ACTIVE) {
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 245, 0, TEXT_RENDER_MODE_INSTANT); // chicken name: "[CHICKEN_1_NAME]"
                    result = TRUE;
                }
            }
            break;

        // stall 2
        case 20:
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                if (gChickens[1].flags & CHICKEN_ACTIVE) {
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 246, 0, TEXT_RENDER_MODE_INSTANT); // chicken name: "[CHICKEN_2_NAME]"
                    result = TRUE;
                }
            }
            break;

        // stall 3
        case 21:
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                if (gChickens[2].flags & CHICKEN_ACTIVE) {
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 247, 0, TEXT_RENDER_MODE_INSTANT); // chicken name: "[CHICKEN_3_NAME]"
                    result = TRUE;
                }
            }
            break;

        // stall 4
        case 22:
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                if (gChickens[3].flags & CHICKEN_ACTIVE) {
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 248, 0, TEXT_RENDER_MODE_INSTANT); // chicken name: "[CHICKEN_4_NAME]"
                    result = TRUE;
                }
            }
            break;

        // stall 5
        case 23:
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                if (gChickens[4].flags & CHICKEN_ACTIVE) {
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 249, 0, TEXT_RENDER_MODE_INSTANT); // chicken name: "[CHICKEN_5_NAME]"
                    result = TRUE;
                }
            }
            break;

        // stall 6
        case 24:
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                if (gChickens[5].flags & CHICKEN_ACTIVE) {
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 250, 0, TEXT_RENDER_MODE_INSTANT); // chicken name: "[CHICKEN_6_NAME]"
                    result = TRUE;
                }
            }
            break;

    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleKitchenLevelInteractions);

bool handleKitchenLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    switch (levelInteractionIndex) {

        // exit to main house
        case 1:
            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(HOUSE_SPAWN_POINT_2);
            }
            break;

        // bathroom door
        case 2:
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                result = TRUE;
                levelInteractionsInfo.mapAdditionsIndex = 2;
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                setSpawnPoint(BATHROOM_SPAWN_POINT_1);
            }        
            break;

        // freezer
        case 16:
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                activateMapAddition(MAIN_MAP_INDEX, 0, 1);
                loadOverlayScreen(10, FREEZER_LOAD);
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                result = TRUE;
            }
            break;

        // recipe book
        case 21:
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                setMainLoopCallbackFunctionIndex(RECIPE_BOOK_LOAD);
                levelInteractionsInfo.interactionSfxIndex = OPEN_SFX;
                result = TRUE;
            }
            break;
        
        // kitchen picture
        case 22:
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                setMainLoopCallbackFunctionIndex(KITCHEN_PICTURE_LOAD);
                levelInteractionsInfo.interactionSfxIndex = OPEN_SFX;
                result = TRUE;
            }
            break;

    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleBathroomLevelInteractions);

bool handleBathroomLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    switch (levelInteractionIndex) {

        // exit to house or kitchen
        case 1:
            
            result = TRUE;
            
            if (checkLifeEventBit(HAVE_KITCHEN)) {
                setSpawnPoint(KITCHEN_SPAWN_POINT_2);
            } else {            
                setSpawnPoint(FARM_SPAWN_POINT_7);
            }

            break;

        // unused
        case 2:
            break;

        // bath
        case 16:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                if (gPlayer.heldItem == 0 && entities[ENTITY_PLAYER].coordinates.z >= -44.0f && entities[ENTITY_PLAYER].coordinates.z < -36.0f) {
                    setDailyEventBit(SUSPEND_TIME_DURING_ANIMATION);
                    setPlayerAction(BATHING, ANIM_DEFAULT);
                    levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                    result = 2;
                }
            }         

            break;

        // toilet
        case 17:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                if (gPlayer.heldItem == 0 && entities[ENTITY_PLAYER].coordinates.x >= 42.0f && entities[ENTITY_PLAYER].coordinates.x < 50.0f) {
                    setDailyEventBit(SUSPEND_TIME_DURING_ANIMATION);
                    setPlayerAction(USING_TOILET, ANIM_DEFAULT);
                    gHappiness += adjustValue(gHappiness, 2, MAX_HAPPINESS);
                    result = 2;
                    levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                }
            }            

            break;

    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleGreenhouseLevelInteractions);

bool handleGreenhouseLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    // exit to farm
    if (levelInteractionIndex == 1) {
        if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
            result = TRUE;
            setSpawnPoint(FARM_SPAWN_POINT_8);
        }
    } 
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleVillage1LevelInteractions);

bool handleVillage1LevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    switch (levelInteractionIndex) {
        
        // exit to road
        case 1:
            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(ROAD_SPAWN_POINT_4);
            }
            break;
        
        // exit to village 2
        case 2:
            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(VILLAGE_2_SPAWN_POINT_2);
            }
            break;

        // flower shop entrance
        case 3:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) { 
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                } else {
                    levelInteractionsInfo.mapAdditionsIndex = 0;
                    result = TRUE;
                    setSpawnPoint(FLOWER_SHOP_SPAWN_POINT_1);
                }
                
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                
            }
        
            break;

        // bakery entrance
        case 4:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (gPlayer.direction == DIRECTION_N) {
                    
                    if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) { 
                        showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                        result = TRUE;
                    } else {
                        levelInteractionsInfo.mapAdditionsIndex = 1;
                        result = TRUE;
                        setSpawnPoint(BAKERY_SPAWN_POINT_1);
                    }
                    
                    levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                        
                }
                
            }
        
            break;

        // rick store entrance
        case 5:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) { 
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                } else {
                    levelInteractionsInfo.mapAdditionsIndex = 4;
                    result = TRUE;
                    setSpawnPoint(RICK_STORE_SPAWN_POINT_1);
                }
                
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                
            }
        
            break;

        // saibara entrance
        case 6:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) { 
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                } else {
                    levelInteractionsInfo.mapAdditionsIndex = 3;
                    result = TRUE;
                    setSpawnPoint(SOUVENIR_SHOP_SPAWN_POINT_1);
                }
                
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                
            }
        
            break;

        // church entrance
        case 7:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) { 
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                } else {
                    result = TRUE;
                    setSpawnPoint(CHURCH_SPAWN_POINT_1);
                }
                
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                
            }
        
            break;

        // tavern entrance
        case 8:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) { 
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                } else {
                    result = TRUE;
                    setSpawnPoint(TAVERN_SPAWN_POINT_1);
                }
                
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                
            }
        
            break;

        // square entrance 1
        case 9:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                if (gPlayer.direction == DIRECTION_W) {
                    result = TRUE;
                    setSpawnPoint(SQUARE_SPAWN_POINT_1);
                }
            }
            
            break;

        // square entrance 2
        case 10:
            
            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                if (gPlayer.direction == DIRECTION_W) {
                    result = TRUE;
                    setSpawnPoint(SQUARE_SPAWN_POINT_3);
                }
            }
            
            break;

        // square entrance 3
        case 37:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                if (gPlayer.direction == DIRECTION_SW) {
                    result = TRUE;
                    setSpawnPoint(SQUARE_SPAWN_POINT_3);
                }
            }
            
            break;

        // square entrance 4
        case 38:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                if (gPlayer.direction == DIRECTION_NW) {
                    result = TRUE;
                    setSpawnPoint(SQUARE_SPAWN_POINT_3);
                }
            }
            
            break;

        // square entrance 5
        case 39:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                if (gPlayer.direction == DIRECTION_SW) {
                    result = TRUE;
                    setSpawnPoint(SQUARE_SPAWN_POINT_1);
                }
            }
            
            break;

        // square entrance 6
        case 40:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                if (gPlayer.direction == DIRECTION_NW) {
                    result = TRUE;
                    setSpawnPoint(SQUARE_SPAWN_POINT_1);
                }
            }
            
            break;

        // village 2 entrance 2
        case 11:
            
            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(VILLAGE_2_SPAWN_POINT_7);
            }
            
            break;

        // bakery entrance 2
        case 12:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) {
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;

                } else {
                    levelInteractionsInfo.mapAdditionsIndex = 2;
                    result = TRUE;
                    setSpawnPoint(BAKERY_SPAWN_POINT_3);
                }
                
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                
            }
            
            break;
        
    }
    
    return result;
   
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleFlowerShopLevelInteractions);

u8 handleFlowerShopLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    u8 result = 0;
    
    switch (levelInteractionIndex) {

        // exit to village
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = 1;
                setSpawnPoint(VILLAGE_1_SPAWN_POINT_3);
            }
            break;
        
        // popuri room entrance
        case 2:
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) { 
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = 1;
                } else {
                    levelInteractionsInfo.mapAdditionsIndex = 0;
                    result = 1;
                    setSpawnPoint(POPURI_ROOM_SPAWN_POINT_1);
                }
                
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                
            }
        
            break;

        // Lilia interaction
        case 16:

            if (gPlayer.direction == DIRECTION_N) {
                
                if (gSeason == WINTER && (24 < gDayOfMonth && gDayOfMonth < 30)) {

                    if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                        if (gPlayer.heldItem == 0) {
                            if (adjustValue(flowerShopPoints, -10, MAX_FLOWER_SHOP_POINTS) == -10) {
                                setMainLoopCallbackFunctionIndex(LOTTERY_LOAD);
                                result = 1; 
                            } else {
                                showTextBox(TEXT_BOX_WITH_AVATAR, FESTIVALS_TEXT_INDEX, 62, 0, TEXT_RENDER_MODE_CHARACTER); // Lillia: "You can draw 1 lottery ticket for every 10 points on the card..."
                                result = 1;
                            }
                        }
                        result = 1;
                    }

                } else {
                    if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                        showMessageBox(TEXT_BOX_WITH_AVATAR, DIALOGUE_SHOP, DIALOGUE_SHOP_FLOWER_SHOP_COUNTER, DIALOGUE_MESSAGE_BOX_AUTO_RESET, TEXT_RENDER_MODE_CHARACTER); // shop dialogue .segment_39 -> SHOW_TEXT shop/0 Lillia welcome: "Welcome♡..."
                        result = 1;
                    }
                }
                
            }

            break;

        // selling prices list
        case 17:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

                switch (gSeason) {
                    case SPRING:
                        showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 14, 0, TEXT_RENDER_MODE_INSTANT);
                        break;
                    case SUMMER:
                        showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 15, 0, TEXT_RENDER_MODE_INSTANT);
                        break;
                    case AUTUMN:
                        showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 16, 0, TEXT_RENDER_MODE_INSTANT);
                        break;
                    case WINTER:
                        showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 201, 0, TEXT_RENDER_MODE_INSTANT);
                        break;
                    
                }

                result = 1;
        
            }

            break;

        // calendar
        case 18:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

                switch (gSeason) {

                    case SPRING:
                        showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 17, 0, TEXT_RENDER_MODE_INSTANT);
                        break;
                    case SUMMER:
                        showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 18, 0, TEXT_RENDER_MODE_INSTANT);
                        break;
                    case AUTUMN:
                        showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 19, 0, TEXT_RENDER_MODE_INSTANT);
                        break;
                    case WINTER:
                        showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 20, 0, TEXT_RENDER_MODE_INSTANT);
                        break;
                    
                }

                result = 1;
                
            }

            break;

        // turnip seeds slot
        case 19:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                if (gPlayer.heldItem == 0) {
                    if (checkShopItemShouldBeDisplayed(FLOWER_SHOP_TURNIP_SEEDS_ITEM)) {
                        handlePickUpShopItem(FLOWER_SHOP_TURNIP_SEEDS_ITEM);
                    }
                    result = 2;
                }
            
            }

            break;

        // potato seeds slot
        case 20:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                if (gPlayer.heldItem == 0) {
                    if (checkShopItemShouldBeDisplayed(FLOWER_SHOP_POTATO_SEEDS_ITEM)) {
                        handlePickUpShopItem(FLOWER_SHOP_POTATO_SEEDS_ITEM);
                    }
                    result = 2;
                }
            
            }

            break;

        // cabbage seeds slot
        case 21:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                if (gPlayer.heldItem == 0) {
                    if (checkShopItemShouldBeDisplayed(FLOWER_SHOP_CABBAGE_SEEDS_ITEM)) {
                        handlePickUpShopItem(FLOWER_SHOP_CABBAGE_SEEDS_ITEM);
                    }
                    result = 2;
                }
            
            }

            break;

        // tomato seeds slot
        case 22:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                if (gPlayer.heldItem == 0) {
                    if (checkShopItemShouldBeDisplayed(FLOWER_SHOP_TOMATO_SEEDS_ITEM)) {
                        handlePickUpShopItem(FLOWER_SHOP_TOMATO_SEEDS_ITEM);
                    }
                    result = 2;
                }
            
            }

            break;

        // corn seeds slot
        case 23:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                if (gPlayer.heldItem == 0) {
                    if (checkShopItemShouldBeDisplayed(FLOWER_SHOP_CORN_SEEDS_ITEM)) {
                        handlePickUpShopItem(FLOWER_SHOP_CORN_SEEDS_ITEM);
                    }
                    result = 2;
                }
            
            }

            break;

        // eggplant seeds slot
        case 24:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                if (gPlayer.heldItem == 0) {
                    if (checkShopItemShouldBeDisplayed(FLOWER_SHOP_EGGPLANT_SEEDS_ITEM)) {
                        handlePickUpShopItem(FLOWER_SHOP_EGGPLANT_SEEDS_ITEM);
                    }
                    result = 2;
                }
            
            }

            break;

        // grass seeds slot
        case 25:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                if (gPlayer.heldItem == 0) {
                    if (checkShopItemShouldBeDisplayed(FLOWER_SHOP_GRASS_SEEDS_ITEM)) {
                        handlePickUpShopItem(FLOWER_SHOP_GRASS_SEEDS_ITEM);
                    }
                    result = 2;
                }
            
            }

            break;

        // moon drop seeds slot
        case 26:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                if (gPlayer.heldItem == 0) {
                    
                    if (!checkShopItemShouldBeDisplayed(FLOWER_SHOP_STRAWBERRY_SEEDS_ITEM)) {
                        
                        if (checkShopItemShouldBeDisplayed(FLOWER_SHOP_MOON_DROP_SEEDS_ITEM)) {
                            handlePickUpShopItem(FLOWER_SHOP_MOON_DROP_SEEDS_ITEM);
                        }

                        result = 2;
                        
                    } else {
                        handlePickUpShopItem(FLOWER_SHOP_STRAWBERRY_SEEDS_ITEM);
                        result = 2;
                    }
                    
                }
            
            }

            break;

        // blue mist seeds slot
        case 27:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                if (gPlayer.heldItem == 0) {
                    if (checkShopItemShouldBeDisplayed(FLOWER_SHOP_BLUE_MIST_SEEDS_ITEM)) {
                        handlePickUpShopItem(FLOWER_SHOP_BLUE_MIST_SEEDS_ITEM);
                    }
                    result = 2;
                }
            
            }

            break;

        // popuri's flower notebook
        case 30:
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showMessageBox(TEXT_BOX_WITH_AVATAR, DIALOGUE_SHOP, DIALOGUE_SHOP_POPURIS_NOTEBOOK, DIALOGUE_MESSAGE_BOX_AUTO_RESET, TEXT_RENDER_MODE_CHARACTER); // shop dialogue .segment_40 -> SHOW_TEXT shop/37 "Popuri's flower notebook♡"
                result = 1;
            }
        
        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handlePopuriRoomLevelInteractions);

bool handlePopuriRoomLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {
    
    bool result = FALSE;
    
    // exit to flower shop
    if (levelInteractionIndex == 1) {
        if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
            result = TRUE;
            setSpawnPoint(FLOWER_SHOP_SPAWN_POINT_2);
        }
    } 
    
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleBakeryLevelInteractions);

bool handleBakeryLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    switch (levelInteractionIndex) {

        // exit to village
        case 1:
            
            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(VILLAGE_1_SPAWN_POINT_4);
            }
            
            break;

        // elli room entrance
        case 2:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) { 
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                } else {
                    levelInteractionsInfo.mapAdditionsIndex = 0;
                    result = TRUE;
                    setSpawnPoint(ELLI_ROOM_SPAWN_POINT_1);
                }
                
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                
            }
        
            break;

        // exit 2 to village 
        case 3:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(VILLAGE_1_SPAWN_POINT_12);
            }
            
            break;

        // jeff interaction
        case 16:

            if (gPlayer.direction == DIRECTION_N) {
                
                if (gSeason == WINTER && (24 < gDayOfMonth && gDayOfMonth < 30)) {

                    if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                        if (gPlayer.heldItem == 0) {
                            if (adjustValue(bakeryCardPoints, -10, MAX_BAKERY_CARD_POINTS) == -10) {
                                setMainLoopCallbackFunctionIndex(LOTTERY_LOAD);
                                result = TRUE; 
                            } else {
                                showTextBox(TEXT_BOX_WITH_AVATAR, FESTIVALS_TEXT_INDEX, 70, 0, TEXT_RENDER_MODE_CHARACTER); // Jeff: "You can draw a lottery ticket when you have 10 points on the card..."
                                result = TRUE;
                            }
                        }
                        result = TRUE;
                    }

                } else {
                    if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                        showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 67, 0, TEXT_RENDER_MODE_CHARACTER); // Jeff: "May I help you? If you'd like to buy cakes please choose from the case..."
                        result = TRUE;
                    }
                }
                
            }

            break;

        // food menu
        case 17:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (gPlayer.direction == DIRECTION_N && gPlayer.heldItem == 0) {
                    showDialogueTextBox(DIALOGUE_MENU_BAKERY_FOOD);
                    result = TRUE;
                }
            
            }

            break;

        // drink menu
        case 18:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (gPlayer.heldItem == 0) {
                    showDialogueTextBox(DIALOGUE_MENU_BAKERY_DRINK_MENU);
                    result = TRUE;
                }
            
            }

            break;

        
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleElliRoomLevelInteractions);

bool handleElliRoomLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    // exit to bakery
    if (levelInteractionIndex == 1) {
        if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
            result = TRUE;
            setSpawnPoint(BAKERY_SPAWN_POINT_2);
        }
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleRickStoreLevelInteractions);

bool handleRickStoreLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    switch (levelInteractionIndex) {

        // exit to village
        case 1:
        
            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = 1;
                setSpawnPoint(VILLAGE_1_SPAWN_POINT_5);
            }
            
            break;

        // interaction with Rick
        case 16:
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (gPlayer.direction == DIRECTION_N) {
                        showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 68, 0, TEXT_RENDER_MODE_CHARACTER); // Rick: "Yes, yes. When you want to buy something, pick it up and select it."
                        result = 1;
                }
            
            }

            break;

        // clippers slot
        case 17:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                if (gPlayer.heldItem == 0) {
                    if (checkShopItemShouldBeDisplayed(RICK_STORE_CLIPPERS_ITEM)) {
                        handlePickUpShopItem(RICK_STORE_CLIPPERS_ITEM);
                    }
                    result = 2;
                }
            
            }

            break;

        // brush slot
        case 18:
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                if (gPlayer.heldItem == 0) {
                    if (checkShopItemShouldBeDisplayed(RICK_STORE_BRUSH_ITEM)) {
                        handlePickUpShopItem(RICK_STORE_BRUSH_ITEM);
                    }
                    result = 2;
                }
            
            }

            break;

        // milker slot
        case 19:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                if (gPlayer.heldItem == 0) {
                    if (checkShopItemShouldBeDisplayed(RICK_STORE_MILKER_ITEM)) {
                        handlePickUpShopItem(RICK_STORE_MILKER_ITEM);
                    }
                    result = 2;
                }
            
            }

            break;

        // blue feather slot
        case 20:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                if (gPlayer.heldItem == 0) {
                    if (checkShopItemShouldBeDisplayed(RICK_STORE_BLUE_FEATHER_ITEM)) {
                        handlePickUpShopItem(RICK_STORE_BLUE_FEATHER_ITEM);
                    }
                    result = 2;
                }
            
            }

            break;

        // cabinet or ice cream maker slot
        case 21:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                if (gPlayer.heldItem == 0) {
                    if (checkShopItemShouldBeDisplayed(RICK_STORE_CABINET_ITEM)) {
                        handlePickUpShopItem(RICK_STORE_CABINET_ITEM);
                    }
                    if (checkShopItemShouldBeDisplayed(RICK_STORE_ICE_CREAM_MAKER_ITEM)) {
                        handlePickUpShopItem(RICK_STORE_ICE_CREAM_MAKER_ITEM);
                    }
                    result = 2;
                }
            
            }

            break;

        // rug slot
        case 22:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                if (gPlayer.heldItem == 0) {
                    if (checkShopItemShouldBeDisplayed(RICK_STORE_RUG_ITEM)) {
                        handlePickUpShopItem(RICK_STORE_RUG_ITEM);
                    }
                    result = 2;
                }
            
            }

            break;

        // bookcases
        case 24:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 54, 0, TEXT_RENDER_MODE_CHARACTER); // Rick: "Those are tools and parts for my inventions..."
                result = 1;
            }

            break;
        
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleSouvenirShopLevelInteractions);

u8 handleSouvenirShopLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    u8 result = 0;
    
    switch (levelInteractionIndex) {

        // exit to village
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = 1;
                setSpawnPoint(VILLAGE_1_SPAWN_POINT_6);
            }
            break;

        // ocarina slot
        case 17:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                if (gPlayer.heldItem == 0) {
                    if (checkShopItemShouldBeDisplayed(SOUVENIR_SHOP_OCARINA_ITEM)) {
                        handlePickUpShopItem(SOUVENIR_SHOP_OCARINA_ITEM);
                    }
                    result = 2;
                }
            }
            break;

        // vase slot
        case 18:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                if (gPlayer.heldItem == 0) {
                    if (checkShopItemShouldBeDisplayed(SOUVENIR_SHOP_VASE_EARLY_ITEM)) {
                        handlePickUpShopItem(SOUVENIR_SHOP_VASE_EARLY_ITEM);
                    }
                    if (checkShopItemShouldBeDisplayed(SOUVENIR_SHOP_BLUE_VASE_ITEM)) {
                        handlePickUpShopItem(SOUVENIR_SHOP_BLUE_VASE_ITEM);
                    }
                    result = 2;
                }
            }
            break;

        // don't touch
        case 16:
        case 19:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 202, 0, TEXT_RENDER_MODE_CHARACTER); // Saibara: "Hey, you. Don't touch"
                result = 1;
            }
            break;

    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleChurchLevelInteractions);

bool handleChurchLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    switch (levelInteractionIndex) {

        // exit to village
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(VILLAGE_1_SPAWN_POINT_7);
            }

            break;

        // harvest goddess statue
        case 16:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 192, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;
            }

            break;

        // organ
        case 17:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 191, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;
            }

            break;

        // stove
        case 19:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 208, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;
            }

            break;

    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleTavernLevelInteractions);

bool handleTavernLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    switch (levelInteractionIndex) {

        // exit to village
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(VILLAGE_1_SPAWN_POINT_8);
            }

            break;

        // interaction with Duke
        case 17:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 120, 0, TEXT_RENDER_MODE_CHARACTER); // Duke: "Welcome. Please make yourself comfortable."
                result = TRUE;
            }

            break;

        // menu
        case 18:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {            
                if (gPlayer.heldItem == 0) {
                    showDialogueTextBox(DIALOGUE_MENU_TAVERN_MENU);
                    result = TRUE;
                }  
            }

            break;

        // calendar
        case 19:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {   

                switch (gSeason) {

                    case SPRING:
                        showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 203, 0, TEXT_RENDER_MODE_INSTANT);
                        break;
                    case SUMMER:
                        showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 204, 0, TEXT_RENDER_MODE_INSTANT);
                        break;
                    case AUTUMN:
                        showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 205, 0, TEXT_RENDER_MODE_INSTANT);
                        break;
                    case WINTER:
                        showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 206, 0, TEXT_RENDER_MODE_INSTANT);
                        break;      

                }
                
                result = TRUE;

            }

            break;

    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleVillage2LevelInteractions);

bool handleVillage2LevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    switch (levelInteractionIndex) {

        // exit to road
        case 1:
        
            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(ROAD_SPAWN_POINT_5);
            }
            
            break;

        // exit to village 1
        case 2:
            
            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(VILLAGE_1_SPAWN_POINT_2);
            }
            
            break;

        //  library entrance
        case 3:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL) || checkDailyEventBit(MARIA_LOCATION_OVERRIDE)) { 
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                } else {
                    levelInteractionsInfo.mapAdditionsIndex = 1;
                    result = TRUE;
                    setSpawnPoint(LIBRARY_SPAWN_POINT_1);
                }
                
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                
            }
        
            break;

        // mayor house entrance
        case 4:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) { 
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                } else {
                    levelInteractionsInfo.mapAdditionsIndex = 0;
                    result = TRUE;
                    setSpawnPoint(MAYOR_HOUSE_SPAWN_POINT_1);
                }
                
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                
            }
        
            break;

        // potion shop entrance
        case 5:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) { 
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                } else {
                    levelInteractionsInfo.mapAdditionsIndex = 3;
                    result = TRUE;
                    setSpawnPoint(POTION_SHOP_SPAWN_POINT_1);
                }
                
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                
            }
        
            break;

        // midwife's house entrance
        case 6:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) { 
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                } else {
                    levelInteractionsInfo.mapAdditionsIndex = 2;
                    result = TRUE;
                    setSpawnPoint(MIDWIFE_HOUSE_SPAWN_POINT_1);
                }
                
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                
            }
        
            break;
        
        // exit to village 1 2
        case 7:
            
            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(VILLAGE_1_SPAWN_POINT_11);
            }
            
            break;

        // library sign
        case 16:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 184, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;

            }

            break;

        // cemetery signs
        case 17:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 181, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;

            }

            break;

        // grandpa grave
        case 18:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 352, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;

            }

            break;

        // animal gravestone
        case 19:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

                if (checkLifeEventBit(ANIMAL_FUNERAL)) {
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 351, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                } else {
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 359, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                }
            
            }

            break;

        // grave 3
        case 20:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 353, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;
            
            }

            break;

        // grave 4
        case 21:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 353, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;
            
            }

            break;

        // grave 5
        case 22:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 354, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;

            }

            break;

        // grave 6
        case 23:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 355, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;

            }

            break;
        
    }
    
    return result;
    
}

// INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleLibraryLevelInteractions);

bool handleLibraryLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    switch (levelInteractionIndex) {

        // exit to village 2
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(VILLAGE_2_SPAWN_POINT_3);
            }
            
            break;

        // interaction with Maria
        case 16:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {  

                if (gPlayer.direction == DIRECTION_N) {

                    if (checkLifeEventBit(MARRIED) && gWife == MARIA) {
                        showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 215, 0, TEXT_RENDER_MODE_CHARACTER); 
                    } else {
                        showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 214, 0, TEXT_RENDER_MODE_CHARACTER); 
                    }
                    
                    result = TRUE;
                    
                }
                
            }

            break;

        // bookshelf 1
        case 17:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {  

                if (gPlayer.heldItem == 0) {

#ifdef _JP
                    showDialogueTextBox(DIALOGUE_MENU_LIBRARY_BOOKSHELF_1); 
#else
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LIBRARY_TEXT_INDEX, 0, 0, TEXT_RENDER_MODE_INSTANT);
#endif
                    result = TRUE;
                    
                } 
                        
            }

            break;    
        
        // bookshelf 2
        case 18:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {  

                if (gPlayer.heldItem == 0) {

#ifdef _JP
                    showDialogueTextBox(DIALOGUE_MENU_LIBRARY_BOOKSHELF_2); 
#else
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LIBRARY_TEXT_INDEX, 1, 0, TEXT_RENDER_MODE_INSTANT);
#endif
                    result = TRUE;
                    
                } 
                        
            }

            break;          

        // bookshelf 3
        case 19:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {  

                if (gPlayer.heldItem == 0) {

#ifdef _JP
                    showDialogueTextBox(DIALOGUE_MENU_LIBRARY_BOOKSHELF_3); 
#else
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LIBRARY_TEXT_INDEX, 2, 0, TEXT_RENDER_MODE_INSTANT);
#endif
                    result = TRUE;
                    
                } 
                        
            }

            break;          
        
        // bookshelf 4
        case 20:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {  

                if (gPlayer.heldItem == 0) {

#ifdef _JP
                    showDialogueTextBox(DIALOGUE_MENU_LIBRARY_BOOKSHELF_4); 
#else
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LIBRARY_TEXT_INDEX, 3, 0, TEXT_RENDER_MODE_INSTANT);
#endif
                    result = TRUE;
                    
                } 
                        
            }

            break;          
        
        // bookshelf 5
        case 21:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {  

                if (gPlayer.heldItem == 0) {
                    
#ifdef _JP
                    showDialogueTextBox(DIALOGUE_MENU_LIBRARY_BOOKSHELF_5); 
#else
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LIBRARY_TEXT_INDEX, 4, 0, TEXT_RENDER_MODE_INSTANT);
#endif
                    result = TRUE;
                    
                } 
                        
            }

            break;          
         
        // bookshelf 6
        case 22:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {  

                if (gPlayer.heldItem == 0) {

#ifdef _JP
                    showDialogueTextBox(DIALOGUE_MENU_LIBRARY_BOOKSHELF_6); 
#else
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LIBRARY_TEXT_INDEX, 5, 0, TEXT_RENDER_MODE_INSTANT);
#endif
                    result = TRUE;
                    
                } 
                        
            }

            break;
        
        // bookshelf 7
        case 23:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {  

                if (gPlayer.heldItem == 0) {

#ifdef _JP
                    showDialogueTextBox(DIALOGUE_MENU_LIBRARY_BOOKSHELF_7); 
#else
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LIBRARY_TEXT_INDEX, 6, 0, TEXT_RENDER_MODE_INSTANT);
#endif
                    result = TRUE;
                    
                } 
                        
            }

            break;          
        
        // bookshelf 8
        case 24:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {  

                if (gPlayer.heldItem == 0) {

#ifdef _JP
                    showDialogueTextBox(DIALOGUE_MENU_LIBRARY_BOOKSHELF_8); 
#else
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LIBRARY_TEXT_INDEX, 7, 0, TEXT_RENDER_MODE_INSTANT);
#endif
                    result = TRUE;
                    
                } 
                        
            }

            break;          
        
        // bookshelf 9
        case 25:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

                if (gPlayer.direction == DIRECTION_W && gPlayer.heldItem == 0) {

#ifdef _JP
                    showDialogueTextBox(DIALOGUE_MENU_LIBRARY_BOOKSHELF_9); 
#else
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LIBRARY_TEXT_INDEX, 8, 0, TEXT_RENDER_MODE_INSTANT);
#endif
                    result = TRUE;
                    
                } 
                        
            }

            break;   
        
        // bookshelf 10
        case 26:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {  

                if (gPlayer.direction == DIRECTION_W && gPlayer.heldItem == 0) {

#ifdef _JP
                    showDialogueTextBox(DIALOGUE_MENU_LIBRARY_BOOKSHELF_10); 
#else
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LIBRARY_TEXT_INDEX, 9, 0, TEXT_RENDER_MODE_INSTANT);
#endif
                    result = TRUE;
                    
                } 
                        
            }

            break;          
        
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleMidwifeHouseLevelInteractions);

bool handleMidwifeHouseLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    switch (levelInteractionIndex) {

        // exit to village 2
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) { 
                result = TRUE;
                setSpawnPoint(VILLAGE_2_SPAWN_POINT_6);
            }

            break;

        // bookshelf
        case 16:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 209, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;
            }

            break;

    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleMayorHouseLevelInteractions);

bool handleMayorHouseLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    switch (levelInteractionIndex) {

        // exit to village 2
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(VILLAGE_2_SPAWN_POINT_4);
            }
            
            break;

        // maria room entrance
        case 2:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) { 
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                } else {
                    levelInteractionsInfo.mapAdditionsIndex = 0;
                    result = TRUE;
                    setSpawnPoint(MARIA_ROOM_SPAWN_POINT_1);
                }
                
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                
            }
        
            break;

        // old stove
        case 16:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                switch (gSeason) {

                    case SPRING:
                    case SUMMER:
                    case AUTUMN:
                    case WINTER:
                        showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 207, 0, TEXT_RENDER_MODE_INSTANT);
                        break;

                }
                
                result = TRUE; 
            
            }

            break;

    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleMariaRoomLevelInteractions);

bool handleMariaRoomLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

   bool result = FALSE;

    switch (levelInteractionIndex) {

        // exit to mayor house
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(MAYOR_HOUSE_SPAWN_POINT_2);
            }
            
            break;

    } 

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handlePotionShopLevelInteractions);

u8 handlePotionShopLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = 0;

    switch (levelInteractionIndex) {

        // exit to village 2
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = 1;
                setSpawnPoint(VILLAGE_2_SPAWN_POINT_5);
            }
            
            break;
        
        // bedroom door
        case 2:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) { 
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = 1;
                } else {
                    levelInteractionsInfo.mapAdditionsIndex = 0;
                    result = 1;
                    setSpawnPoint(POTION_SHOP_BEDROOM_SPAWN_POINT_1);
                }
                
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                
            }
        
            break;
        
        // cure-all slot
        case 16:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {  

                if (gPlayer.heldItem == 0) {

                    switch (checkShopItemShouldBeDisplayed(POTION_SHOP_CURE_ALL_ITEM)) {

                        case 0:
                            showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 108, 0, TEXT_RENDER_MODE_CHARACTER); // Potion dealer: "The medicine's not ready. Come back later."
                            result = 1;
                            break;
                        case POTION_SHOP_CAN_BUY:
                            handlePickUpShopItem(POTION_SHOP_CURE_ALL_ITEM);
                            result = 2;
                            break;
                        case POTION_SHOP_BOTTLE_NOT_EMPTY:
                            showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 111, 0, TEXT_RENDER_MODE_CHARACTER); // Potion dealer: "What? This bottle isn't open yet."
                            result = 1;
                            break;
                        case POTION_SHOP_NO_BOTTLE:
                            showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 107, 0, TEXT_RENDER_MODE_CHARACTER); // Potion dealer: "What? No bottle? You can't take anything home without one..."
                            result = 1;
                            break;

                    }
                    
                } 
                        
            }

            break;    
        
        // vitamin slot
        case 17:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {  

                if (gPlayer.heldItem == 0) {

                    switch (checkShopItemShouldBeDisplayed(POTION_SHOP_VITAMIN_ITEM)) {

                        case 0:
                            showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 108, 0, TEXT_RENDER_MODE_CHARACTER); // Potion dealer (shop text 108): "The medicine's not ready. Come back later."
                            result = 1;
                            break;
                        case POTION_SHOP_CAN_BUY:
                            handlePickUpShopItem(POTION_SHOP_VITAMIN_ITEM);
                            result = 2;
                            break;
                        case POTION_SHOP_BOTTLE_NOT_EMPTY:
                            showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 111, 0, TEXT_RENDER_MODE_CHARACTER); // Potion dealer: "What? This bottle isn't open yet."
                            result = 1;
                            break;
                        case POTION_SHOP_NO_BOTTLE:
                            showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 107, 0, TEXT_RENDER_MODE_CHARACTER); // Potion dealer: "What? No bottle? You can't take anything home without one..."
                            result = 1;
                            break;

                    }
                    
                } 
                        
            }

            break;    
        
        // strong vitamin slot
        case 18:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {  

                if (gPlayer.heldItem == 0) {

                    switch (checkShopItemShouldBeDisplayed(POTION_SHOP_STRONG_VITAMINS_ITEM)) {

                        case 0:
                            showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 108, 0, TEXT_RENDER_MODE_CHARACTER); // Potion dealer (shop text 108): "The medicine's not ready. Come back later."
                            result = 1;
                            break;
                        case POTION_SHOP_CAN_BUY:
                            handlePickUpShopItem(POTION_SHOP_STRONG_VITAMINS_ITEM);
                            result = 2;
                            break;
                        case POTION_SHOP_BOTTLE_NOT_EMPTY:
                            showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 111, 0, TEXT_RENDER_MODE_CHARACTER); // Potion dealer: "What? This bottle isn't open yet."
                            result = 1;
                            break;
                        case POTION_SHOP_NO_BOTTLE:
                            showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 107, 0, TEXT_RENDER_MODE_CHARACTER); // Potion dealer: "What? No bottle? You can't take anything home without one..."
                            result = 1;
                            break;

                    }
                    
                } 
                        
            }

            break;   
        
        // bookshelf
        case 19:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

                showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 112, 0, TEXT_RENDER_MODE_CHARACTER); // Potion dealer: "Those are for mixing later. Don't touch."
                result = 1;
            
            }

            break;
        
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handlePotionShopBedroomLevelInteractions);

bool handlePotionShopBedroomLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    switch (levelInteractionIndex) {

        // exit to potion shop
        case 1:
            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(POTION_SHOP_SPAWN_POINT_2);
            }
            break;

        // stove
        case 16:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                switch (gSeason) {

                    case SPRING:
                    case SUMMER:
                    case AUTUMN:
                    case WINTER:
                        showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 208, 0, TEXT_RENDER_MODE_INSTANT);
                        break;

                }

                result = TRUE;
            }

            break;

    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleSquareLevelInteractions);

u8 handleSquareLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    u8 result = 0;

    switch (levelInteractionIndex) {

        // exit to village 1
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = 1;
                setSpawnPoint(VILLAGE_1_SPAWN_POINT_9);
            }
            
            break;

        // race track entrance
        case 2:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {  

                levelInteractionsInfo.mapAdditionsIndex = 0;
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                result = 1;
                setSpawnPoint(RACE_TRACK_SPAWN_POINT_1);
                
            }
            
            break;

        // exit to village 1
        case 3:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = 1;
                setSpawnPoint(VILLAGE_1_SPAWN_POINT_10);
            }
            
            break;

        case 16:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

                if (gPlayer.heldItem == 0) {
                    showDialogueTextBox(DIALOGUE_MENU_SQUARE_STALL);
                    result = 1;
                }
                
            }

            break;
        
        // horse/dog race prizes/mayor interaction
        case 21:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                if (checkDailyEventBit(HORSE_RACE)) {

                    if (checkAlreadyHaveHorseRacePrize(0) && checkAlreadyHaveHorseRacePrize(1) && checkAlreadyHaveHorseRacePrize(2)) {
                        showTextBox(TEXT_BOX_WITH_AVATAR, FESTIVALS_TEXT_INDEX, 71, 0, TEXT_RENDER_MODE_CHARACTER);
                    } else {
                        pauseAllCutsceneExecutors();
                        setMainLoopCallbackFunctionIndex(RACE_GIFTS_LOAD);
                    }
                    
                } else {

                    if (checkAlreadyHaveDogRacePrize(0) && checkAlreadyHaveDogRacePrize(1) && checkAlreadyHaveDogRacePrize(2)) {
                        showTextBox(TEXT_BOX_WITH_AVATAR, FESTIVALS_TEXT_INDEX, 71, 0, TEXT_RENDER_MODE_CHARACTER);
                    } else {
                        pauseAllCutsceneExecutors();
                        setMainLoopCallbackFunctionIndex(RACE_GIFTS_LOAD);
                    }

                }
                
                result = 1;
                
            }
            
            break;

        // mayor wife horse/dog race interaction
        case 22:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {  

                if (gRacingContext.playerRaceNumber == gRacingContext.currentRaceIndex) {
                    showTextBox(TEXT_BOX_WITH_AVATAR, FESTIVALS_TEXT_INDEX, 10, 0, TEXT_RENDER_MODE_CHARACTER);
                } else if (gRacingContext.currentRaceIndex == 3) {
                    showTextBox(TEXT_BOX_WITH_AVATAR, FESTIVALS_TEXT_INDEX, 8, 0, TEXT_RENDER_MODE_CHARACTER);
                } else if (!gRacingContext.betPlacedFlags[gRacingContext.currentRaceIndex]) {
                    pauseAllCutsceneExecutors();
                    setMainLoopCallbackFunctionIndex(RACE_BETTING_LOAD);
                } else {
                    showTextBox(TEXT_BOX_WITH_AVATAR, FESTIVALS_TEXT_INDEX, 7, 0, TEXT_RENDER_MODE_CHARACTER);
                }
                
                result = 1;
                
            }
            
            break;

        // flower festival seeds stall
        case 24:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                if (gPlayer.heldItem == 0) {
                
                    if (checkShopItemShouldBeDisplayed(FLOWER_FESTIVAL_PINK_CAT_MINT_SEEDS_ITEM)) {
                        pauseAllCutsceneExecutors();
                        // pick up shop item
                        handlePickUpShopItem(FLOWER_FESTIVAL_PINK_CAT_MINT_SEEDS_ITEM);
                    }
                    
                    result = 2;
                
                }
                
            }
            
            break;

        // flower festival goddess voting box and rick stall
        case 26:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

                if (gSeason == SPRING && (18 < gDayOfMonth && gDayOfMonth < 23)) {

                    if (gVoteForFlowerFestivalGoddess == 0xFF) {
                        showDialogueTextBox(DIALOGUE_MENU_FLOWER_FESTIVAL_VOTE);
                    } else {
                        showTextBox(TEXT_BOX_WITH_AVATAR, FESTIVALS_TEXT_INDEX, 35, 0, TEXT_RENDER_MODE_INSTANT);
                    }

                    result = 1;
                    
                } else if (!checkHaveTool(EMPTY_BOTTLE)) {

                    if (gPlayer.heldItem == 0) {
                    
                        if (checkShopItemShouldBeDisplayed(FLOWER_FESTIVAL_EMPTY_BOTTLE_ITEM)) {
                            pauseAllCutsceneExecutors();
                            handlePickUpShopItem(FLOWER_FESTIVAL_EMPTY_BOTTLE_ITEM);
                        } else if (checkShopItemShouldBeDisplayed(FIREWORKS_FESTIVAL_EMPTY_BOTTLE_ITEM)) {
                            pauseAllCutsceneExecutors();   
                            handlePickUpShopItem(FIREWORKS_FESTIVAL_EMPTY_BOTTLE_ITEM);
                        }
                        
                        result = 2;
                        
                    }
                    
                } else {
                    showTextBox(TEXT_BOX_WITH_AVATAR, FESTIVALS_TEXT_INDEX, 38, 0, TEXT_RENDER_MODE_CHARACTER); // Rick: "Oh, I have nothing to sell anymore."
                }

            }
            
            break;
        
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleMountain1LevelInteractions);

bool handleMountain1LevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    switch (levelInteractionIndex) {

        // exit to road
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) { 
                result = TRUE;
                setSpawnPoint(ROAD_SPAWN_POINT_6);                
            }
            break;

        // exit to mountain 2
        case 2:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) { 
                result = TRUE;
                setSpawnPoint(MOUNTAIN_2_SPAWN_POINT_1);                
            }

            break;

        // exit to top of mountain 1
        case 3:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) { 
                result = TRUE;
                setSpawnPoint(TOP_OF_MOUNTAIN_1_SPAWN_POINT_1);                
            }
            break;

        // fisherman tent
        case 19:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 173, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;
            }

            break;

    }
    
    return result;    
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleMountain2LevelInteractions);

u8 handleMountain2LevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    u8 result = 0;
    
    switch (levelInteractionIndex) {
        
        // exit to mountain 1
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = 1;
                setSpawnPoint(MOUNTAIN_1_SPAWN_POINT_2);
            }
            
            break;

        // cave entrance
        case 2:
            
            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = 1;
                setSpawnPoint(CAVE_SPAWN_POINT_1);
            }
            
            break;

        // exit to pond
        case 3:
            
            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = 1;
                setSpawnPoint(POND_SPAWN_POINT_1);
            }
            
            break;

        // carpenter hut entrance
        case 4:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (gPlayer.direction == DIRECTION_N) {
                    
                    if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) { 
                        
                        showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                        result = 1;
                        
                    } else {
                        
                        if (gYear == 1) {

                            if (!(gSeason == AUTUMN && (19 < gDayOfMonth && gDayOfMonth < 28))) {
                                
                                if (gSeason == WINTER) {
                                    if (8 < gDayOfMonth && gDayOfMonth < 17) {
                                        showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                                        result = 1;
                                    } else {
                                        levelInteractionsInfo.mapAdditionsIndex = 3;
                                        result = 1;
                                        setSpawnPoint(CARPENTER_HUT_SPAWN_POINT_1);
                                    }
                                } else {
                                    levelInteractionsInfo.mapAdditionsIndex = 3;
                                    result = 1;
                                    setSpawnPoint(CARPENTER_HUT_SPAWN_POINT_1);
                                }

                            } else {
                                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                                result = 1;
                            }
                            
                        } else {
                            levelInteractionsInfo.mapAdditionsIndex = 3;
                            result = 1;
                            setSpawnPoint(CARPENTER_HUT_SPAWN_POINT_1);
                        }
                    }
                    
                    levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                    
                }
            
            }

            break;
    
        // exit to moon mountain
        case 5:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = 1;
                setSpawnPoint(MOON_MOUNTAIN_SPAWN_POINT_1);
            }
            
            break;

        // exit to top of mountain 1
        case 6:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = 1;
                setSpawnPoint(TOP_OF_MOUNTAIN_1_SPAWN_POINT_2);
            }
            
            break;

        // climbing tree
        case 17:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (gPlayer.heldItem == 0) {

                    if (getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 16.0f) == 17) {
                        setDailyEventBit(SUSPEND_TIME_DURING_ANIMATION);
                        setPlayerAction(CLIMBING_TREE, ANIM_CLIMBING_TREE);
                        result = 2;
                    }
                    
                }
            }
            
            break;
    
        // jumping down spot
        case 18:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (gPlayer.direction == DIRECTION_S) {
                    setDailyEventBit(SUSPEND_TIME_DURING_ANIMATION);
                    setPlayerAction(JUMPING_DOWN, ANIM_JUMPING);
                    result = 2;
                }
            
            }

            break;
    
        // carpenter hut sign
        case 19:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 175, 0, TEXT_RENDER_MODE_INSTANT);
                result = 1;
            }

            break;

    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleTopOfMountain1LevelInteractions);

u8 handleTopOfMountain1LevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = 0;

    switch (levelInteractionIndex) {

        // exit to mountain 1
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = 1;
                setSpawnPoint(MOUNTAIN_1_SPAWN_POINT_3);
            }
            
            break;

        // exit to mountain 2
        case 2:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = 1;
                setSpawnPoint(MOUNTAIN_2_SPAWN_POINT_6);
            }
            
            break;

        // bridge out sign
        case 17:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 171, 0, TEXT_RENDER_MODE_INSTANT);
                result = 1;

            }

            break;

        // hot springs
        case 18:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {  

                if (!checkDailyEventBit(DAY_CONSUMING_CUTSCENE)) {

                    if (gPlayer.heldItem == 0) {
                        if (-48.0f <= entities[ENTITY_PLAYER].coordinates.x && entities[ENTITY_PLAYER].coordinates.x < -40.0f) {
                            setDailyEventBit(SUSPEND_TIME_DURING_ANIMATION);
                            setPlayerAction(USING_HOT_SPRINGS, ANIM_DEFAULT);
                            levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                            result = 2;
                        }
                    }
                    
                }
            
            }

            break;
        
        // hot springs sign
        case 20:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 174, 0, TEXT_RENDER_MODE_INSTANT);
                result = 1;
            }

            break;
        
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleMoonMountainLevelInteractions);

bool handleMoonMountainLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    switch (levelInteractionIndex) {

        // exit to mountain 2
        case 1:
            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) { 
                result = TRUE;
                setSpawnPoint(MOUNTAIN_2_SPAWN_POINT_5);                
            }
            break;

        // dumpling house entrance
        case 2:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) {
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                } else {
                    result = TRUE;
                    levelInteractionsInfo.mapAdditionsIndex = 0;
                    setSpawnPoint(DUMPLING_HOUSE_SPAWN_POINT_1);                
                }
                
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
            }

            break;        

        // sign
        case 16:
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 177, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;
            }

            break;

    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleRoadLevelInteractions);

bool handleRoadLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    switch (levelInteractionIndex) {

        // exit to farm
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(FARM_SPAWN_POINT_2);
            }
            
            break;

        // exit to ranch
        case 2:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(RANCH_SPAWN_POINT_1);
            }
            
            break;

        // exit to vineyard
        case 3:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(VINEYARD_SPAWN_POINT_1);
            }
            
            break;

        // exit to village 1
        case 4:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(VILLAGE_1_SPAWN_POINT_1);
            }
            
            break;

        // exit to village 2
        case 5:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(VILLAGE_2_SPAWN_POINT_1);
            }
            
            break;

        // exit to mountain 1
        case 6:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(MOUNTAIN_1_SPAWN_POINT_1);
            }
            
            break;

        // vineyard sign
        case 16:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 180, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;

            }

            break;

        // ranch sign
        case 17:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 182, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;

            }

            break;

        // village sign
        case 18:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 183, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;

            }

            break;
        
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleCarpenterHutLevelInteractions);

bool handleCarpenterHutLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;
    
    switch (levelInteractionIndex) {
        
        // exit to mountain 2
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(MOUNTAIN_2_SPAWN_POINT_4);
            } 
        
            break;

        // house extensions selection
        case 16:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

                if (!checkDailyEventBit(HOUSE_EXTENSION_SELECTED)) {
                    pauseGameplay();
                    loadOverlayScreen(1, HOME_EXTENSIONS_SELECT_LOAD);
                    result = TRUE;
                } else {
                    showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 110, 0, TEXT_RENDER_MODE_CHARACTER); // Master carpenter: "I'm going now."
                    result = TRUE;
                }
            
            }  

            break;

        // tools
        case 17:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 145, 0, TEXT_RENDER_MODE_CHARACTER); // Master carpenter: "Hey, be careful around all the tools there."
                result = TRUE;
            }

            break;
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleDumplingHouseLevelInteractions);

bool handleDumplingHouseLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    switch (levelInteractionIndex) {

        // exit to moon mountain
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(MOON_MOUNTAIN_SPAWN_POINT_2);
            }

            break;

    } 

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleCaveLevelInteractions);

bool handleCaveLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    switch (levelInteractionIndex) {

        // exit to mountain 2
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) { 
                result = TRUE;
                setSpawnPoint(MOUNTAIN_2_SPAWN_POINT_2);                
            }

            break;

        // harvest sprite cave entrance
        case 2:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) {
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                } else {
                    result = TRUE;
                    setSpawnPoint(HARVEST_SPRITE_CAVE_SPAWN_POINT_1);
                }
            }

            break;

        // mine entrance
        case 3:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 178, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
            }

            break;
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleHarvestSpriteCaveLevelInteractions);

bool handleHarvestSpriteCaveLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    switch (levelInteractionIndex) {

        // exit to cave
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) { 
                result = TRUE;
                setSpawnPoint(CAVE_SPAWN_POINT_2);                
            }

            break;

        // tools
        case 16:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                if (getRandomNumberInRange(0, 1)) {
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 148, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                } else {
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 149, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;         
                }
            }

            break;

        // bunk bed
        case 17:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 157, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;
            }

            break;

        // little hole
        case 18:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) {
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                } else if (getRandomNumberInRange(0, 1)) {
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 152, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                } else {
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 153, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                }
                
            }
            
            break;

    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleMineLevelInteractions);

bool handleMineLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    switch (levelInteractionIndex) {
        
        // exit to cave
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(CAVE_SPAWN_POINT_3);
            }

            break;

    } 
    
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handlePondLevelInteractions);

bool handlePondLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {
    
    bool result = FALSE;

    switch (levelInteractionIndex) {
        
        // exit to mountain 2
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) { 
                result = TRUE;
                setSpawnPoint(MOUNTAIN_2_SPAWN_POINT_3);                
            }
            
            break;

    }
    
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleVineyardLevelInteractions);

bool handleVineyardLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    switch (levelInteractionIndex) {

        // exit to vineyard
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(ROAD_SPAWN_POINT_3);
            }
            
            break;

        // vineyard house entrance
        case 2:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) { 
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                } else {
                    levelInteractionsInfo.mapAdditionsIndex = 0;
                    result = TRUE;
                    setSpawnPoint(VINEYARD_HOUSE_SPAWN_POINT_2);
                }
                
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                
            }
        
            break;

        // vineyard cellar entrance
        case 3:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) { 
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                } else {
                    levelInteractionsInfo.mapAdditionsIndex = 1;
                    result = TRUE;
                    setSpawnPoint(VINEYARD_CELLAR_SPAWN_POINT_1);
                }
                
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                
            }
        
            break;
        
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleVineyardHouseLevelInteractions);

bool handleVineyardHouseLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;

    switch (levelInteractionIndex) {

        // karen room entrance
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) { 
                result = TRUE;
                setSpawnPoint(KAREN_ROOM_SPAWN_POINT_1);                
            }

            break;

        // exit to vineyard
        case 2:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) { 
                result = TRUE;
                setSpawnPoint(VINEYARD_SPAWN_POINT_2);                
            }

            break;

        // stove
        case 17:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 207, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;
            }

            break;

    }
    
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleKarenRoomLevelInteractions);

bool handleKarenRoomLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;    
    
    switch (levelInteractionIndex) {

        // exit to vineyard house
        case 1:
        
            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {

                if (gPlayer.direction == DIRECTION_E) { 
                    result = TRUE;
                    setSpawnPoint(VINEYARD_HOUSE_SPAWN_POINT_1);
                }

            }

            break;

    }
    
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleVineyardCellarLevelInteractions);

bool handleVineyardCellarLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;
    
    switch (levelInteractionIndex) {

        // exit to vineyard
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(VINEYARD_SPAWN_POINT_3);
            }
            break;

        // stairs to basement
         case 2:

             if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) { 
                 if (DIRECTION_NE < gPlayer.direction && gPlayer.direction < (MAX_DIRECTIONS + 1) || gPlayer.direction == DIRECTION_NE) {
                    result = TRUE;
                    setSpawnPoint(VINEYARD_CELLAR_BASEMENT_SPAWN_POINT_1);
                 }
             }

            break;     

        // press barrel
        case 16:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 210, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;
            }

            break;

        // machine
        case 17:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 211, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;
            }
            break;

    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleVineyardCellarBasementLevelInteractions);

bool handleVineyardCellarBasementLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE; 

    switch (levelInteractionIndex) {

        // stairs to upper cellar
        case 1:
            
            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) { 
                result = TRUE;
                setSpawnPoint(VINEYARD_CELLAR_SPAWN_POINT_2);
            }

            break;

        // wine rack
        case 16:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 212, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;
            }

            break;

    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleRaceTrackLevelInteractions);

bool handleRaceTrackLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE; 
    
    switch (levelInteractionIndex) {
        
        // exit to square
        case 1:
            result = TRUE;
            setSpawnPoint(SQUARE_SPAWN_POINT_2);
            break;
        
        // stall
        case 16:
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                if (gPlayer.heldItem == 0) {
                    if (checkDailyEventBit(HORSE_RACE)) {
                        showDialogueTextBox(DIALOGUE_MENU_HORSE_RACE_STALL);
                    } else {
                        showDialogueTextBox(DIALOGUE_MENU_DOG_RACE_STALL);
                    }
                    result = TRUE;
                }            
            }
            break;

    }
    
    return result;
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleRanchLevelInteractions);

bool handleRanchLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;
    
    switch (levelInteractionIndex) {

        // exit to road
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(ROAD_SPAWN_POINT_2);
            }

            break;
        
        // exit to beach
        case 2:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(BEACH_SPAWN_POINT_2);
            }

            break;
        
        // ranch store entrance
        case 3:
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                
                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL) || (gSeason == AUTUMN && gDayOfMonth == 3)) {
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                } else {
                    levelInteractionsInfo.mapAdditionsIndex = 2;
                    result = TRUE;
                    setSpawnPoint(RANCH_STORE_SPAWN_POINT_1);
                }
                
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                
            }
            
            break;
        
        // ranch house entrance
        case 4:
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                
                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) { 
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;
                } else {
                    levelInteractionsInfo.mapAdditionsIndex = 1;
                    result = TRUE;
                    setSpawnPoint(RANCH_HOUSE_SPAWN_POINT_1);
                }
                
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                
            }
            
            break;
        
        // ranch barn entrance
        case 5:
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 

                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) {
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = TRUE;

                } else {
                    levelInteractionsInfo.mapAdditionsIndex = 0;
                    result = TRUE;
                    setSpawnPoint(RANCH_BARN_SPAWN_POINT_1);
                }
                
                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
                
            }
            
            break;
        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleRanchHouseLevelInteractions);

bool handleRanchHouseLevelInteractions(u16 mapIndex, u8 collisionIndex) {

    bool result = FALSE;

    switch (collisionIndex) {

        // exit to ranch
        case 1: 

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(RANCH_SPAWN_POINT_4);
            }

            break;

        // tools
        case 16:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 149, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;
            }

            break;

        // bed
        case 17:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 147, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;
            }

            break;

        // stove
        case 18:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 208, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;
            }

            break;
    }
    
    return result;
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleRanchStoreLevelInteractions);

u8 handleRanchStoreLevelInteractions(u16 mapIndex, u8 collisionIndex) {

    u8 result = 0;
    
    switch (collisionIndex) {

        // exit
        case 1:
        
            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = 1;
                setSpawnPoint(RANCH_SPAWN_POINT_3);
            }
            break;

        // ann's room
        case 2:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

                if (checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) {
                    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 360, 0, TEXT_RENDER_MODE_INSTANT);
                    result = 1;
                } else {
                    levelInteractionsInfo.mapAdditionsIndex = 0;
                    result = 1;
                    setSpawnPoint(ANN_ROOM_SPAWN_POINT_1);
                }

                levelInteractionsInfo.interactionSfxIndex = DOOR_OPEN_SFX;
            } 

            break;

        // doug interaction
        case 16:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A) && gPlayer.direction == DIRECTION_W) {

                    if (!checkDailyEventBit(PURCHASED_ANIMAL) && !checkDailyEventBit(ANIMAL_SALE_IN_PROGRESS)) {

                         if (checkDailyEventBit(DAILY_ANIMAL_TRANSACTION)) {
                            showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 357, 0, TEXT_RENDER_MODE_CHARACTER); // Doug: "No, no. We are closing now."
                        } else {
                            showDialogueTextBox(DIALOGUE_MENU_RANCH_STORE_ANIMALS_ROOT);
                        }

                    } else {
                        showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 356, 0, TEXT_RENDER_MODE_CHARACTER); // Doug: "What? I'm coming right now."
                    }

                result = 1;   

            } 

            break;

        // chicken feed slot
        case 17:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                if (gPlayer.heldItem == 0) {
                    if (checkShopItemShouldBeDisplayed(RANCH_STORE_CHICKEN_FEED_ITEM)) {
                        handlePickUpShopItem(RANCH_STORE_CHICKEN_FEED_ITEM);
                    }
                    result = 2;
                }
            }

            break;

        // fodder slot
        case 18:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                if (gPlayer.heldItem == 0) {
                    if (checkShopItemShouldBeDisplayed(RANCH_STORE_FODDER_ITEM)) {
                        handlePickUpShopItem(RANCH_STORE_FODDER_ITEM);
                    }
                    result = 2;
                }
            }

            break;

        // miracle potion slot
        case 19:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                if (gPlayer.heldItem == 0) {
                     if (checkShopItemShouldBeDisplayed(RANCH_STORE_MIRACLE_POTION_ITEM)) {
                        handlePickUpShopItem(RANCH_STORE_MIRACLE_POTION_ITEM);
                    }
                    result = 2;
                }
            }

            break;

        // cow medicine slot
        case 20:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                if (gPlayer.heldItem == 0) {
                     if (checkShopItemShouldBeDisplayed(RANCH_STORE_COW_MEDICINE_ITEM)) {
                        handlePickUpShopItem(RANCH_STORE_COW_MEDICINE_ITEM);
                    }
                    result = 2;
                }
            }

            break;

        // animal notebook
        case 21:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                showMessageBox(TEXT_BOX_WITHOUT_AVATAR, DIALOGUE_SHOP, DIALOGUE_SHOP_ANIMAL_NOTEBOOK, DIALOGUE_MESSAGE_BOX_AUTO_RESET, TEXT_RENDER_MODE_INSTANT); // shop dialogue .segment_41 -> SHOW_TEXT shop/94 "Animal notebook"
                result = 1;
            }

            break;

   }
    
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleAnnRoomLevelInteractions);

bool handleAnnRoomLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE; 

    switch (levelInteractionIndex) {

        // exit to ranch store
        case 1:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(RANCH_STORE_SPAWN_POINT_2);
            }

            break;

        // stove
        case 19:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) { 
                showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 207, 0, TEXT_RENDER_MODE_INSTANT);
                result = TRUE;
            }

            break;

    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleRanchBarnLevelInteractions);

bool handleRanchBarnLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;    

    // exit to ranch
    if (levelInteractionIndex == 1) {
        if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
            result = TRUE;
            setSpawnPoint(RANCH_SPAWN_POINT_5);
        }
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/levelInteractions", handleBeachLevelInteractions);

bool handleBeachLevelInteractions(u16 mapIndex, u8 levelInteractionIndex) {

    bool result = FALSE;    
    
    switch (levelInteractionIndex) {

        // unused
        case 1:
            break;

        // exit to ranch
        case 2:

            if (!checkDailyEventBit(FESTIVAL_DAY_INTERACTION_GUARD)) {
                result = TRUE;
                setSpawnPoint(RANCH_SPAWN_POINT_2);
            }

            break;

    }
    
    return result;

}

// FIXME:
// hack to get this rodata to align along 10 bytes
static const u32 padding[2] = { 0, 0 };
