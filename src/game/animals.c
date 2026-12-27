#include "common.h"

#include "game/animals.h"

#include "system/controller.h"
#include "system/entity.h"
#include "system/graphic.h"
#include "system/mapController.h"
#include "system/math.h"
#include "system/message.h"

#include "game/groundObjects.h"
#include "game/game.h"
#include "game/gameAudio.h"
#include "game/gameStatus.h"
#include "game/items.h"
#include "game/level.h"
#include "game/player.h"
#include "game/time.h"
#include "game/weather.h"

#include "mainproc.h"

#include "assetIndices/dialogueMenus.h"
#include "assetIndices/entities.h"
#include "assetIndices/maps.h"
#include "assetIndices/sfxs.h"
#include "assetIndices/sprites.h"

#include "data/animation/entityAnimationScripts/animationLabels/bunny.h"
#include "data/animation/entityAnimationScripts/animationLabels/dog.h"
#include "data/animation/entityAnimationScripts/animationLabels/horseGrown.h"

#include "buffers/buffers.h"

// bss
Chicken gChickens[MAX_CHICKENS];
MiscAnimal gMiscAnimals[MAX_MISC_ANIMALS];
FarmAnimal gFarmAnimals[MAX_FARM_ANIMALS];
Dog dogInfo;
Horse horseInfo;

// watched cow stalls
u8 mrsManaCow1Index;
u8 mrsManaCow2Index;
u8 mrsManaCow3Index;

// shared bss
u8 bornChickenIndex;
u8 bornAnimalIndex;
u8 gCowFestivalEnteredCowIndex;
// price
u32 gAnimalSalePrice;

// game variable strings
u8 gMilkTypeString[2];
u8 D_801886D4[6];
u8 gDeadAnimalName[6];

u8 bornChickenIndex;
// newest animal index (generic)?
u8 gSelectedAnimalIndex;
// dead animal count
// TODO: label
u16 deadAnimalCount;
// purchased animal type
u8 selectedAnimalType;


// data

Vec3f chickenStartingCoordinates[] = {
    { -96.0f, 0.0f, 48.0f },
    { -96.0f, 0.0f, 16.0f },
    { -96.0f, 0.0f, -16.0f },
    { -96.0f, 0.0f, -48.0f },
    { -96.0f, 0.0f, -80.0f },
    { -96.0f, 0.0f, -112.0f },
    { -96.0f, 0.0f, 48.0f },
    { -96.0f, 0.0f, 16.0f },
    { -96.0f, 0.0f, -16.0f },
    { -96.0f, 0.0f, -48.0f },
    { -96.0f, 0.0f, -80.0f },
    { -96.0f, 0.0f, -112.0f },
};

Vec3f farmAnimalStartingCoordinates[] = {
    { -96.0f, 0.0f, 80.0f },
    { -96.0f, 0.0f, 16.0f },
    { -96.0f, 0.0f, -48.0f },
    { -96.0f, 0.0f, -112.0f },
    { 64.0f, 0.0f, 80.0f },
    { 64.0f, 0.0f, 16.0f },
    { 64.0f, 0.0f, -48.0f },
    { 64.0f, 0.0f, -112.0f },
};

Vec3f pregnantCowStartingCoordinates = { 208.0f, 0.0f, -208.0f };

u16 smallMilkInfo[4] = { SMALL_MILK_HELD_ITEM, 100, 6500, 10 };
u16 mediumMilkInfo[4] = { MEDIUM_MILK_HELD_ITEM, 150, 7000, 20 };
u16 largeMilkInfo[4] = { LARGE_MILK_HELD_ITEM, 300,  7500, 30 };
u16 goldenMilkInfo[4] = { GOLDEN_MILK_HELD_ITEM, 500, 8500, 50 };

SheepItemInfo sheepWoolInfo = {
    { WOOL_HELD_ITEM, 900, 4200 },
    { WOOL_HELD_ITEM, 900, 4600 },
    { HIGH_QUALITY_WOOL_HELD_ITEM, 1800, 5000}
};

// forward declarations
void setAnimalState(u8, u8, u8, u8, u8);               
void adjustFarmAnimalAffection(u8, s8); 
void setFarmAnimalLocation(u8); 
void resetFarmAnimalLocation(u8 mapIndex, u8 animalIndex);
void updateDog();                                  
void updateHorse();                                  
void updateHorseGrown();                                 
void updateHorseNotGrown();       
void updateHorseAge(void);
void updateFarmAnimalStartOfDay(u8 index);
void updateChickenStartOfDay(u8 index);
void updateDogAffectionIfFed(void);
u8 spawnMiscAnimal(u8 index, u8 direction, f32 x, f32 y, f32 z);          
void initializeDogEntity();                                  
void initializeChickenEntity(u8);                               
void initializeFarmAnimalEntity(u8);                               
void initializeHorseEntity();                                  
void initializeMiscAnimalEntity(u8, u8); 
void updateChicken(u8);                               
void updateFarmAnimal(u8);                               
void updateMiscAnimal(u8);     
void updateAdultCowNormal(u8 index);      
void updateAdultCowHappy(u8 index);
void updateAdultCowMad(u8 index);
void updateAdultCowSick(u8 index);          
void updateBabyCow(u8 index); 
void updatePregnantCow(u8 index);
void updateAdultChickenNormal(u8 index);
void updateAdultChickenStarved(u8 index);
void updateChick(u8 index);
void updateChickenEgg(u8 index);
void updateAdultChickenStarved(u8 index);
void updateCalf(u8 index);
void updateMiscDog(u8 index);    
void updateBabySheep(u8 index);
void updateAdultSheepNormal(u8 index);
void updateAdultSheepSick(u8 index);
void updateShearedSheepNormal(u8 index);
void updateShearedSheepSick(u8 index);
void updatePlayerDog(u8);
void updateVillageDog(u8);
void updateCat(u8);
void updateRanchHorse(u8);
void updateWildSheep(u8);
void updateRanchCow(u8);
void updateFox(u8);
void updateBunny(u8);
void updateSquirrel(u8);
void updateMonkey(u8);
void updateSparrow(u8);
void updateBird(u8);
void updateCrab(u8);
void updateSnake(u8);
void updateWhiteButterfly(u8);
void updateLadybug(u8);
void updateCicada(u8);
void updateHornedBeetle(u8);
void updateStagBeetle(u8);
void setAnimalSalePrice(void);
void updateDragonfly(u8);
void updateCricket(u8);                
void updateDogActionState(void);         
void showAnimalExpressionBubble(u8, u8, u8);


//INCLUDE_ASM("asm/nonmatchings/game/animals", deactivateAnimalEntities);

void deactivateAnimalEntities(void) {

    u8 i;

    if (dogInfo.flags & DOG_ENTITY_LOADED) {
        deactivateEntity(dogInfo.entityIndex);
    }

    dogInfo.actionState = ANIMAL_ACTION_IDLE;
    dogInfo.stateTimer = 0;
    dogInfo.flags &= ~DOG_ENTITY_LOADED;

    for (i = 0; i < MAX_CHICKENS; i++) {

        if (gChickens[i].flags & CHICKEN_ENTITY_LOADED) {
            deactivateEntity(gChickens[i].entityIndex);
        }

        gChickens[i].actionState = ANIMAL_ACTION_IDLE;
        gChickens[i].stateTimer = 0;
        gChickens[i].flags &= ~CHICKEN_ENTITY_LOADED;
        
    }

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {

        if (gFarmAnimals[i].flags & FARM_ANIMAL_ENTITY_LOADED) {
            deactivateEntity(gFarmAnimals[i].entityIndex);
        }

        gFarmAnimals[i].actionState = ANIMAL_ACTION_IDLE;
        gFarmAnimals[i].stateTimer = 0;
        gFarmAnimals[i].flags &= ~FARM_ANIMAL_ENTITY_LOADED;
        
    }

    if (horseInfo.flags & HORSE_ENTITY_LOADED) {
        deactivateEntity(horseInfo.entityIndex);
    }

    horseInfo.actionState = ANIMAL_ACTION_IDLE;
    horseInfo.stateTimer = 0;
    horseInfo.flags &= ~HORSE_ENTITY_LOADED;

    for (i = 0; i < MAX_MISC_ANIMALS; i++) {
        
        if (gMiscAnimals[i].flags & MISC_ANIMAL_ENTITY_LOADED) {
            deactivateEntity(gMiscAnimals[i].entityIndex);
        }
        
        gMiscAnimals[i].flags = 0;
        gMiscAnimals[i].actionState = ANIMAL_ACTION_IDLE;
        gMiscAnimals[i].timer = 0;
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", setAnimalState);

void setAnimalState(u8 animalType, u8 index, u8 type, u8 condition, u8 actionState) {

    switch (animalType) {       
        
        case 0:
            break;
        
        case ANIMAL_CLASS_CHICKEN:
            
            if (type != ANIMAL_STATE_UNCHANGED) {
                gChickens[index].type = type;
                gChickens[index].typeCounter = 0;
            }
            
            if (condition != ANIMAL_STATE_UNCHANGED) {
                gChickens[index].condition = condition;
                gChickens[index].conditionCounter = 0;
            }
            
            if (actionState != ANIMAL_STATE_UNCHANGED) {
                gChickens[index].actionState = actionState;
            }

            gChickens[index].speed = 0;
            gChickens[index].stateTimer = 0;
            gChickens[index].unk_1B = 0;
        
            break;
        
        case ANIMAL_CLASS_FARM_ANIMAL:
            
            if (type != ANIMAL_STATE_UNCHANGED) {
                gFarmAnimals[index].type = type;
                gFarmAnimals[index].typeCounter = 0;
            }
            
            if (condition != ANIMAL_STATE_UNCHANGED) {
                gFarmAnimals[index].condition = condition;
                gFarmAnimals[index].conditionCounter = 0;
            }
            
            if (actionState != ANIMAL_STATE_UNCHANGED) {
                gFarmAnimals[index].actionState = actionState;
            }

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
        
            break;
        
        default:
            break;
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", adjustAllAnimalAffection);

void adjustAllAnimalAffection(s8 amount) {

    u8 i;

    adjustDogAffection(amount);
    adjustHorseAffection(amount);

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {
        adjustFarmAnimalAffection(i, amount);
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", adjustDogAffection);

inline void adjustDogAffection(s8 amount) {
    if (dogInfo.flags & DOG_ACTIVE) {
        dogInfo.affection += adjustValue(dogInfo.affection, amount, MAX_AFFECTION);
    }
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", adjustHorseAffection);

inline void adjustHorseAffection(s8 amount) {
    if (horseInfo.flags & HORSE_ACTIVE) {
        horseInfo.affection += adjustValue(horseInfo.affection, amount, MAX_AFFECTION);
    }
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", adjustFarmAnimalAffection);

void adjustFarmAnimalAffection(u8 animalIndex, s8 amount) {
    
    s8 adjusted;
    
    if (gFarmAnimals[animalIndex].flags & FARM_ANIMAL_ACTIVE) {
    
        switch (gFarmAnimals[animalIndex].type) {

            case BABY_COW:
            case CALF:
            case PREGNANT_COW:
            case BABY_SHEEP:
                adjusted = amount;
                break;

            case ADULT_COW:

                switch (gFarmAnimals[animalIndex].condition) {
                    
                    case COW_NORMAL:
                        adjusted = amount;
                        break;

                    case COW_MAD:
                        adjusted = (amount >= 0) ? (amount / 2) : -(amount * 2);
                        break;
                    
                    case COW_HAPPY:
                        adjusted = (amount >= 0) ? (amount * 2) : -(amount / 2);
                        break;

                    case COW_SICK:
                        adjusted = (amount >= 0) ? (amount / 2) : -(amount * 2);
                        break;
                    
                }

                break;

            case SHEARED_SHEEP:
                
                switch (gFarmAnimals[animalIndex].condition) {

                    case SHEEP_NORMAL:
                        adjusted = amount;
                        break;
                
                    case SHEEP_SICK:
                        adjusted = (amount >= 0) ? (amount / 2) : -(amount * 2);
                        break;
                
                }
                
                break;

            case ADULT_SHEEP:
                
                switch (gFarmAnimals[animalIndex].condition) {
                    
                    case SHEEP_NORMAL:
                        adjusted = amount;
                        break;
                        
                    case SHEEP_SICK:
                        adjusted = (amount >= 0) ? (amount / 2) : -(amount * 2);
                        break;
            
                }

                break;

        }

        gFarmAnimals[animalIndex].affection += adjustValue(gFarmAnimals[animalIndex].affection, adjusted, MAX_AFFECTION);
    
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", getMilkHeldItemIndex);

inline u16 getMilkHeldItemIndex(u8 animalIndex, u8 infoIndex) {

    u16 res;
    
    if (gFarmAnimals[animalIndex].cowFestivalPlacement == 0) {

        res = goldenMilkInfo[infoIndex];
        
    } else {

        if (gFarmAnimals[animalIndex].affection <= 150) {
            res = smallMilkInfo[infoIndex];
        }

        if (150 < gFarmAnimals[animalIndex].affection && gFarmAnimals[animalIndex].affection < 221) {
            res = mediumMilkInfo[infoIndex];
        }

        if (gFarmAnimals[animalIndex].affection >= 221) {
            res = largeMilkInfo[infoIndex];
        }
        
    }

    return res;

}

//INCLUDE_ASM("asm/nonmatchings/game/animals", getWoolHeldItemIndex);

inline u16 getWoolHeldItemIndex(u8 animalIndex, u8 infoIndex) {

    u16 res;

    if (gFarmAnimals[animalIndex].affection < 100) {
        res = sheepWoolInfo.lowAffection[infoIndex];
    }

    if (99 < gFarmAnimals[animalIndex].affection && gFarmAnimals[animalIndex].affection < 200) {
        res = sheepWoolInfo.mediumAffection[infoIndex];
    }

    if (gFarmAnimals[animalIndex].affection >= 200) {
        res = sheepWoolInfo.highAffection[infoIndex];
    }
    
    return res;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", handlePlayerAnimalInteraction);

bool handlePlayerAnimalInteraction(void) {

    Vec3f projectedPosition;
    
    bool set = FALSE;
    u8 i;
    
    u16 textIndex;
    u16 tempFlags;
    u8 groundObjectIndex;

    if (!(gPlayer.flags & PLAYER_RIDING_HORSE)) {

        if (gPlayer.heldItem == 0) {

            if ((dogInfo.flags & DOG_ENTITY_LOADED) && entities[dogInfo.entityIndex].entityCollidedWithIndex == ENTITY_PLAYER && entities[dogInfo.entityIndex].buttonPressed == BUTTON_A) {

                // ???
                if (!i) {
                    gPlayer.heldItem = DOG_HELD_ITEM;
                } else {
                    gPlayer.heldItem = PUPPY_1_HELD_ITEM;
                }
                
                deactivateEntity(dogInfo.entityIndex);
                setPlayerAction(PICKING_UP_ITEM, ANIM_PICKING_UP_ITEM);

                dogInfo.flags &= ~(DOG_ENTITY_LOADED | DOG_FOLLOWING);
                dogInfo.flags |= DOG_HELD;

                if (!(dogInfo.flags & DOG_HELD_DAILY)) {

                    adjustDogAffection(1);

                    dogInfo.flags |= DOG_HELD_DAILY;
                    
                }
                
                set = TRUE;
                
            }

            for (i = 0; i < MAX_CHICKENS && !set; i++) {

                if ((gChickens[i].flags & CHICKEN_ENTITY_LOADED) && entities[gChickens[i].entityIndex].entityCollidedWithIndex == ENTITY_PLAYER && entities[gChickens[i].entityIndex].buttonPressed == BUTTON_A) {

                    if (checkDailyEventBit(ANIMAL_SALE_IN_PROGRESS) && getLevelFlags(gChickens[i].location) & LEVEL_FARM) {

                        if (gChickens[i].type == ADULT_CHICKEN) {

                            setGameVariableString(13, gChickens[i].name, 6);
                            showDialogueTextBox(DIALOGUE_MENU_RANCH_STORE_ANIMAL_SELL_CONFIRM);
                            
                            selectedAnimalType = CHICKEN_TYPE;
                            gSelectedAnimalIndex = i;
                            
                            setAnimalSalePrice();
                            
                            
                        } else {
                            showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 92, 0, TEXT_RENDER_MODE_INSTANT);
                        }
                        
                        set = TRUE;
                        
                    } else {

                        switch (gChickens[i].type) {

                            case ADULT_CHICKEN:
                                gPlayer.heldItem = CHICKEN_HELD_ITEM;
                                gChickens[i].flags |= CHICKEN_HELD;
                                set = TRUE;
                                break;
                            
                            case CHICK:
                                gPlayer.heldItem = CHICK_HELD_ITEM;
                                gChickens[i].flags |= CHICKEN_HELD;
                                set = TRUE;
                                break;
                            
                            case CHICKEN_EGG:

                                if (!(gChickens[i].flags & CHICKEN_EGG_INCUBATING)) {
                                    set = TRUE;
                                    gPlayer.heldItem = EGG_HELD_ITEM;
                                    gChickens[i].flags = 0;
                                }
                                
                                break;
                            
                        }

                        if (set) {
                            
                            deactivateEntity(gChickens[i].entityIndex);
                            
                            setPlayerAction(PICKING_UP_ITEM, ANIM_PICKING_UP_ITEM);
                            gPlayer.heldAnimalIndex = i;
                            
                            gChickens[i].flags &= ~CHICKEN_ENTITY_LOADED;
                            
                        }
                        
                    }
                    
                }

            }

            for (i = 0; i < MAX_FARM_ANIMALS && !set; i++) {

                if ((gFarmAnimals[i].flags & FARM_ANIMAL_ENTITY_LOADED) && entities[gFarmAnimals[i].entityIndex].entityCollidedWithIndex == ENTITY_PLAYER) {

                    if (entities[gFarmAnimals[i].entityIndex].buttonPressed == BUTTON_A) {
                        
                        if (checkDailyEventBit(ANIMAL_SALE_IN_PROGRESS) && getLevelFlags(gFarmAnimals[i].location) & LEVEL_FARM) {

                            if ((gFarmAnimals[i].type == ADULT_COW || gFarmAnimals[i].type == ADULT_SHEEP) && (!(COW_HAPPY < gFarmAnimals[i].condition && gFarmAnimals[i].condition < COW_DEAD))) {
                                
                                setGameVariableString(13, gFarmAnimals[i].name, 6);
                                showDialogueTextBox(DIALOGUE_MENU_RANCH_STORE_ANIMAL_SELL_CONFIRM);
                                
                                if (gFarmAnimals[i].type == ADULT_COW) {
                                    selectedAnimalType = COW_TYPE;
                                } else {
                                    selectedAnimalType = SHEEP_TYPE;
                                }
                                
                                gSelectedAnimalIndex = i;
                                
                                setAnimalSalePrice();
                                
                            }  else {
                                showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 92, 0, TEXT_RENDER_MODE_INSTANT);
                            }
                        
                        } else if (checkDailyEventBit(COW_FESTIVAL_ENTRY_DAILY)) {
    
                            if (gFarmAnimals[i].type == ADULT_COW && !(COW_HAPPY < gFarmAnimals[i].condition && gFarmAnimals[i].condition < COW_DEAD)) {
                                
                                showDialogueTextBox(DIALOGUE_MENU_COW_FESTIVAL_ENTRY_CONFIRM);
                                
                                setGameVariableString(13, gFarmAnimals[i].name, 6);
                                gSelectedAnimalIndex = i;
                                
                            }  else {
                                showTextBox(TEXT_BOX_WITH_AVATAR, FESTIVALS_TEXT_INDEX, 53, 0, TEXT_RENDER_MODE_CHARACTER);
                            }
                            
                        } else {
    
                            setMessageBoxInterpolationWithFlags(0, -4, TEXT_RENDER_MODE_INSTANT);
                            setMessageBoxViewSpacePosition(0, 0.0f, -64.0f, 352.0f);
                            setMessageBoxSpriteIndices(0, 1, 0, 0);
                            
                            setGameVariableString(13, gFarmAnimals[i].name, 6);
    
                            switch (gFarmAnimals[i].condition) {
    
                                case COW_NORMAL:
                                    textIndex = 0;
                                    break;
                                
                                case COW_HAPPY:
                                    textIndex = 2;
                                    break;
    
                                case COW_MAD:
                                    textIndex = 1;
                                    break;
                                
                                case COW_SICK:
                                    textIndex = 3;
                                    break;
                                
                            }
    
                            if (gFarmAnimals[i].type == PREGNANT_COW) {
    
                                convertNumberToGameVariableString(21, COW_PREGNANCY_DURATION - gFarmAnimals[i].typeCounter, STANDALONE);
    
                                switch (gFarmAnimals[i].typeCounter) {
                                    
                                    case 0:
                                        textIndex = 4;
                                        break;
                                    case COW_PREGNANCY_DURATION:
                                        textIndex = 6;
                                        break;
                                    default:
                                        textIndex = 5;
                                        break;
                                    
                                }
    
                            }
    
                            showTextBox(TEXT_BOX_WITHOUT_AVATAR, ANIMAL_INTERACTIONS_TEXT_INDEX, textIndex, 0, TEXT_RENDER_MODE_INSTANT);
    
                            gFarmAnimals[i].flags |= (FARM_ANIMAL_APPROACHING  | FARM_ANIMAL_FOLLOWING);
                            
                            if (!(gFarmAnimals[i].flags & FARM_ANIMAL_TALKED_TO)) {
                                
                                adjustFarmAnimalAffection(i, 1);
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, ANIMAL_STATE_UNCHANGED, FARM_ANIMAL_ACTION_HAPPY);
    
                                gFarmAnimals[i].flags |= FARM_ANIMAL_COLLISION_WITH_PLAYER;
                                
                                showAnimalExpressionBubble(COW_TYPE, i, ANIMAL_EXPRESSION_HEART);
    
                                gFarmAnimals[i].flags |= FARM_ANIMAL_TALKED_TO;
                                
                            }
                            
                        }
    
                        gFarmAnimals[i].flags &= ~FARM_ANIMAL_LINGERING;
    
                    }

                    set = TRUE;
                    
                }
                
            }
            
            if (horseInfo.flags & HORSE_ENTITY_LOADED && entities[horseInfo.entityIndex].entityCollidedWithIndex == ENTITY_PLAYER && entities[horseInfo.entityIndex].buttonPressed == BUTTON_A) {

                if (gPlayer.heldItem == 0) {

                    if (horseInfo.grown == TRUE) {

                        if (!checkTerrainCollisionInDirection(ENTITY_PLAYER, 24, convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, gMainMapIndex)) 
                            && !checkTerrainCollisionInDirection(ENTITY_PLAYER, 16, convertScreenDirectionToWorldDirection(gPlayer.direction, gMainMapIndex))) {
                            
                            projectedPosition = projectEntityPosition(ENTITY_PLAYER, 32, convertScreenDirectionToWorldDirection(gPlayer.direction, MAIN_MAP_INDEX));
                             
                            groundObjectIndex = getGroundObjectIndexFromCoordinates(projectedPosition.x, projectedPosition.z);

                            if (groundObjectIndex == OUTSIDE_OF_FIELD || (getGroundObjectPlayerInteractionsFlags(groundObjectIndex) & GROUND_OBJECT_PLACEABLE)) {
                                
                                setPlayerAction(MOUNTING_HORSE, ANIM_MOUNT_HORSE);

                                horseInfo.flags &= ~(HORSE_ENTITY_LOADED | HORSE_FOLLOWING);

                                if (!(horseInfo.flags & HORSE_RODE_DAILY)) {
                                    adjustHorseAffection(1);
                                    horseInfo.flags |= HORSE_RODE_DAILY;
                                }
                                
                                set = TRUE;
                                
                            }
                            
                        }
                        
                    } else {

                        setMessageBoxInterpolationWithFlags(0, -4, TEXT_RENDER_MODE_INSTANT);
                        setMessageBoxViewSpacePosition(0, 0.0f, -64.0f, 352.0f);
                        setMessageBoxSpriteIndices(0, 1, 0, 0);
                        setGameVariableString(3, horseInfo.name, 6);
                        
                        if (horseInfo.age == 0) {
                            showTextBox(TEXT_BOX_WITHOUT_AVATAR, ANIMAL_INTERACTIONS_TEXT_INDEX, 7, 0, TEXT_RENDER_MODE_INSTANT);
                        } else {
                            showTextBox(TEXT_BOX_WITHOUT_AVATAR, ANIMAL_INTERACTIONS_TEXT_INDEX, 8, 0, TEXT_RENDER_MODE_INSTANT);
                        }

                        horseInfo.flags |= HORSE_FOLLOWING;
                            
                        if (!(horseInfo.flags & HORSE_TALKED_TO_DAILY)) {

                            horseInfo.actionState = HORSE_ACTION_HAPPY;

                            if (checkHaveKeyItem(STAMINA_CARROT)) {
                                adjustHorseAffection(2);
                            } else {
                                adjustHorseAffection(1);
                            }

                            horseInfo.flags |= (HORSE_COLLISION_WITH_PLAYER | HORSE_TALKED_TO_DAILY);
                            
                            showAnimalExpressionBubble(HORSE_TYPE, 0, ANIMAL_EXPRESSION_HEART);
                            
                        }
                    
                        set = TRUE;
    
                    }
                    
                }
                
            }

            for (i = 0; i < MAX_MISC_ANIMALS && !set; i++) {

                if (gMiscAnimals[i].flags & MISC_ANIMAL_ENTITY_LOADED) {

                    if (entities[gMiscAnimals[i].entityIndex].entityCollidedWithIndex == ENTITY_PLAYER && entities[gMiscAnimals[i].entityIndex].buttonPressed == BUTTON_A) {

                        switch (gMiscAnimals[i].animalType) {

                            case MISC_ANIMAL_PLAYER_DOG:
                                gPlayer.heldItem = DOG_2_HELD_ITEM;
                                set = TRUE;
                                break;
                            
                            case MISC_ANIMAL_NPC_DOG:
                                gPlayer.heldItem = PUPPY_1_HELD_ITEM;
                                set = TRUE;
                                break;
                            
                            case MISC_ANIMAL_CAT:
                                gPlayer.heldItem = CAT_HELD_ITEM;
                                set = TRUE;
                                break;
                            
                            case MISC_ANIMAL_FOX:
                                gPlayer.heldItem = FOX_HELD_ITEM;
                                set = TRUE;
                                break;
                            
                            case MISC_ANIMAL_BUNNY:
                                gPlayer.heldItem = RABBIT_HELD_ITEM;
                                set = TRUE;
                                break;
                            
                            case MISC_ANIMAL_SQUIRREL:

                                if (!(15 < gMiscAnimals[i].actionState && gMiscAnimals[i].actionState < 18)) {
                                    gPlayer.heldItem = SQUIRREL_HELD_ITEM;
                                    set = TRUE;
                                }
                                
                                break;
                            
                            case MISC_ANIMAL_MONKEY:
                                
                                if (!(15 < gMiscAnimals[i].actionState && gMiscAnimals[i].actionState < 18)) {
                                    gPlayer.heldItem = MONKEY_HELD_ITEM;
                                    set = TRUE;
                                }
                                
                                break;

                            case MISC_ANIMAL_LADYBUG:

                                if (gMiscAnimals[i].actionState != INSECT_ACTION_RELEASED) {
                                    gPlayer.heldItem = LADYBUG_HELD_ITEM;
                                    set = TRUE;
                                }
                                
                                break;
                            
                            case MISC_ANIMAL_CICADA:
                                                                
                                if (gMiscAnimals[i].actionState != INSECT_ACTION_RELEASED) {
                                    gPlayer.heldItem = CICADA_HELD_ITEM;
                                    set = TRUE;
                                }
                                
                                break;
                            
                            case MISC_ANIMAL_HORNED_BEETLE:
                                                                
                                if (gMiscAnimals[i].actionState != INSECT_ACTION_RELEASED) {
                                    gPlayer.heldItem = HORNED_BEETLE_HELD_ITEM;
                                    set = TRUE;
                                }
                                
                                break;
                            
                            case MISC_ANIMAL_STAG_BEETLE:
                                                                
                                if (gMiscAnimals[i].actionState != INSECT_ACTION_RELEASED) {
                                    gPlayer.heldItem = STAG_BEETLE_HELD_ITEM;
                                    set = TRUE;
                                }
                                
                                break;
                            
                            case MISC_ANIMAL_CRICKET:
                                                                
                                if (gMiscAnimals[i].actionState != INSECT_ACTION_RELEASED) {
                                    gPlayer.heldItem = CRICKET_HELD_ITEM;
                                    set = TRUE;
                                }
                                
                                break;
                            
                            case MISC_ANIMAL_WHITE_BUTTERFLY:
                                                                
                                if (gMiscAnimals[i].actionState != INSECT_ACTION_RELEASED) {
                                    gPlayer.heldItem = BUTTERFLY_HELD_ITEM;
                                    set = TRUE;
                                }
                                
                                break;
                            
                            case MISC_ANIMAL_DRAGONFLY:

                                if (gMiscAnimals[i].actionState != INSECT_ACTION_RELEASED) {
                                    gPlayer.heldItem = RED_DRAGONFLY_HELD_ITEM;
                                    set = TRUE;
                                }
                                
                                break;
                            
                        }

                        if (set) {

                            deactivateEntity(gMiscAnimals[i].entityIndex);
                            
                            setPlayerAction(PICKING_UP_ITEM, ANIM_PICKING_UP_ITEM);
                            gPlayer.heldAnimalIndex = i;

                            gMiscAnimals[i].flags = 0;
                            
                        }

                        if (!checkDailyEventBit(HELD_ANIMAL)) {

                            gHappiness += adjustValue(gHappiness, 1, MAX_HAPPINESS);
                            setDailyEventBit(HELD_ANIMAL);
                            
                        }
                            
                    } else {

                        if (entities[gMiscAnimals[i].entityIndex].proximityEntityIndex == ENTITY_PLAYER) {
                            
                            switch (gMiscAnimals[i].animalType) {

                                case MISC_ANIMAL_SQUIRREL:

                                    if (15 < gMiscAnimals[i].actionState && gMiscAnimals[i].actionState < 18) {
                                        gMiscAnimals[i].actionState = MISC_ANIMAL_ACTION_ESCAPING_UPWARD;    
                                    } else {
                                        gMiscAnimals[i].actionState = MISC_ANIMAL_ACTION_RUNNING_AWAY;
                                        gMiscAnimals[i].flags |= MISC_ANIMAL_RUNNING_AWAY;
                                    }
                                    
                                    break;

                                case MISC_ANIMAL_MONKEY:

                                    if (15 < gMiscAnimals[i].actionState && gMiscAnimals[i].actionState < 18) {
                                        gMiscAnimals[i].actionState = MISC_ANIMAL_ACTION_ESCAPING_UPWARD;
                                    } else {
                                        gMiscAnimals[i].actionState = MISC_ANIMAL_ACTION_RUNNING_AWAY;
                                        gMiscAnimals[i].flags |= MISC_ANIMAL_RUNNING_AWAY;
                                    }
                                    
                                    break;

                                case MISC_ANIMAL_FOX:
                                    gMiscAnimals[i].actionState = MISC_ANIMAL_ACTION_RUNNING_AWAY;
                                    gMiscAnimals[i].flags |= MISC_ANIMAL_RUNNING_AWAY;
                                    break;

                                case MISC_ANIMAL_BUNNY:
                                    gMiscAnimals[i].actionState = MISC_ANIMAL_ACTION_RUNNING_AWAY;
                                    gMiscAnimals[i].flags |= MISC_ANIMAL_RUNNING_AWAY;
                                    break;

                                case MISC_ANIMAL_SPARROW:
                                    gMiscAnimals[i].actionState = MISC_ANIMAL_ACTION_RUNNING_AWAY;
                                    gMiscAnimals[i].flags |= MISC_ANIMAL_RUNNING_AWAY;
                                    break;

                                case MISC_ANIMAL_BIRD:
                                    gMiscAnimals[i].actionState = MISC_ANIMAL_ACTION_RUNNING_AWAY;
                                    gMiscAnimals[i].flags |= MISC_ANIMAL_RUNNING_AWAY;
                                    break;

                                case MISC_ANIMAL_CRAB:
                                    gMiscAnimals[i].actionState = MISC_ANIMAL_ACTION_RUNNING_AWAY;
                                    gMiscAnimals[i].flags |= MISC_ANIMAL_RUNNING_AWAY;
                                    break;

                                case MISC_ANIMAL_SNAKE:
                                    break;
                                
                            }
                        
                            if (!checkDailyEventBit(HELD_ANIMAL)) {

                                gHappiness += adjustValue(gHappiness, 1, MAX_HAPPINESS);
                                setDailyEventBit(HELD_ANIMAL);
                                
                            }
                            
                        }
                        
                    }
                    
                }
                
            }
            
        }
        
    }
    
    return set;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", initializeAnimalEntities);

void initializeAnimalEntities(void) {

    u8 i;

    if (!checkLifeEventBit(ENTERED_DOG_RACE) || !checkDailyEventBit(DOG_RACE)) {
        initializeDogEntity();
    }

    for (i = 0; i < MAX_CHICKENS; i++) {
        initializeChickenEntity(i);
    }

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {
        initializeFarmAnimalEntity(i);
    }

    if (!checkLifeEventBit(ENTERED_HORSE_RACE) || !checkDailyEventBit(HORSE_RACE)) {
        initializeHorseEntity();
    }

    // other animals
    for (i = 0; i < MAX_MISC_ANIMALS; i++) {
        initializeMiscAnimalEntity(i, ANIMAL_ACTION_IDLE);
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", deactivateAnimalsAfterCutscene);

void deactivateAnimalsAfterCutscene(void) {

    u8 i;

    if (dogInfo.flags & DOG_ENTITY_LOADED) {
        if (entities[dogInfo.entityIndex].flags & ENTITY_IS_CURRENTLY_ANIMATED) {
            deactivateEntity(dogInfo.entityIndex);
        }
    }

    for (i = 0; i < MAX_CHICKENS; i++) {

        if (gChickens[i].flags & CHICKEN_ENTITY_LOADED) {

            if (entities[gChickens[i].entityIndex].flags & ENTITY_IS_CURRENTLY_ANIMATED) {
                deactivateEntity(gChickens[i].entityIndex);
            }

        }
    }

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {
        if (gFarmAnimals[i].flags & FARM_ANIMAL_ENTITY_LOADED) {
            if (entities[gFarmAnimals[i].entityIndex].flags & ENTITY_IS_CURRENTLY_ANIMATED) {
                deactivateEntity(gFarmAnimals[i].entityIndex);
            }
        }
    }

    if (horseInfo.flags & HORSE_ENTITY_LOADED) {
        if (entities[horseInfo.entityIndex].flags & ENTITY_IS_CURRENTLY_ANIMATED) {
            deactivateEntity(horseInfo.entityIndex);
        }
    }

    for (i = 0; i < MAX_MISC_ANIMALS; i++) {
        if (gMiscAnimals[i].flags & MISC_ANIMAL_ENTITY_LOADED) {
            if (entities[gMiscAnimals[i].entityIndex].flags & ENTITY_IS_CURRENTLY_ANIMATED) {
                deactivateEntity(gMiscAnimals[i].entityIndex);
            }
        }
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateAnimalCoordinates);

void updateAnimalCoordinates(void) {

    u8 i = 0;

    if ((dogInfo.flags & DOG_ENTITY_LOADED) && (dogInfo.location == gBaseMapIndex)) {
        dogInfo.coordinates.x = entities[dogInfo.entityIndex].coordinates.x; 
        dogInfo.coordinates.y = entities[dogInfo.entityIndex].coordinates.y;
        dogInfo.coordinates.z = entities[dogInfo.entityIndex].coordinates.z;
    }

    for (i = 0; i < MAX_CHICKENS; i++) {

        if ((gChickens[i].flags & CHICKEN_ENTITY_LOADED) && (gChickens[i].location == gBaseMapIndex)) {

            gChickens[i].coordinates.x = entities[gChickens[i].entityIndex].coordinates.x; 
            gChickens[i].coordinates.y = entities[gChickens[i].entityIndex].coordinates.y;
            gChickens[i].coordinates.z = entities[gChickens[i].entityIndex].coordinates.z;
            
        }
        
    }

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {

        if ((gFarmAnimals[i].flags & FARM_ANIMAL_ENTITY_LOADED) && (gFarmAnimals[i].location == gBaseMapIndex)) {

            gFarmAnimals[i].coordinates.x = entities[gFarmAnimals[i].entityIndex].coordinates.x; 
            gFarmAnimals[i].coordinates.y = entities[gFarmAnimals[i].entityIndex].coordinates.y;
            gFarmAnimals[i].coordinates.z = entities[gFarmAnimals[i].entityIndex].coordinates.z;
            
        }
        
    }

    if ((horseInfo.flags & HORSE_ENTITY_LOADED) && (horseInfo.location == gBaseMapIndex)) {
        horseInfo.coordinates.x = entities[horseInfo.entityIndex].coordinates.x; 
        horseInfo.coordinates.y = entities[horseInfo.entityIndex].coordinates.y;
        horseInfo.coordinates.z = entities[horseInfo.entityIndex].coordinates.z;
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateAnimals);

void updateAnimals(void) {

    u8 i;
    
    updateDog();

    for (i = 0; i < MAX_CHICKENS; i++) {
        updateChicken(i);
    }

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {
        updateFarmAnimal(i);
    }

    updateHorse();
    
    for (i = 0; i < MAX_MISC_ANIMALS; i++) {
        updateMiscAnimal(i);
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", feedAllAnimals);

void feedAllAnimals(void) {

    u8 i;

    for (i = 0; i < MAX_CHICKENS; i++) {
        gChickens[i].flags |= CHICKEN_FED;
    }

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {
        gFarmAnimals[i].flags |= (FARM_ANIMAL_FED | FARM_ANIMAL_ATE_GRASS);
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", resetAnimalStatuses);

void resetAnimalStatuses(void) {

    u8 i;
    
    updateDogAffectionIfFed();

    dogInfo.flags &= ~(DOG_HELD_DAILY | DOG_WHISTLED_FOR_DAILY);

    for (i = TOTAL_CHICKEN_STALLS; i < MAX_CHICKENS; i++) {
        if (!(gChickens[i].flags & CHICKEN_EGG_INCUBATING)) {
            gChickens[i].flags = 0;
        }
    }

    for (i = 0; i < MAX_CHICKENS; i++) {
        updateChickenStartOfDay(i);
        gChickens[i].flags &= ~(CHICKEN_FED | CHICKEN_RAINED_ON);
    }

    for (i = 0; i < MAX_FARM_ANIMALS; i++) { 
        updateFarmAnimalStartOfDay(i);
        gFarmAnimals[i].flags &= ~(FARM_ANIMAL_FED | FARM_ANIMAL_ATE_GRASS | FARM_ANIMAL_BRUSHED | FARM_ANIMAL_MILKED | FARM_ANIMAL_PREGNANT | FARM_ANIMAL_SHEARED | FARM_ANIMAL_TALKED_TO | FARM_ANIMAL_RAINED_ON);
    }

    updateHorseAge();

    horseInfo.flags &= ~(HORSE_BRUSHED_DAILY | HORSE_WHISTLED_DAILY | HORSE_RODE_DAILY | HORSE_TALKED_TO_DAILY);
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", initializeNewChicken);

u8 initializeNewChicken(u8 animalType, u8 parentIndex) {

    u32 padding[4];
    
    u8 chickenIndex;
    u8 i;
    u8 firstSlot;

    chickenIndex = 0xFF;
    firstSlot = animalType != CHICKEN_EGG ? 0 : TOTAL_CHICKEN_STALLS;
    
    for (i = 0; i < TOTAL_CHICKEN_STALLS && chickenIndex == 0xFF; i++) {

        if (!(gChickens[i + firstSlot].flags & CHICKEN_ACTIVE)) {
            chickenIndex = i + firstSlot;
        }
        
    }

    if (chickenIndex != 0xFF) {

        if (parentIndex == 0xFF) {

            gChickens[chickenIndex].location = COOP;

            gChickens[chickenIndex].coordinates.x = chickenStartingCoordinates[chickenIndex].x;
            gChickens[chickenIndex].coordinates.y = chickenStartingCoordinates[chickenIndex].y;
            gChickens[chickenIndex].coordinates.z = chickenStartingCoordinates[chickenIndex].z;
            
        } else {

            gChickens[chickenIndex].location = gChickens[parentIndex].location;

            gChickens[chickenIndex].coordinates.x = gChickens[parentIndex].coordinates.x;
            gChickens[chickenIndex].coordinates.y = gChickens[parentIndex].coordinates.y;
            gChickens[chickenIndex].coordinates.z = gChickens[parentIndex].coordinates.z;
            
        }

        setAnimalState(ANIMAL_CLASS_CHICKEN, chickenIndex, animalType, CHICKEN_NORMAL, ANIMAL_ACTION_IDLE);

        gChickens[chickenIndex].direction = DIRECTION_W;
        gChickens[chickenIndex].flags = CHICKEN_ACTIVE;
        
    }

    return chickenIndex;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", initializeChicken);

void initializeChicken(u8 chickenIndex) {

    gChickens[chickenIndex].location = 0;
    
    gChickens[chickenIndex].actionState = ANIMAL_ACTION_IDLE;
    gChickens[chickenIndex].direction = 0;
    gChickens[chickenIndex].speed = 0;
    gChickens[chickenIndex].stateTimer = 0;
    gChickens[chickenIndex].unk_1B = 0;

    gChickens[chickenIndex].type = 0;
    gChickens[chickenIndex].condition = 0;
    gChickens[chickenIndex].typeCounter = 0;
    gChickens[chickenIndex].conditionCounter = 0;

    gChickens[chickenIndex].coordinates.x = 0;
    gChickens[chickenIndex].coordinates.y = 0;
    gChickens[chickenIndex].coordinates.z = 0;
    
    gChickens[chickenIndex].flags = 0;
    
    gChickens[chickenIndex].name[0] = 0;
    gChickens[chickenIndex].name[1] = 0;
    gChickens[chickenIndex].name[2] = 0;
    gChickens[chickenIndex].name[3] = 0;
    gChickens[chickenIndex].name[4] = 0;
    gChickens[chickenIndex].name[5] = 0;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", func_8008820C);

u8 initializeNewFarmAnimal(u8 animalType, u8 motherIndex) {

    // FIXME: shouldn't be necessary
    u32 padding[4];

    u8 index = 0xFF;
    u8 i = 0;

    // find free farm animal slot
    do {

        if (!(gFarmAnimals[i].flags & FARM_ANIMAL_ACTIVE)) {
            index = i;
        }

        i++;
        
    } while (i < MAX_FARM_ANIMALS && index == 0xFF);

    if (index != 0xFF) {
        
        setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, animalType, COW_NORMAL, ANIMAL_ACTION_IDLE);
        setFarmAnimalLocation(index);

        gFarmAnimals[index].birthdaySeason = gSeason;
        gFarmAnimals[index].flags = FARM_ANIMAL_ACTIVE;
        gFarmAnimals[index].birthdayDayOfMonth = gDayOfMonth;
        gFarmAnimals[index].cowFestivalPlacement = 0xFF;
        gFarmAnimals[index].affection = 0;

        if (animalType == BABY_COW) {

            gFarmAnimals[index].motherName[0] = gFarmAnimals[motherIndex].name[0];
            gFarmAnimals[index].motherName[1] = gFarmAnimals[motherIndex].name[1];
            gFarmAnimals[index].motherName[2] = gFarmAnimals[motherIndex].name[2];
            gFarmAnimals[index].motherName[3] = gFarmAnimals[motherIndex].name[3];
            gFarmAnimals[index].motherName[4] = gFarmAnimals[motherIndex].name[4];
            gFarmAnimals[index].motherName[5] = gFarmAnimals[motherIndex].name[5];
            
        } else {

            gFarmAnimals[index].motherName[0] = 0xF6;
            gFarmAnimals[index].motherName[1] = 0xF6;
            gFarmAnimals[index].motherName[2] = 0xF6;
            gFarmAnimals[index].motherName[3] = 0xF6;
            gFarmAnimals[index].motherName[4] = 0xF6;
            gFarmAnimals[index].motherName[5] = 0xF6;
            
        }
        
    }

    return index;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", setMrsManaCowsNames);

void setMrsManaCowsNames(void) {

    mrsManaCow1Index = initializeNewFarmAnimal(CALF, 0);
    mrsManaCow2Index = initializeNewFarmAnimal(CALF, 0);
    mrsManaCow3Index = initializeNewFarmAnimal(CALF, 0);

#ifdef _JP    
    gFarmAnimals[mrsManaCow1Index].name[0] = 0x22;
    gFarmAnimals[mrsManaCow1Index].name[1] = 0xE2;
    gFarmAnimals[mrsManaCow1Index].name[2] = 0xF;
    gFarmAnimals[mrsManaCow1Index].name[3] = char_TERMINATOR;
    gFarmAnimals[mrsManaCow1Index].name[4] = char_TERMINATOR;
    gFarmAnimals[mrsManaCow1Index].name[5] = char_TERMINATOR;

    gFarmAnimals[mrsManaCow2Index].name[0] = 0x22;
    gFarmAnimals[mrsManaCow2Index].name[1] = 0xE2;
    gFarmAnimals[mrsManaCow2Index].name[2] = 1;
    gFarmAnimals[mrsManaCow2Index].name[3] = 0x10;
    gFarmAnimals[mrsManaCow2Index].name[4] = char_TERMINATOR;
    gFarmAnimals[mrsManaCow2Index].name[5] = char_TERMINATOR;

    gFarmAnimals[mrsManaCow3Index].name[0] = 0x22;
    gFarmAnimals[mrsManaCow3Index].name[1] = 0x22;
    gFarmAnimals[mrsManaCow3Index].name[2] = 9;
    gFarmAnimals[mrsManaCow3Index].name[3] = char_TERMINATOR;
    gFarmAnimals[mrsManaCow3Index].name[4] = char_TERMINATOR;
    gFarmAnimals[mrsManaCow3Index].name[5] = char_TERMINATOR;
#else

    gFarmAnimals[mrsManaCow1Index].name[0] = char_M;
    gFarmAnimals[mrsManaCow1Index].name[1] = char_o;
    gFarmAnimals[mrsManaCow1Index].name[2] = char_m;
    gFarmAnimals[mrsManaCow1Index].name[3] = char_o;
    gFarmAnimals[mrsManaCow1Index].name[4] = char_k;
    gFarmAnimals[mrsManaCow1Index].name[5] = char_o;

    gFarmAnimals[mrsManaCow2Index].name[0] = char_M;
    gFarmAnimals[mrsManaCow2Index].name[1] = char_o;
    gFarmAnimals[mrsManaCow2Index].name[2] = char_i;
    gFarmAnimals[mrsManaCow2Index].name[3] = char_t;
    gFarmAnimals[mrsManaCow2Index].name[4] = char_i;
    gFarmAnimals[mrsManaCow2Index].name[5] = char_TERMINATOR;

    gFarmAnimals[mrsManaCow3Index].name[0] = char_M;
    gFarmAnimals[mrsManaCow3Index].name[1] = char_o;
    gFarmAnimals[mrsManaCow3Index].name[2] = char_t;
    gFarmAnimals[mrsManaCow3Index].name[3] = char_a;
    gFarmAnimals[mrsManaCow3Index].name[4] = char_TERMINATOR;
    gFarmAnimals[mrsManaCow3Index].name[5] = char_TERMINATOR;

#endif
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", initializeWatchedCows);

// initialize watched cows from Doug
void initializeWatchedCows(void) {
    initializeFarmAnimal(mrsManaCow1Index);
    initializeFarmAnimal(mrsManaCow2Index);
    initializeFarmAnimal(mrsManaCow3Index);
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", setFarmAnimalLocation);

void setFarmAnimalLocation(u8 animalIndex) {

    gFarmAnimals[animalIndex].location = BARN;

    if (gFarmAnimals[animalIndex].type == PREGNANT_COW) {
        
        gFarmAnimals[animalIndex].coordinates.x = pregnantCowStartingCoordinates.x;
        gFarmAnimals[animalIndex].coordinates.y = pregnantCowStartingCoordinates.y;
        gFarmAnimals[animalIndex].coordinates.z = pregnantCowStartingCoordinates.z;
        gFarmAnimals[animalIndex].direction = DIRECTION_N;

    } else {

        gFarmAnimals[animalIndex].coordinates.x = farmAnimalStartingCoordinates[animalIndex].x;
        gFarmAnimals[animalIndex].coordinates.y = farmAnimalStartingCoordinates[animalIndex].y;
        gFarmAnimals[animalIndex].coordinates.z = farmAnimalStartingCoordinates[animalIndex].z;
        
        if (animalIndex >= 4) {
            gFarmAnimals[animalIndex].direction = DIRECTION_E;
        } else {
            gFarmAnimals[animalIndex].direction = DIRECTION_W;
        }

    }
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", initializeFarmAnimal);

void initializeFarmAnimal(u8 animalIndex) {

    gFarmAnimals[animalIndex].location = 0;
    
    gFarmAnimals[animalIndex].actionState = ANIMAL_ACTION_IDLE;
    gFarmAnimals[animalIndex].direction = 0;
    gFarmAnimals[animalIndex].speed = 0;
    gFarmAnimals[animalIndex].stateTimer = 0;
    gFarmAnimals[animalIndex].unk_1E = 0;
    
    gFarmAnimals[animalIndex].type = 0;
    gFarmAnimals[animalIndex].condition = 0;
    gFarmAnimals[animalIndex].typeCounter = 0;
    gFarmAnimals[animalIndex].conditionCounter = 0;

    gFarmAnimals[animalIndex].coordinates.x = 0;
    gFarmAnimals[animalIndex].coordinates.y = 0;
    gFarmAnimals[animalIndex].coordinates.z = 0;

    gFarmAnimals[animalIndex].flags = 0;
    
    gFarmAnimals[animalIndex].name[0] = 0;
    gFarmAnimals[animalIndex].name[1] = 0;
    gFarmAnimals[animalIndex].name[2] = 0;
    gFarmAnimals[animalIndex].name[3] = 0;
    gFarmAnimals[animalIndex].name[4] = 0;
    gFarmAnimals[animalIndex].name[5] = 0;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", initializeDog);

void initializeDog(void) {

    dogInfo.location = FARM;
    dogInfo.coordinates.y = 0.0f;
    dogInfo.actionState = ANIMAL_ACTION_IDLE;
    dogInfo.direction = DIRECTION_S;
    dogInfo.affection = 0; 
    dogInfo.speed = 0;
    dogInfo.stateTimer = 0;
    dogInfo.unk_1B = 0;
    dogInfo.flags = DOG_ACTIVE;
    dogInfo.coordinates.x = -432.0f;
    dogInfo.coordinates.z = 96.0f;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", initializeHorse);

void initializeHorse(void) {
    
    horseInfo.location = FARM;
    horseInfo.coordinates.y = 0.0f;
    horseInfo.actionState = ANIMAL_ACTION_IDLE;
    horseInfo.direction = DIRECTION_S;
    horseInfo.speed = 0;
    horseInfo.stateTimer = 0;
    horseInfo.unk_1B = 0;
    horseInfo.grown = FALSE;
    horseInfo.age = 0;
    horseInfo.affection = 0;
    horseInfo.flags = HORSE_ACTIVE;
    horseInfo.coordinates.x = -240.0f;
    horseInfo.coordinates.z = -384.0f;

}

//INCLUDE_ASM("asm/nonmatchings/game/animals", setAnimalLocations);

void setAnimalLocations(u8 mapIndex) {

    u8 i;
    
    resetDogLocation(mapIndex);
    resetHorseLocation(mapIndex);

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {
        resetFarmAnimalLocation(mapIndex, i);
    }

    for (i = 0; i < MAX_CHICKENS; i++) {
        resetChickenLocation(mapIndex, i);
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/animals", resetDogLocation);

void resetDogLocation(u8 mapIndex) {

    if (dogInfo.flags & DOG_ACTIVE && (mapIndex == 0xFF || dogInfo.location == mapIndex)) {
        dogInfo.location = FARM;
        dogInfo.coordinates.y = 0.0f;
        dogInfo.direction = DIRECTION_S;
        dogInfo.flags &= ~DOG_HELD;
        dogInfo.coordinates.x = -432.0f;
        dogInfo.coordinates.z = 96.0f;
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/animals", resetHorseLocation);

void resetHorseLocation(u8 mapIndex) {

    if (horseInfo.flags & HORSE_ACTIVE && (mapIndex == 0xFF || horseInfo.location == mapIndex)) {
        horseInfo.coordinates.y = 0;
        horseInfo.location = FARM;
        horseInfo.direction = DIRECTION_S;
        horseInfo.coordinates.x = -240.0f;
        horseInfo.coordinates.z = -384.0f;
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/animals", resetFarmAnimalLocation);

void resetFarmAnimalLocation(u8 mapIndex, u8 animalIndex) {

    if ((gFarmAnimals[animalIndex].flags & FARM_ANIMAL_ACTIVE) && (mapIndex == 0xFF ||  gFarmAnimals[animalIndex].location == mapIndex)) {
        setFarmAnimalLocation(animalIndex);
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", resetChickenLocation);

void resetChickenLocation(u8 mapIndex, u8 chickenIndex) {

    if ((gChickens[chickenIndex].flags & CHICKEN_ACTIVE) && (mapIndex == 0xFF || gChickens[chickenIndex].location == mapIndex)) {

        gChickens[chickenIndex].location = COOP;

        if (gChickens[chickenIndex].flags & CHICKEN_EGG_INCUBATING) {

            gChickens[chickenIndex].coordinates.x = 96.0f;
            gChickens[chickenIndex].coordinates.y = 0;
            gChickens[chickenIndex].coordinates.z = -144.0f;
            
        } else {

            gChickens[chickenIndex].coordinates.x = chickenStartingCoordinates[chickenIndex].x;
            gChickens[chickenIndex].coordinates.y = chickenStartingCoordinates[chickenIndex].y;
            gChickens[chickenIndex].coordinates.z = chickenStartingCoordinates[chickenIndex].z;
            
        }

        gChickens[chickenIndex].flags &= ~CHICKEN_HELD;
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", spawnWildAnimals);

void spawnWildAnimals(void) {

    switch (gBaseMapIndex) {
        
        case FARM:

            if (gSeason != WINTER && gWeather == SUNNY && 5 < gHour && gHour < 9) {

                if (gMiscAnimals[4].spawnVariant == 1) {
                    spawnMiscAnimal(MISC_ANIMAL_SPARROW, DIRECTION_S, -336.0f, 0.0f, 0.0f);
                    spawnMiscAnimal(MISC_ANIMAL_SPARROW, DIRECTION_S, -368.0f, 0.0f, 32.0f);
                }

                if (gMiscAnimals[4].spawnVariant == 2) {
                    spawnMiscAnimal(MISC_ANIMAL_SPARROW, DIRECTION_S, 320.0f, 0.0f, -352.0f);
                    spawnMiscAnimal(MISC_ANIMAL_SPARROW, DIRECTION_S, 288.0f, 0.0f, -352.0f);
                }
                
            }
            
            break;
        
        case POND:

            if (gSeason == AUTUMN && 12 < gHour && gHour < 22 && gMiscAnimals[0].spawnVariant >= 2 && (u8)(gPlayer.heldItem + 0x75) >= 8) {
                spawnMiscAnimal(MISC_ANIMAL_FOX, DIRECTION_E, -192.0f, 0.0f, -64.0f);
            }

            if (gSeason == WINTER && 12 < gHour && gHour < 22 && gMiscAnimals[0].spawnVariant == 1 && (u8)(gPlayer.heldItem + 0x75) >= 8) {
                spawnMiscAnimal(MISC_ANIMAL_FOX, DIRECTION_E, -192.0f, 0.0f, -64.0f);
            }
            
            if (gSeason == SPRING && 8 < gHour && gHour < 15 && gMiscAnimals[1].spawnVariant == 1 && (u8)(gPlayer.heldItem + 0x65) >= 8) {
                spawnMiscAnimal(MISC_ANIMAL_BUNNY, DIRECTION_N, -192.0f, 0.0f, -160.0f);
            }

            if (gSeason == SUMMER && 10 < gHour && gHour < 17 && !(gMiscAnimals[1].spawnVariant < 2) && (u8)(gPlayer.heldItem + 0x65) >= 8) {
                spawnMiscAnimal(MISC_ANIMAL_BUNNY, DIRECTION_N, -192.0f, 0.0f, -160.0f);
            }

            if (gSeason == SUMMER && 10 < gHour && gHour < 17 && gMiscAnimals[2].spawnVariant == 1 && (u8)(gPlayer.heldItem + 0x6D) >= 8) {
                gMiscAnimals[spawnMiscAnimal(MISC_ANIMAL_SQUIRREL, DIRECTION_S, 144.0f, 0.0f, -256.0f)].actionState = 16;
            }

            if (gSeason == WINTER && 10 < gHour && gHour < 17 && gMiscAnimals[3].spawnVariant >= 2 && (u8)(gPlayer.heldItem + 0x5D) >= 8) {
                spawnMiscAnimal(MISC_ANIMAL_MONKEY, DIRECTION_E, -192.0f, 0.0f, -224.0f);
            }

            if (gSeason == SUMMER && gWeather != RAIN && 7 < gHour && gHour < 16 && gMiscAnimals[4].spawnVariant < 2) {
                spawnMiscAnimal(MISC_ANIMAL_SNAKE, DIRECTION_S, 96.0f, 0.0f, -64.0f);
            }

            break;

        case MOUNTAIN_1:

            if (gSeason == SUMMER && 10 < gHour && gHour < 17 && gMiscAnimals[1].spawnVariant < 2 && (u8)(gPlayer.heldItem + 0x65) >= 8) {
                spawnMiscAnimal(MISC_ANIMAL_BUNNY, DIRECTION_W, 128.0f, 0.0f, 64.0f);
            }

            if (gSeason == SPRING && 6 < gHour && gHour < 16 && !(gMiscAnimals[2].spawnVariant < 2) && (u8)(gPlayer.heldItem + 0x6D) >= 8) {
                spawnMiscAnimal(MISC_ANIMAL_SQUIRREL, DIRECTION_S, 256.0f, 0.0f, -416.0f);
            }
            
            if (gSeason == SUMMER && 10 < gHour && gHour < 17 && gMiscAnimals[2].spawnVariant < 1 && (u8)(gPlayer.heldItem + 0x6D) >= 8) {
                spawnMiscAnimal(MISC_ANIMAL_SQUIRREL, DIRECTION_S, 160.0f, 0.0f, 128.0f);
            }

            if (gSeason == AUTUMN && 10 < gHour && gHour < 17 && gMiscAnimals[3].spawnVariant == 1 && (u8)(gPlayer.heldItem + 0x5D) >= 8) {
                spawnMiscAnimal(MISC_ANIMAL_MONKEY, DIRECTION_S, -96.0f, 0.0f, 128.0f);
            }

            if (gSeason == SUMMER && gWeather != RAIN && 7 < gHour && gHour < 16 && !(gMiscAnimals[4].spawnVariant < 2)) {
                spawnMiscAnimal(MISC_ANIMAL_SNAKE, DIRECTION_S, 160.0f, 0.0f, 128.0f);
            }

            if (gSeason == AUTUMN && gWeather != RAIN && 8 < gHour && gHour < 16 && !(gMiscAnimals[5].spawnVariant < 2) && gPlayer.heldItem != RED_DRAGONFLY_HELD_ITEM) {
                spawnMiscAnimal(MISC_ANIMAL_DRAGONFLY, DIRECTION_S, 0.0f, 0.0f, -128.0f);
            }

            if (gSeason == AUTUMN && gWeather != RAIN && 8 < gHour && gHour < 16 && gMiscAnimals[4].spawnVariant < 2 && gPlayer.heldItem != CRICKET_HELD_ITEM) {
                spawnMiscAnimal(MISC_ANIMAL_CRICKET, DIRECTION_S, 128.0f, 0.0f, 64.0f);
            }
            
            break;

        case MOUNTAIN_2:

            if (gSeason == AUTUMN && 12 < gHour && gHour < 22 && gMiscAnimals[0].spawnVariant < 2 && (u8)(gPlayer.heldItem + 0x75) >= 8) {
                spawnMiscAnimal(MISC_ANIMAL_FOX, DIRECTION_E, -128.0f, 0.0f, 224.0f);
            }

            if (gSeason == WINTER && 12 < gHour && gHour < 22 && gMiscAnimals[0].spawnVariant == 0 && (u8)(gPlayer.heldItem + 0x75) >= 8) {
                spawnMiscAnimal(MISC_ANIMAL_FOX, DIRECTION_E, -128.0f, 0.0f, 224.0f);
            }
            
            if (gSeason == SPRING && 8 < gHour && gHour < 15 && gMiscAnimals[1].spawnVariant < 1 && (u8)(gPlayer.heldItem + 0x65) >= 8) {
                spawnMiscAnimal(MISC_ANIMAL_BUNNY, DIRECTION_N, -192.0f, 0.0f, -192.0f);
            }

            if (gSeason == SPRING && 6 < gHour && gHour < 16 && gMiscAnimals[2].spawnVariant < 2 && (u8)(gPlayer.heldItem + 0x6D) >= 8) {
                spawnMiscAnimal(MISC_ANIMAL_SQUIRREL, DIRECTION_S, -224.0f, 0.0f, -160.0f);
            }

            if (gSeason == SUMMER && 10 < gHour && gHour < 17 && gMiscAnimals[3].spawnVariant < 2 && (u8)(gPlayer.heldItem + 0x5D) >= 8) {
                spawnMiscAnimal(MISC_ANIMAL_MONKEY, DIRECTION_S, -320.0f, 0.0f, -320.0f);
            }

            if (gSeason == SUMMER && 10 < gHour && gHour < 17 && !(gMiscAnimals[3].spawnVariant < 2) && (u8)(gPlayer.heldItem + 0x5D) >= 8) {
                spawnMiscAnimal(MISC_ANIMAL_MONKEY, DIRECTION_S, 0.0f, 0.0f, 288.0f);
            }

            if (gSeason == AUTUMN && 10 < gHour && gHour < 17 && gMiscAnimals[3].spawnVariant == 0 && (u8)(gPlayer.heldItem + 0x5D) >= 8) {
                gMiscAnimals[spawnMiscAnimal(MISC_ANIMAL_MONKEY, DIRECTION_S, -112.0f, 0.0f, -160.0f)].actionState = 16;
            }

            if (gSeason != WINTER && gWeather != RAIN && 7 < gHour && gHour < 16 && gMiscAnimals[4].spawnVariant < 2) {
                spawnMiscAnimal(MISC_ANIMAL_BIRD, DIRECTION_S, -128.0f, 0.0f, 32.0f);
                spawnMiscAnimal(MISC_ANIMAL_BIRD, DIRECTION_E, -96.0f, 0.0f, 64.0f);
            }

            if (gSeason < AUTUMN && gWeather != RAIN && 8 < gHour && gHour < 16 && gPlayer.heldItem < LADYBUG_HELD_ITEM) {
                spawnMiscAnimal(MISC_ANIMAL_LADYBUG, DIRECTION_S, 96.0f, 0.0f, -96.0f);
            }

            if (gSeason == SUMMER && gWeather != RAIN && 8 < gHour && gHour < 16 && gMiscAnimals[3].spawnVariant < 2 && gPlayer.heldItem != CICADA_HELD_ITEM) {
                spawnMiscAnimal(MISC_ANIMAL_CICADA, DIRECTION_S, -112.0f, 0.0f, -160.0f);
            }
            
            break;
        
        case TOP_OF_MOUNTAIN_1:

            if (gSeason == SUMMER && gWeather != RAIN && 8 < gHour && gHour < 16 && gMiscAnimals[0].spawnVariant < 2 && gPlayer.heldItem != HORNED_BEETLE_HELD_ITEM) {
                spawnMiscAnimal(MISC_ANIMAL_HORNED_BEETLE, DIRECTION_S, 192.0f, 0.0f, -192.0f);
            }

            if (gSeason == SUMMER && gWeather != RAIN && 8 < gHour && gHour < 16 && gMiscAnimals[1].spawnVariant < 2 && gPlayer.heldItem != STAG_BEETLE_HELD_ITEM) {
                spawnMiscAnimal(MISC_ANIMAL_STAG_BEETLE, DIRECTION_S, 224.0f, 0.0f, 0.0f);
            }

            break;
        
        case MOON_MOUNTAIN:

            if (gSeason != WINTER && gWeather != RAIN && 7 < gHour && gHour < 16 && !(gMiscAnimals[4].spawnVariant < 2)) {
                spawnMiscAnimal(MISC_ANIMAL_BIRD, DIRECTION_S, 192.0f, 0.0f, -64.0f);
                spawnMiscAnimal(MISC_ANIMAL_BIRD, DIRECTION_E, 224.0f, 0.0f, -96.0f);
            }

            if (gSeason == AUTUMN && gWeather != RAIN && 8 < gHour && gHour < 16 && gMiscAnimals[5].spawnVariant == 0 && gPlayer.heldItem != RED_DRAGONFLY_HELD_ITEM) {
                spawnMiscAnimal(MISC_ANIMAL_DRAGONFLY, DIRECTION_S, 128.0f, 0.0f, -256.0f);
            }

            break;
        
        case SQUARE:

            if (gSeason != WINTER && gWeather == SUNNY && 5 < gHour && gHour < 9 && gMiscAnimals[4].spawnVariant == 3) {
                spawnMiscAnimal(MISC_ANIMAL_SPARROW, DIRECTION_S, -128.0f, 0.0f, 0.0f);
                spawnMiscAnimal(MISC_ANIMAL_SPARROW, DIRECTION_S, -96.0f, 0.0f, -32.0f);
            }

            break;
        
        case BEACH:

            if (gSeason == SUMMER && gWeather != RAIN && 7 < gHour && gHour < 16) {
                spawnMiscAnimal(MISC_ANIMAL_CRAB, DIRECTION_S, -256.0f, 0.0f, -64.0f);
            }

            break;

        case VILLAGE_1:
                
            if (gSeason < AUTUMN && gWeather != RAIN && 8 < gHour && gHour < 16 && gMiscAnimals[0].spawnVariant == 0 && gPlayer.heldItem != BUTTERFLY_HELD_ITEM) {
                spawnMiscAnimal(MISC_ANIMAL_WHITE_BUTTERFLY, DIRECTION_S, 64.0f, 0.0f, -352.0f);
            }

            if (gSeason < AUTUMN && gWeather != RAIN && 8 < gHour && gHour < 16 && gMiscAnimals[0].spawnVariant == 1 && gPlayer.heldItem != BUTTERFLY_HELD_ITEM) {
                spawnMiscAnimal(MISC_ANIMAL_WHITE_BUTTERFLY, DIRECTION_S, -448.0f, 0.0f, 0.0f);
            }

            if (gSeason < AUTUMN && gWeather != RAIN && 8 < gHour && gHour < 16 && gMiscAnimals[5].spawnVariant == 1 && gPlayer.heldItem < LADYBUG_HELD_ITEM) {
                spawnMiscAnimal(MISC_ANIMAL_LADYBUG, DIRECTION_S, -448.0f, 0.0f, 64.0f);
            }
        
            break;

        case VILLAGE_2:

#ifdef _JP
            if (checkLifeEventBit(PUPPIES) && 8 < gHour && gHour < 18) {

                if (gWeather != RAIN && gSeason != WINTER) {
    
                    if (1) {
                        
                        if ((u8)(gPlayer.heldItem + 0x55) >= 8) {
                            spawnMiscAnimal(MISC_ANIMAL_PLAYER_DOG, DIRECTION_S, 400.0f, 0.0f, -160.0f);
                        } 
                        
                        if ((u8)(gPlayer.heldItem - 0x7B) >= 8) {
                            spawnMiscAnimal(MISC_ANIMAL_NPC_DOG, DIRECTION_S, 432.0f, 0.0f, -160.0f);
                        }
                        
                    }
    
                }
                
            }
            
            if (8 < gHour && gHour < 18 && !(SUNNY < gWeather && gWeather < UNUSED_RAIN)) {
                
                if ((u8)(gPlayer.heldItem + 0x7D) >= 8) {
                    spawnMiscAnimal(MISC_ANIMAL_CAT, DIRECTION_S, 32.0f, 0.0f, -96.0f);
                }
            
                spawnMiscAnimal(MISC_ANIMAL_CAT, DIRECTION_S, 0.0f, 0.0f, -64.0f);
            
            }

            break;
#else
            if (8 < gHour && gHour < 18) {

                if (gWeather != RAIN && gSeason != WINTER) {
                    
                    if ((u8)(gPlayer.heldItem + 0x55) >= 8) {
                        spawnMiscAnimal(MISC_ANIMAL_PLAYER_DOG, DIRECTION_S, 400.0f, 0.0f, -160.0f);
                    }
    
                    if (checkLifeEventBit(PUPPIES) && (u8)(gPlayer.heldItem - 0x7B) >= 8) {
                        spawnMiscAnimal(MISC_ANIMAL_NPC_DOG, DIRECTION_S, 432.0f, 0.0f, -160.0f);
                    }
                    
                }

                if (8 < gHour && gHour < 18 && !(SUNNY < gWeather && gWeather < UNUSED_RAIN)) {
                    
                    if ((u8)(gPlayer.heldItem + 0x7D) >= 8) {
                        spawnMiscAnimal(MISC_ANIMAL_CAT, DIRECTION_S, 32.0f, 0.0f, -96.0f);
                    }
                
                    spawnMiscAnimal(MISC_ANIMAL_CAT, DIRECTION_S, 0.0f, 0.0f, -64.0f);
                
                }
                
            }

            break;
#endif

        case POTION_SHOP:

            if (gWeather == RAIN || gSeason == WINTER)  {

                if ((u8)(gPlayer.heldItem + 0x55) >= 8) {
                    spawnMiscAnimal(MISC_ANIMAL_PLAYER_DOG, DIRECTION_S, -64.0f, 0.0f, -64.0f);
                }

                if (checkLifeEventBit(PUPPIES) && (u8)(gPlayer.heldItem - 0x7B) >= 8) {
                    spawnMiscAnimal(MISC_ANIMAL_NPC_DOG, DIRECTION_S, -96.0f, 0.0f, -64.0f);
                }
                
            }
            
            break;
        
        case RANCH:

            if (gMiscAnimals[0].spawnVariant < 2 && gWeather != RAIN && gSeason != WINTER) {
                spawnMiscAnimal(MISC_ANIMAL_HORSE_2, DIRECTION_N, -384.0f, 0.0f, 32.0f);
            }

            if (gMiscAnimals[1].spawnVariant < 2 && gWeather != RAIN && gSeason != WINTER) {
                spawnMiscAnimal(MISC_ANIMAL_HORSE, DIRECTION_E, -320.0f, 0.0f, 0.0f);
            }
   
            if (gMiscAnimals[2].spawnVariant < 2 && gWeather != RAIN && gSeason != WINTER) {
                spawnMiscAnimal(MISC_ANIMAL_HORSE, DIRECTION_S, -288.0f, 0.0f, 96.0f);
            }         
   
            if (gMiscAnimals[3].spawnVariant < 2 && gWeather != RAIN && gSeason != WINTER) {
                spawnMiscAnimal(MISC_ANIMAL_SHEEP, DIRECTION_N, -288.0f, 0.0f, 128.0f);
            }         
   
            if (gMiscAnimals[4].spawnVariant < 2 && gWeather != RAIN && gSeason != WINTER) {
                spawnMiscAnimal(MISC_ANIMAL_COW, DIRECTION_E, -352.0f, 0.0f, 80.0f);
            }         

            break;
        
        case RANCH_BARN:

            if (gMiscAnimals[0].spawnVariant >= 2 || gWeather == RAIN || gSeason == WINTER) {
                spawnMiscAnimal(MISC_ANIMAL_HORSE_2, DIRECTION_W, -96.0f, 0.0f, -192.0f);
            }

            if (gMiscAnimals[1].spawnVariant >= 2 || gWeather == RAIN || gSeason == WINTER) {
                spawnMiscAnimal(MISC_ANIMAL_HORSE, DIRECTION_W, -96.0f, 0.0f, -128.0f);
            }

            if (gMiscAnimals[2].spawnVariant >= 2 || gWeather == RAIN || gSeason == WINTER) {
                spawnMiscAnimal(MISC_ANIMAL_HORSE, DIRECTION_W, -96.0f, 0.0f, 64.0f);
            }

            if (gMiscAnimals[3].spawnVariant >= 2 || gWeather == RAIN || gSeason == WINTER) {
                spawnMiscAnimal(MISC_ANIMAL_SHEEP, DIRECTION_E, 0.0f, 0.0f, 64.0f);
            }

            if (gMiscAnimals[4].spawnVariant >= 2 || gWeather == RAIN || gSeason == WINTER) {
                spawnMiscAnimal(MISC_ANIMAL_COW, DIRECTION_E, 0.0f, 0.0f, 128.0f);
            }
            
            break;
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", spawnMiscAnimal);

u8 spawnMiscAnimal(u8 animalType, u8 direction, f32 x, f32 y, f32 z) {

    u32 padding[4];

    u8 i = 0;
    u8 slotIndex = (animalType != MISC_ANIMAL_PLAYER_DOG) ? 0xFF : 6;
    u8 temp;

    if (animalType == MISC_ANIMAL_COW) {
        slotIndex = 5;
    }

    while (i < 5 && slotIndex == 0xFF) {

        if (!(gMiscAnimals[i].flags & MISC_ANIMAL_ACTIVE)) {
            slotIndex = i;
        }
        
        i++;
        
    }
        
    if (slotIndex != 0xFF) {

        gMiscAnimals[slotIndex].animalType = animalType;
        gMiscAnimals[slotIndex].direction = direction;
        gMiscAnimals[slotIndex].actionState = ANIMAL_ACTION_IDLE;
        gMiscAnimals[slotIndex].yDisplacement = 0;
        gMiscAnimals[slotIndex].flags = MISC_ANIMAL_ACTIVE;
        gMiscAnimals[slotIndex].coordinates.x = x;
        gMiscAnimals[slotIndex].coordinates.y = y;
        gMiscAnimals[slotIndex].coordinates.z = z;
        gMiscAnimals[slotIndex].entityIndex = ENTITY_MISC_ANIMAL_BASE_INDEX + slotIndex;
        gMiscAnimals[slotIndex].mapIndex = gBaseMapIndex;
        
    }

    return slotIndex;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateDogAffectionIfFed);

void updateDogAffectionIfFed(void) {
    
    if (checkDailyEventBit(FED_DOG) && (dogInfo.flags & DOG_ACTIVE)) {
        dogInfo.affection += adjustValue(dogInfo.affection, 2, MAX_AFFECTION);
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateChickenStartOfDay);

void updateChickenStartOfDay(u8 index) {
    
    if ((gChickens[index].flags & CHICKEN_ACTIVE) && !(gChickens[index].flags & CHICKEN_NEWBORN)) {
        
        if (gChickens[index].flags & CHICKEN_RAINED_ON) {
            
            gChickens[index].flags &= ~CHICKEN_FED;

        } else {

            if (gChickens[index].location != COOP) {
                gChickens[index].flags &= ~CHICKEN_FED;
            }

            if (gChickens[index].location == FARM) {
                
                if (gSeason != WINTER) {
                    gChickens[index].flags |= CHICKEN_FED;
                } 

            } 

        }

        switch (gChickens[index].type) {
        
            case CHICKEN_EGG:
                
                if (gChickens[index].flags & CHICKEN_EGG_INCUBATING) {
                    
                    gChickens[index].typeCounter++;
                    
                    if (gChickens[index].typeCounter == CHICKEN_EGG_INCUBATION_DURATION) {
                        
                        bornChickenIndex = initializeNewChicken(CHICK, 0xFF);
                        
                        if (bornChickenIndex != 0xFF) {

                            gChickens[bornChickenIndex].flags |= CHICKEN_NEWBORN;
                            gChickens[index].flags &= ~CHICKEN_ACTIVE;

                            setLifeEventBit(CHICKEN_BORN);
                            
                        } else {                        
                            gChickens[index].typeCounter--;
                        }
                        
                    }
                    
                }
                
                break;
            
            case CHICK:
                
                gChickens[index].typeCounter++;
                
                if (gChickens[index].typeCounter == CHICK_DURATION) {
                    setAnimalState(ANIMAL_CLASS_CHICKEN, index, ADULT_CHICKEN, CHICKEN_NORMAL, ANIMAL_ACTION_IDLE);
                }
                
                break;
            
            case ADULT_CHICKEN:
                
                switch (gChickens[index].condition) {
                    
                    case CHICKEN_NORMAL:
                        
                        if ((gChickens[index].flags & CHICKEN_FED)) {
                            initializeNewChicken(CHICKEN_EGG, index);
                        } else {
                            setAnimalState(ANIMAL_CLASS_CHICKEN, index, ANIMAL_STATE_UNCHANGED, CHICKEN_STARVED, ANIMAL_ACTION_IDLE);
                        }
                        
                        break;
                    
                    case CHICKEN_STARVED:
                        
                        if (gChickens[index].flags & CHICKEN_FED) {
                            setAnimalState(ANIMAL_CLASS_CHICKEN, index, ANIMAL_STATE_UNCHANGED, CHICKEN_NORMAL, ANIMAL_ACTION_IDLE);
                        } else {
                            
                            gChickens[index].conditionCounter++;
                            
                            if (gChickens[index].conditionCounter == 3) {
                                
                                setAnimalState(ANIMAL_CLASS_CHICKEN, index, ANIMAL_STATE_UNCHANGED, CHICKEN_DEAD, ANIMAL_STATE_UNCHANGED);
                                
                                gChickens[index].flags = 0;

                                setLifeEventBit(ANIMAL_DIED);
                                
                                gDeadAnimalName[0] = gChickens[index].name[0];
                                gDeadAnimalName[1] = gChickens[index].name[1];
                                gDeadAnimalName[2] = gChickens[index].name[2];
                                gDeadAnimalName[3] = gChickens[index].name[3];
                                gDeadAnimalName[4] = gChickens[index].name[4];
                                gDeadAnimalName[5] = gChickens[index].name[5];

                            }
                            
                        }
                        
                        break;
                    
                }

            break;
            
        }
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateFarmAnimalStartOfDay);

void updateFarmAnimalStartOfDay(u8 index) {
    
    if ((gFarmAnimals[index].flags & FARM_ANIMAL_ACTIVE) && !(gFarmAnimals[index].flags & FARM_ANIMAL_NEWBORN)) {
        
        if (gFarmAnimals[index].flags & FARM_ANIMAL_RAINED_ON) {
            
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_FED | FARM_ANIMAL_ATE_GRASS);

        } else if (gFarmAnimals[index].location == FARM) {
            
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_FED | FARM_ANIMAL_ATE_GRASS);
            
            if (checkAnimalCanEatGrass()) {
                gFarmAnimals[index].flags |= (FARM_ANIMAL_FED | FARM_ANIMAL_ATE_GRASS);
            }
            
        } else {
            adjustFarmAnimalAffection(index, -1);
        }

        if (gCowFestivalEnteredCowIndex != 0xFF) {
            
            if (gCowFestivalEnteredCowIndex == index) {
                gFarmAnimals[gCowFestivalEnteredCowIndex].flags |= (FARM_ANIMAL_FED | FARM_ANIMAL_ATE_GRASS);
            }
            
        }

        switch (gFarmAnimals[index].type) {
            
            case BABY_COW:
                gFarmAnimals[index].typeCounter++;
                
                if (gFarmAnimals[index].typeCounter == COW_INFANCY_DURATION) {
                    setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, CALF, ANIMAL_STATE_UNCHANGED, ANIMAL_ACTION_IDLE);
                }
                
                break;
            
            case CALF:
                gFarmAnimals[index].typeCounter++;
                
                if (gFarmAnimals[index].typeCounter == COW_YOUTH_DURATION) {
                    setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ADULT_COW, ANIMAL_STATE_UNCHANGED, ANIMAL_ACTION_IDLE);
                }
                
                break;
            
            case ADULT_COW:
                
                switch (gFarmAnimals[index].condition) {
                    
                    case COW_NORMAL:
                        
                        if (!(gFarmAnimals[index].flags & FARM_ANIMAL_FED)) {
                            
                            adjustFarmAnimalAffection(index, -8);
                            
                            if (!(getRandomNumberInRange(0, 1))) {
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ANIMAL_STATE_UNCHANGED, COW_SICK, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(index, -30);
                                gHappiness += adjustValue(gHappiness, -10, MAX_HAPPINESS);
                            }
        
                        } else if (gFarmAnimals[index].location == FARM) {
                            
                            if (!(getRandomNumberInRange(0, 3))) {
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ANIMAL_STATE_UNCHANGED, COW_HAPPY, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(index, 30);
                                gHappiness += adjustValue(gHappiness, 5, MAX_HAPPINESS);
                            }
                            
                        }
                        
                        if (gFarmAnimals[index].flags & FARM_ANIMAL_PREGNANT) {
                            setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, PREGNANT_COW, ANIMAL_STATE_UNCHANGED, ANIMAL_ACTION_IDLE);
                        }
                        
                        break;

                    case COW_HAPPY:

                        gFarmAnimals[index].conditionCounter++;
                            
                        if (gFarmAnimals[index].conditionCounter == 3) {
                            setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ANIMAL_STATE_UNCHANGED, COW_NORMAL, ANIMAL_ACTION_IDLE);
                        }
                        
                        break;
                    
                    case COW_MAD:
                        
                        if (gFarmAnimals[index].flags & FARM_ANIMAL_FED) {
                            
                            adjustFarmAnimalAffection(index, -8);
                            
                            gFarmAnimals[index].conditionCounter++;
                            
                            if (gFarmAnimals[index].conditionCounter == 3) {
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ANIMAL_STATE_UNCHANGED, COW_NORMAL, ANIMAL_ACTION_IDLE);
                            }
                            
                        }
                        
                        break;

                    case COW_SICK:
                        
                        gFarmAnimals[index].conditionCounter++;
                        
                        if (gFarmAnimals[index].conditionCounter == ANIMAL_DEATH_COUNT) {
                            
                            setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ANIMAL_STATE_UNCHANGED, COW_DEAD, ANIMAL_STATE_UNCHANGED);

                            gFarmAnimals[index].flags = 0;
                            
                            setLifeEventBit(ANIMAL_DIED);
                            
                            gDeadAnimalName[0] = gFarmAnimals[index].name[0];
                            gDeadAnimalName[1] = gFarmAnimals[index].name[1];
                            gDeadAnimalName[2] = gFarmAnimals[index].name[2];
                            gDeadAnimalName[3] = gFarmAnimals[index].name[3];
                            gDeadAnimalName[4] = gFarmAnimals[index].name[4];
                            gDeadAnimalName[5] = gFarmAnimals[index].name[5];
                            
                        }
                        
                        break;
                    
                }
            
                break;
            
            case PREGNANT_COW:
                
                gFarmAnimals[index].typeCounter++;
                
                if (gFarmAnimals[index].typeCounter == COW_PREGNANCY_DURATION) {
                    
                    bornAnimalIndex = initializeNewFarmAnimal(BABY_COW, index);
                    
                    if (bornAnimalIndex != 0xFF) {
    
                        gFarmAnimals[bornAnimalIndex].flags |= FARM_ANIMAL_NEWBORN;
                        gFarmAnimals[bornAnimalIndex].affection = gFarmAnimals[index].affection / 2;
                        
                        setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ADULT_COW, ANIMAL_STATE_UNCHANGED, ANIMAL_ACTION_IDLE);
                        setLifeEventBit(FARM_ANIMAL_BORN);
                    
                    } else {
                        gFarmAnimals[index].typeCounter--;
                    }
                    
                }
                
                break;
            
            case BABY_SHEEP:
                
                gFarmAnimals[index].typeCounter++;
                
                if (gFarmAnimals[index].typeCounter == SHEEP_YOUTH_DURATION) {
                    setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ADULT_SHEEP, ANIMAL_STATE_UNCHANGED, ANIMAL_ACTION_IDLE);
                }
    
                break;
            
            case SHEARED_SHEEP:
                
                gFarmAnimals[index].typeCounter++;
                
                if (gFarmAnimals[index].typeCounter == WOOL_REGROW_DURATION) {
                    setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ADULT_SHEEP, ANIMAL_STATE_UNCHANGED, ANIMAL_ACTION_IDLE);
                }
                
                switch (gFarmAnimals[index].condition) {
                    
                    case SHEEP_NORMAL:
                        
                        if (!(gFarmAnimals[index].flags & FARM_ANIMAL_FED)) {
                            
                            adjustFarmAnimalAffection(index, -8);
                            
                            if (!(getRandomNumberInRange(0, 1))) {
                                
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ANIMAL_STATE_UNCHANGED, SHEEP_SICK, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(index, -30);
                                
                                gHappiness += adjustValue(gHappiness, -10, MAX_HAPPINESS);
                                
                            }
                            
                        }
                        
                        break;
                    
                    case SHEEP_SICK:
                        
                        gFarmAnimals[index].conditionCounter++;
                        
                        if (gFarmAnimals[index].conditionCounter == ANIMAL_DEATH_COUNT) {
                            
                            setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ANIMAL_STATE_UNCHANGED, SHEEP_DEAD, ANIMAL_STATE_UNCHANGED);
                            gFarmAnimals[index].flags = 0;
                            
                            setLifeEventBit(ANIMAL_DIED);
                            
                            gDeadAnimalName[0] = gFarmAnimals[index].name[0];
                            gDeadAnimalName[1] = gFarmAnimals[index].name[1];
                            gDeadAnimalName[2] = gFarmAnimals[index].name[2];
                            gDeadAnimalName[3] = gFarmAnimals[index].name[3];
                            gDeadAnimalName[4] = gFarmAnimals[index].name[4];
                            gDeadAnimalName[5] = gFarmAnimals[index].name[5];
                            
                        }
                        
                        break;
                    
                }
                
                break;
            
            case ADULT_SHEEP:
                
                switch (gFarmAnimals[index].condition) {
                    
                    case SHEEP_NORMAL:

                        if (!(gFarmAnimals[index].flags & FARM_ANIMAL_FED)) {
                            
                            adjustFarmAnimalAffection(index, -8);
                            
                            if (!(getRandomNumberInRange(0, 1))) {
                                
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ANIMAL_STATE_UNCHANGED, SHEEP_SICK, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(index, -30);
                                gHappiness += adjustValue(gHappiness, -10, MAX_HAPPINESS);
                                
                            }
                        }
                        
                        break;
    
                    case SHEEP_SICK:
                        
                        gFarmAnimals[index].conditionCounter++;
                        
                        if (gFarmAnimals[index].conditionCounter == ANIMAL_DEATH_COUNT) {
                            
                            setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ANIMAL_STATE_UNCHANGED, SHEEP_DEAD, ANIMAL_STATE_UNCHANGED);
                            gFarmAnimals[index].flags = 0;
                            
                            setLifeEventBit(ANIMAL_DIED);
                            
                            gDeadAnimalName[0] = gFarmAnimals[index].name[0];
                            gDeadAnimalName[1] = gFarmAnimals[index].name[1];
                            gDeadAnimalName[2] = gFarmAnimals[index].name[2];
                            gDeadAnimalName[3] = gFarmAnimals[index].name[3];
                            gDeadAnimalName[4] = gFarmAnimals[index].name[4];
                            gDeadAnimalName[5] = gFarmAnimals[index].name[5];
                            
                        }
                        
                        break;
                    
                }
    
                break;
            
        }
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateHorseAge);

void updateHorseAge(void) {

    if ((horseInfo.flags & HORSE_ACTIVE) && horseInfo.grown == FALSE) {
        
        horseInfo.age++;
    
        if (horseInfo.age == HORSE_YOUTH_DURATION) {
            horseInfo.grown = TRUE;
            setLifeEventBit(HORSE_GROWN);
        }
    
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", initializeDogEntity);

void initializeDogEntity(void) {
    
    if ((dogInfo.flags & DOG_ACTIVE) && (dogInfo.location == gBaseMapIndex) && !(dogInfo.flags & DOG_HELD)) {
        
        dogInfo.entityIndex = ENTITY_DOG;
        
        loadEntity(ENTITY_DOG, ENTITY_ASSET_PLAYER_DOG, TRUE);
        setEntityCollidable(dogInfo.entityIndex, TRUE);
        setEntityYMovement(dogInfo.entityIndex, TRUE);
        setCameraTrackingEntity(dogInfo.entityIndex, FALSE);
        
        setEntityDirection(dogInfo.entityIndex, convertWorldDirectionToScreenDirection(dogInfo.direction, MAIN_MAP_INDEX));
        setEntityCoordinates(dogInfo.entityIndex, dogInfo.coordinates.x, dogInfo.coordinates.y, dogInfo.coordinates.z);
        
        dogInfo.actionState = ANIMAL_ACTION_IDLE;
        dogInfo.stateTimer = 0;
        dogInfo.flags |= DOG_ENTITY_LOADED;
        
    }
    
    updateDog();
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", initializeChickenEntity);

void initializeChickenEntity(u8 chickenIndex) {

    if ((gChickens[chickenIndex].flags & CHICKEN_ACTIVE) && (gChickens[chickenIndex].location == gBaseMapIndex) && !(gChickens[chickenIndex].flags & CHICKEN_HELD)) {
    
        gChickens[chickenIndex].entityIndex = chickenIndex + ENTITY_CHICKEN_BASE_INDEX;
        
        switch (gChickens[chickenIndex].type) {

            case ADULT_CHICKEN:
                initializeAnimalEntity(chickenIndex + ENTITY_CHICKEN_BASE_INDEX, (u16*)ENTITY_SLOTS_2_7_PALETTE, (AnimationFrameMetadata*)ENTITY_SLOTS_2_7_ANIM_METADATA, (u32*)ENTITY_SLOTS_2_7_SPRITESHEET_INDEX, (u32*)ENTITY_SLOTS_2_7_TEXTURE_TO_PALETTE_LOOKUP);
                loadEntity(gChickens[chickenIndex].entityIndex, ENTITY_ASSET_CHICKEN, TRUE);
                break;         
            
            case CHICK:
                initializeAnimalEntity(chickenIndex + ENTITY_CHICKEN_BASE_INDEX, (u16*)ENTITY_CHICK_PALETTE, (AnimationFrameMetadata*)ENTITY_CHICK_ANIM_METADATA, (u32*)ENTITY_CHICK_SPRITESHEET_INDEX, (u32*)ENTITY_CHICK_TEXTURE_TO_PALETTE_LOOKUP);
                loadEntity(gChickens[chickenIndex].entityIndex, ENTITY_ASSET_CHICK, TRUE);
                break;
            
            case CHICKEN_EGG:
                initializeAnimalEntity(chickenIndex + ENTITY_CHICKEN_BASE_INDEX, (u16*)ENTITY_SLOTS_8_13_PALETTE, (AnimationFrameMetadata*)ENTITY_SLOTS_8_13_ANIM_METADATA, (u32*)ENTITY_SLOTS_8_13_SPRITESHEET_INDEX, (u32*)ENTITY_SLOTS_8_13_TEXTURE_TO_PALETTE_LOOKUP);
                loadEntity(gChickens[chickenIndex].entityIndex, ENTITY_ASSET_STATIC_ITEM, TRUE);
                break;
            
            default:
                break;
            
        }

        setEntityCollidable(gChickens[chickenIndex].entityIndex, TRUE);
        setEntityYMovement(gChickens[chickenIndex].entityIndex, TRUE);
        setCameraTrackingEntity(gChickens[chickenIndex].entityIndex, FALSE);

        setEntityDirection(gChickens[chickenIndex].entityIndex, convertWorldDirectionToScreenDirection(gChickens[chickenIndex].direction, MAIN_MAP_INDEX));        
        setEntityCoordinates(gChickens[chickenIndex].entityIndex, gChickens[chickenIndex].coordinates.x, gChickens[chickenIndex].coordinates.y, gChickens[chickenIndex].coordinates.z);
        
        gChickens[chickenIndex].actionState = ANIMAL_ACTION_IDLE;
        gChickens[chickenIndex].flags |= CHICKEN_ENTITY_LOADED;
        
    }
    
    updateChicken(chickenIndex);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", initializeFarmAnimalEntity);

void initializeFarmAnimalEntity(u8 index) {

    if ((gFarmAnimals[index].flags & FARM_ANIMAL_ACTIVE) && (gCowFestivalEnteredCowIndex != index) && (gFarmAnimals[index].location == gBaseMapIndex)) {
        
        gFarmAnimals[index].entityIndex = index + ENTITY_FARM_ANIMAL_BASE_INDEX;
        
        switch (gFarmAnimals[index].type) {

            case BABY_COW:
                initializeAnimalEntity(gFarmAnimals[index].entityIndex, (u16*)ENTITY_BABY_COW_PALETTE, (AnimationFrameMetadata*)ENTITY_BABY_COW_ANIM_METADATA, (u32*)ENTITY_BABY_COW_SPRITESHEET_INDEX, (u32*)ENTITY_BABY_COW_TEXTURE_TO_PALETTE_LOOKUP);
                loadEntity(gFarmAnimals[index].entityIndex, ENTITY_ASSET_CALF, TRUE);
                break;
            case CALF:
                initializeAnimalEntity(gFarmAnimals[index].entityIndex, (u16*)ENTITY_CALF_PALETTE, (AnimationFrameMetadata*)ENTITY_CALF_ANIM_METADATA, (u32*)ENTITY_CALF_SPRITESHEET_INDEX, (u32*)ENTITY_CALF_TEXTURE_TO_PALETTE_LOOKUP);
                loadEntity(gFarmAnimals[index].entityIndex, ENTITY_ASSET_YOUNG_COW, TRUE);
                break;
            case ADULT_COW:
                initializeAnimalEntity(gFarmAnimals[index].entityIndex, (u16*)ENTITY_SLOTS_21_28_PALETTE, (AnimationFrameMetadata*)ENTITY_SLOTS_21_28_ANIM_METADATA, (u32*)ENTITY_SLOTS_21_28_SPRITESHEET_INDEX, (u32*)ENTITY_SLOTS_21_28_TEXTURE_TO_PALETTE_LOOKUP);
                loadEntity(gFarmAnimals[index].entityIndex, ENTITY_ASSET_COW, TRUE);
                break;
            case PREGNANT_COW:
                initializeAnimalEntity(gFarmAnimals[index].entityIndex, (u16*)ENTITY_PREGNANT_COW_PALETTE, (AnimationFrameMetadata*)ENTITY_PREGNANT_COW_ANIM_METADATA, (u32*)ENTITY_PREGNANT_COW_SPRITESHEET_INDEX, (u32*)ENTITY_PREGNANT_COW_TEXTURE_TO_PALETTE_LOOKUP);
                loadEntity(gFarmAnimals[index].entityIndex, ENTITY_ASSET_COW_INDOORS, TRUE);
                break;
            case BABY_SHEEP:
                initializeAnimalEntity(gFarmAnimals[index].entityIndex, (u16*)ENTITY_BABY_SHEEP_PALETTE, (AnimationFrameMetadata*)ENTITY_BABY_SHEEP_ANIM_METADATA, (u32*)ENTITY_BABY_SHEEP_SPRITESHEET_INDEX, (u32*)ENTITY_BABY_SHEEP_TEXTURE_TO_PALETTE_LOOKUP);
                loadEntity(gFarmAnimals[index].entityIndex, ENTITY_ASSET_LAMB, TRUE);
                break;
            case ADULT_SHEEP:
            case SHEARED_SHEEP:
                initializeAnimalEntity(gFarmAnimals[index].entityIndex, (u16*)ENTITY_ADULT_SHEEP_PALETTE, (AnimationFrameMetadata*)ENTITY_ADULT_SHEEP_ANIM_METADATA, (u32*)ENTITY_ADULT_SHEEP_SPRITESHEET_INDEX, (u32*)ENTITY_ADULT_SHEEP_TEXTURE_TO_PALETTE_LOOKUP);
                loadEntity(gFarmAnimals[index].entityIndex, ENTITY_ASSET_SHEEP, TRUE);
                break;

        }

        if (gFarmAnimals[index].location == BARN) {
            setFarmAnimalLocation(index);
        }
        
        setEntityCollidable(gFarmAnimals[index].entityIndex, TRUE);
        setEntityYMovement(gFarmAnimals[index].entityIndex, TRUE);
        setCameraTrackingEntity(gFarmAnimals[index].entityIndex, FALSE);

        setEntityDirection(gFarmAnimals[index].entityIndex, convertWorldDirectionToScreenDirection(gFarmAnimals[index].direction, MAIN_MAP_INDEX));
        setEntityCoordinates(gFarmAnimals[index].entityIndex, gFarmAnimals[index].coordinates.x, gFarmAnimals[index].coordinates.y, gFarmAnimals[index].coordinates.z);
    
        setEntityHandlesMultipleCollisions(gFarmAnimals[index].entityIndex, FALSE);
    
        gFarmAnimals[index].flags |= FARM_ANIMAL_ENTITY_LOADED;
        gFarmAnimals[index].flags &= ~(FARM_ANIMAL_APPROACHING | FARM_ANIMAL_LINGERING);
        
        if ((gWeather == SUNNY) || !(getLevelFlags(gFarmAnimals[index].location) & LEVEL_OUTDOORS)) {
            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
        } else {
            gFarmAnimals[index].actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;
        }
    
    }
    
    updateFarmAnimal(index);

}

//INCLUDE_ASM("asm/nonmatchings/game/animals", initializeHorseEntity);

void initializeHorseEntity(void) {

    if ((horseInfo.flags & HORSE_ACTIVE) && (horseInfo.location == gBaseMapIndex) && !(horseInfo.flags & HORSE_BEING_RODE)) {
        
        horseInfo.entityIndex = ENTITY_HORSE;
        
        switch (horseInfo.grown) {                      
            case FALSE:
                loadEntity(ENTITY_HORSE, ENTITY_ASSET_HORSE_PONY, TRUE);
                break;
            case TRUE:
                loadEntity(ENTITY_HORSE, ENTITY_ASSET_HORSE_GROWN, TRUE);
                break;
        }
        
        setEntityCollidable(horseInfo.entityIndex, TRUE);
        setEntityYMovement(horseInfo.entityIndex, TRUE);
        setCameraTrackingEntity(horseInfo.entityIndex, FALSE);
        
        setEntityDirection(horseInfo.entityIndex, convertWorldDirectionToScreenDirection(horseInfo.direction, MAIN_MAP_INDEX));
        setEntityCoordinates(horseInfo.entityIndex, horseInfo.coordinates.x, horseInfo.coordinates.y, horseInfo.coordinates.z);
        
        horseInfo.actionState = ANIMAL_ACTION_IDLE;
        horseInfo.flags |= HORSE_ENTITY_LOADED;

    }
    
    updateHorse();

}

//INCLUDE_ASM("asm/nonmatchings/game/animals", initializeMiscAnimalEntity);

void initializeMiscAnimalEntity(u8 index, u8 actionState) {

    if ((gMiscAnimals[index].flags & MISC_ANIMAL_ACTIVE) && (index < MAX_MISC_ANIMALS)) {
        
        // initialize entity objects if needed
        switch (gMiscAnimals[index].animalType) {

            case MISC_ANIMAL_PLAYER_DOG:
                initializeAnimalEntity(gMiscAnimals[index].entityIndex, (u16*)ENTITY_SLOTS_1_20_PALETTE, (AnimationFrameMetadata*)ENTITY_SLOTS_1_20_ANIM_METADATA, (u32*)ENTITY_SLOTS_1_20_SPRITESHEET_INDEX, (u32*)ENTITY_SLOTS_1_20_TEXTURE_TO_PALETTE_LOOKUP);
                setEntityPaletteIndex(gMiscAnimals[index].entityIndex, 2);
                break;

            case MISC_ANIMAL_COW:
                initializeAnimalEntity(gMiscAnimals[index].entityIndex, (u16*)ENTITY_SLOTS_21_28_PALETTE, (AnimationFrameMetadata*)ENTITY_SLOTS_21_28_ANIM_METADATA, (u32*)ENTITY_SLOTS_21_28_SPRITESHEET_INDEX, (u32*)ENTITY_SLOTS_21_28_TEXTURE_TO_PALETTE_LOOKUP);
                break;

            default:

                switch (index) {

                    case 0:
                        initializeAnimalEntity(gMiscAnimals[index].entityIndex, (u16*)ENTITY_SLOT_14_PALETTE, (AnimationFrameMetadata*)ENTITY_SLOT_14_ANIM_METADATA, (u32*)ENTITY_SLOT_14_SPRITESHEET_INDEX, (u32*)ENTITY_SLOT_14_TEXTURE_TO_PALETTE_LOOKUP);
                        break;
                    case 1:
                        initializeAnimalEntity(gMiscAnimals[index].entityIndex, (u16*)ENTITY_SLOT_15_PALETTE, (AnimationFrameMetadata*)ENTITY_SLOT_15_ANIM_METADATA, (u32*)ENTITY_SLOT_15_SPRITESHEET_INDEX, (u32*)ENTITY_SLOT_15_TEXTURE_TO_PALETTE_LOOKUP);
                        break;
                    case 2:
                        initializeAnimalEntity(gMiscAnimals[index].entityIndex, (u16*)ENTITY_SLOT_16_PALETTE, (AnimationFrameMetadata*)ENTITY_SLOT_16_ANIM_METADATA, (u32*)ENTITY_SLOT_16_SPRITESHEET_INDEX, (u32*)ENTITY_SLOT_16_TEXTURE_TO_PALETTE_LOOKUP);
                        break;
                    case 3:
                        initializeAnimalEntity(gMiscAnimals[index].entityIndex, (u16*)ENTITY_SLOT_17_PALETTE, (AnimationFrameMetadata*)ENTITY_SLOT_17_ANIM_METADATA, (u32*)ENTITY_SLOT_17_SPRITESHEET_INDEX, (u32*)ENTITY_SLOT_17_TEXTURE_TO_PALETTE_LOOKUP);
                        break;
                    case 4:
                        initializeAnimalEntity(gMiscAnimals[index].entityIndex, (u16*)ENTITY_SLOT_18_PALETTE, (AnimationFrameMetadata*)ENTITY_SLOT_18_ANIM_METADATA, (u32*)ENTITY_SLOT_18_SPRITESHEET_INDEX, (u32*)ENTITY_SLOT_18_TEXTURE_TO_PALETTE_LOOKUP);
                        break;

                }

                // set different palette for horse 2
                if (gMiscAnimals[index].animalType == MISC_ANIMAL_HORSE_2) {
                    setEntityPaletteIndex(gMiscAnimals[index].entityIndex, 0);
                }

                break;

        }
        
        switch (gMiscAnimals[index].animalType) {

            case MISC_ANIMAL_PLAYER_DOG:
                loadEntity(gMiscAnimals[index].entityIndex, ENTITY_ASSET_PLAYER_DOG, TRUE);
                break;
            case MISC_ANIMAL_NPC_DOG:
                loadEntity(gMiscAnimals[index].entityIndex, ENTITY_ASSET_DOG_VILLAGE, TRUE);
                break;
            case MISC_ANIMAL_CAT:
                loadEntity(gMiscAnimals[index].entityIndex, ENTITY_ASSET_CAT, TRUE);
                break;
            case MISC_ANIMAL_HORSE:
            case MISC_ANIMAL_HORSE_2:
                loadEntity(gMiscAnimals[index].entityIndex, ENTITY_ASSET_HORSE_UNBRIDLED, TRUE);
                break;
            case MISC_ANIMAL_SHEEP:
                loadEntity(gMiscAnimals[index].entityIndex, ENTITY_ASSET_SHEEP, TRUE);
                break;
            case MISC_ANIMAL_COW:
                loadEntity(gMiscAnimals[index].entityIndex, ENTITY_ASSET_COW, TRUE);
                break;
            case MISC_ANIMAL_FOX:
                loadEntity(gMiscAnimals[index].entityIndex, ENTITY_ASSET_FOX, TRUE);
                break;
            case MISC_ANIMAL_BUNNY:
                loadEntity(gMiscAnimals[index].entityIndex, ENTITY_ASSET_BUNNY, TRUE);
                break;
            case MISC_ANIMAL_SQUIRREL:
                loadEntity(gMiscAnimals[index].entityIndex, ENTITY_ASSET_SQUIRREL, TRUE);
                break;
            case MISC_ANIMAL_MONKEY:
                loadEntity(gMiscAnimals[index].entityIndex, ENTITY_ASSET_MONKEY, TRUE);
                break;
            case MISC_ANIMAL_SPARROW:
                loadEntity(gMiscAnimals[index].entityIndex, ENTITY_ASSET_BIRD, TRUE);
                setEntityPaletteIndex(gMiscAnimals[index].entityIndex, 0);
                break;
            case MISC_ANIMAL_BIRD:
                loadEntity(gMiscAnimals[index].entityIndex, ENTITY_ASSET_BIRD, TRUE);
                break;
            case MISC_ANIMAL_CRAB:
                loadEntity(gMiscAnimals[index].entityIndex, ENTITY_ASSET_CRAB, TRUE);
                break;
            case MISC_ANIMAL_SNAKE:
                loadEntity(gMiscAnimals[index].entityIndex, ENTITY_ASSET_SNAKE, TRUE);
                break;
            case MISC_ANIMAL_WHITE_BUTTERFLY:
                loadEntity(gMiscAnimals[index].entityIndex, ENTITY_ASSET_WHITE_BUTTERFLY, TRUE);
                break;
            case MISC_ANIMAL_LADYBUG:
                loadEntity(gMiscAnimals[index].entityIndex, ENTITY_ASSET_LADYBUG, TRUE);
                break;
            case MISC_ANIMAL_CICADA:
                loadEntity(gMiscAnimals[index].entityIndex, ENTITY_ASSET_CICADA, TRUE);
                break;
            case MISC_ANIMAL_HORNED_BEETLE:
                loadEntity(gMiscAnimals[index].entityIndex, ENTITY_ASSET_HORNED_BEETLE, TRUE);
                break;
            case MISC_ANIMAL_STAG_BEETLE:
                loadEntity(gMiscAnimals[index].entityIndex, ENTITY_ASSET_STAG_BEETLE, TRUE);
                break;
            case MISC_ANIMAL_DRAGONFLY:
                loadEntity(gMiscAnimals[index].entityIndex, ENTITY_ASSET_DRAGONFLY, TRUE);
                break;
            case MISC_ANIMAL_CRICKET:
                loadEntity(gMiscAnimals[index].entityIndex, ENTITY_ASSET_BELL_RING_CRICKET, TRUE);
                break;
        }

        setEntityCollidable(gMiscAnimals[index].entityIndex, TRUE);
        setEntityYMovement(gMiscAnimals[index].entityIndex, TRUE);
        setCameraTrackingEntity(gMiscAnimals[index].entityIndex, FALSE);
        
        setEntityDirection(gMiscAnimals[index].entityIndex, convertWorldDirectionToScreenDirection(gMiscAnimals[index].direction, MAIN_MAP_INDEX));
        setEntityCoordinates(gMiscAnimals[index].entityIndex, gMiscAnimals[index].coordinates.x, gMiscAnimals[index].coordinates.y, gMiscAnimals[index].coordinates.z);
        setEntityHandlesMultipleCollisions(gMiscAnimals[index].entityIndex, FALSE);
        
        gMiscAnimals[index].actionState = actionState;
        gMiscAnimals[index].flags |= MISC_ANIMAL_ENTITY_LOADED;
    
    }
    
    updateMiscAnimal(index);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateDog);

void updateDog(void) {

    Vec3f movementVector;

    if ((dogInfo.flags & DOG_ACTIVE) && (dogInfo.flags & DOG_ENTITY_LOADED)) {
        
        if (checkEntityAnimationStateChanged(dogInfo.entityIndex) || dogInfo.flags & DOG_COLLISION_WITH_PLAYER) {

            if (dogInfo.stateTimer == 0) {
                updateDogActionState();
            } else {
                dogInfo.stateTimer--;
            }
            
            dogInfo.flags &= ~DOG_COLLISION_WITH_PLAYER;
            
        }
        
        setEntityDirection(dogInfo.entityIndex, convertWorldDirectionToScreenDirection(dogInfo.direction, MAIN_MAP_INDEX));
        movementVector = getMovementVectorFromDirection(dogInfo.speed, dogInfo.direction, 0.0f);
        setEntityMovementVector(dogInfo.entityIndex, movementVector.x, movementVector.y, movementVector.z, dogInfo.speed);

    } 
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateDogActionState);

void updateDogActionState(void) {

    u16 randomValue;
    
    switch (dogInfo.actionState) {

        case ANIMAL_ACTION_IDLE:
            
            dogInfo.speed = 0;
            dogInfo.stateTimer = 10;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_STANDING_1_DIRECTIONAL);
            
            if (dogInfo.flags & DOG_FOLLOWING) {
                
                dogInfo.direction = calculateAnimalDirectionToPlayer(entities[dogInfo.entityIndex].coordinates.x, entities[dogInfo.entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);
                dogInfo.actionState = DOG_ACTION_RUNNING;
                
            } else {

                if (getRandomNumberInRange(0, 60) < 40) {
                    dogInfo.actionState = ANIMAL_ACTION_IDLE;
                } else {
    
                    randomValue = getRandomNumberInRange(0, 20);
                    
                    if (randomValue < 7) {
                        dogInfo.direction = randomValue;
                    }
                    
                    randomValue = getRandomNumberInRange(0, 10);
    
                    if (randomValue == 0) {
                        dogInfo.actionState = ANIMAL_ACTION_WALKING;
                    }
                    if (randomValue == 1) {
                        dogInfo.actionState = DOG_ACTION_SITTING_DOWN;
                    }
                    if (randomValue == 2) {
                        dogInfo.actionState = DOG_ACTION_STANDING_2;
                    }
                    if (randomValue == 3) {
                        dogInfo.actionState = DOG_ACTION_RUNNING;
                    }
                    if (randomValue == 4) {
                        dogInfo.actionState = DOG_ACTION_BARKING_1;
                    }
                    if (randomValue == 5) {
                        dogInfo.actionState = DOG_ACTION_EATING;
                    }
                    if (randomValue == 6) {
                        dogInfo.actionState = DOG_ACTION_SNIFFING;
                    }
                    if (randomValue == 7) {
                        dogInfo.actionState = DOG_ACTION_URINATING;
                    }
                    if (randomValue == 8) {
                        dogInfo.actionState = DOG_ACTION_DIGGING;
                    }
                    if (randomValue == 9) {
                        dogInfo.actionState = DOG_ACTION_LOOKING;
                    }
                    if (randomValue == 10) {
                        dogInfo.actionState = DOG_ACTION_BARKING_2;
                    }
                    
                }
                    
            } 

            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;

        case ANIMAL_ACTION_WALKING:
    
            dogInfo.speed = 1;
            dogInfo.stateTimer = 10;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_WALKING_DIRECTIONAL);
            
            randomValue = getRandomNumberInRange(0, 19);
            
            if (randomValue < 10) {
                dogInfo.actionState = ANIMAL_ACTION_WALKING;
            } else if (randomValue >= 15) {
                dogInfo.actionState = DOG_ACTION_RUNNING;
            } else {
                dogInfo.actionState = ANIMAL_ACTION_IDLE;
            }

            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;

        case DOG_ACTION_SITTING_DOWN:

            dogInfo.speed = 0;
            dogInfo.stateTimer = 0;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_SITTING_2_DIRECTIONAL);
            dogInfo.actionState = DOG_ACTION_SITTING;
            
            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;

        case DOG_ACTION_STANDING_2:

            dogInfo.speed = 0;
            dogInfo.stateTimer = 10;
            dogInfo.unk_1B = 0;

            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_STANDING_2_DIRECTIONAL);
    
            randomValue = getRandomNumberInRange(0, 20);
            
            if (randomValue < 10) {
                
                dogInfo.actionState = DOG_ACTION_STANDING_2;
                
            } else {

                if (9 < randomValue && randomValue < 12) {
                    dogInfo.actionState = ANIMAL_ACTION_IDLE;
                }

                if (11 < randomValue && randomValue < 14) {
                    dogInfo.actionState = DOG_ACTION_SITTING_BRIEFLY;
                }

                if (13 < randomValue && randomValue < 16) {
                    dogInfo.actionState = DOG_ACTION_ON_BELLY;
                }
                
                if (15 < randomValue && randomValue < 18) {
                    dogInfo.actionState = DOG_ACTION_EAR_FLAPPING;
                }
                
                if (17 < randomValue && randomValue < 20) {
                    dogInfo.actionState = DOG_ACTION_SITTING_SNIFFING;
                }
               
            }
            
            dogInfo.flags |= DOG_STATE_CHANGED;

            break;
        
        case DOG_ACTION_RUNNING:
            
            dogInfo.speed = 2;
            dogInfo.stateTimer = 0;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_RUNNING_DIRECTIONAL);
            
            if (dogInfo.flags & DOG_FOLLOWING) {
                
                dogInfo.direction = calculateAnimalDirectionToPlayer(entities[dogInfo.entityIndex].coordinates.x, entities[dogInfo.entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);
                
                if (!(getRandomNumberInRange(0, 20))) {
                    dogInfo.flags &= ~DOG_FOLLOWING;
                }
                
            } else {

                randomValue = getRandomNumberInRange(0, 19);

                if (randomValue < 10) {
                    
                    dogInfo.actionState = DOG_ACTION_RUNNING;
                    
                } else {
    
                    if (9 < randomValue && randomValue < 13) {
                        dogInfo.actionState = ANIMAL_ACTION_IDLE;
                    }
    
                    if (12 < randomValue && randomValue < 16) {
                        dogInfo.actionState = ANIMAL_ACTION_WALKING;
                    }
    
                    if (15 < randomValue && randomValue < 19) {
                        dogInfo.actionState = DOG_ACTION_JUMPING_1;
                    }
                   
                }
            
            }
            
            dogInfo.flags |= DOG_STATE_CHANGED;

            break;

        case DOG_ACTION_BARKING_1:
            
            dogInfo.speed = 0;
            dogInfo.stateTimer = 0;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_BARKING_1_DIRECTIONAL);
            
            if (!getRandomNumberInRange(0, 2)) {
                dogInfo.actionState = DOG_ACTION_BARKING_1;
            } else {
                dogInfo.actionState = DOG_ACTION_STANDING_2;
            }
    
            dogInfo.flags |= DOG_STATE_CHANGED;

            break;


        case DOG_ACTION_EATING:

            dogInfo.speed = 0;
            dogInfo.stateTimer = 0;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_EATING_DIRECTIONAL);
            
            if (!getRandomNumberInRange(0, 2)) {
                dogInfo.actionState = DOG_ACTION_EATING;
            } else {
                dogInfo.actionState = ANIMAL_ACTION_IDLE;
            }
    
            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;

        case DOG_ACTION_SNIFFING:

            dogInfo.speed = 0;
            dogInfo.stateTimer = 0;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_SNIFFING_DIRECTIONAL);
            
            if (!getRandomNumberInRange(0, 2)) {
                dogInfo.actionState = DOG_ACTION_SNIFFING;
            } else {
                dogInfo.actionState = ANIMAL_ACTION_IDLE;
            }
    
            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;
        
        case DOG_ACTION_URINATING:

            dogInfo.speed = 0;
            dogInfo.stateTimer = 0;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_URINATING_DIRECTIONAL);
            
            if (getRandomNumberInRange(0, 2)) {
                dogInfo.actionState = ANIMAL_ACTION_IDLE;
            } else {
                dogInfo.actionState = DOG_ACTION_URINATING;
            }
    
            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;
        
        // unimplemented/cut
        case 9:
            
            dogInfo.speed = 0;
            dogInfo.stateTimer = 0;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_184_DIRECTIONAL);
            
            dogInfo.actionState = 26;
            
            break;
        
        case DOG_ACTION_DIGGING:
            
            dogInfo.speed = 0;
            dogInfo.stateTimer = 10;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_DIGGING_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                dogInfo.actionState = DOG_ACTION_DIGGING;
            } else {
                dogInfo.actionState = ANIMAL_ACTION_IDLE;
            }

            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;
                
        case DOG_ACTION_SITTING_BRIEFLY:
            
            dogInfo.speed = 0;
            dogInfo.stateTimer = 10;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_SITTING_1_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                dogInfo.actionState = DOG_ACTION_SITTING_BRIEFLY;
            } else {
                dogInfo.actionState = DOG_ACTION_STANDING_2;
            }

            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;
                        
        case DOG_ACTION_ON_BELLY:
            
            dogInfo.speed = 0;
            dogInfo.stateTimer = 10;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_ON_BELLY_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                dogInfo.actionState = DOG_ACTION_ON_BELLY;
            } else {
                dogInfo.actionState = DOG_ACTION_STANDING_2;
            }

            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;
                        
        case DOG_ACTION_EAR_FLAPPING:
            
            dogInfo.speed = 0;
            dogInfo.stateTimer = 0;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_EAR_FLAPPING_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                dogInfo.actionState = DOG_ACTION_EAR_FLAPPING;
            } else {
                dogInfo.actionState = DOG_ACTION_STANDING_2;
            }

            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;
                        
        case DOG_ACTION_SITTING_SNIFFING:
            
            dogInfo.speed = 0;
            dogInfo.stateTimer = 0;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_SITTING_SNIFFING_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                dogInfo.actionState = DOG_ACTION_SITTING_SNIFFING;
            } else {
                dogInfo.actionState = DOG_ACTION_STANDING_2;
            }

            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;

        case DOG_ACTION_SITTING:
            
            dogInfo.speed = 0;
            dogInfo.stateTimer = 10;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_SITTING_1_DIRECTIONAL);

            randomValue = getRandomNumberInRange(0, 14);

            if (randomValue < 10) {
                dogInfo.actionState = DOG_ACTION_SITTING;
            }
            if (randomValue == 10) {
                dogInfo.actionState = DOG_ACTION_STANDING_UP;
            }
            if (randomValue == 11) {
                dogInfo.actionState = DOG_ACTION_SITTING_HAPPY;
            }
            if (randomValue == 12) {
                dogInfo.actionState = DOG_ACTION_SLEEPING;
            }
            if (randomValue == 13) {
                dogInfo.actionState = DOG_ACTION_SCRATCHING;
            }
            if (randomValue == 14) {
                dogInfo.actionState = DOG_ACTION_SITTING_LOOKING;
            }

            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;
                        
        case DOG_ACTION_SITTING_HAPPY:
            
            dogInfo.speed = 0;
            dogInfo.stateTimer = 0;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_SITTING_HAPPY_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                dogInfo.actionState = DOG_ACTION_SITTING_HAPPY;
            } else {
                dogInfo.actionState = DOG_ACTION_SITTING;
            }

            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;
                        
        case DOG_ACTION_SLEEPING:
            
            dogInfo.speed = 0;
            dogInfo.stateTimer = 0;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_SLEEPING_2_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                dogInfo.actionState = DOG_ACTION_SLEEPING;
            } else {
                dogInfo.actionState = DOG_ACTION_SITTING;
            }

            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;

        case DOG_ACTION_SCRATCHING:
            
            dogInfo.speed = 0;
            dogInfo.stateTimer = 0;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_SCRATCHING_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                dogInfo.actionState = DOG_ACTION_SCRATCHING;
            } else {
                dogInfo.actionState = DOG_ACTION_SITTING;
            }

            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;

        
        case DOG_ACTION_SITTING_LOOKING:
            
            dogInfo.speed = 0;
            dogInfo.stateTimer = 10;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_SITTING_LOOKING_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                dogInfo.actionState = DOG_ACTION_SITTING_LOOKING;
            } else {
                dogInfo.actionState = DOG_ACTION_SITTING;
            }

            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;

        case DOG_ACTION_JUMPING_1:
            
            dogInfo.speed = 1;
            dogInfo.stateTimer = 0;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_JUMPING_1_DIRECTIONAL);
            
            dogInfo.actionState = DOG_ACTION_JUMPING_2;
            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;        
        
        case DOG_ACTION_JUMPING_2:
            
            dogInfo.speed = 2;
            dogInfo.stateTimer = 0;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_JUMPING_2_DIRECTIONAL);
            
            dogInfo.actionState = DOG_ACTION_RUNNING_2;
            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;     
        
        case DOG_ACTION_RUNNING_2:
            
            dogInfo.speed = 1;
            dogInfo.stateTimer = 0;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_RUNNING_2_DIRECTIONAL);
            
            dogInfo.actionState = ANIMAL_ACTION_IDLE;
            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;     
                                
        case DOG_ACTION_LOOKING:
            
            dogInfo.speed = 0;
            dogInfo.stateTimer = 0;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_LOOKING_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                dogInfo.actionState = DOG_ACTION_LOOKING;
            } else {
                dogInfo.actionState = ANIMAL_ACTION_IDLE;
            }

            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;
                                
        case DOG_ACTION_BARKING_2:
            
            dogInfo.speed = 0;
            dogInfo.stateTimer = 0;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_BARKING_2_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                dogInfo.actionState = DOG_ACTION_BARKING_2;
            } else {
                dogInfo.actionState = ANIMAL_ACTION_IDLE;
            }

            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;

        // unimplemented/cut
        case 26:
            
            dogInfo.speed = 0;
            dogInfo.stateTimer = 0;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_192_DIRECTIONAL);
            
            dogInfo.actionState = ANIMAL_ACTION_IDLE;
            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;     
        
        case DOG_ACTION_STANDING_UP:
            
            dogInfo.speed = 0;
            dogInfo.stateTimer = 0;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_SITTING_2_DIRECTIONAL);
            
            dogInfo.actionState = ANIMAL_ACTION_IDLE;
            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;     
        
        case DOG_ACTION_COLLISION:
            
            dogInfo.speed = 0;
            dogInfo.stateTimer = 0;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_STANDING_1_DIRECTIONAL);
            
            dogInfo.flags |= DOG_STATE_CHANGED;
            
            break;     

        case DOG_ACTION_HIT:
            dogInfo.speed = 0;
            dogInfo.stateTimer = 0;
            dogInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(dogInfo.entityIndex, DOG_ANIMATION_BARKING_2_DIRECTIONAL);
            
            dogInfo.actionState = ANIMAL_ACTION_IDLE;
            dogInfo.flags |= DOG_STATE_CHANGED;
            
            playSfx(DOG_HIT_SFX);
            
            break;
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateChicken);

void updateChicken(u8 index) {
    
    Vec3f movementVector;

    if (gChickens[index].flags & CHICKEN_ACTIVE && gChickens[index].flags & CHICKEN_ENTITY_LOADED) {
    
        if ((checkEntityAnimationStateChanged(gChickens[index].entityIndex) || gChickens[index].flags & CHICKEN_COLLISION_WITH_PLAYER)) {
    
            switch(gChickens[index].type) {
    
                case ADULT_CHICKEN:
    
                    switch(gChickens[index].condition) {
                        case CHICKEN_NORMAL:
                            updateAdultChickenNormal(index);
                            break;
                        case CHICKEN_STARVED:
                            updateAdultChickenStarved(index);
                            break;
                    }
        
                    break;
    
                case CHICK:
                    updateChick(index);
                    break;
        
                case CHICKEN_EGG:
                    updateChickenEgg(index);
                    break;
    
                }

            gChickens[index].flags &= ~CHICKEN_COLLISION_WITH_PLAYER;
    
        }

        setEntityDirection(gChickens[index].entityIndex, convertWorldDirectionToScreenDirection(gChickens[index].direction, MAIN_MAP_INDEX));
        
        movementVector = getMovementVectorFromDirection(gChickens[index].speed, gChickens[index].direction, 0);
        setEntityMovementVector(gChickens[index].entityIndex, movementVector.x, movementVector.y, movementVector.z, gChickens[index].speed);
    
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateAdultChickenNormal);

void updateAdultChickenNormal(u8 index) {

    u16 randomValue;

    switch (gChickens[index].actionState) {
        
        case ANIMAL_ACTION_IDLE:
            
            gChickens[index].speed = 0;
            gChickens[index].stateTimer = 0;
            gChickens[index].unk_1B = 0;

            setEntityDirectionalAnimation(gChickens[index].entityIndex, 0);

            if (getRandomNumberInRange(0, 100) < 40) {
                gChickens[index].actionState = ANIMAL_ACTION_IDLE;
            } else {

                randomValue = getRandomNumberInRange(0, 10);
                
                if (randomValue < 7) {
                    gChickens[index].direction = randomValue;
                }
                
                randomValue = getRandomNumberInRange(0, 60);
                
                if (randomValue < 20) {
                    gChickens[index].actionState = ANIMAL_ACTION_WALKING;
                }
                if (19 < randomValue && randomValue < 40) {
                    gChickens[index].actionState = 2;
                }
                if (39 < randomValue && randomValue < 60) {
                    gChickens[index].actionState = 3;
                }
            
            }

            gChickens[index].flags |= CHICKEN_STATE_CHANGED;
            
            break;
            
        case ANIMAL_ACTION_WALKING:
            gChickens[index].speed  = 1;
            gChickens[index].stateTimer = 0;
            gChickens[index].unk_1B = 0;
            
            setEntityDirectionalAnimation(gChickens[index].entityIndex, 8);
            
            if (getRandomNumberInRange(0, 20) < 10) {
                gChickens[index].actionState = ANIMAL_ACTION_WALKING;
            } else {
                gChickens[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gChickens[index].flags |= CHICKEN_STATE_CHANGED;
            playSfx(CHICKEN_CLUCK);
            
            break;

        case 2:
            gChickens[index].speed = 0;
            gChickens[index].stateTimer = 0;
            gChickens[index].unk_1B = 0;
            
            setEntityDirectionalAnimation(gChickens[index].entityIndex, 16);

            gChickens[index].actionState = ANIMAL_ACTION_IDLE;
            gChickens[index].flags |= CHICKEN_STATE_CHANGED;
            
            break;

        case 3:

            gChickens[index].speed = 0;
            gChickens[index].stateTimer = 0;
            gChickens[index].unk_1B = 0;

            setEntityDirectionalAnimation(gChickens[index].entityIndex, 32);
        
            if (getRandomNumberInRange(0,19) < 10) {
                gChickens[index].actionState = ANIMAL_ACTION_IDLE;      
            } else {
                gChickens[index].actionState = 4;
            }

            gChickens[index].flags |= CHICKEN_STATE_CHANGED;
            
            break;

        case 4:
            gChickens[index].speed = 0;
            gChickens[index].stateTimer = 0;
            gChickens[index].unk_1B = 0;

            setEntityDirectionalAnimation(gChickens[index].entityIndex, 24);
            
            if (getRandomNumberInRange(0, 19) < 10) {
                gChickens[index].actionState = 4;
            } else {
                gChickens[index].actionState = 3;
            }
        
            gChickens[index].flags |= CHICKEN_STATE_CHANGED;
            
            break;
        
        case CHICKEN_ACTION_COLLISION:
            gChickens[index].speed = 0;
            gChickens[index].stateTimer = 0;
            gChickens[index].unk_1B = 0;

            setEntityDirectionalAnimation(gChickens[index].entityIndex, 0);
            
            gChickens[index].flags |= CHICKEN_STATE_CHANGED;

            break;

        case CHICKEN_ACTION_HIT:
            gChickens[index].speed = 0;
            gChickens[index].stateTimer = 0;
            gChickens[index].unk_1B = 0;

            setEntityDirectionalAnimation(gChickens[index].entityIndex, 48);
            
            gChickens[index].actionState = ANIMAL_ACTION_IDLE;
            gChickens[index].flags |= CHICKEN_STATE_CHANGED;
            
            playSfx(CHICKEN_HIT_SFX);
            
            break;
        
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateAdultChickenStarved);

void updateAdultChickenStarved(u8 chickenIndex) {

    u16 randomValue;
    
    gChickens[chickenIndex].speed = 0;
    gChickens[chickenIndex].stateTimer = 0;
    gChickens[chickenIndex].unk_1B = 0;

    setEntityDirectionalAnimation(gChickens[chickenIndex].entityIndex, 40);

    randomValue = getRandomNumberInRange(0, 1000);
    
    if (randomValue < 7) {
        gChickens[chickenIndex].direction = randomValue;
    }
    
    gChickens[chickenIndex].actionState = ANIMAL_ACTION_IDLE;
    gChickens[chickenIndex].flags |= CHICKEN_STATE_CHANGED;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateChick);

void updateChick(u8 index) {

    u16 randomValue ;

    switch (gChickens[index].actionState) {

        case ANIMAL_ACTION_IDLE:
            gChickens[index].speed = 0;
            gChickens[index].stateTimer = 0;
            gChickens[index].unk_1B = 0;

            setEntityDirectionalAnimation(gChickens[index].entityIndex, 0);

            if (getRandomNumberInRange(0, 100) < 40) {
                gChickens[index].actionState = ANIMAL_ACTION_IDLE;
            } else {
                
                randomValue = getRandomNumberInRange(0, 10);
                
                if (randomValue  < 7) {
                    gChickens[index].direction = randomValue;
                }
                
                randomValue = getRandomNumberInRange(0, 40);

                if (randomValue  < 20) {
                    gChickens[index].actionState = ANIMAL_ACTION_WALKING;
                }
                if (19 < randomValue  && randomValue  < 40) {
                    gChickens[index].actionState = 2;
                }
            }
            
            gChickens[index].flags |= CHICKEN_STATE_CHANGED;

            break;

        case ANIMAL_ACTION_WALKING:
            gChickens[index].speed = 1;
            gChickens[index].stateTimer = 0;
            gChickens[index].unk_1B = 0;
            
            setEntityDirectionalAnimation(gChickens[index].entityIndex, 8);
            
            if (getRandomNumberInRange(0, 20) < 10) {
                gChickens[index].actionState = ANIMAL_ACTION_WALKING;
            } else {
                gChickens[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gChickens[index].flags |= CHICKEN_STATE_CHANGED;
            
            playSfx(BIRD_CHIRP);
            
            break;

        case 2:
            gChickens[index].speed = 0;
            gChickens[index].stateTimer = 0;
            gChickens[index].unk_1B = 0;
        
            setEntityDirectionalAnimation(gChickens[index].entityIndex, 16);
        
            gChickens[index].actionState = ANIMAL_ACTION_IDLE;
            gChickens[index].flags |= CHICKEN_STATE_CHANGED;
        
            break;

        case CHICKEN_ACTION_COLLISION:
            gChickens[index].speed = 0;
            gChickens[index].stateTimer = 0;
            gChickens[index].unk_1B = 0;
            
            setEntityDirectionalAnimation(gChickens[index].entityIndex, 0);

            gChickens[index].flags |= CHICKEN_STATE_CHANGED;
        
            break;
        
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateChickenEgg);

void updateChickenEgg(u8 chickenIndex) {

    switch (gChickens[chickenIndex].actionState) {

        case ANIMAL_ACTION_IDLE:
        case CHICKEN_ACTION_COLLISION:
            gChickens[chickenIndex].speed = 0;
            gChickens[chickenIndex].stateTimer = 0;
            gChickens[chickenIndex].unk_1B = 0;
            setEntityAnimation(gChickens[chickenIndex].entityIndex, 19);
            gChickens[chickenIndex].flags |= CHICKEN_STATE_CHANGED;
            
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateFarmAnimal);

void updateFarmAnimal(u8 index) {

    Vec3f movementVector;
    u8 levelInteractionIndex;

    if ((gFarmAnimals[index].flags & FARM_ANIMAL_ACTIVE) && (gFarmAnimals[index].flags & FARM_ANIMAL_ENTITY_LOADED)) {

        if ((checkEntityAnimationStateChanged(gFarmAnimals[index].entityIndex)) || (gFarmAnimals[index].flags & FARM_ANIMAL_COLLISION_WITH_PLAYER)) {
            
            if (entities[gFarmAnimals[index].entityIndex].proximityEntityIndex == ENTITY_PLAYER) {

                if (!(gFarmAnimals[index].flags & FARM_ANIMAL_FOLLOWING)) {

                    gFarmAnimals[index].direction = gPlayer.direction;
                    gFarmAnimals[index].actionState = 1;

                    gFarmAnimals[index].flags &= ~(FARM_ANIMAL_APPROACHING);
                    gFarmAnimals[index].flags |= (FARM_ANIMAL_LINGERING | FARM_ANIMAL_FOLLOWING);

                }

            }
            
            switch (gFarmAnimals[index].type) {

                case BABY_COW:
                    updateBabyCow(index);
                    break;

                case CALF:
                    updateCalf(index);
                    break;

                case ADULT_COW:

                    switch(gFarmAnimals[index].condition) {

                        case COW_NORMAL:
                            updateAdultCowNormal(index);
                            break;

                        case COW_HAPPY:
                            updateAdultCowHappy(index);
                            break;

                        case COW_MAD:
                            updateAdultCowMad(index);
                            break;

                        case COW_SICK:
                            updateAdultCowSick(index);
                            break;

                    }
                    
                    break;

                case PREGNANT_COW:
                    updatePregnantCow(index);
                    break;

                case BABY_SHEEP:
                    updateBabySheep(index);
                    break;

                case ADULT_SHEEP:

                    switch(gFarmAnimals[index].condition) {

                        case SHEEP_NORMAL:
                            updateAdultSheepNormal(index);
                            break;

                        case SHEEP_SICK:
                            updateAdultSheepSick(index);
                            break;

                    }
    
                    break;

                case SHEARED_SHEEP:

                    switch(gFarmAnimals[index].condition) {

                        case SHEEP_NORMAL:
                            updateShearedSheepNormal(index);
                            break;

                        case SHEEP_SICK:
                            updateShearedSheepSick(index);
                            break;

                    }
    
                    break;

                }

            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_FOLLOWING | FARM_ANIMAL_COLLISION_WITH_PLAYER);

        }
       
        setEntityDirection(gFarmAnimals[index].entityIndex, convertWorldDirectionToScreenDirection(gFarmAnimals[index].direction, MAIN_MAP_INDEX));
        
        movementVector = getMovementVectorFromDirection(gFarmAnimals[index].speed, gFarmAnimals[index].direction, 0.0f);
        setEntityMovementVector(gFarmAnimals[index].entityIndex, movementVector.x, movementVector.y, movementVector.z, gFarmAnimals[index].speed);
       
        levelInteractionIndex = getLevelInteractionIndexFromEntityPosition(gFarmAnimals[index].entityIndex, 0, 32);
        
        switch(gFarmAnimals[index].location) {

            case FARM_SPRING:

                if (levelInteractionIndex == 6) {

                    gFarmAnimals[index].location = BARN;
                    deactivateEntity(gFarmAnimals[index].entityIndex);

                    gFarmAnimals[index].flags &= ~FARM_ANIMAL_ENTITY_LOADED;
                    activateMapAddition(MAIN_MAP_INDEX, 27, 0);  

                }
                
                break;

            case BARN:

                if (levelInteractionIndex == 1) {

                    gFarmAnimals[index].location = FARM_SPRING;
                    deactivateEntity(gFarmAnimals[index].entityIndex);
                    gFarmAnimals[index].flags &= ~FARM_ANIMAL_ENTITY_LOADED;

                    gFarmAnimals[index].coordinates.x = -128.0f;
                    gFarmAnimals[index].coordinates.y = 0.0f;
                    gFarmAnimals[index].coordinates.z = -288.0f;

                }
                
                break;

        }

    }

}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateAdultCowNormal);

void updateAdultCowNormal(u8 index) {
    
    u16 randomValue;

    switch (gFarmAnimals[index].actionState) {
        
        case ANIMAL_ACTION_IDLE:
        
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 0);
            
            if ((gFarmAnimals[index].flags & FARM_ANIMAL_APPROACHING) || (gFarmAnimals[index].flags & FARM_ANIMAL_LINGERING)) {
                
                gFarmAnimals[index].direction = calculateAnimalDirectionToPlayer(entities[gFarmAnimals[index].entityIndex].coordinates.x, entities[gFarmAnimals[index].entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);
                gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                
            } else {
                
                if (getRandomNumberInRange(0, 60) < 40) {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
                } else {
                    
                    randomValue = getRandomNumberInRange(0, 20);
                    
                    if (randomValue < 7) {
                        gFarmAnimals[index].direction = randomValue;
                    }
        
                    randomValue = getRandomNumberInRange(0, 5);
                    
                    if (randomValue == 0) {
                        gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                    }
                    
                    if (randomValue == 1) {
                        gFarmAnimals[index].actionState = 2;
                    }
                    
                    if (randomValue == 2) {
                        gFarmAnimals[index].actionState = 3;
                    }
                    
                    if (randomValue == 3) {
                        gFarmAnimals[index].actionState = 4;
                    }
                    
                    if (randomValue == 4) {
                        gFarmAnimals[index].actionState = 5;
                    }
                    
                    if (randomValue == 5) {
                        gFarmAnimals[index].actionState = 6;
                    }
                    
                }
                    
            }
                
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
                
            break;
            
        case ANIMAL_ACTION_WALKING:
            
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            gFarmAnimals[index].speed = 1.0f;
            
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 8);
            
            if (gFarmAnimals[index].flags & FARM_ANIMAL_APPROACHING) {
            
                gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;
                gFarmAnimals[index].direction = calculateAnimalDirectionToPlayer(entities[gFarmAnimals[index].entityIndex].coordinates.x, entities[gFarmAnimals[index].entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);
                
                if (!(getRandomNumberInRange(0, 20))) {
                    gFarmAnimals[index].flags &= ~(FARM_ANIMAL_APPROACHING);
                }
                
            } else if (gFarmAnimals[index].flags & FARM_ANIMAL_LINGERING) {
                
                if (!(getRandomNumberInRange(0, 40))) {
                    gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);
                }
                
            } else {
                
                if (getRandomNumberInRange(0, 20) < 10) {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                } else {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
                }
            
            }
            
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
            
        case 2:
            
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 32);
            
            randomValue = getRandomNumberInRange(0, 2);
            
            if (randomValue == 0) {
                gFarmAnimals[index].actionState = 2;
            }
            
            if (randomValue == 1) {
                gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            if (randomValue == 2) {
                gFarmAnimals[index].actionState = 9;
            }
            
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
            
        case 3:
            
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 16);
            
            gFarmAnimals[index].actionState = 7;
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
            
        case 4:
            
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 56);
            
            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
            
        case 5:
            
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 64);
            
            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
            
        case 6:
            
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 72);
            
            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
            
        case 7:
            
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 24);
            
            randomValue = getRandomNumberInRange(0, 11);
            
            if (randomValue < 10) {
                gFarmAnimals[index].actionState = 7;
            }
            if (randomValue == 10) {
                gFarmAnimals[index].actionState = 8;
            }
            if (randomValue == 11) {
                gFarmAnimals[index].actionState = 10;
            }
            
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
            
        case 8:
            
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 40);
            
            if (getRandomNumberInRange(0, 4) < 4) {
                gFarmAnimals[index].actionState = 8;
            } else {
                gFarmAnimals[index].actionState = 7;
            }
            
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
            
        case 9:
            
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 48);
            
            gFarmAnimals[index].actionState = 2;
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
            
        case 10:
            
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 16);
            
            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
            
        case FARM_ANIMAL_ACTION_COLLISION:
            
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 0);
            
            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;
            
            break;
        
        case FARM_ANIMAL_ACTION_HAPPY:
            
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 80);
            
            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;
            
            playSfx(COW_HAPPY_SFX);
            
            break;
            
        case FARM_ANIMAL_ACTION_HIT:
            
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 88);
            
            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            
            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;
            
            playSfx(COW_HIT_SFX);
            
            break;
            
        case FARM_ANIMAL_ACTION_BAD_WEATHER:
            
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 96);
            
            gFarmAnimals[index].actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;
            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;
            
            break;
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateAdultCowHappy);

void updateAdultCowHappy(u8 index) {

    u16 randomValue;
    u16 tempDirection;
    
    switch (gFarmAnimals[index].actionState) {

        case ANIMAL_ACTION_IDLE:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 176);

            if ((gFarmAnimals[index].flags & FARM_ANIMAL_APPROACHING) || (gFarmAnimals[index].flags & FARM_ANIMAL_LINGERING)) {

                gFarmAnimals[index].direction = calculateAnimalDirectionToPlayer(
                    entities[gFarmAnimals[index].entityIndex].coordinates.x,
                    entities[gFarmAnimals[index].entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                
            } else {
        
                if (getRandomNumberInRange(0, 60) < 40) {
                
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

                } else {

                    tempDirection = getRandomNumberInRange(0, 20);

                    if (tempDirection < 7) {
                        gFarmAnimals[index].direction = tempDirection;
                    }

                    randomValue = getRandomNumberInRange(0, 5);

                    if (randomValue == 0) {
                        gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                    }
                    
                    if (randomValue == 1) {
                        gFarmAnimals[index].actionState = 2;
                    }

                    if (randomValue == 2) {
                        gFarmAnimals[index].actionState = 3;
                    }

                    if (randomValue == 3) {
                        gFarmAnimals[index].actionState = 4;
                    }

                    if (randomValue == 4) {
                        gFarmAnimals[index].actionState = 5;
                    }

                    if (randomValue == 5) {
                        gFarmAnimals[index].actionState = 6;
                    }

                }
                
            }
        
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;
        
        case ANIMAL_ACTION_WALKING:

            gFarmAnimals[index].speed = 1.0f;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 184);

            if (gFarmAnimals[index].flags & FARM_ANIMAL_APPROACHING) {

                gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;

                gFarmAnimals[index].direction = calculateAnimalDirectionToPlayer(
                    entities[gFarmAnimals[index].entityIndex].coordinates.x,
                    entities[gFarmAnimals[index].entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                if (getRandomNumberInRange(0, 20) == 0) {
                    gFarmAnimals[index].flags &= ~FARM_ANIMAL_APPROACHING;
                } 
                
            } else if (gFarmAnimals[index].flags & FARM_ANIMAL_LINGERING) {

                 if (getRandomNumberInRange(0, 40) == 0) {
                    gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;
                } 
                
            } else {

                if (getRandomNumberInRange(0, 20) < 10) {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                } else {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
                }
                
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;            
            break;

        case 2:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 208);

            randomValue = getRandomNumberInRange(0, 2); 
            
            if (randomValue == 0) {
                gFarmAnimals[index].actionState = 2;
            } 
            if (randomValue == 1) {
                gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            if (randomValue == 2) {
                gFarmAnimals[index].actionState = 9;
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 3:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 192);
            
            gFarmAnimals[index].actionState = 7;
            
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 4:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 232);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 5:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 240);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 6:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 248);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 7:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 200);

            randomValue = getRandomNumberInRange(0, 11);

            if (randomValue < 10) {
                gFarmAnimals[index].actionState = 7;
            }

            if (randomValue == 10) {
                gFarmAnimals[index].actionState = 8;
            }

            if (randomValue == 11) {
                gFarmAnimals[index].actionState = 10;
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 8:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 216);

            if (getRandomNumberInRange(0, 4) >= 4) {
                gFarmAnimals[index].actionState = 7;
            } else {
                gFarmAnimals[index].actionState = 8;
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;

        case 9:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 224);

            gFarmAnimals[index].actionState = 2;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 10:
                    
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 192);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;
        
        case FARM_ANIMAL_ACTION_COLLISION:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 176);

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
        case FARM_ANIMAL_ACTION_HAPPY:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 80);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(COW_HAPPY_SFX);
            
            break;
        
        case FARM_ANIMAL_ACTION_HIT:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 256);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(COW_HIT_SFX);

            break;
        
        case FARM_ANIMAL_ACTION_BAD_WEATHER:
            
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 96);

            gFarmAnimals[index].actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateAdultCowMad);

void updateAdultCowMad(u8 index) {

    u16 randomValue;
    u16 tempDirection;
    
    switch (gFarmAnimals[index].actionState) {

        case ANIMAL_ACTION_IDLE:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 104);

            randomValue = getRandomNumberInRange(0, 60);

            if ((gFarmAnimals[index].flags & FARM_ANIMAL_APPROACHING) || (gFarmAnimals[index].flags & FARM_ANIMAL_LINGERING)) {

                gFarmAnimals[index].direction = calculateAnimalDirectionToPlayer(
                    entities[gFarmAnimals[index].entityIndex].coordinates.x,
                    entities[gFarmAnimals[index].entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                
            } else {
        
                if (randomValue < 40) {
                
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

                } else {

                    tempDirection = getRandomNumberInRange(0, 20);

                    if (tempDirection < 7) {
                        gFarmAnimals[index].direction = tempDirection;
                    }

                    randomValue = getRandomNumberInRange(0, 5);

                    if (randomValue == 0) {
                        gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                    }
                    
                    if (randomValue == 1) {
                        gFarmAnimals[index].actionState = 2;
                    }

                    if (randomValue == 2) {
                        gFarmAnimals[index].actionState = 3;
                    }

                    if (randomValue == 3) {
                        gFarmAnimals[index].actionState = 4;
                    }

                }
                
            }
        
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        
        case ANIMAL_ACTION_WALKING:

            gFarmAnimals[index].speed = 0.5f;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 112);

            if (gFarmAnimals[index].flags & FARM_ANIMAL_APPROACHING) {

                gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;

                gFarmAnimals[index].direction = calculateAnimalDirectionToPlayer(
                    entities[gFarmAnimals[index].entityIndex].coordinates.x,
                    entities[gFarmAnimals[index].entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                if (getRandomNumberInRange(0, 20) == 0) {
                    gFarmAnimals[index].flags &= ~FARM_ANIMAL_APPROACHING;
                } 
                
            } else if (gFarmAnimals[index].flags & FARM_ANIMAL_LINGERING) {

                 if (getRandomNumberInRange(0, 40) == 0) {
                    gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;
                } 
                
            } else {

                if (getRandomNumberInRange(0, 20) < 10) {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                } else {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
                }
                
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;            
            break;

        case 2:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 136);

            randomValue = getRandomNumberInRange(0, 2); 
            
            if (randomValue == 0) {
                gFarmAnimals[index].actionState = 2;
            } 
            if (randomValue == 1) {
                gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            if (randomValue == 2) {
                gFarmAnimals[index].actionState = 7;
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 3:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 120);
            
            gFarmAnimals[index].actionState = 5;
            
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 4:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 168);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 5:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 128);

            randomValue = getRandomNumberInRange(0, 11);

            if (randomValue < 10) {
                gFarmAnimals[index].actionState = 5;
            }

            if (randomValue == 10) {
                gFarmAnimals[index].actionState = 6;
            }

            if (randomValue == 11) {
                gFarmAnimals[index].actionState = 8;
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 6:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 144);

            if (getRandomNumberInRange(0, 4) >= 4) {
                gFarmAnimals[index].actionState = 5;
            } else {
                gFarmAnimals[index].actionState = 6;
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 7:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 152);

            gFarmAnimals[index].actionState = 2;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 8:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 120);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;

        case FARM_ANIMAL_ACTION_COLLISION:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 104);

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
        case FARM_ANIMAL_ACTION_HAPPY:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 80);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(COW_HAPPY_SFX);
            
            break;
        
        case FARM_ANIMAL_ACTION_HIT:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 160);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(COW_HIT_SFX);

            break;
        
        case FARM_ANIMAL_ACTION_BAD_WEATHER:
            
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 96);

            gFarmAnimals[index].actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateAdultCowSick);

void updateAdultCowSick(u8 index) {

    u16 randomValue;
    u16 tempDirection;
    
    switch (gFarmAnimals[index].actionState) {

        case ANIMAL_ACTION_IDLE:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 264);

            if ((gFarmAnimals[index].flags & FARM_ANIMAL_APPROACHING) || (gFarmAnimals[index].flags & FARM_ANIMAL_LINGERING)) {

                gFarmAnimals[index].direction = calculateAnimalDirectionToPlayer(
                    entities[gFarmAnimals[index].entityIndex].coordinates.x,
                    entities[gFarmAnimals[index].entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                
            } else {
        
                if (getRandomNumberInRange(0, 60) < 40) {
                
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

                } else {

                    tempDirection = getRandomNumberInRange(0, 20);

                    if (tempDirection < 7) {
                        gFarmAnimals[index].direction = tempDirection;
                    }

                    randomValue = getRandomNumberInRange(0, 5);

                    if (randomValue == 0) {
                        gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                    }
                    
                    if (randomValue == 1) {
                        gFarmAnimals[index].actionState = 2;
                    }

                    if (randomValue == 2) {
                        gFarmAnimals[index].actionState = 3;
                    }

                    if (randomValue == 3) {
                        gFarmAnimals[index].actionState = 4;
                    }

                }
                
            }
        
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        
        case ANIMAL_ACTION_WALKING:

            gFarmAnimals[index].speed = 0.5f;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 272);

            if (gFarmAnimals[index].flags & FARM_ANIMAL_APPROACHING) {

                gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;

                gFarmAnimals[index].direction = calculateAnimalDirectionToPlayer(
                    entities[gFarmAnimals[index].entityIndex].coordinates.x,
                    entities[gFarmAnimals[index].entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                if (getRandomNumberInRange(0, 20) == 0) {
                    gFarmAnimals[index].flags &= ~FARM_ANIMAL_APPROACHING;
                } 
                
            } else if (gFarmAnimals[index].flags & FARM_ANIMAL_LINGERING) {

                 if (getRandomNumberInRange(0, 40) == 0) {
                    gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;
                } 
                
            } else {

                if (getRandomNumberInRange(0, 20) < 10) {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                } else {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
                }
                
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;            
            break;

        case 2:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 296);

            randomValue = getRandomNumberInRange(0, 2); 
            
            if (randomValue == 0) {
                gFarmAnimals[index].actionState = 2;
            } 
            if (randomValue == 1) {
                gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            if (randomValue == 2) {
                gFarmAnimals[index].actionState = 6;
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 3:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 280);
            
            gFarmAnimals[index].actionState = 5;
            
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;  
            
            break;

        case 4:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 312);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 5:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 288);

            randomValue = getRandomNumberInRange(0, 11);

            if (randomValue < 10) {
                gFarmAnimals[index].actionState = 5;
            }

            if (randomValue == 10) {
                gFarmAnimals[index].actionState = 6;
            }

            if (randomValue == 11) {
                gFarmAnimals[index].actionState = 7;
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 6:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 304);

            gFarmAnimals[index].actionState = 2;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 7:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 280);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case FARM_ANIMAL_ACTION_COLLISION:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 264);

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
        case FARM_ANIMAL_ACTION_HAPPY:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 80);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(COW_HAPPY_SFX);
            
            break;
        
        case FARM_ANIMAL_ACTION_HIT:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 264);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);

            break;
        
        case FARM_ANIMAL_ACTION_BAD_WEATHER:
            
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 96);

            gFarmAnimals[index].actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateCalf);

void updateCalf(u8 index) {
    
    u16 randomValue;
    u16 tempDirection;
    
    switch (gFarmAnimals[index].actionState) {
        
        case ANIMAL_ACTION_IDLE:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 0);

            if ((gFarmAnimals[index].flags & FARM_ANIMAL_APPROACHING) || (gFarmAnimals[index].flags & FARM_ANIMAL_LINGERING)) {

                gFarmAnimals[index].direction = calculateAnimalDirectionToPlayer(
                    entities[gFarmAnimals[index].entityIndex].coordinates.x,
                    entities[gFarmAnimals[index].entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                
            } else {
        
                if (getRandomNumberInRange(0, 60) < 40) {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
                } else {

                    tempDirection = getRandomNumberInRange(0, 20);

                    if (tempDirection < 7) {
                        gFarmAnimals[index].direction = tempDirection;
                    }

                    randomValue = getRandomNumberInRange(0, 5);

                    if (randomValue == 0) {
                        gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                    }
                    
                    if (randomValue == 1) {
                        gFarmAnimals[index].actionState = 2;
                    }

                    if (randomValue == 2) {
                        gFarmAnimals[index].actionState = 3;
                    }

                    if (randomValue == 3) {
                        gFarmAnimals[index].actionState = 4;
                    }
                    
                    if (randomValue == 4) {
                        gFarmAnimals[index].actionState = 5;
                    }

                    if (randomValue == 5) {
                        gFarmAnimals[index].actionState = 6;
                    }

                }
                
            }
        
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        
        case ANIMAL_ACTION_WALKING:

            gFarmAnimals[index].speed = 1.0f;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 8);

            if (gFarmAnimals[index].flags & FARM_ANIMAL_APPROACHING) {

                gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;

                gFarmAnimals[index].direction = calculateAnimalDirectionToPlayer(
                    entities[gFarmAnimals[index].entityIndex].coordinates.x,
                    entities[gFarmAnimals[index].entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                if (getRandomNumberInRange(0, 20) == 0) {
                    gFarmAnimals[index].flags &= ~FARM_ANIMAL_APPROACHING;
                } 
                
            } else if (gFarmAnimals[index].flags & FARM_ANIMAL_LINGERING) {

                 if (getRandomNumberInRange(0, 40) == 0) {
                    gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;
                } 
                
            } else {

                if (getRandomNumberInRange(0, 20) < 10) {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                } else {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
                }
                
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;            
            break;

        case 2:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 16);

            randomValue = getRandomNumberInRange(0, 2); 
            
            if (randomValue == 0) {
                gFarmAnimals[index].actionState = 2;
            } 
            if (randomValue == 1) {
                gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            if (randomValue == 2) {
                gFarmAnimals[index].actionState = 8;
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 3:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 24);

            randomValue = getRandomNumberInRange(0, 2); 
            
            if (randomValue == 0) {
                gFarmAnimals[index].actionState = 3;
            } 
            if (randomValue == 1) {
                gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            if (randomValue == 2) {
                gFarmAnimals[index].actionState = 7;
            }
            
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;  
            
            break;

        case 4:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 48);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 5:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 56);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 6:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 64);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 7:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 32);

            if (getRandomNumberInRange(0, 4) >= 4) {
                gFarmAnimals[index].actionState = 3;
            } else {
                gFarmAnimals[index].actionState = 7;
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 8:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 40);

            gFarmAnimals[index].actionState = 2;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;
    
        case FARM_ANIMAL_ACTION_COLLISION:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 0);

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
        case FARM_ANIMAL_ACTION_HAPPY:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 72);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(COW_HAPPY_SFX);
            
            break;
        
        case FARM_ANIMAL_ACTION_HIT:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 80);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(COW_HIT_SFX);
            
            break;
        
        case FARM_ANIMAL_ACTION_BAD_WEATHER:
            
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 88);

            gFarmAnimals[index].actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateBabyCow);

void updateBabyCow(u8 index) {

    u16 randomValue;
    u16 tempDirection;
    
    switch (gFarmAnimals[index].actionState) {
        
        case ANIMAL_ACTION_IDLE:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 0);

            if ((gFarmAnimals[index].flags & FARM_ANIMAL_APPROACHING) || (gFarmAnimals[index].flags & FARM_ANIMAL_LINGERING)) {

                gFarmAnimals[index].direction = calculateAnimalDirectionToPlayer(
                    entities[gFarmAnimals[index].entityIndex].coordinates.x,
                    entities[gFarmAnimals[index].entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                
            } else {
        
                if (getRandomNumberInRange(0, 60) < 40) {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
                } else {

                    tempDirection = getRandomNumberInRange(0, 20);

                    if (tempDirection < 7) {
                        gFarmAnimals[index].direction = tempDirection;
                    }

                    randomValue = getRandomNumberInRange(0, 5);

                    if (randomValue == 0) {
                        gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                    }
                    
                    if (randomValue == 1) {
                        gFarmAnimals[index].actionState = 2;
                    }

                    if (randomValue == 2) {
                        gFarmAnimals[index].actionState = 3;
                    }

                    if (randomValue == 3) {
                        gFarmAnimals[index].actionState = 4;
                    }
                    
                    if (randomValue == 4) {
                        gFarmAnimals[index].actionState = 5;
                    }

                    if (randomValue == 5) {
                        gFarmAnimals[index].actionState = 6;
                    }

                }
                
            }
        
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        
        case ANIMAL_ACTION_WALKING:

            gFarmAnimals[index].speed = 1.0f;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 8);

            if (gFarmAnimals[index].flags & FARM_ANIMAL_APPROACHING) {

                gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;

                gFarmAnimals[index].direction = calculateAnimalDirectionToPlayer(
                    entities[gFarmAnimals[index].entityIndex].coordinates.x,
                    entities[gFarmAnimals[index].entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                if (getRandomNumberInRange(0, 20) == 0) {
                    gFarmAnimals[index].flags &= ~FARM_ANIMAL_APPROACHING;
                } 
                
            } else if (gFarmAnimals[index].flags & FARM_ANIMAL_LINGERING) {

                 if (getRandomNumberInRange(0, 40) == 0) {
                    gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;
                } 
                
            } else {

                if (getRandomNumberInRange(0, 20) < 10) {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                } else {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
                }
                
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;            
            break;

        case 2:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 16);

            randomValue = getRandomNumberInRange(0, 2); 
            
            if (randomValue == 0) {
                gFarmAnimals[index].actionState = 2;
            } 
            if (randomValue == 1) {
                gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            if (randomValue == 2) {
                gFarmAnimals[index].actionState = 8;
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 3:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 24);

            randomValue = getRandomNumberInRange(0, 2); 
            
            if (randomValue == 0) {
                gFarmAnimals[index].actionState = 3;
            } 
            if (randomValue == 1) {
                gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            if (randomValue == 2) {
                gFarmAnimals[index].actionState = 7;
            }
            
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;  
            
            break;

        case 4:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 48);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 5:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 56);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 6:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 64);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 7:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 32);

            if (getRandomNumberInRange(0, 4) >= 4) {
                gFarmAnimals[index].actionState = 3;
            } else {
                gFarmAnimals[index].actionState = 7;
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 8:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 40);

            gFarmAnimals[index].actionState = 2;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;
    
        case FARM_ANIMAL_ACTION_COLLISION:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 0);

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
        case FARM_ANIMAL_ACTION_HAPPY:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 72);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(COW_HAPPY_SFX);
            
            break;
        
        case FARM_ANIMAL_ACTION_HIT:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 80);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(COW_HIT_SFX);
            
            break;
        
        case FARM_ANIMAL_ACTION_BAD_WEATHER:
            
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 88);

            gFarmAnimals[index].actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updatePregnantCow);

void updatePregnantCow(u8 index) {

    u16 randomValue;
    u16 tempDirection;
    
    switch (gFarmAnimals[index].actionState) {
        
        case ANIMAL_ACTION_IDLE:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 0);

            if ((gFarmAnimals[index].flags & FARM_ANIMAL_APPROACHING) || (gFarmAnimals[index].flags & FARM_ANIMAL_LINGERING)) {

                gFarmAnimals[index].direction = calculateAnimalDirectionToPlayer(
                    entities[gFarmAnimals[index].entityIndex].coordinates.x,
                    entities[gFarmAnimals[index].entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                
            } else {
        
                if (getRandomNumberInRange(0, 60) < 40) {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
                } else {

                    tempDirection = getRandomNumberInRange(0, 20);

                    if (tempDirection < 7) {
                        gFarmAnimals[index].direction = tempDirection;
                    }

                    randomValue = getRandomNumberInRange(0, 5);

                    if (randomValue == 0) {
                        gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                    }
                    
                    if (randomValue == 1) {
                        gFarmAnimals[index].actionState = 2;
                    }

                    if (randomValue == 2) {
                        gFarmAnimals[index].actionState = 3;
                    }

                    if (randomValue == 3) {
                        gFarmAnimals[index].actionState = 4;
                    }
                    
                    if (randomValue == 4) {
                        gFarmAnimals[index].actionState = 5;
                    }

                    if (randomValue == 5) {
                        gFarmAnimals[index].actionState = 6;
                    }

                }
                
            }
        
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;
        
        case ANIMAL_ACTION_WALKING:

            gFarmAnimals[index].speed = 0.5f;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 8);

            if (gFarmAnimals[index].flags & FARM_ANIMAL_APPROACHING) {

                gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;

                gFarmAnimals[index].direction = calculateAnimalDirectionToPlayer(
                    entities[gFarmAnimals[index].entityIndex].coordinates.x,
                    entities[gFarmAnimals[index].entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                if (getRandomNumberInRange(0, 20) == 0) {
                    gFarmAnimals[index].flags &= ~FARM_ANIMAL_APPROACHING;
                } 
                
            } else if (gFarmAnimals[index].flags & FARM_ANIMAL_LINGERING) {

                 if (getRandomNumberInRange(0, 40) == 0) {
                    gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;
                } 
                
            } else {

                if (getRandomNumberInRange(0, 20) < 10) {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                } else {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
                }
                
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;            
            break;

        case 2:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 32);

            randomValue = getRandomNumberInRange(0, 2); 
            
            if (randomValue == 0) {
                gFarmAnimals[index].actionState = 2;
            } 
            if (randomValue == 1) {
                gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            if (randomValue == 2) {
                gFarmAnimals[index].actionState = 8;
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 3:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 16);

            gFarmAnimals[index].actionState = 9;
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;  
            
            break;

        case 4:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 56);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 5:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 64);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 6:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 72);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 7:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 40);

            if (getRandomNumberInRange(0, 4) >= 4) {
                gFarmAnimals[index].actionState = 3;
            } else {
                gFarmAnimals[index].actionState = 7;
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 8:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 48);

            gFarmAnimals[index].actionState = 2;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;
        
        case 9:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 24);

            randomValue = getRandomNumberInRange(0, 2); 
            
            if (randomValue == 0) {
                gFarmAnimals[index].actionState = 9;
            } 
            if (randomValue == 1) {
                gFarmAnimals[index].actionState = 3;
            }
            if (randomValue == 2) {
                gFarmAnimals[index].actionState = 7;
            }
            
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;
    
        case FARM_ANIMAL_ACTION_COLLISION:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 0);

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
        case FARM_ANIMAL_ACTION_HAPPY:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 80);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(COW_HAPPY_SFX);
            
            break;
        
        case FARM_ANIMAL_ACTION_HIT:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 88);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(COW_HIT_SFX);
            
            break;
        
        case FARM_ANIMAL_ACTION_BAD_WEATHER:
            
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 96);

            gFarmAnimals[index].actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateAdultSheepNormal);

void updateAdultSheepNormal(u8 index) {

    u16 randomValue;
    u16 tempDirection;
    
    switch (gFarmAnimals[index].actionState) {
        
        case ANIMAL_ACTION_IDLE:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 0);

            if ((gFarmAnimals[index].flags & FARM_ANIMAL_APPROACHING) || (gFarmAnimals[index].flags & FARM_ANIMAL_LINGERING)) {

                gFarmAnimals[index].direction = calculateAnimalDirectionToPlayer(
                    entities[gFarmAnimals[index].entityIndex].coordinates.x,
                    entities[gFarmAnimals[index].entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                
            } else {
        
                if (getRandomNumberInRange(0, 60) < 40) {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
                } else {

                    tempDirection = getRandomNumberInRange(0, 20);

                    if (tempDirection < 7) {
                        gFarmAnimals[index].direction = tempDirection;
                    }

                    randomValue = getRandomNumberInRange(0, 2);

                    if (randomValue == 0) {
                        gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                    }
                    
                    if (randomValue == 1) {
                        gFarmAnimals[index].actionState = 2;
                    }

                    if (randomValue == 2) {
                        gFarmAnimals[index].actionState = 3;
                    }

                }
                
            }
        
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case ANIMAL_ACTION_WALKING:

            gFarmAnimals[index].speed = 1.0f;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 8);

            if (gFarmAnimals[index].flags & FARM_ANIMAL_APPROACHING) {

                gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;

                gFarmAnimals[index].direction = calculateAnimalDirectionToPlayer(
                    entities[gFarmAnimals[index].entityIndex].coordinates.x,
                    entities[gFarmAnimals[index].entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                if (getRandomNumberInRange(0, 20) == 0) {
                    gFarmAnimals[index].flags &= ~FARM_ANIMAL_APPROACHING;
                } 
                
            } else if (gFarmAnimals[index].flags & FARM_ANIMAL_LINGERING) {

                 if (getRandomNumberInRange(0, 40) == 0) {
                    gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;
                } 
                
            } else {

                if (getRandomNumberInRange(0, 20) < 10) {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                } else {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
                }
                
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;            
            break;

        case 2:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 16);

            if (getRandomNumberInRange(0, 2) == 0) {
                gFarmAnimals[index].actionState = 2;
            } else {
                gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;  

            break;

        case 3:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 24);

            gFarmAnimals[index].actionState = 4;

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;  
            
            break;


        case 4:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 32);

            randomValue = getRandomNumberInRange(0, 11);

            if (randomValue < 10) {
                gFarmAnimals[index].actionState = 4;
            }

            if (randomValue == 10) {
                gFarmAnimals[index].actionState = 4;
            }

            if (randomValue == 11) {
                gFarmAnimals[index].actionState = 6;
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 5:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 40);

            if (getRandomNumberInRange(0, 4) >= 4) {
                gFarmAnimals[index].actionState = 4;
            } else {
                gFarmAnimals[index].actionState = 5;
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 6:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 24);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;
    
        case FARM_ANIMAL_ACTION_COLLISION:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 0);

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
        case FARM_ANIMAL_ACTION_HAPPY:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 0);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(SHEEP_SFX);
            
            break;
        
        case FARM_ANIMAL_ACTION_HIT:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 48);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(SHEEP_SFX);
            
            break;
        
        case FARM_ANIMAL_ACTION_BAD_WEATHER:
            
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 48);

            gFarmAnimals[index].actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateAdultSheepSick);

void updateAdultSheepSick(u8 index) {

    switch (gFarmAnimals[index].actionState) {
        
        case ANIMAL_ACTION_IDLE:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 40);

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
    
        case FARM_ANIMAL_ACTION_COLLISION:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 0);

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
        case FARM_ANIMAL_ACTION_HAPPY:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 0);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
        case FARM_ANIMAL_ACTION_HIT:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 48);

            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
        case FARM_ANIMAL_ACTION_BAD_WEATHER:
            
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 48);

            gFarmAnimals[index].actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;

            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
    
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateShearedSheepNormal);

void updateShearedSheepNormal(u8 index) {

    u16 randomValue;

    switch(gFarmAnimals[index].actionState) {
        
        case 0:
            
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 56);

            if (gFarmAnimals[index].flags & FARM_ANIMAL_APPROACHING || gFarmAnimals[index].flags & FARM_ANIMAL_LINGERING) {
                
                gFarmAnimals[index].direction = calculateAnimalDirectionToPlayer(entities[gFarmAnimals[index].entityIndex].coordinates.x, entities[gFarmAnimals[index].entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);
                gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
            
            } else if (getRandomNumberInRange(0, 60) < 40) {
            
                gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
                    
            } else {
                
                randomValue = getRandomNumberInRange(0, 20);
                
                if (randomValue < 7) {
                    gFarmAnimals[index].direction = randomValue;
                }

                randomValue = getRandomNumberInRange(0, 2);

                if (randomValue == 0) {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                } 
                
                if (randomValue == 1) {
                    gFarmAnimals[index].actionState = 2;
                } 
                
                if (randomValue == 2) {
                    gFarmAnimals[index].actionState = 3;
                }
                
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;

        case 1:
            
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            gFarmAnimals[index].speed = 1.0f;
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 64);

            if (gFarmAnimals[index].flags & FARM_ANIMAL_APPROACHING) {

                gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;
                gFarmAnimals[index].direction = calculateAnimalDirectionToPlayer(entities[gFarmAnimals[index].entityIndex].coordinates.x, entities[gFarmAnimals[index].entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);

                if (!getRandomNumberInRange(0, 20)) {
                    gFarmAnimals[index].flags &= ~FARM_ANIMAL_APPROACHING;
                }
                
            } else if (gFarmAnimals[index].flags & FARM_ANIMAL_LINGERING) {

                if (!getRandomNumberInRange(0, 40)) {
                    gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;
                }
                
            } else {
                if (getRandomNumberInRange(0, 20) < 10) {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                } else {
                    gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
                }
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;

        case 2:
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 72);
            
            if (!getRandomNumberInRange(0, 2)) {
                gFarmAnimals[index].actionState = 2;
            } else {
                gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
        
            break;

        case 3:
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 80);
            gFarmAnimals[index].actionState = 4;
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 4:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 88);

            randomValue = getRandomNumberInRange(0, 11);

            if (randomValue < 10) {
                gFarmAnimals[index].actionState = 4;
            } 
            
            if (randomValue == 10) {
                gFarmAnimals[index].actionState = 4;
            } 
            
            if (randomValue == 11) {
                gFarmAnimals[index].actionState = 6;
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;

        case 5:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 96);

            if (getRandomNumberInRange(0, 4) >= 4) {
                gFarmAnimals[index].actionState = 4;
            } else {
                gFarmAnimals[index].actionState = 5;
            }

            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;

            break;

        case 6:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 80);
            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            gFarmAnimals[index].flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;

        case 16:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 56);
            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;
            break;

        case 17:

            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 56);
            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;
            playSfx(SHEEP_SFX);
        
            break;

        case 18:
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 104);
            gFarmAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;
            playSfx(SHEEP_SFX);
            break;

        case 19:
            gFarmAnimals[index].speed = 0;
            gFarmAnimals[index].stateTimer = 0;
            gFarmAnimals[index].unk_1E = 0;
            setEntityDirectionalAnimation(gFarmAnimals[index].entityIndex, 104);
            gFarmAnimals[index].actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;
            gFarmAnimals[index].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[index].flags &= ~FARM_ANIMAL_LINGERING;
            break;

    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateShearedSheepSick);

void updateShearedSheepSick(u8 farmAnimalIndex) {

    u16 randomValue;
    
    switch (gFarmAnimals[farmAnimalIndex].actionState) {
        
        case ANIMAL_ACTION_IDLE:
            gFarmAnimals[farmAnimalIndex].speed = 0;
            gFarmAnimals[farmAnimalIndex].stateTimer = 0;
            gFarmAnimals[farmAnimalIndex].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[farmAnimalIndex].entityIndex, 96);

            gFarmAnimals[farmAnimalIndex].flags |= FARM_ANIMAL_STATE_CHANGED;

            break;

        case FARM_ANIMAL_ACTION_COLLISION:    
            gFarmAnimals[farmAnimalIndex].speed = 0;
            gFarmAnimals[farmAnimalIndex].stateTimer = 0;
            gFarmAnimals[farmAnimalIndex].unk_1E = 0;
    
            setEntityDirectionalAnimation(gFarmAnimals[farmAnimalIndex].entityIndex, 96);

            gFarmAnimals[farmAnimalIndex].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[farmAnimalIndex].flags &= ~FARM_ANIMAL_LINGERING;
            
            break;

        case FARM_ANIMAL_ACTION_HAPPY:
            gFarmAnimals[farmAnimalIndex].speed = 0;
            gFarmAnimals[farmAnimalIndex].stateTimer = 0;
            gFarmAnimals[farmAnimalIndex].unk_1E = 0;
    
            setEntityDirectionalAnimation(gFarmAnimals[farmAnimalIndex].entityIndex, 96);

            gFarmAnimals[farmAnimalIndex].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[farmAnimalIndex].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[farmAnimalIndex].flags &= ~FARM_ANIMAL_LINGERING;
            
            break;
        
        case FARM_ANIMAL_ACTION_HIT:
            gFarmAnimals[farmAnimalIndex].speed = 0;
            gFarmAnimals[farmAnimalIndex].stateTimer = 0;
            gFarmAnimals[farmAnimalIndex].unk_1E = 0;
    
            setEntityDirectionalAnimation(gFarmAnimals[farmAnimalIndex].entityIndex, 104);

            gFarmAnimals[farmAnimalIndex].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[farmAnimalIndex].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[farmAnimalIndex].flags &= ~FARM_ANIMAL_LINGERING;
            
            break;

        case FARM_ANIMAL_ACTION_BAD_WEATHER:    
            gFarmAnimals[farmAnimalIndex].speed = 0;
            gFarmAnimals[farmAnimalIndex].stateTimer = 0;
            gFarmAnimals[farmAnimalIndex].unk_1E = 0;
    
            setEntityDirectionalAnimation(gFarmAnimals[farmAnimalIndex].entityIndex, 104);

            gFarmAnimals[farmAnimalIndex].actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;

            gFarmAnimals[farmAnimalIndex].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[farmAnimalIndex].flags &= ~FARM_ANIMAL_LINGERING;
            
            break;

    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateBabySheep);

void updateBabySheep(u8 farmAnimalIndex) {

    u16 randomValue;
    
    switch (gFarmAnimals[farmAnimalIndex].actionState) {
        
        case ANIMAL_ACTION_IDLE:
            gFarmAnimals[farmAnimalIndex].speed = 0;
            gFarmAnimals[farmAnimalIndex].stateTimer = 0;
            gFarmAnimals[farmAnimalIndex].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[farmAnimalIndex].entityIndex, 0);

            if (gFarmAnimals[farmAnimalIndex].flags & FARM_ANIMAL_APPROACHING || gFarmAnimals[farmAnimalIndex].flags & FARM_ANIMAL_LINGERING) {

                gFarmAnimals[farmAnimalIndex].direction = calculateAnimalDirectionToPlayer(entities[gFarmAnimals[farmAnimalIndex].entityIndex].coordinates.x, 
                                   entities[gFarmAnimals[farmAnimalIndex].entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);

                gFarmAnimals[farmAnimalIndex].actionState = ANIMAL_ACTION_WALKING;
                
            } else if (getRandomNumberInRange(0, 60) < 40) {

                gFarmAnimals[farmAnimalIndex].actionState = ANIMAL_ACTION_IDLE;
                
            } else {

                randomValue = getRandomNumberInRange(0, 20);

                if (randomValue < 7) {
                    gFarmAnimals[farmAnimalIndex].direction = randomValue;
                }

                randomValue = getRandomNumberInRange(0, 2);

                if (randomValue == 0) {
                    gFarmAnimals[farmAnimalIndex].actionState = ANIMAL_ACTION_WALKING;
                }

                if (randomValue == 1) {
                    gFarmAnimals[farmAnimalIndex].actionState = 2;
                }

                if (randomValue == 2) {
                    gFarmAnimals[farmAnimalIndex].actionState = 3;
                }
                
            }

            gFarmAnimals[farmAnimalIndex].flags |= FARM_ANIMAL_STATE_CHANGED;

            break;

        case ANIMAL_ACTION_WALKING:
            gFarmAnimals[farmAnimalIndex].speed = 1.0f;
            gFarmAnimals[farmAnimalIndex].stateTimer = 0;
            gFarmAnimals[farmAnimalIndex].unk_1E = 0;

            setEntityDirectionalAnimation(gFarmAnimals[farmAnimalIndex].entityIndex, 8);

            if (gFarmAnimals[farmAnimalIndex].flags & FARM_ANIMAL_APPROACHING) {

                gFarmAnimals[farmAnimalIndex].flags &= ~FARM_ANIMAL_LINGERING;

                gFarmAnimals[farmAnimalIndex].direction = calculateAnimalDirectionToPlayer(entities[gFarmAnimals[farmAnimalIndex].entityIndex].coordinates.x, 
                                   entities[gFarmAnimals[farmAnimalIndex].entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);

                if (!getRandomNumberInRange(0, 20)) {
                    gFarmAnimals[farmAnimalIndex].flags &= ~FARM_ANIMAL_APPROACHING;
                }
                
            } else if (gFarmAnimals[farmAnimalIndex].flags & FARM_ANIMAL_LINGERING) {

                if (!getRandomNumberInRange(0, 40)) {
                    gFarmAnimals[farmAnimalIndex].flags &= ~FARM_ANIMAL_LINGERING;
                }
                
            } else {

                if (getRandomNumberInRange(0, 20) < 10) {
                    gFarmAnimals[farmAnimalIndex].actionState = ANIMAL_ACTION_WALKING;
                } else {
                    gFarmAnimals[farmAnimalIndex].actionState = ANIMAL_ACTION_IDLE;
                }
                
            }

            gFarmAnimals[farmAnimalIndex].flags |= FARM_ANIMAL_STATE_CHANGED;

            break;

        case 2:    
            gFarmAnimals[farmAnimalIndex].speed = 0;
            gFarmAnimals[farmAnimalIndex].stateTimer = 0;
            gFarmAnimals[farmAnimalIndex].unk_1E = 0;
    
            setEntityDirectionalAnimation(gFarmAnimals[farmAnimalIndex].entityIndex, 16);

            if (!getRandomNumberInRange(0, 2)) {
                gFarmAnimals[farmAnimalIndex].actionState = 2;
            } else {
                gFarmAnimals[farmAnimalIndex].actionState = ANIMAL_ACTION_IDLE;
            }

            gFarmAnimals[farmAnimalIndex].flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
        
        case 3:    
            gFarmAnimals[farmAnimalIndex].speed = 0;
            gFarmAnimals[farmAnimalIndex].stateTimer = 0;
            gFarmAnimals[farmAnimalIndex].unk_1E = 0;
    
            setEntityDirectionalAnimation(gFarmAnimals[farmAnimalIndex].entityIndex, 32);

            gFarmAnimals[farmAnimalIndex].actionState = 4;

            gFarmAnimals[farmAnimalIndex].flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
        
        case 4:    
            gFarmAnimals[farmAnimalIndex].speed = 0;
            gFarmAnimals[farmAnimalIndex].stateTimer = 0;
            gFarmAnimals[farmAnimalIndex].unk_1E = 0;
    
            setEntityDirectionalAnimation(gFarmAnimals[farmAnimalIndex].entityIndex, 40);

            randomValue = getRandomNumberInRange(0, 11); 

            if (randomValue < 10) {
                gFarmAnimals[farmAnimalIndex].actionState = 4;
            } 
            
            if (randomValue == 10) {
                gFarmAnimals[farmAnimalIndex].actionState = 4;
            } 
            
            if (randomValue == 11) {
                gFarmAnimals[farmAnimalIndex].actionState = 6;
            } 

            gFarmAnimals[farmAnimalIndex].flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
    
        case 5:    
            gFarmAnimals[farmAnimalIndex].speed = 0;
            gFarmAnimals[farmAnimalIndex].stateTimer = 0;
            gFarmAnimals[farmAnimalIndex].unk_1E = 0;
    
            setEntityDirectionalAnimation(gFarmAnimals[farmAnimalIndex].entityIndex, 24);

            if (getRandomNumberInRange(0, 4) < 4) {
                gFarmAnimals[farmAnimalIndex].actionState = 5;
            } else {
                gFarmAnimals[farmAnimalIndex].actionState = 4;
            }

            gFarmAnimals[farmAnimalIndex].flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;

        case 6:    
            gFarmAnimals[farmAnimalIndex].speed = 0;
            gFarmAnimals[farmAnimalIndex].stateTimer = 0;
            gFarmAnimals[farmAnimalIndex].unk_1E = 0;
    
            setEntityDirectionalAnimation(gFarmAnimals[farmAnimalIndex].entityIndex, 32);

            gFarmAnimals[farmAnimalIndex].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[farmAnimalIndex].flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;

        case FARM_ANIMAL_ACTION_COLLISION:    
            gFarmAnimals[farmAnimalIndex].speed = 0;
            gFarmAnimals[farmAnimalIndex].stateTimer = 0;
            gFarmAnimals[farmAnimalIndex].unk_1E = 0;
    
            setEntityDirectionalAnimation(gFarmAnimals[farmAnimalIndex].entityIndex, 0);

            gFarmAnimals[farmAnimalIndex].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[farmAnimalIndex].flags &= ~FARM_ANIMAL_LINGERING;
            
            break;

        case FARM_ANIMAL_ACTION_HAPPY:
        case FARM_ANIMAL_ACTION_HIT:
            gFarmAnimals[farmAnimalIndex].speed = 0;
            gFarmAnimals[farmAnimalIndex].stateTimer = 0;
            gFarmAnimals[farmAnimalIndex].unk_1E = 0;
    
            setEntityDirectionalAnimation(gFarmAnimals[farmAnimalIndex].entityIndex, 0);

            gFarmAnimals[farmAnimalIndex].actionState = ANIMAL_ACTION_IDLE;

            gFarmAnimals[farmAnimalIndex].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[farmAnimalIndex].flags &= ~FARM_ANIMAL_LINGERING;
            playSfx(SHEEP_SFX);
            
            break;

        case FARM_ANIMAL_ACTION_BAD_WEATHER:    
            gFarmAnimals[farmAnimalIndex].speed = 0;
            gFarmAnimals[farmAnimalIndex].stateTimer = 0;
            gFarmAnimals[farmAnimalIndex].unk_1E = 0;
    
            setEntityDirectionalAnimation(gFarmAnimals[farmAnimalIndex].entityIndex, 0);

            gFarmAnimals[farmAnimalIndex].actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;

            gFarmAnimals[farmAnimalIndex].flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[farmAnimalIndex].flags &= ~FARM_ANIMAL_LINGERING;
            
            break;

    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateHorse);

void updateHorse(void) {

    Vec3f movementVector;

    if ((horseInfo.flags & HORSE_ACTIVE) && (horseInfo.flags & HORSE_ENTITY_LOADED)) {

        if (checkEntityAnimationStateChanged(horseInfo.entityIndex) || horseInfo.flags & HORSE_COLLISION_WITH_PLAYER) {
            
            switch (horseInfo.grown) {
                case FALSE:
                    updateHorseNotGrown();
                    break;                    
                case TRUE:
                    updateHorseGrown();
                    break;
            }
            
            horseInfo.flags &= ~(HORSE_COLLISION_WITH_PLAYER | 0x80);
            
        }
        
        setEntityDirection(horseInfo.entityIndex, convertWorldDirectionToScreenDirection(horseInfo.direction, MAIN_MAP_INDEX));
        movementVector = getMovementVectorFromDirection(horseInfo.speed, horseInfo.direction, 0.0f);
        setEntityMovementVector(horseInfo.entityIndex, movementVector.x, movementVector.y, movementVector.z, horseInfo.speed);

    } 
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateHorseGrown);

void updateHorseGrown(void) {

    u16 tempDirection;
    u16 randomValue;
    
    switch (horseInfo.actionState) {

        case ANIMAL_ACTION_IDLE:
            
            horseInfo.speed = 0;
            horseInfo.stateTimer = 0;
            horseInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(horseInfo.entityIndex, HORSE_GROWN_ANIMATION_STANDING_DIRECTIONAL);
            
            if (horseInfo.flags & HORSE_FOLLOWING) {

                horseInfo.direction = calculateAnimalDirectionToPlayer(entities[horseInfo.entityIndex].coordinates.x, entities[horseInfo.entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);
                horseInfo.actionState = HORSE_ACTION_RUNNING;
                
            } else {

                if (getRandomNumberInRange(0, 60) < 40)  {
                    
                    horseInfo.actionState = ANIMAL_ACTION_IDLE;
                    
                } else {
                        
                    tempDirection = getRandomNumberInRange(0, 20);

                    if (tempDirection < 7) {
                        horseInfo.direction = tempDirection;
                    }

                    randomValue = getRandomNumberInRange(0, 5);

                    if (randomValue == 0) {
                        horseInfo.actionState = ANIMAL_ACTION_WALKING;
                    }
                    
                    if (randomValue == 1) {
                        horseInfo.actionState = HORSE_GROWN_ACTION_EATING;
                    }

                    if (randomValue == 2) {
                        horseInfo.actionState = HORSE_GROWN_ACTION_LOWERING_HEAD;
                    }

                    if (randomValue == 3) {
                        horseInfo.actionState = HORSE_ACTION_RUNNING;
                    }

                    if (randomValue == 4) {
                        horseInfo.actionState = HORSE_GROWN_ACTION_STANDING_2;
                    }

                    if (randomValue == 5) {
                        horseInfo.actionState = HORSE_GROWN_ACTION_CHEWING;
                    }
                    
                }

            } 
            
            horseInfo.flags |= HORSE_STATE_CHANGED;
            break;

        case ANIMAL_ACTION_WALKING:

            horseInfo.speed = 1;
            horseInfo.stateTimer = 0;
            horseInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(horseInfo.entityIndex, HORSE_GROWN_ANIMATION_WALKING_DIRECTIONAL);
            
            if (getRandomNumberInRange(0, 20) < 10) {
                horseInfo.actionState = ANIMAL_ACTION_WALKING;
            } else {
                horseInfo.actionState = ANIMAL_ACTION_IDLE;
            }

            horseInfo.flags |= HORSE_STATE_CHANGED;
            break;

        case HORSE_GROWN_ACTION_EATING:

            horseInfo.speed = 0;
            horseInfo.stateTimer = 0;
            horseInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(horseInfo.entityIndex, HORSE_GROWN_ANIMATION_EATING_DIRECTIONAL);

            if (getRandomNumberInRange(0, 2) == 0) {
                horseInfo.actionState = HORSE_GROWN_ACTION_EATING;
            } else {   
                horseInfo.actionState = ANIMAL_ACTION_IDLE;    
            }       
            
            horseInfo.flags |= HORSE_STATE_CHANGED;
            break;

        case HORSE_GROWN_ACTION_LOWERING_HEAD:

            horseInfo.speed = 0;
            horseInfo.stateTimer = 0;
            horseInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(horseInfo.entityIndex, HORSE_GROWN_ANIMATION_LOWERING_HEAD_DIRECTIONAL);
            
            horseInfo.actionState = HORSE_GROWN_ACTION_EATING_2;
            horseInfo.flags |= HORSE_STATE_CHANGED;
            
            break;

        case HORSE_ACTION_RUNNING:

            horseInfo.speed = 2;
            horseInfo.stateTimer = 0;
            horseInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(horseInfo.entityIndex, HORSE_GROWN_ANIMATION_RUNNING_DIRECTIONAL);

            if (horseInfo.flags & HORSE_FOLLOWING) {
                
                horseInfo.direction = calculateAnimalDirectionToPlayer(entities[horseInfo.entityIndex].coordinates.x, entities[horseInfo.entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);
                
                if (getRandomNumberInRange(0, 20) == 0) {
                    horseInfo.flags &= ~(HORSE_FOLLOWING);
                }
                
            } else {
                
                if (getRandomNumberInRange(0, 19) < 10) {
                    horseInfo.actionState = HORSE_ACTION_RUNNING;
                } else {                
                    horseInfo.actionState = ANIMAL_ACTION_IDLE;    
                }
                
            }
        
            horseInfo.flags |= HORSE_STATE_CHANGED;
            break;

        case HORSE_GROWN_ACTION_STANDING_2:

            horseInfo.speed = 0;
            horseInfo.stateTimer = 0;
            horseInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(horseInfo.entityIndex, HORSE_GROWN_ANIMATION_STANDING_2_DIRECTIONAL);

            if (getRandomNumberInRange(0, 2) == 0) {
                horseInfo.actionState = HORSE_GROWN_ACTION_STANDING_2;
            } else {   
                horseInfo.actionState = ANIMAL_ACTION_IDLE;    
            }
           
            horseInfo.flags |= HORSE_STATE_CHANGED;
            break;

        case HORSE_GROWN_ACTION_CHEWING:

            horseInfo.speed = 0;
            horseInfo.stateTimer = 0;
            horseInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(horseInfo.entityIndex, HORSE_GROWN_ANIMATION_CHEWING_DIRECTIONAL);

            if (getRandomNumberInRange(0, 2) == 0) {
                horseInfo.actionState = HORSE_GROWN_ACTION_CHEWING;
            } else {
                horseInfo.actionState = ANIMAL_ACTION_IDLE;    
            }
           
            horseInfo.flags |= HORSE_STATE_CHANGED;
            break;

        case HORSE_GROWN_ACTION_EATING_2:

            horseInfo.speed = 0;
            horseInfo.stateTimer = 0;
            horseInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(horseInfo.entityIndex, HORSE_GROWN_ANIMATION_EATING_2_DIRECTIONAL);

            if (getRandomNumberInRange(0, 2) == 0) {
                horseInfo.actionState = HORSE_GROWN_ACTION_EATING_2;
            } else {
                horseInfo.actionState = ANIMAL_ACTION_IDLE;    
            }
           
            horseInfo.flags |= HORSE_STATE_CHANGED;
            break;

        // unimplemented/cut
        case 8:
            
            horseInfo.speed = 0;
            horseInfo.stateTimer = 0;
            horseInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(horseInfo.entityIndex, HORSE_GROWN_ANIMATION_48_DIRECTIONAL);

            if (getRandomNumberInRange(0, 2) == 0) {
                horseInfo.actionState = 8;
            } else {
                horseInfo.actionState = ANIMAL_ACTION_IDLE;    
            }
           
            horseInfo.flags |= HORSE_STATE_CHANGED;
            break;
        
        
        case HORSE_ACTION_COLLISION:
            
            horseInfo.speed = 0;
            horseInfo.stateTimer = 0;
            horseInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(horseInfo.entityIndex, HORSE_GROWN_ANIMATION_STANDING_DIRECTIONAL);
            
            horseInfo.flags |= (HORSE_STATE_CHANGED | 0x80); 
            horseInfo.flags &= ~(0x40);
            
            break;

        case HORSE_ACTION_HAPPY:

            horseInfo.speed = 0;
            horseInfo.stateTimer = 0;
            horseInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(horseInfo.entityIndex, HORSE_GROWN_ANIMATION_STANDING_2_DIRECTIONAL);
            
            horseInfo.actionState = ANIMAL_ACTION_IDLE;
            horseInfo.flags |= (HORSE_STATE_CHANGED | 0x80); 
            horseInfo.flags &= ~(0x40);
            
            playSfx(HORSE_HAPPY_SFX);
            
            break;

        case HORSE_ACTION_HIT:

            horseInfo.speed = 0;
            horseInfo.stateTimer = 0;
            horseInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(horseInfo.entityIndex, HORSE_GROWN_ANIMATION_STANDING_DIRECTIONAL);
            
            horseInfo.actionState = ANIMAL_ACTION_IDLE;
            horseInfo.flags |= (HORSE_STATE_CHANGED | 0x80); 
            horseInfo.flags &= ~(0x40);
            
            playSfx(HORSE_NEIGH);
            
            break;

        default:
            break;
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateHorseNotGrown);

void updateHorseNotGrown(void) {

    u16 tempDirection;
    u16 randomValue;
    
    switch (horseInfo.actionState) {

        case ANIMAL_ACTION_IDLE:
            
            horseInfo.speed = 0;
            horseInfo.stateTimer = 0;
            horseInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(horseInfo.entityIndex, 0);
            
            if (horseInfo.flags & HORSE_FOLLOWING) {

                horseInfo.direction = calculateAnimalDirectionToPlayer(entities[horseInfo.entityIndex].coordinates.x, entities[horseInfo.entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);
                horseInfo.actionState = HORSE_ACTION_RUNNING;
                
            } else {

                if (getRandomNumberInRange(0, 60) < 40)  {
                    
                    horseInfo.actionState = ANIMAL_ACTION_IDLE;
                    
                } else {
                        
                    tempDirection = getRandomNumberInRange(0, 20);

                    if (tempDirection < 7) {
                        horseInfo.direction = tempDirection;
                    }

                    randomValue = getRandomNumberInRange(0, 5);

                    if (randomValue == 0) {
                        horseInfo.actionState = ANIMAL_ACTION_WALKING;
                    }
                    
                    if (randomValue == 1) {
                        horseInfo.actionState = 2;
                    }

                    if (randomValue == 2) {
                        horseInfo.actionState = 3;
                    }

                    if (randomValue == 3) {
                        horseInfo.actionState = HORSE_ACTION_RUNNING;
                    }

                    if (randomValue == 4) {
                        horseInfo.actionState = 5;
                    }
                    
                }

            } 
            
            horseInfo.flags |= HORSE_STATE_CHANGED;
            break;

        case ANIMAL_ACTION_WALKING:

            horseInfo.speed = 1;
            horseInfo.stateTimer = 0;
            horseInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(horseInfo.entityIndex, 8);
            
            if (getRandomNumberInRange(0, 20) < 10) {
                horseInfo.actionState = ANIMAL_ACTION_WALKING;
            } else {
                horseInfo.actionState = ANIMAL_ACTION_IDLE;
            }

            horseInfo.flags |= HORSE_STATE_CHANGED;
            break;

        case 2:

            horseInfo.speed = 0;
            horseInfo.stateTimer = 0;
            horseInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(horseInfo.entityIndex, 32);

            if (getRandomNumberInRange(0, 2) == 0) {
                horseInfo.actionState = 2;
            } else {   
                horseInfo.actionState = ANIMAL_ACTION_IDLE;    
            }       
            
            horseInfo.flags |= HORSE_STATE_CHANGED;
            break;

        case 3:

            horseInfo.speed = 0;
            horseInfo.stateTimer = 0;
            horseInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(horseInfo.entityIndex, 24);
            
            horseInfo.actionState = 6;
            horseInfo.flags |= HORSE_STATE_CHANGED;
            
            break;

        case HORSE_ACTION_RUNNING:

            horseInfo.speed = 2;
            horseInfo.stateTimer = 0;
            horseInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(horseInfo.entityIndex, 16);

            if (horseInfo.flags & HORSE_FOLLOWING) {
                
                horseInfo.direction = calculateAnimalDirectionToPlayer(entities[horseInfo.entityIndex].coordinates.x, entities[horseInfo.entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);
                
                if (getRandomNumberInRange(0, 20) == 0) {
                    horseInfo.flags &= ~HORSE_FOLLOWING;
                }
                
            } else {
                
                if (getRandomNumberInRange(0, 2) == 0) {
                    horseInfo.actionState = HORSE_ACTION_RUNNING;
                } else {                
                    horseInfo.actionState = ANIMAL_ACTION_IDLE;    
                }
                
            }
        
            horseInfo.flags |= HORSE_STATE_CHANGED;
            break;

        case 5:

            horseInfo.speed = 0;
            horseInfo.stateTimer = 0;
            horseInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(horseInfo.entityIndex, 48);

            if (getRandomNumberInRange(0, 2) == 0) {
                horseInfo.actionState = 5;
            } else {   
                horseInfo.actionState = ANIMAL_ACTION_IDLE;    
            }
           
            horseInfo.flags |= HORSE_STATE_CHANGED;
            break;

        case 6:

            horseInfo.speed = 0;
            horseInfo.stateTimer = 0;
            horseInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(horseInfo.entityIndex, 40);

            if (getRandomNumberInRange(0, 2) == 0) {
                horseInfo.actionState = 6;
            } else {
                horseInfo.actionState = ANIMAL_ACTION_IDLE;    
            }
           
            horseInfo.flags |= HORSE_STATE_CHANGED;
            break;
        
        case HORSE_ACTION_COLLISION:
            
            horseInfo.speed = 0;
            horseInfo.stateTimer = 0;
            horseInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(horseInfo.entityIndex, 0);
            
            horseInfo.flags |= (HORSE_STATE_CHANGED | 0x80); 
            horseInfo.flags &= ~(0x40);
            
            break;

        case HORSE_ACTION_HAPPY:

            horseInfo.speed = 0;
            horseInfo.stateTimer = 0;
            horseInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(horseInfo.entityIndex, 48);
            
            horseInfo.actionState = ANIMAL_ACTION_IDLE;
            horseInfo.flags |= (HORSE_STATE_CHANGED | 0x80); 
            horseInfo.flags &= ~(0x40);
            
            playSfx(HORSE_HAPPY_SFX);
            
            break;

        case HORSE_ACTION_HIT:

            horseInfo.speed = 0;
            horseInfo.stateTimer = 0;
            horseInfo.unk_1B = 0;
            
            setEntityDirectionalAnimation(horseInfo.entityIndex, 0);
            
            horseInfo.actionState = ANIMAL_ACTION_IDLE;
            horseInfo.flags |= (HORSE_STATE_CHANGED | 0x80); 
            horseInfo.flags &= ~(0x40);
            
            playSfx(HORSE_NEIGH);
            
            break;

        default:
            break;
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateMiscAnimal);

void updateMiscAnimal(u8 index) {

    Vec3f movementVector;

    if ((gMiscAnimals[index].flags & MISC_ANIMAL_ACTIVE) && (gMiscAnimals[index].flags & MISC_ANIMAL_ENTITY_LOADED)) {

        if (checkEntityAnimationStateChanged(gMiscAnimals[index].entityIndex) || gMiscAnimals[index].actionState == MISC_ANIMAL_ACTION_RUNNING_AWAY) {

            switch (gMiscAnimals[index].animalType) {

                case MISC_ANIMAL_PLAYER_DOG:
                    updateMiscDog(index);
                    break;

                case MISC_ANIMAL_NPC_DOG:
                    updateVillageDog(index);
                    break;

                case MISC_ANIMAL_CAT:
                    updateCat(index);
                    break;

                case MISC_ANIMAL_HORSE:
                case MISC_ANIMAL_HORSE_2:
                    updateRanchHorse(index);
                    break;

                case MISC_ANIMAL_SHEEP:
                    updateWildSheep(index);
                    break;

                case MISC_ANIMAL_COW:
                    updateRanchCow(index);
                    break;
                case MISC_ANIMAL_FOX:
                    updateFox(index);
                    break;
                case MISC_ANIMAL_BUNNY:
                    updateBunny(index);
                    break;
                case MISC_ANIMAL_SQUIRREL:
                    updateSquirrel(index);
                    break;
                case MISC_ANIMAL_MONKEY:
                    updateMonkey(index);
                    break;
                case MISC_ANIMAL_SPARROW:
                    updateSparrow(index);
                    break;
                case MISC_ANIMAL_BIRD:
                    updateBird(index);
                    break;
                case MISC_ANIMAL_CRAB:
                    updateCrab(index);
                    break;
                case MISC_ANIMAL_SNAKE:
                    updateSnake(index);
                    break;
                case MISC_ANIMAL_WHITE_BUTTERFLY:
                    updateWhiteButterfly(index);
                    break;
                case MISC_ANIMAL_LADYBUG:
                    updateLadybug(index);
                    break;
                case MISC_ANIMAL_CICADA:
                    updateCicada(index);
                    break;
                case MISC_ANIMAL_HORNED_BEETLE:
                    updateHornedBeetle(index);
                    break;
                case MISC_ANIMAL_STAG_BEETLE:
                    updateStagBeetle(index);
                    break;
                case MISC_ANIMAL_DRAGONFLY:
                    updateDragonfly(index);
                    break;
                case MISC_ANIMAL_CRICKET:
                    updateCricket(index);
                    break;

            }

        }
         
        setEntityDirection(gMiscAnimals[index].entityIndex, convertWorldDirectionToScreenDirection(gMiscAnimals[index].direction, MAIN_MAP_INDEX));
        
        movementVector = getMovementVectorFromDirection(gMiscAnimals[index].speed, gMiscAnimals[index].direction, 0.0f);
        movementVector.y = gMiscAnimals[index].yDisplacement;
        
        setEntityMovementVector(gMiscAnimals[index].entityIndex, movementVector.x, movementVector.y, movementVector.z, gMiscAnimals[index].speed);
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateMiscDog);

void updateMiscDog(u8 index) {
    
    u16 randomValue;
    
    switch (gMiscAnimals[index].actionState) {

         case ANIMAL_ACTION_IDLE:

            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 10;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_STANDING_1_DIRECTIONAL);

             if (getRandomNumberInRange(0, 60) < 40) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            } else {
                 
                randomValue = getRandomNumberInRange(0, 20);

                if (randomValue < 7) {
                    gMiscAnimals[index].direction = randomValue;
                }

                randomValue = getRandomNumberInRange(0, 11);

                if (randomValue == 0) {
                    gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                }
                
                if (randomValue == 1) {
                    gMiscAnimals[index].actionState = DOG_ACTION_SITTING_DOWN;
                }
                
                if (randomValue == 2) {
                    gMiscAnimals[index].actionState = DOG_ACTION_STANDING_2;
                }

                if (randomValue == 3) {
                    gMiscAnimals[index].actionState = DOG_ACTION_RUNNING;
                }
                 
                if (randomValue == 4) {
                    gMiscAnimals[index].actionState = DOG_ACTION_BARKING_1;
                }
                
                if (randomValue == 5) {
                    gMiscAnimals[index].actionState = DOG_ACTION_EATING;
                }
                
                if (randomValue == 6) {
                    gMiscAnimals[index].actionState = DOG_ACTION_SNIFFING;
                }

                if (randomValue == 9) {
                    gMiscAnimals[index].actionState = DOG_ACTION_DIGGING;
                }
                 
                if (randomValue == 10) {
                    gMiscAnimals[index].actionState = DOG_ACTION_LOOKING;
                }
                 
                if (randomValue == 11) {
                    gMiscAnimals[index].actionState = DOG_ACTION_BARKING_2;
                }             
                 
            }

            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case ANIMAL_ACTION_WALKING:
            gMiscAnimals[index].speed = 1;
            gMiscAnimals[index].timer = 10;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_WALKING_DIRECTIONAL);

            randomValue = getRandomNumberInRange(0, 19);
            
            if (randomValue < 10) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
            } else if (randomValue < 15) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            } else {
                gMiscAnimals[index].actionState = DOG_ACTION_RUNNING;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            break;
        
        case DOG_ACTION_SITTING_DOWN:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_SITTING_2_DIRECTIONAL);
            
            gMiscAnimals[index].actionState = DOG_ACTION_SITTING;
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case DOG_ACTION_STANDING_2:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 10;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_STANDING_2_DIRECTIONAL);

            randomValue = getRandomNumberInRange(0, 20);
            
            if (randomValue < 10) {

                gMiscAnimals[index].actionState = DOG_ACTION_STANDING_2;

            } else {

                if (9 < randomValue && randomValue < 12) {
                    gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
                } 
                if (11 < randomValue && randomValue < 14) {
                    gMiscAnimals[index].actionState = DOG_ACTION_SITTING_BRIEFLY;
                }
                if (13 < randomValue && randomValue < 16) {
                    gMiscAnimals[index].actionState = DOG_ACTION_ON_BELLY;   
                }
                if (15 < randomValue && randomValue < 18) {
                    gMiscAnimals[index].actionState = DOG_ACTION_EAR_FLAPPING;   
                }
                if (17 < randomValue && randomValue < 20) {
                    gMiscAnimals[index].actionState = DOG_ACTION_SITTING_SNIFFING;   
                }

            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_RUNNING:
            gMiscAnimals[index].speed = 2;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_RUNNING_DIRECTIONAL);

            randomValue = getRandomNumberInRange(0, 19);
            
            if (randomValue >= 10) {

                if (9 < randomValue && randomValue < 13) {
                    gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
                } 
                if (12 < randomValue && randomValue < 16) {
                    gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                }
                if (15 < randomValue && randomValue < 19) {
                    gMiscAnimals[index].actionState = DOG_ACTION_JUMPING_1;   
                }

            } else {
                gMiscAnimals[index].actionState = DOG_ACTION_RUNNING;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case DOG_ACTION_BARKING_1:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_BARKING_1_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = DOG_ACTION_BARKING_1;
            } else {
                gMiscAnimals[index].actionState = DOG_ACTION_STANDING_2;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_EATING:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_EATING_DIRECTIONAL);

            if (getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            } else {
                gMiscAnimals[index].actionState = DOG_ACTION_EATING;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
        case DOG_ACTION_SNIFFING:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_SNIFFING_DIRECTIONAL);

            if (getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            } else {
                gMiscAnimals[index].actionState = DOG_ACTION_SNIFFING;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_URINATING:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_URINATING_DIRECTIONAL);

            if (getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            } else {
                gMiscAnimals[index].actionState = DOG_ACTION_URINATING;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 9:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_184_DIRECTIONAL);

            gMiscAnimals[index].actionState = 26;
            
            break;

        case DOG_ACTION_DIGGING:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 10;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_DIGGING_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = DOG_ACTION_DIGGING;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_SITTING_BRIEFLY:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 10;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_SITTING_1_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = DOG_ACTION_SITTING_BRIEFLY;
            } else {
                gMiscAnimals[index].actionState = DOG_ACTION_STANDING_2;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_ON_BELLY:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 10;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_ON_BELLY_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = DOG_ACTION_ON_BELLY;
            } else {
                gMiscAnimals[index].actionState = DOG_ACTION_STANDING_2;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            break;
     
        case DOG_ACTION_EAR_FLAPPING:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_EAR_FLAPPING_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = DOG_ACTION_EAR_FLAPPING;
            } else {
                gMiscAnimals[index].actionState = DOG_ACTION_STANDING_2;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
        case DOG_ACTION_SITTING_SNIFFING:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_SITTING_SNIFFING_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = DOG_ACTION_SITTING_SNIFFING;
            } else {
                gMiscAnimals[index].actionState = DOG_ACTION_STANDING_2;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_SITTING:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 10;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_SITTING_1_DIRECTIONAL);

            randomValue = getRandomNumberInRange(0, 14);
            
            if (randomValue < 10) {
                gMiscAnimals[index].actionState = DOG_ACTION_SITTING;
            } 
            if (randomValue == 10) {
                gMiscAnimals[index].actionState = DOG_ACTION_STANDING_UP;
            } 
            if (randomValue == 11) {
                gMiscAnimals[index].actionState = DOG_ACTION_SITTING_HAPPY;
            }  
            if (randomValue == 12) {
                gMiscAnimals[index].actionState = DOG_ACTION_SLEEPING;
            }
            if (randomValue == 13) {
                gMiscAnimals[index].actionState = DOG_ACTION_SCRATCHING;
            }
            if (randomValue == 14) {
                gMiscAnimals[index].actionState = DOG_ACTION_SITTING_LOOKING;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
        case DOG_ACTION_SITTING_HAPPY:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_SITTING_HAPPY_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = DOG_ACTION_SITTING_HAPPY;
            } else {
                gMiscAnimals[index].actionState = DOG_ACTION_SITTING;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
                
        case DOG_ACTION_SLEEPING:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_SLEEPING_2_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = DOG_ACTION_SLEEPING;
            } else {
                gMiscAnimals[index].actionState = DOG_ACTION_SITTING;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
                
        case DOG_ACTION_SCRATCHING:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_SCRATCHING_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = DOG_ACTION_SCRATCHING;
            } else {
                gMiscAnimals[index].actionState = DOG_ACTION_SITTING;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
                
        case DOG_ACTION_SITTING_LOOKING:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 10;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_SITTING_LOOKING_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = DOG_ACTION_SITTING_LOOKING;
            } else {
                gMiscAnimals[index].actionState = DOG_ACTION_SITTING;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
                 
        case DOG_ACTION_JUMPING_1:
            gMiscAnimals[index].speed = 1;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_JUMPING_1_DIRECTIONAL);

            gMiscAnimals[index].actionState = DOG_ACTION_JUMPING_2;
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;       
                 
        case DOG_ACTION_JUMPING_2:
            gMiscAnimals[index].speed = 2;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_JUMPING_2_DIRECTIONAL);

            gMiscAnimals[index].actionState = DOG_ACTION_RUNNING_2;
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;       

        case DOG_ACTION_RUNNING_2:
            gMiscAnimals[index].speed = 1;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_RUNNING_2_DIRECTIONAL);

            gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;      

        case DOG_ACTION_LOOKING:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_LOOKING_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = DOG_ACTION_LOOKING;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;      

        case DOG_ACTION_BARKING_2:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_BARKING_2_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = DOG_ACTION_BARKING_2;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;      

        case 26:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_192_DIRECTIONAL);

            gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;      

        case DOG_ACTION_STANDING_UP:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, DOG_ANIMATION_SITTING_2_DIRECTIONAL);

            gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;      
        
     }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateVillageDog);

void updateVillageDog(u8 index) {

    u16 randomValue;
    
    switch (gMiscAnimals[index].actionState) {

         case ANIMAL_ACTION_IDLE:

            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 0);

             if (getRandomNumberInRange(0, 60) < 40) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            } else {
                 
                randomValue = getRandomNumberInRange(0, 20);

                if (randomValue < 7) {
                    gMiscAnimals[index].direction = randomValue;
                }

                randomValue = getRandomNumberInRange(0, 8);

                if (randomValue == 0) {
                    gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                }
                
                if (randomValue == 1) {
                    gMiscAnimals[index].actionState = 2;
                }
                
                if (randomValue == 2) {
                    gMiscAnimals[index].actionState = 3;
                }

                if (randomValue == 3) {
                    gMiscAnimals[index].actionState = 4;
                }
                 
                if (randomValue == 4) {
                    gMiscAnimals[index].actionState = 5;
                }
                
                if (randomValue == 5) {
                    gMiscAnimals[index].actionState = 6;
                }
                
                if (randomValue == 6) {
                    gMiscAnimals[index].actionState = 7;
                }

                if (randomValue == 7) {
                    gMiscAnimals[index].actionState = 8;
                }
                 
                if (randomValue == 8) {
                    gMiscAnimals[index].actionState = 9;
                }
                 
            }

            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case ANIMAL_ACTION_WALKING:
            gMiscAnimals[index].speed = 1;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 8);

            randomValue = getRandomNumberInRange(0, 19);
            
            if (randomValue < 10) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
            } else if (randomValue < 15) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            } else {
                gMiscAnimals[index].actionState = 4;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            break;
        
        case 2:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 48);
            
            gMiscAnimals[index].actionState = 12;
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case 3:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 32);

            randomValue = getRandomNumberInRange(0, 20);
            
            if (randomValue >= 10) {

                if (9 < randomValue && randomValue < 13) {
                    gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
                } 
                if (13 < randomValue && randomValue < 17) {
                    gMiscAnimals[index].actionState = 10;
                }
                if (16 < randomValue && randomValue < 20) {
                    gMiscAnimals[index].actionState = 11;   
                }
                
            } else {
                gMiscAnimals[index].actionState = 3;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 4:
            gMiscAnimals[index].speed = 2;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 16);

            randomValue = getRandomNumberInRange(0, 19);
            
            if (randomValue < 10) {
                gMiscAnimals[index].actionState = 4;
            } else if (randomValue < 15) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case 5:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 80);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = 5;
            } else {
                gMiscAnimals[index].actionState = 3;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 6:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 88);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = 6;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
        case 7:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 96);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = 7;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 8:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 112);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = 8;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 9:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 104);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = 9;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 10:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 24);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = 10;
            } else {
                gMiscAnimals[index].actionState = 3;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 11:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 56);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = 11;
            } else {
                gMiscAnimals[index].actionState = 3;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 12:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 40);

            randomValue = getRandomNumberInRange(0, 12);
            
            if (randomValue < 10) {
                gMiscAnimals[index].actionState = 12;
            } 
            if (randomValue == 10) {
                gMiscAnimals[index].actionState = 15;
            } 
            if (randomValue == 11) {
                gMiscAnimals[index].actionState = 13;
            }  
            if (randomValue == 12) {
                gMiscAnimals[index].actionState = 14;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            break;
     
        case 13:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 64);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = 13;
            } else {
                gMiscAnimals[index].actionState = 14;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
        case 14:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 72);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = 14;
            } else {
                gMiscAnimals[index].actionState = 14;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 15:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 48);

            gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
     }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateCat);

void updateCat(u8 index) {
    
    u32 randomValue;
    u16 randomValue2;
    u16 randomValue3;
    u8 tempDirection;
    
    switch (gMiscAnimals[index].actionState) {

        case ANIMAL_ACTION_IDLE:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 0);

            if (getRandomNumberInRange(0, 60) < 40) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            } else {

                randomValue = getRandomNumberInRange(0, 10);

                if (randomValue < 7) {
                    randomValue &= 0xFFFE;
                    randomValue2 = randomValue;
                    gMiscAnimals[index].direction = randomValue2;
                }

                randomValue = getRandomNumberInRange(0, 4);

                if (randomValue == 0) {
                    gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                }
                
                if (randomValue == 1) {
                    gMiscAnimals[index].actionState = 2;
                }
                
                if (randomValue == 2) {
                    gMiscAnimals[index].actionState = 3;
                }

                if (randomValue == 3) {
                    gMiscAnimals[index].actionState = 4;
                }

            }

            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case ANIMAL_ACTION_WALKING:
            gMiscAnimals[index].speed = 1;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 8);

            randomValue2 = getRandomNumberInRange(0, 19);
            
            if (randomValue2 < 10) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
            } else if (randomValue2 < 15) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            } else {
                gMiscAnimals[index].actionState = 5;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            playSfx(CAT_MEOW);
            break;

        case 2:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 32);

            randomValue3 = getRandomNumberInRange(0, 20);
            
            if (randomValue3 >= 10) {

                if (9 < randomValue3 && randomValue3 < 13) {
                    gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
                } 
                if (13 < randomValue3 && randomValue3 < 17) {
                    gMiscAnimals[index].actionState = 6;
                }
                if (16 < randomValue3 && randomValue3 < 20) {
                    gMiscAnimals[index].actionState = 7;   
                }
                
            } else {
                gMiscAnimals[index].actionState = 2;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 3:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 24);

            randomValue = getRandomNumberInRange(0, 19);

            if (randomValue >= 10) {

                if (randomValue >= 15) {
                    gMiscAnimals[index].actionState = 2;
                } else {
                    gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
                }
                
            } else {
                gMiscAnimals[index].actionState = 3;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
        case 4:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityAnimation(gMiscAnimals[index].entityIndex, 56);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = 4;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
        case 5:
            gMiscAnimals[index].speed = 1;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 16);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = 5;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
       case 6:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 48);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = 6;
            } else {
                gMiscAnimals[index].actionState = 2;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;     

        case 7:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityAnimation(gMiscAnimals[index].entityIndex, 57);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = 7;
            } else {
                gMiscAnimals[index].actionState = 2;
            }

            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateRanchHorse);

void updateRanchHorse(u8 index) {

    u16 randomValue;
    
    switch (gMiscAnimals[index].actionState) {

         case ANIMAL_ACTION_IDLE:

            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 0);

             if (getRandomNumberInRange(0, 60) < 56) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            } else {
                 
                randomValue = getRandomNumberInRange(0, 8);

                if (randomValue < 7) {
                    gMiscAnimals[index].direction = randomValue;
                }

                 gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                 
            }

            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case ANIMAL_ACTION_WALKING:
            gMiscAnimals[index].speed = 1;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 8);
            
            if (getRandomNumberInRange(0, 19) < 4) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

     }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateWildSheep);

void updateWildSheep(u8 index) {

    u16 randomValue;
    u8 tempDirection;
    
    switch (gMiscAnimals[index].actionState) {

        case ANIMAL_ACTION_IDLE:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 0);

            if (getRandomNumberInRange(0, 60) < 40) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            } else {

                randomValue = getRandomNumberInRange(0, 20);

                if (randomValue < 7) {
                    gMiscAnimals[index].direction = randomValue;
                }

                randomValue = getRandomNumberInRange(0, 2);

                if (randomValue == 0) {
                    gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                }
                
                if (randomValue == 1) {
                    gMiscAnimals[index].actionState = 2;
                }
                
                if (randomValue == 2) {
                    gMiscAnimals[index].actionState = 3;
                }

            }

            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case ANIMAL_ACTION_WALKING:
            gMiscAnimals[index].speed = 1;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 8);

            if (getRandomNumberInRange(0, 20) < 10) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case 2:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 16);

            if (!getRandomNumberInRange(0, 2)) {
                gMiscAnimals[index].actionState = 2;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 3:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 24);

            gMiscAnimals[index].actionState = 4;
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
        case 4:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 32);

            randomValue = getRandomNumberInRange(0, 11);
            
            if (randomValue < 10) {
                gMiscAnimals[index].actionState = 4;
            }
            
            if (randomValue == 10) {
                gMiscAnimals[index].actionState = 4;
            }
            
            if (randomValue == 11) {
                gMiscAnimals[index].actionState = 6;
            }

            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
        case 5:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 40);

            if (getRandomNumberInRange(0, 4) < 4) {
                gMiscAnimals[index].actionState = 5;
            } else {
                gMiscAnimals[index].actionState = 4;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
       case 6:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 24);

            gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;     

    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateRanchCow);

void updateRanchCow(u8 index) {

    u16 randomValue;
    u8 tempDirection;
    
    switch (gMiscAnimals[index].actionState) {

        case ANIMAL_ACTION_IDLE:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 0);

            if (getRandomNumberInRange(0, 60) < 40) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            } else {

                randomValue = getRandomNumberInRange(0, 20);

                if (randomValue < 7) {
                    gMiscAnimals[index].direction = randomValue;
                }

                randomValue = getRandomNumberInRange(0, 5);

                if (randomValue == 0) {
                    gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                }
                
                if (randomValue == 1) {
                    gMiscAnimals[index].actionState = 2;
                }
                
                if (randomValue == 2) {
                    gMiscAnimals[index].actionState = 3;
                }
                
                if (randomValue == 3) {
                    gMiscAnimals[index].actionState = 4;
                }

                if (randomValue == 4) {
                    gMiscAnimals[index].actionState = 5;
                }
                
                if (randomValue == 5) {
                    gMiscAnimals[index].actionState = 6;
                }
            }

            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case ANIMAL_ACTION_WALKING:
            gMiscAnimals[index].speed = 1;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 8);

            if (getRandomNumberInRange(0, 20) < 10) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case 2:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 32);

            randomValue = getRandomNumberInRange(0, 2);
            
            if (randomValue == 0) {
                gMiscAnimals[index].actionState = 2;
            }
            
            if (randomValue == 1) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            if (randomValue == 2) {
                gMiscAnimals[index].actionState = 9;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 3:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 16);

            gMiscAnimals[index].actionState = 7;
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
        case 4:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 56);

            gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
        case 5:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 64);

            gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
       case 6:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 72);

            gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;     

        case 7:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 24);

            randomValue = getRandomNumberInRange(0, 11);
            
            if (randomValue < 10) {
                gMiscAnimals[index].actionState = 7;
            }
            
            if (randomValue == 10) {
                gMiscAnimals[index].actionState = 8;
            }
            
            if (randomValue == 11) {
                gMiscAnimals[index].actionState = 10;
            }

            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            
            break;

        case 8:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 40);

            if (getRandomNumberInRange(0, 4) < 4) {
                 gMiscAnimals[index].actionState = 8;
            } else {
                 gMiscAnimals[index].actionState = 7;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
       
        case 9:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 48);

            gMiscAnimals[index].actionState = 2;
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 10:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 16);

            gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;


    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateFox);

void updateFox(u8 index) {
    
    u16 randomValue;
    u8 tempDirection;
    
    switch (gMiscAnimals[index].actionState) {

        case ANIMAL_ACTION_IDLE:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 0);

            if (getRandomNumberInRange(0, 60) < 40) {
                
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
                
            } else {
                randomValue = getRandomNumberInRange(0, 10);

                if (randomValue < 7) {
                    gMiscAnimals[index].direction = randomValue;
                }

                randomValue = getRandomNumberInRange(0, 2);

                if (randomValue == 0) {
                    gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                }
                
                if (randomValue == 1) {
                    gMiscAnimals[index].actionState = 2;
                }
                
                if (randomValue == 2) {
                    gMiscAnimals[index].actionState = 3;
                }
                
            }

            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case ANIMAL_ACTION_WALKING:
            gMiscAnimals[index].speed = 1;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 8);

            if (getRandomNumberInRange(0, 19) < 10) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case 2:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 16);

            if (getRandomNumberInRange(0, 20) < 10) {
                gMiscAnimals[index].actionState = 2;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 3:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 24);
            
            if (getRandomNumberInRange(0, 19) < 10) {
                gMiscAnimals[index].actionState = 3;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }

            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case MISC_ANIMAL_ACTION_RUNNING_AWAY:
            gMiscAnimals[index].speed = 4;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 8);

            tempDirection = calculateAnimalDirectionToPlayer(entities[gMiscAnimals[index].entityIndex].coordinates.x, entities[gMiscAnimals[index].entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);

            gMiscAnimals[index].direction = (tempDirection + 4) % 8;
            
            if (!getRandomNumberInRange(0, 30)) {
                gMiscAnimals[index].flags &= ~MISC_ANIMAL_RUNNING_AWAY;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            
            break;

    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateBunny);

void updateBunny(u8 index) {

    u16 randomValue;
    u8 tempDirection;
    
    switch (gMiscAnimals[index].actionState) {

        case ANIMAL_ACTION_IDLE:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, BUNNY_ANIMATION_STANDING_DIRECTIONAL);

            if (getRandomNumberInRange(0, 60) < 40) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            } else {

                randomValue = getRandomNumberInRange(0, 10);

                if (randomValue < 7) {
                    gMiscAnimals[index].direction = randomValue;
                }

                randomValue = getRandomNumberInRange(0, 2);

                if (randomValue == 0) {
                    gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                }
                
                if (randomValue == 1) {
                    gMiscAnimals[index].actionState = 2;
                }
                
                if (randomValue == 2) {
                    gMiscAnimals[index].actionState = 3;
                }
                
            }

            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case ANIMAL_ACTION_WALKING:
            gMiscAnimals[index].speed = 1;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, BUNNY_ANIMATION_HOPPING_DIRECTIONAL);

            if (getRandomNumberInRange(0, 19) < 10) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case 2:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, BUNNY_ANIMATION_STANDING_2_DIRECTIONAL);

            if (getRandomNumberInRange(0, 20) < 10) {
                gMiscAnimals[index].actionState = 2;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 3:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            if (getRandomNumberInRange(0, 1)) {
                setEntityAnimation(gMiscAnimals[index].entityIndex, BUNNY_ANIMATION_LOOK_AROUND_SW);
            } else {
                setEntityAnimation(gMiscAnimals[index].entityIndex, BUNNY_ANIMATION_LOOK_AROUND_SE);
            }

            gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case MISC_ANIMAL_ACTION_RUNNING_AWAY:
            gMiscAnimals[index].speed = 4;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, BUNNY_ANIMATION_HOPPING_DIRECTIONAL);

            tempDirection = calculateAnimalDirectionToPlayer(entities[gMiscAnimals[index].entityIndex].coordinates.x, entities[gMiscAnimals[index].entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);

            gMiscAnimals[index].direction = (tempDirection + 4) % 8;
            
            if (!getRandomNumberInRange(0, 30)) {
                gMiscAnimals[index].flags &= ~MISC_ANIMAL_RUNNING_AWAY;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            
            break;

    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateSquirrel);

void updateSquirrel(u8 index) {

    u16 randomValue;
    u8 tempDirection;
    
    switch (gMiscAnimals[index].actionState) {

        case ANIMAL_ACTION_IDLE:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 0);

            if (getRandomNumberInRange(0, 60) < 40) {
                
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
                
            } else {
                
                randomValue = getRandomNumberInRange(0, 10);

                if (randomValue < 7) {
                    gMiscAnimals[index].direction = randomValue;
                }

                randomValue = getRandomNumberInRange(0, 1);

                if (randomValue == 0) {
                    gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                }
                
                if (randomValue == 1) {
                    gMiscAnimals[index].actionState = 2;
                }
                
            } 
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;


        case ANIMAL_ACTION_WALKING:
            gMiscAnimals[index].speed = 1;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 8);

            if (getRandomNumberInRange(0, 19) < 10) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            
            break;
        
        case 2:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 16);

            if (getRandomNumberInRange(0, 20) < 10) {
                gMiscAnimals[index].actionState = 2;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;


    
        case 16:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 0);

            gMiscAnimals[index].actionState = 16;
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            
            break;

        case MISC_ANIMAL_ACTION_ESCAPING_UPWARD:
            setEntityCollidable(gMiscAnimals[index].entityIndex, FALSE);
            setEntityYMovement(gMiscAnimals[index].entityIndex, FALSE);
            setEntityShadow(gMiscAnimals[index].entityIndex, NO_SHADOW_SPRITE);

            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].yDisplacement = 2;

            setEntityAnimation(gMiscAnimals[index].entityIndex, 25);

            gMiscAnimals[index].timer++;
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            if (gMiscAnimals[index].timer == 6) {
                deactivateEntity(gMiscAnimals[index].entityIndex);
                gMiscAnimals[index].flags = 0;
            }
            
            break;
        
       case MISC_ANIMAL_ACTION_RUNNING_AWAY:
            gMiscAnimals[index].speed = 4;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 8);
            
            tempDirection = calculateAnimalDirectionToPlayer(entities[gMiscAnimals[index].entityIndex].coordinates.x, entities[gMiscAnimals[index].entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);

            gMiscAnimals[index].direction = (tempDirection + 4) % 8;
            
            if (!getRandomNumberInRange(0, 30)) {
                gMiscAnimals[index].flags &= ~MISC_ANIMAL_RUNNING_AWAY;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateMonkey);

void updateMonkey(u8 index) {

    u16 randomValue;
    u8 tempDirection;
    
    switch (gMiscAnimals[index].actionState) {

        case ANIMAL_ACTION_IDLE:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 0);

            if (getRandomNumberInRange(0, 60) >= 40) {

                randomValue = getRandomNumberInRange(0, 10);

                if (randomValue < 7) {
                    gMiscAnimals[index].direction = randomValue;
                }

                randomValue = getRandomNumberInRange(0, 2);

                if (randomValue == 0) {
                    gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
                }
                
                if (randomValue == 1) {
                    gMiscAnimals[index].actionState = 2;
                }
                
                if (randomValue == 2) {
                    gMiscAnimals[index].actionState = 3;
                }
                
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }

            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;


        case ANIMAL_ACTION_WALKING:
            gMiscAnimals[index].speed = 1;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 8);

            if (getRandomNumberInRange(0, 19) < 10) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;



        case 2:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 16);

            if (getRandomNumberInRange(0, 20) < 10) {
                gMiscAnimals[index].actionState = 2;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            playSfx(MONKEY_SFX);
            
            break;


        case 3:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityAnimation(gMiscAnimals[index].entityIndex, 34);

            gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
    
        case 16:
            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 0);

            gMiscAnimals[index].actionState = 16;
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            
            break;

        case MISC_ANIMAL_ACTION_ESCAPING_UPWARD:

            setEntityCollidable(gMiscAnimals[index].entityIndex, FALSE);
            setEntityYMovement(gMiscAnimals[index].entityIndex, FALSE);
            setEntityShadow(gMiscAnimals[index].entityIndex, NO_SHADOW_SPRITE);

            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].yDisplacement = 2;

            setEntityAnimation(gMiscAnimals[index].entityIndex, 29);

            gMiscAnimals[index].timer++;
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            if (gMiscAnimals[index].timer == 6) {
                deactivateEntity(gMiscAnimals[index].entityIndex);
                gMiscAnimals[index].flags = 0;
            }
            
            break;
        
       case MISC_ANIMAL_ACTION_RUNNING_AWAY:
            gMiscAnimals[index].speed = 4;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 8);
            
            tempDirection = calculateAnimalDirectionToPlayer(entities[gMiscAnimals[index].entityIndex].coordinates.x, entities[gMiscAnimals[index].entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);

            gMiscAnimals[index].direction = (tempDirection + 4) % 8;
            
            if (!getRandomNumberInRange(0, 30)) {
                gMiscAnimals[index].flags &= ~MISC_ANIMAL_RUNNING_AWAY;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            break;


    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateSparrow);

void updateSparrow(u8 index) {

    u16 randomValue;
    
    switch (gMiscAnimals[index].actionState) {

        case ANIMAL_ACTION_IDLE:

            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 0);
            
            if (getRandomNumberInRange(0, 60) < 40) {

                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            
            } else {
                
                randomValue = getRandomNumberInRange(0, 10);
                
                if (randomValue < 7) {
                    gMiscAnimals[index].direction = randomValue;
                }

                if (getRandomNumberInRange(0, 30) >= 28) {
                    gMiscAnimals[index].actionState = MISC_ANIMAL_ACTION_RUNNING_AWAY;
                } else {
                    gMiscAnimals[index].actionState = 1;
                }
                
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case 1:

            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            randomValue = getRandomNumberInRange(0, 3); 

            switch (randomValue) {

                case 0:
                    setEntityAnimation(gMiscAnimals[index].entityIndex, 16);
                    break;
                case 1:
                    setEntityAnimation(gMiscAnimals[index].entityIndex, 17);
                    break;
                case 2:
                    setEntityAnimation(gMiscAnimals[index].entityIndex, 18);
                    break;
                
                case 3:
                    setEntityAnimation(gMiscAnimals[index].entityIndex, 19);
                    break;
            } 
                
            if (getRandomNumberInRange(0, 60) < 40) {
                gMiscAnimals[index].actionState = 1;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            playSfx(BIRD_CHIRP_2);
            
            break;

        case MISC_ANIMAL_ACTION_RUNNING_AWAY:

            setEntityCollidable(gMiscAnimals[index].entityIndex, FALSE);
            setEntityTracksCollisions(gMiscAnimals[index].entityIndex, FALSE);
            enableEntityMovement(gMiscAnimals[index].entityIndex, FALSE);
            setEntityYMovement(gMiscAnimals[index].entityIndex, FALSE);
            setEntityShadow(gMiscAnimals[index].entityIndex, NO_SHADOW_SPRITE);
            
            entities[gMiscAnimals[index].entityIndex].yOffset = 0;
            
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 8);
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            if (gMiscAnimals[index].timer < 129) {
                gMiscAnimals[index].speed = 4;
                gMiscAnimals[index].yDisplacement = 2;
                gMiscAnimals[index].timer++;
            } else {
                deactivateEntity(gMiscAnimals[index].entityIndex);
                gMiscAnimals[index].flags = 0;
            }
            
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateBird);

void updateBird(u8 index) {
    
    u16 randomValue;
    
    switch (gMiscAnimals[index].actionState) {

        case ANIMAL_ACTION_IDLE:

            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 0);
            
            if (getRandomNumberInRange(0, 60) < 40) {

                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            
            } else {
                
                randomValue = getRandomNumberInRange(0, 10);
                
                if (randomValue < 7) {
                    gMiscAnimals[index].direction = randomValue;
                }

                if (getRandomNumberInRange(0, 30) >= 28) {
                    gMiscAnimals[index].actionState = MISC_ANIMAL_ACTION_RUNNING_AWAY;
                } else {
                    gMiscAnimals[index].actionState = 1;
                }
                
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case 1:

            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            randomValue = getRandomNumberInRange(0, 3); 

            switch (randomValue) {

                case 0:
                    setEntityAnimation(gMiscAnimals[index].entityIndex, 16);
                    break;
                case 1:
                    setEntityAnimation(gMiscAnimals[index].entityIndex, 17);
                    break;
                case 2:
                    setEntityAnimation(gMiscAnimals[index].entityIndex, 18);
                    break;
                
                case 3:
                    setEntityAnimation(gMiscAnimals[index].entityIndex, 19);
                    break;
            } 
                
            if (getRandomNumberInRange(0, 60) < 40) {
                gMiscAnimals[index].actionState = 1;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            if (!getRandomNumberInRange(0, 1)) {
                playSfx(BIRD_1_SFX);
            } else {
                playSfx(BIRD_2_SFX);
            }
            
            break;

        case MISC_ANIMAL_ACTION_RUNNING_AWAY:

            setEntityCollidable(gMiscAnimals[index].entityIndex, FALSE);
            setEntityTracksCollisions(gMiscAnimals[index].entityIndex, FALSE);
            enableEntityMovement(gMiscAnimals[index].entityIndex, FALSE);
            setEntityYMovement(gMiscAnimals[index].entityIndex, FALSE);
            setEntityShadow(gMiscAnimals[index].entityIndex, NO_SHADOW_SPRITE);
            entities[gMiscAnimals[index].entityIndex].yOffset = 0;
            
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 8);

            gMiscAnimals[index].speed = 4;
            gMiscAnimals[index].yDisplacement = 2;
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            gMiscAnimals[index].timer++;
                    
            break;

    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateCrab);

void updateCrab(u8 index) {
    
    u32 randomValue;
    u16 randomValue2;
    
    switch (gMiscAnimals[index].actionState) {

        case ANIMAL_ACTION_IDLE:

            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 0);
            
            if (getRandomNumberInRange(0, 60) >= 40) {

                randomValue = getRandomNumberInRange(0, 10);

                if (randomValue < 7) {
                    // ???
                    randomValue &= ~3;
                    randomValue2 = randomValue;
                    gMiscAnimals[index].direction = randomValue2;
                } 
                
                gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
            
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case ANIMAL_ACTION_WALKING:

            gMiscAnimals[index].speed = 1;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 8);

            if (getRandomNumberInRange(0, 19) < 10) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case MISC_ANIMAL_ACTION_RUNNING_AWAY:

            setEntityCollidable(gMiscAnimals[index].entityIndex, FALSE);
            setEntityYMovement(gMiscAnimals[index].entityIndex, FALSE);
            gMiscAnimals[index].direction = DIRECTION_E;
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 8);
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            if (gMiscAnimals[index].timer < 17) {
                gMiscAnimals[index].speed = 4;
                gMiscAnimals[index].yDisplacement = 0;
                gMiscAnimals[index].timer++;
            } else {
                deactivateEntity(gMiscAnimals[index].entityIndex);
                gMiscAnimals[index].flags = 0;
            }
                    
            break;
            
    }
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateSnake);

void updateSnake(u8 index) {

    u16 randomValue;
    
    switch (gMiscAnimals[index].actionState) {

        case ANIMAL_ACTION_IDLE:

            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 0);
            
            if (getRandomNumberInRange(0, 60) >= 40) {
                
                randomValue = getRandomNumberInRange(0, 10);
                
                if (randomValue < 7) {
                    gMiscAnimals[index].direction = randomValue;
                }
                
                gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
            
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case ANIMAL_ACTION_WALKING:

            gMiscAnimals[index].speed = 1;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
            
            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 8);

            if (getRandomNumberInRange(0, 19) < 10) {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_WALKING;
            } else {
                gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            }
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case MISC_ANIMAL_ACTION_RUNNING_AWAY:

            setEntityDirectionalAnimation(gMiscAnimals[index].entityIndex, 8);
            
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            if (gMiscAnimals[index].timer < 33) {
                gMiscAnimals[index].speed = 4;
                gMiscAnimals[index].yDisplacement = 0;
                gMiscAnimals[index].timer++;
            } else {
                deactivateEntity(gMiscAnimals[index].entityIndex);
                gMiscAnimals[index].flags = 0;
            }
                    
            break;
            
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateWhiteButterfly);

void updateWhiteButterfly(u8 index) {

    switch (gMiscAnimals[index].actionState) {

        case ANIMAL_ACTION_IDLE:
        case INSECT_ACTION_RELEASED:

            setEntityCollidable(gMiscAnimals[index].entityIndex, FALSE);
            setEntityTracksCollisions(gMiscAnimals[index].entityIndex, FALSE);
    
            entities[gMiscAnimals[index].entityIndex].yOffset = 32;
    
            gMiscAnimals[index].speed = 1;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
    
            setEntityAnimation(gMiscAnimals[index].entityIndex, 2);
    
            gMiscAnimals[index].direction = getRandomNumberInRange(0, 7);
            gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            
            break;
        
        default:
            break;
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateLadybug);

void updateLadybug(u8 index) {

    switch (gMiscAnimals[index].actionState) {

        case ANIMAL_ACTION_IDLE:
        case INSECT_ACTION_RELEASED:

            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;
    
            setEntityAnimation(gMiscAnimals[index].entityIndex, 0);

            gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            break;
        
        default:
            break;
    
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateCicada);

void updateCicada(u8 index) {

    switch (gMiscAnimals[index].actionState) {

        case ANIMAL_ACTION_IDLE:

            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityAnimation(gMiscAnimals[index].entityIndex, 0);

            entities[gMiscAnimals[index].entityIndex].yOffset = 64;

            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            if (!(5 < gHour && gHour < 16)) {
                playSfx(CICADA_2_SFX);
            } else {
                playSfx(CICADA_1_SFX);
            }
            
            break;
        
        case INSECT_ACTION_RELEASED:

            setEntityCollidable(gMiscAnimals[index].entityIndex, FALSE);
            setEntityTracksCollisions(gMiscAnimals[index].entityIndex, FALSE);
            enableEntityMovement(gMiscAnimals[index].entityIndex, FALSE);
            setEntityYMovement(gMiscAnimals[index].entityIndex, FALSE);
            setEntityShadow(gMiscAnimals[index].entityIndex, NO_SHADOW_SPRITE);

            entities[gMiscAnimals[index].entityIndex].yOffset = 0;

            setEntityAnimation(gMiscAnimals[index].entityIndex, 2);

            gMiscAnimals[index].speed = 4;
            gMiscAnimals[index].yDisplacement = 2;

            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            gMiscAnimals[index].timer++;
            
            break;    
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateHornedBeetle);

void updateHornedBeetle(u8 index) {

     switch (gMiscAnimals[index].actionState) {

        case ANIMAL_ACTION_IDLE:

            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityAnimation(gMiscAnimals[index].entityIndex, 0);

            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            break;
        
        case INSECT_ACTION_RELEASED:

            setEntityCollidable(gMiscAnimals[index].entityIndex, FALSE);
            setEntityTracksCollisions(gMiscAnimals[index].entityIndex, FALSE);
            enableEntityMovement(gMiscAnimals[index].entityIndex, FALSE);
            setEntityYMovement(gMiscAnimals[index].entityIndex, FALSE);
            setEntityShadow(gMiscAnimals[index].entityIndex, NO_SHADOW_SPRITE);

            entities[gMiscAnimals[index].entityIndex].yOffset = 0;

            setEntityAnimation(gMiscAnimals[index].entityIndex, 4);

            gMiscAnimals[index].speed = 4;
            gMiscAnimals[index].yDisplacement = 2;

            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            gMiscAnimals[index].timer++;
            
            break;    
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateStagBeetle);

void updateStagBeetle(u8 index) {

    switch (gMiscAnimals[index].actionState) {

        case ANIMAL_ACTION_IDLE:

            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityAnimation(gMiscAnimals[index].entityIndex, 0);

            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            break;
        
        case INSECT_ACTION_RELEASED:

            setEntityCollidable(gMiscAnimals[index].entityIndex, FALSE);
            setEntityTracksCollisions(gMiscAnimals[index].entityIndex, FALSE);
            enableEntityMovement(gMiscAnimals[index].entityIndex, FALSE);
            setEntityYMovement(gMiscAnimals[index].entityIndex, FALSE);
            setEntityShadow(gMiscAnimals[index].entityIndex, NO_SHADOW_SPRITE);

            entities[gMiscAnimals[index].entityIndex].yOffset = 0;

            setEntityAnimation(gMiscAnimals[index].entityIndex, 4);

            gMiscAnimals[index].speed = 4;
            gMiscAnimals[index].yDisplacement = 2;

            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            gMiscAnimals[index].timer++;
            
            break;    
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateDragonfly);

void updateDragonfly(u8 index) {

    u16 randomValue;
    
    switch (gMiscAnimals[index].actionState) {

        case ANIMAL_ACTION_IDLE:
        case INSECT_ACTION_RELEASED:

            setEntityCollidable(gMiscAnimals[index].entityIndex, FALSE);
            setEntityTracksCollisions(gMiscAnimals[index].entityIndex, FALSE);
                        
            entities[gMiscAnimals[index].entityIndex].yOffset = 32;

            gMiscAnimals[index].speed = 1;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityAnimation(gMiscAnimals[index].entityIndex, 2);

            randomValue = getRandomNumberInRange(0, 20);

            if (randomValue < 7) {
                gMiscAnimals[index].direction = randomValue;
            }
            
            gMiscAnimals[index].actionState = ANIMAL_ACTION_IDLE;
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;
            
            break;    
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", updateCricket);

void updateCricket(u8 index) {
    
    switch (gMiscAnimals[index].actionState) {

        case ANIMAL_ACTION_IDLE:

            gMiscAnimals[index].speed = 0;
            gMiscAnimals[index].timer = 0;
            gMiscAnimals[index].unk_14 = 0;

            setEntityAnimation(gMiscAnimals[index].entityIndex, 0);

            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            break;
        
        case INSECT_ACTION_RELEASED:

            setEntityAnimation(gMiscAnimals[index].entityIndex, 2);
            gMiscAnimals[index].flags |= MISC_ANIMAL_STATE_CHANGED;

            if (gMiscAnimals[index].timer < 33) {
                gMiscAnimals[index].speed = 2;
                gMiscAnimals[index].yDisplacement = 0;
                gMiscAnimals[index].timer++;
            } else {
                deactivateEntity(gMiscAnimals[index].entityIndex);
                gMiscAnimals[index].flags = 0;
            }
            
            break;    
        
    }
    
}
//INCLUDE_ASM("asm/nonmatchings/game/animals", handleFarmAnimalPlayerCollision);

void handleFarmAnimalPlayerCollision(void) {
    
    u8 i = 0;
    bool set = FALSE;

    checkEntityProximity(ENTITY_PLAYER, 0.0f, 8.0f, 0);
    
    while (i < MAX_FARM_ANIMALS && !set) {
        
        if ((gFarmAnimals[i].flags & FARM_ANIMAL_ENTITY_LOADED) && (entities[gFarmAnimals[i].entityIndex].entityCollidedWithIndex == ENTITY_PLAYER)) {
            setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, ANIMAL_STATE_UNCHANGED, FARM_ANIMAL_ACTION_COLLISION);
            set = TRUE;
            gFarmAnimals[i].flags |= FARM_ANIMAL_COLLISION_WITH_PLAYER; 
        }
        
        i++;
        
    } 
        
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", handleChickenPlayerCollision);

void handleChickenPlayerCollision(void) {

    u8 i = 0;
    bool set = FALSE;

    checkEntityProximity(ENTITY_PLAYER, 0.0f, 8.0f, 0);

    while (i < MAX_CHICKENS && !set) {

        if ((gChickens[i].flags & CHICKEN_ENTITY_LOADED) && entities[gChickens[i].entityIndex].entityCollidedWithIndex == ENTITY_PLAYER) {

            setAnimalState(ANIMAL_CLASS_CHICKEN, i, ANIMAL_STATE_UNCHANGED, ANIMAL_STATE_UNCHANGED, CHICKEN_ACTION_COLLISION);
            set = TRUE;
            gChickens[i].flags |= CHICKEN_COLLISION_WITH_PLAYER;

        }

        i++;
        
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/animals", handleDogPlayerCollision);

void handleDogPlayerCollision(void) {

    checkEntityProximity(ENTITY_PLAYER, 0.0f, 8.0f, 0);
    
    if ((dogInfo.flags & DOG_ENTITY_LOADED) && (entities[dogInfo.entityIndex].entityCollidedWithIndex == ENTITY_PLAYER)) {
        dogInfo.actionState = DOG_ACTION_COLLISION;
        dogInfo.flags |= DOG_COLLISION_WITH_PLAYER;
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", handleHorsePlayerInteraction);

bool handleHorsePlayerInteraction(void) {
    
    bool result;

    checkEntityProximity(ENTITY_PLAYER, 0.0f, 8.0f, 0);
    
    result = FALSE;

    if ((horseInfo.flags & HORSE_ENTITY_LOADED) && (entities[horseInfo.entityIndex].entityCollidedWithIndex == ENTITY_PLAYER)) {
        result = TRUE;
        horseInfo.actionState = HORSE_ACTION_COLLISION;
        horseInfo.flags |= HORSE_COLLISION_WITH_PLAYER;
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", handleHorseGrownPlayerInteraction);

bool handleHorseGrownPlayerInteraction(void) {
    
    bool result = FALSE;

    if ((horseInfo.flags & HORSE_ENTITY_LOADED) && (horseInfo.grown == TRUE) && (entities[horseInfo.entityIndex].entityCollidedWithIndex == ENTITY_PLAYER)) {
        horseInfo.actionState = HORSE_ACTION_COLLISION;
        horseInfo.flags |=  HORSE_COLLISION_WITH_PLAYER;
        result = TRUE;
    }
    
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/game/animals", handleBrushFarmAnimal);

bool handleBrushFarmAnimal(void) {

    u8 i = 0;
    bool set = FALSE;

    while (i < MAX_FARM_ANIMALS && !set) {

        if ((gFarmAnimals[i].flags & FARM_ANIMAL_ENTITY_LOADED) && gFarmAnimals[i].actionState == FARM_ANIMAL_ACTION_COLLISION) {

            setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, ANIMAL_STATE_UNCHANGED, ANIMAL_ACTION_IDLE);

            if (!(gFarmAnimals[i].flags & FARM_ANIMAL_BRUSHED)) {

                switch (gFarmAnimals[i].type) {

                    case BABY_COW ... PREGNANT_COW:
                        adjustFarmAnimalAffection(i, 2);
                        setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, ANIMAL_STATE_UNCHANGED, FARM_ANIMAL_ACTION_HAPPY);
                        gFarmAnimals[i].flags |= (FARM_ANIMAL_BRUSHED | FARM_ANIMAL_COLLISION_WITH_PLAYER);
                        showAnimalExpressionBubble(COW_TYPE, i, ANIMAL_EXPRESSION_HEART);
                        set = TRUE;
                        break;

                    case BABY_SHEEP ... SHEARED_SHEEP:
                        adjustFarmAnimalAffection(i, 2);
                        setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, ANIMAL_STATE_UNCHANGED, FARM_ANIMAL_ACTION_HAPPY);
                        gFarmAnimals[i].flags |= (FARM_ANIMAL_BRUSHED | FARM_ANIMAL_COLLISION_WITH_PLAYER);
                        showAnimalExpressionBubble(COW_TYPE, i, ANIMAL_EXPRESSION_HEART);
                        set = TRUE;
                        break;
                    
                    default:
                        break;
                    
                }
                
            }
            
        }
        
        i++;
        
    } 

    return set;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", handleBrushHorse);

bool handleBrushHorse(void) {

    bool result = FALSE;
    
    if (horseInfo.flags & HORSE_ENTITY_LOADED) {

        if (horseInfo.actionState == HORSE_ACTION_COLLISION) {
            
            horseInfo.actionState = ANIMAL_ACTION_IDLE;
            
            if (!(horseInfo.flags & HORSE_BRUSHED_DAILY)) {
                
                horseInfo.actionState = HORSE_ACTION_HAPPY;
                
                adjustHorseAffection(2);
            
                horseInfo.flags |= (HORSE_COLLISION_WITH_PLAYER | HORSE_BRUSHED_DAILY);
                showAnimalExpressionBubble(HORSE_TYPE, 0, ANIMAL_EXPRESSION_HEART);
                result = TRUE;
            
            }
                    
        }
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", handleHorseShippingItem);

bool handleHorseShippingItem(void) {

    bool result = FALSE;
    
    if ((horseInfo.flags & HORSE_ENTITY_LOADED) && (horseInfo.actionState == HORSE_ACTION_COLLISION)) {
        
        horseInfo.actionState = ANIMAL_ACTION_IDLE;
        horseInfo.flags |= HORSE_COLLISION_WITH_PLAYER;
        showAnimalExpressionBubble(HORSE_TYPE, 0, ANIMAL_EXPRESSION_EXCLAMATION);
        
        result = TRUE;
    
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", handleAnimalMedicineUse);

bool handleAnimalMedicineUse(void) {

    u8 i = 0;
    bool set = FALSE;

    while (i < MAX_FARM_ANIMALS && !set) {

        if ((gFarmAnimals[i].flags & FARM_ANIMAL_ENTITY_LOADED) && gFarmAnimals[i].actionState == FARM_ANIMAL_ACTION_COLLISION) {

            setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, ANIMAL_STATE_UNCHANGED, ANIMAL_ACTION_IDLE);

            switch (gFarmAnimals[i].type) {

                case ADULT_COW:
                case ADULT_SHEEP ... SHEARED_SHEEP:
                    if (gFarmAnimals[i].condition == COW_SICK) {
                        setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, COW_NORMAL, ANIMAL_ACTION_IDLE);
                        set = TRUE;
                    } 
                    break;
                
            }
            
        }

        i++;
        
    } 

    return set;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", handleMilkCow);

bool handleMilkCow(void) {

    u8 i = 0;
    bool set = FALSE;

    while (i < MAX_FARM_ANIMALS && !set) {

        if ((gFarmAnimals[i].flags & FARM_ANIMAL_ENTITY_LOADED) && gFarmAnimals[i].actionState == FARM_ANIMAL_ACTION_COLLISION) {

            setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, ANIMAL_STATE_UNCHANGED, ANIMAL_ACTION_IDLE);

            if (!(gFarmAnimals[i].flags & FARM_ANIMAL_MILKED)) {

                switch (gFarmAnimals[i].type) {

                    case ADULT_COW:
                        
                        if (gFarmAnimals[i].condition < COW_MAD) {
                            adjustFarmAnimalAffection(i, 1);
                            setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, ANIMAL_STATE_UNCHANGED, FARM_ANIMAL_ACTION_HAPPY);
                            gPlayer.heldItem = getMilkHeldItemIndex(i, ANIMAL_INFO_HELD_ITEM);
                            gFarmAnimals[i].flags |= (FARM_ANIMAL_MILKED | FARM_ANIMAL_COLLISION_WITH_PLAYER);
                            showAnimalExpressionBubble(COW_TYPE, i, ANIMAL_EXPRESSION_HEART);
                            set = TRUE;
                        }
                        
                        break;
                    
                    case PREGNANT_COW:

                        adjustFarmAnimalAffection(i, 1);
                        setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, ANIMAL_STATE_UNCHANGED, FARM_ANIMAL_ACTION_HAPPY);

                        gPlayer.heldItem = getMilkHeldItemIndex(i, ANIMAL_INFO_HELD_ITEM);

                        if (gPlayer.heldItem != SMALL_MILK_HELD_ITEM) {
                            gPlayer.heldItem--;
                        }

                        gFarmAnimals[i].flags |= (FARM_ANIMAL_MILKED | FARM_ANIMAL_COLLISION_WITH_PLAYER);
                        showAnimalExpressionBubble(COW_TYPE, i, ANIMAL_EXPRESSION_HEART);
                        set = TRUE;
                        
                        break;
                    
                    
                }
                
            } 
            
        }
        
        i++;
        
    }

    return set;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", handleUseMiraclePotion);

u8 handleUseMiraclePotion(void) {

    u8 i = 0;
    bool set = FALSE;

    if (getTotalFarmAnimalsCount() < MAX_FARM_ANIMALS) {
        
        while (i < MAX_FARM_ANIMALS && !set) {
    
            if ((gFarmAnimals[i].flags & FARM_ANIMAL_ENTITY_LOADED) && gFarmAnimals[i].actionState == FARM_ANIMAL_ACTION_COLLISION) {
    
                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, ANIMAL_STATE_UNCHANGED, ANIMAL_ACTION_IDLE);
                
                if (!(gFarmAnimals[i].flags & FARM_ANIMAL_PREGNANT) && gFarmAnimals[i].type == ADULT_COW) {
                
                    adjustFarmAnimalAffection(i, 10);
                    setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, COW_NORMAL, FARM_ANIMAL_ACTION_HAPPY);
                    
                    gFarmAnimals[i].flags |= (FARM_ANIMAL_PREGNANT | FARM_ANIMAL_COLLISION_WITH_PLAYER);
                    
                    showAnimalExpressionBubble(COW_TYPE, i, ANIMAL_EXPRESSION_HEART);
                    set = TRUE;
                    
                }

            }
    
            i++;
            
        }

    }

    return set;

}

//INCLUDE_ASM("asm/nonmatchings/game/animals", handleGetMilkWithBottle);

bool handleGetMilkWithBottle(void) {

    u8 i = 0;
    bool set = FALSE;

    while (i < MAX_FARM_ANIMALS && !set) {

        if ((gFarmAnimals[i].flags & FARM_ANIMAL_ENTITY_LOADED) && gFarmAnimals[i].actionState == FARM_ANIMAL_ACTION_COLLISION) {

            setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, ANIMAL_STATE_UNCHANGED, ANIMAL_ACTION_IDLE);

            switch (gFarmAnimals[i].type) {

                case ADULT_COW:
                    
                    if (gFarmAnimals[i].condition < COW_MAD) {
                        setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, ANIMAL_STATE_UNCHANGED, FARM_ANIMAL_ACTION_HAPPY);
                        set = TRUE;
                        gFarmAnimals[i].flags |= FARM_ANIMAL_COLLISION_WITH_PLAYER;
                        gPlayer.bottleContents = BOTTLE_CONTENTS_MILK;
                    }

                    break;

                case PREGNANT_COW:

                    setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, ANIMAL_STATE_UNCHANGED, FARM_ANIMAL_ACTION_HAPPY);
                    set = TRUE;
                    gFarmAnimals[i].flags |= FARM_ANIMAL_COLLISION_WITH_PLAYER;
                    gPlayer.bottleContents = BOTTLE_CONTENTS_MILK;

                    break;

            }

        }

        i++;
        
    }

    return set;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", handleShearSheep);

void handleShearSheep(void) {

    u8 i = 0;
    bool set = FALSE;

    while (i < MAX_FARM_ANIMALS && !set) {

        if ((gFarmAnimals[i].flags & FARM_ANIMAL_ENTITY_LOADED) && gFarmAnimals[i].actionState == FARM_ANIMAL_ACTION_COLLISION) {

            setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, ANIMAL_STATE_UNCHANGED, ANIMAL_ACTION_IDLE);

            if (!(gFarmAnimals[i].flags & FARM_ANIMAL_SHEARED) && gFarmAnimals[i].type == ADULT_SHEEP) {
                
                adjustFarmAnimalAffection(i, 2);
                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, SHEARED_SHEEP, ANIMAL_STATE_UNCHANGED, FARM_ANIMAL_ACTION_HAPPY);
                
                gPlayer.heldItem = getWoolHeldItemIndex(i, ANIMAL_INFO_HELD_ITEM);
                gFarmAnimals[i].flags |= FARM_ANIMAL_SHEARED;
                
                showAnimalExpressionBubble(COW_TYPE, i, ANIMAL_EXPRESSION_HEART);
                set = TRUE;
                
            }

        }

        i++;
        
    } 

}

//INCLUDE_ASM("asm/nonmatchings/game/animals", handleHitFarmAnimalWithTool);

bool handleHitFarmAnimalWithTool(void) {

    u8 i = 0;
    bool result = FALSE;

    do {

        if ((gFarmAnimals[i].flags & FARM_ANIMAL_ENTITY_LOADED) && gFarmAnimals[i].actionState == FARM_ANIMAL_ACTION_COLLISION) {

            setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, ANIMAL_STATE_UNCHANGED, ANIMAL_ACTION_IDLE);

            switch (gFarmAnimals[i].type) {

                case BABY_COW ... PREGNANT_COW:
                    
                    adjustFarmAnimalAffection(i, -10);
                    setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, ANIMAL_STATE_UNCHANGED, FARM_ANIMAL_ACTION_HIT);
                    
                    gFarmAnimals[i].flags |= FARM_ANIMAL_COLLISION_WITH_PLAYER;
                    
                    showAnimalExpressionBubble(COW_TYPE, i, ANIMAL_EXPRESSION_ANGER);

                    if (gFarmAnimals[i].type == ADULT_COW) {
                        
                        if (!(getRandomNumberInRange(0, 7))) {
                            setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, COW_MAD, ANIMAL_STATE_UNCHANGED);
                            adjustFarmAnimalAffection(i, -20);
                            gHappiness += adjustValue(gHappiness, -5, MAX_HAPPINESS);
                        }
                        
                    }
                    
                    result = TRUE;
                    
                    break;

                case BABY_SHEEP ... SHEARED_SHEEP:
                    
                    adjustFarmAnimalAffection(i, -10);
                    setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, ANIMAL_STATE_UNCHANGED, FARM_ANIMAL_ACTION_HIT);
                    
                    gFarmAnimals[i].flags |= FARM_ANIMAL_COLLISION_WITH_PLAYER;
                    
                    showAnimalExpressionBubble(COW_TYPE, i, ANIMAL_EXPRESSION_ANGER);
                    
                    result = TRUE;
                    
                    break;                    
                
            }
            
        }

        i++;
        
    } while (i < MAX_FARM_ANIMALS && result == FALSE);

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", handleHitChickenWithTool);

bool handleHitChickenWithTool(void) {

    u8 i = 0;
    bool set = FALSE;

    while (i < MAX_CHICKENS && !set) {

        if ((gChickens[i].flags & CHICKEN_ENTITY_LOADED) && gChickens[i].actionState == CHICKEN_ACTION_COLLISION) {

            setAnimalState(ANIMAL_CLASS_CHICKEN, i, ANIMAL_STATE_UNCHANGED, ANIMAL_STATE_UNCHANGED, ANIMAL_ACTION_IDLE);

             switch (gChickens[i].type) { 

                 case ADULT_CHICKEN:
                    setAnimalState(ANIMAL_CLASS_CHICKEN, i, ANIMAL_STATE_UNCHANGED, ANIMAL_STATE_UNCHANGED, CHICKEN_ACTION_HIT);
                    gChickens[i].flags |= CHICKEN_COLLISION_WITH_PLAYER;
                    showAnimalExpressionBubble(CHICKEN_TYPE, i, ANIMAL_EXPRESSION_ANGER);
                    set = TRUE;
                    break;
                 
                 case CHICK:
                    gChickens[i].flags |= CHICKEN_COLLISION_WITH_PLAYER;
                    showAnimalExpressionBubble(CHICKEN_TYPE, i, ANIMAL_EXPRESSION_ANGER);
                    set = TRUE;
                    break;

                default:
                    break;
                 
             }
            
        }

        i++;
        
    }

    return set;

}

//INCLUDE_ASM("asm/nonmatchings/game/animals", handleHitDogWithTool);
 
bool handleHitDogWithTool(void) {

    bool result = FALSE;
    
    if (dogInfo.flags & DOG_ENTITY_LOADED) {

        if (dogInfo.actionState == DOG_ACTION_COLLISION) {

            dogInfo.actionState = DOG_ACTION_HIT;

            adjustDogAffection(-8);

            dogInfo.flags |= DOG_COLLISION_WITH_PLAYER;
            showAnimalExpressionBubble(DOG_TYPE, 0, ANIMAL_EXPRESSION_ANGER);
            result = TRUE;
            
        }
        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", handleHitHorseWithTool);

bool handleHitHorseWithTool(void) {
    
    bool result = FALSE;
    
    if (horseInfo.flags & HORSE_ENTITY_LOADED) {

        if (horseInfo.actionState == HORSE_ACTION_COLLISION) {

            horseInfo.actionState = HORSE_ACTION_HIT;

            adjustHorseAffection(-8);

            horseInfo.flags |= HORSE_COLLISION_WITH_PLAYER;
            showAnimalExpressionBubble(HORSE_TYPE, 0, ANIMAL_EXPRESSION_ANGER);
            result = TRUE;
            
        }
        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", handleWhistleForDog);

void handleWhistleForDog(void) {

    if (dogInfo.flags & DOG_ENTITY_LOADED) {
        dogInfo.flags |= DOG_FOLLOWING;
        dogInfo.actionState = ANIMAL_ACTION_IDLE;
        playSfx(DOG_BARK_1_SFX);
    }

    if (!(dogInfo.flags & DOG_WHISTLED_FOR_DAILY)) {
        adjustDogAffection(1);
        dogInfo.flags |= DOG_WHISTLED_FOR_DAILY;
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", handleWhistleForHorse);

void handleWhistleForHorse(void) {
    
    if (horseInfo.flags & HORSE_ENTITY_LOADED) {
        horseInfo.flags |= HORSE_FOLLOWING;
        horseInfo.actionState = ANIMAL_ACTION_IDLE;
        playSfx(HORSE_NEIGH);
    }
    
    if (!(horseInfo.flags & HORSE_WHISTLED_DAILY)) {
        adjustHorseAffection(1);
        horseInfo.flags |= HORSE_WHISTLED_DAILY;
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", handleCallFarmAnimalsWithCowBell);

void handleCallFarmAnimalsWithCowBell(void) {

    u8 i;

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {

        if (gFarmAnimals[i].flags & FARM_ANIMAL_ENTITY_LOADED) {
            gFarmAnimals[i].flags |= (FARM_ANIMAL_APPROACHING | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[i].actionState = ANIMAL_ACTION_IDLE;
        }
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", getTotalFarmAnimalsByType);

u8 getTotalFarmAnimalsByType(u8 type) {

    u8 i;
    u8 count = 0;

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {
        
        if (gFarmAnimals[i].flags & FARM_ANIMAL_ACTIVE && gFarmAnimals[i].type == type) {
            count++;
        }
        
    }
    
    return count;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", getTotalPregnantFarmAnimals);

#ifndef _JP
u8 getTotalPregnantFarmAnimals(void) {

    u8 i;
    u8 count = 0;

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {
        
        if ((gFarmAnimals[i].flags & FARM_ANIMAL_ACTIVE) && (gFarmAnimals[i].flags & FARM_ANIMAL_PREGNANT)) {
            count++;
        }
        
    }
    
    return count;

}
#endif

//INCLUDE_ASM("asm/nonmatchings/game/animals", getTotalFarmAnimalsCount);

// check all farm animals + animals going to be born
u8 getTotalFarmAnimalsCount(void) {

    u8 i;
    u8 count = 0;

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {
        
        if (gFarmAnimals[i].flags & FARM_ANIMAL_ACTIVE) {
            
            if (gFarmAnimals[i].type == PREGNANT_COW) {
                count++;
            }

            count++;
        
        }
        
    }
    
    return count;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", getTotalCowsCount);

u8 getTotalCowsCount(void) {

    u8 i;
    u8 count = 0;

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {
        
        if (gFarmAnimals[i].flags & FARM_ANIMAL_ACTIVE) {
            
            if (gFarmAnimals[i].type == CALF || gFarmAnimals[i].type == ADULT_COW || gFarmAnimals[i].type == BABY_COW || gFarmAnimals[i].type == PREGNANT_COW) {
                count++;
            }
    
        }
    }
    
    return count;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", getCowWithHighestAffection);

u8 getCowWithHighestAffection(void) {

    u8 i;
    u8 cowIndex = 0xFF;
    u8 highestAffection = 0;

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {
        
        if ((gFarmAnimals[i].flags & FARM_ANIMAL_ACTIVE) && gFarmAnimals[i].type == ADULT_COW) {

            if (gFarmAnimals[i].affection >= highestAffection) {
                cowIndex = i;
                highestAffection = gFarmAnimals[i].affection;
            }
    
        }
    }
    
    return cowIndex;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", getTotalSheepCount);

u8 getTotalSheepCount(void) {

    u8 i;
    u8 count = 0;

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {
        
        if (gFarmAnimals[i].flags & FARM_ANIMAL_ACTIVE) {
            
            if (PREGNANT_COW < gFarmAnimals[i].type && gFarmAnimals[i].type < SHEARED_SHEEP || gFarmAnimals[i].type == SHEARED_SHEEP) {
                count++;
            }
    
        }
    }
    
    return count;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", getTotalChickenCount);

u8 getTotalChickenCount(void) {

    u8 i;
    u8 count = 0;

    for (i = 0; i < MAX_CHICKENS; i++) {

        if (gChickens[i].flags & CHICKEN_ACTIVE) {
            
            if (gChickens[i].type == CHICK || gChickens[i].type == ADULT_CHICKEN) {
                count++;
            }

            if (gChickens[i].type == CHICKEN_EGG && (gChickens[i].flags & CHICKEN_EGG_INCUBATING)) {
                count++;
            }
            
        }  

    }
    
    return count;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", getHealthyChickenCount);

u8 getHealthyChickenCount(void) {

    u8 i;
    u8 count = 0;

    for (i = 0; i < MAX_CHICKENS; i++) {

        if ((gChickens[i].flags & CHICKEN_ACTIVE) && gChickens[i].type == ADULT_CHICKEN && gChickens[i].condition == CHICKEN_NORMAL) {
            count++;
        }

    }
    
    return count;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", getChickenEggCount);

u8 getChickenEggCount(void) {

    u8 i;
    u8 count = 0;

    for (i = 0; i < MAX_CHICKENS; i++) {

        if ((gChickens[i].flags & CHICKEN_ACTIVE) && gChickens[i].type == CHICKEN_EGG) {
            count++;
        }

    }
    
    return count;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", removeLooseEgg);

void removeLooseEgg() {

    u8 i;
    bool found = FALSE;

    i = 0;
    
    while (i < MAX_CHICKENS && !found) {

        if (!(gChickens[i].flags & CHICKEN_ACTIVE)) {

            i++;

        } else if (gChickens[i].type == CHICKEN_EGG) {
          
            if (!(gChickens[i].flags & CHICKEN_EGG_INCUBATING)) {
                found++;
            }
            
        } else {
            i++;
        }
        
    }

    if (found) {
        
        if (gChickens[i].flags & CHICKEN_ENTITY_LOADED) {
            if (entities[gChickens[i].entityIndex].flags & ENTITY_IS_CURRENTLY_ANIMATED) {
                deactivateEntity(gChickens[i].entityIndex);
            }
        }

        initializeChicken(i);
    
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", getIncubatingEggCount);

u8 getIncubatingEggCount(void) {

    u8 i;
    u8 sum = 0;

    for (i = 0; i < MAX_CHICKENS; i++) {

        if ((gChickens[i].flags & CHICKEN_ACTIVE) && (gChickens[i].type == CHICKEN_EGG) && (gChickens[i].flags & CHICKEN_EGG_INCUBATING)) {
            sum++;
        }
        
    }
    
    return sum;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", func_8009B828);

u8 func_8009B828(u8 festivalWinnersOnly) {

    u8 i;
    u8 count = 0;
    
    for (i = 0; i < MAX_FARM_ANIMALS; i++) {

        if (gFarmAnimals[i].flags & FARM_ANIMAL_ACTIVE) {

            if (gFarmAnimals[i].type == CALF || gFarmAnimals[i].type == ADULT_COW || gFarmAnimals[i].type == BABY_COW || gFarmAnimals[i].type == PREGNANT_COW) {

                if (gFarmAnimals[i].location == FARM) {

                    if (festivalWinnersOnly == FALSE) {
                        count++;
                    } else if (gFarmAnimals[i].cowFestivalPlacement == 0) {
                        count++;
                    }

                }

            }

        }
        
    }

    if (count) {
        count = getFarmGrassTilesSum() != 0;
    }

    return count;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", setAnimalSalePrice);

void setAnimalSalePrice() {

    u8 affection;
    u16 cowSalePrice;
    u16 sheepSalePrice;
    
    switch (selectedAnimalType) {

        case COW_TYPE:
            
            if (gFarmAnimals[gSelectedAnimalIndex].cowFestivalPlacement == 0) {
                
                cowSalePrice = goldenMilkInfo[ANIMAL_INFO_SALE_PRICE];
                
            } else {

                affection = gFarmAnimals[gSelectedAnimalIndex].affection; 

                if (affection < 151) {
                    cowSalePrice = smallMilkInfo[ANIMAL_INFO_SALE_PRICE];
                }
                
                if (150 < affection && affection < 221) {
                    cowSalePrice = mediumMilkInfo[ANIMAL_INFO_SALE_PRICE];
                }
    
                if (affection >= 221) {
                    cowSalePrice = largeMilkInfo[ANIMAL_INFO_SALE_PRICE];
                }
                    
            }

            gAnimalSalePrice = cowSalePrice;
            
            break;

        case SHEEP_TYPE:

            affection = gFarmAnimals[gSelectedAnimalIndex].affection; 
            
            if (affection < 100) {
                sheepSalePrice = sheepWoolInfo.lowAffection[ANIMAL_INFO_SALE_PRICE];
            }
            
            if (99 < affection && affection < 200) {
                sheepSalePrice = sheepWoolInfo.mediumAffection[ANIMAL_INFO_SALE_PRICE];
            }

            if (affection >= 200) {
                sheepSalePrice = sheepWoolInfo.highAffection[ANIMAL_INFO_SALE_PRICE];
            }

            gAnimalSalePrice = sheepSalePrice;
            
            break;
        
        case CHICKEN_TYPE:
            gAnimalSalePrice = 500;
            break;

        default:
            break;

    }

    convertNumberToGameVariableString(18, gAnimalSalePrice, INLINE_TEXT);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", generateMilkTypeString);

void generateMilkTypeString(u8 index) {

    u16 milkHeldItem;

    if (CALF < gFarmAnimals[index].type && gFarmAnimals[index].type < BABY_SHEEP) {

        if (gFarmAnimals[index].cowFestivalPlacement == 0) {
            
            milkHeldItem = goldenMilkInfo[ANIMAL_INFO_HELD_ITEM];
            
        } else {

            if (gFarmAnimals[index].affection < 151) {
                milkHeldItem = smallMilkInfo[ANIMAL_INFO_HELD_ITEM];
            }
            
            if (150 < gFarmAnimals[index].affection && gFarmAnimals[index].affection < 221) {
                milkHeldItem = mediumMilkInfo[ANIMAL_INFO_HELD_ITEM];
            }

            if (gFarmAnimals[index].affection >= 221) {
                milkHeldItem = largeMilkInfo[ANIMAL_INFO_HELD_ITEM];
            }
            
        }

        switch (milkHeldItem) {

            case SMALL_MILK_HELD_ITEM:
                gMilkTypeString[0] = char_S;
                break;
            case MEDIUM_MILK_HELD_ITEM:
                gMilkTypeString[0] = char_M;
                break;
            case LARGE_MILK_HELD_ITEM:
                gMilkTypeString[0] = char_L;
                break;
            case GOLDEN_MILK_HELD_ITEM:
                gMilkTypeString[0] = char_G;
                break;
            default:
                break;
            
        }
        
    } else {
        gMilkTypeString[0] = 0xF6;
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/animals", clearCowFestivalPlacementString);

// same as setCowFestivalPlacementString
// unused
void clearCowFestivalPlacementString(void) {
    D_801886D4[0] = 0xF6;
    D_801886D4[1] = 0xF6;
    D_801886D4[2] = 0xF6;
    D_801886D4[3] = 0xF6;
    D_801886D4[4] = 0xF6;
    D_801886D4[5] = 0xF6;
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", getBestCowFestivalPlacement);

u8 getBestCowFestivalPlacement(void) {

    u8 placement;
    u8 bestPlacement = 0xFF;
    u8 i = 0;

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {

        if (gFarmAnimals[i].flags & FARM_ANIMAL_ACTIVE) {

            if (gFarmAnimals[i].type == CALF || gFarmAnimals[i].type == ADULT_COW || gFarmAnimals[i].type == BABY_COW || gFarmAnimals[i].type == PREGNANT_COW) {
                
                placement = gFarmAnimals[i].cowFestivalPlacement;
    
                if (placement < bestPlacement) {
                    bestPlacement = placement;
                }
                
            }
            
        }
        
    }

    return bestPlacement;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", getDogBestRacePlacement);

u8 getDogBestRacePlacement(void) {
    return dogInfo.bestRacePlacement;
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", getHorseBestRacePlacement);

u8 getHorseBestRacePlacement(void) {
    return horseInfo.bestRacePlacement;
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", randomizeMiscAnimalSpawnVariants);

void randomizeMiscAnimalSpawnVariants(void) {

    u8 i;

    for (i = 0; i < MAX_MISC_ANIMALS; i++) {
        gMiscAnimals[i].spawnVariant = getRandomNumberInRange(0, 3);
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/animals", showAnimalExpressionBubble);

void showAnimalExpressionBubble(u8 animalType, u8 animalIndex, u8 expression) {

    deactivateEntity(ENTITY_EXPRESSION_BUBBLE);
    loadEntity(ENTITY_EXPRESSION_BUBBLE, ENTITY_ASSET_EXPRESSION_BUBBLES, TRUE);
    setCameraTrackingEntity(ENTITY_EXPRESSION_BUBBLE, FALSE);

    switch (animalType) {

        case DOG_TYPE:
            setEntityTrackingTarget(ENTITY_EXPRESSION_BUBBLE, dogInfo.entityIndex, TRACKING_MODE_ROTATE_OFFSET);
            break;

        case HORSE_TYPE:
            setEntityTrackingTarget(ENTITY_EXPRESSION_BUBBLE, horseInfo.entityIndex, TRACKING_MODE_ROTATE_OFFSET);
            break;

        case COW_TYPE:
            setEntityTrackingTarget(ENTITY_EXPRESSION_BUBBLE, gFarmAnimals[animalIndex].entityIndex, TRACKING_MODE_ROTATE_OFFSET);
            break;
        
        case SHEEP_TYPE:
            setEntityTrackingTarget(ENTITY_EXPRESSION_BUBBLE, gFarmAnimals[animalIndex].entityIndex, TRACKING_MODE_ROTATE_OFFSET);
            break;

        case CHICKEN_TYPE:
            setEntityTrackingTarget(ENTITY_EXPRESSION_BUBBLE, gChickens[animalIndex].entityIndex, TRACKING_MODE_ROTATE_OFFSET);
            break;

        default:
            break;
        
    }

    setEntityCollidable(ENTITY_EXPRESSION_BUBBLE, FALSE);
    setEntityYMovement(ENTITY_EXPRESSION_BUBBLE, FALSE);
    setEntityTracksCollisions(ENTITY_EXPRESSION_BUBBLE, FALSE);
    enableEntityMovement(ENTITY_EXPRESSION_BUBBLE, FALSE);

    setEntityColor(ENTITY_EXPRESSION_BUBBLE, mainMap[MAIN_MAP_INDEX].mapGlobals.currentRGBA.r, mainMap[MAIN_MAP_INDEX].mapGlobals.currentRGBA.g, mainMap[MAIN_MAP_INDEX].mapGlobals.currentRGBA.b, mainMap[MAIN_MAP_INDEX].mapGlobals.currentRGBA.a);
    setEntityAttachmentOffset(ENTITY_EXPRESSION_BUBBLE, 0, 48, 0);
    setEntityAnimation(ENTITY_EXPRESSION_BUBBLE, expression);
    
}