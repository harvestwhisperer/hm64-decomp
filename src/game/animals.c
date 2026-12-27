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

u8 mrsManaCow1Index;
u8 mrsManaCow2Index;
u8 mrsManaCow3Index;

// shared bss
u8 bornChickenIndex;
u8 bornAnimalIndex;
u8 gCowFestivalEnteredCowIndex;
u32 gAnimalSalePrice;

u8 gMilkTypeString[2];
u8 gCowFestivalPlacementString[6];
u8 gDeadAnimalName[6];

u8 bornChickenIndex;
u8 gSelectedAnimalIndex;
u16 deadAnimalCount;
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
void updateRanchSheep(u8);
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

void deactivateAnimalEntities(void) {
    Dog *dog = &dogInfo;
    Horse *horse = &horseInfo;


    u8 i;

    if (dog->flags & DOG_ENTITY_LOADED) {
        deactivateEntity(dog->entityIndex);
    }

    dog->actionState = ANIMAL_ACTION_IDLE;
    dog->stateTimer = 0;
    dog->flags &= ~DOG_ENTITY_LOADED;

    for (i = 0; i < MAX_CHICKENS; i++) {
        Chicken *chicken = &gChickens[i];


        if (chicken->flags & CHICKEN_ENTITY_LOADED) {
            deactivateEntity(chicken->entityIndex);
        }

        chicken->actionState = ANIMAL_ACTION_IDLE;
        chicken->stateTimer = 0;
        chicken->flags &= ~CHICKEN_ENTITY_LOADED;
        
    }

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {
        FarmAnimal *farmAnimal = &gFarmAnimals[i];


        if (farmAnimal->flags & FARM_ANIMAL_ENTITY_LOADED) {
            deactivateEntity(farmAnimal->entityIndex);
        }

        farmAnimal->actionState = ANIMAL_ACTION_IDLE;
        farmAnimal->stateTimer = 0;
        farmAnimal->flags &= ~FARM_ANIMAL_ENTITY_LOADED;
        
    }

    if (horse->flags & HORSE_ENTITY_LOADED) {
        deactivateEntity(horse->entityIndex);
    }

    horse->actionState = ANIMAL_ACTION_IDLE;
    horse->stateTimer = 0;
    horse->flags &= ~HORSE_ENTITY_LOADED;

    for (i = 0; i < MAX_MISC_ANIMALS; i++) {
        MiscAnimal *miscAnimal = &gMiscAnimals[i];

        
        if (miscAnimal->flags & MISC_ANIMAL_ENTITY_LOADED) {
            deactivateEntity(miscAnimal->entityIndex);
        }
        
        miscAnimal->flags = 0;
        miscAnimal->actionState = ANIMAL_ACTION_IDLE;
        miscAnimal->timer = 0;
        
    }
    
}

void setAnimalState(u8 animalType, u8 index, u8 type, u8 condition, u8 actionState) {
    Chicken *chicken = &gChickens[index];
    FarmAnimal *farmAnimal = &gFarmAnimals[index];


    switch (animalType) {       
        
        case 0:
            break;

        case ANIMAL_CLASS_CHICKEN:

            if (type != ANIMAL_STATE_UNCHANGED) {
                chicken->type = type;
                chicken->typeCounter = 0;
            }

            if (condition != ANIMAL_STATE_UNCHANGED) {
                chicken->condition = condition;
                chicken->conditionCounter = 0;
            }

            if (actionState != ANIMAL_STATE_UNCHANGED) {
                chicken->actionState = actionState;
            }

            chicken->speed = 0;
            chicken->stateTimer = 0;
            chicken->unk_1B = 0;
        
            break;

        case ANIMAL_CLASS_FARM_ANIMAL:

            if (type != ANIMAL_STATE_UNCHANGED) {
                farmAnimal->type = type;
                farmAnimal->typeCounter = 0;
            }

            if (condition != ANIMAL_STATE_UNCHANGED) {
                farmAnimal->condition = condition;
                farmAnimal->conditionCounter = 0;
            }

            if (actionState != ANIMAL_STATE_UNCHANGED) {
                farmAnimal->actionState = actionState;
            }

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;
        
            break;
        
        default:
            break;
        
    }
    
}

void adjustAllAnimalAffection(s8 amount) {

    u8 i;

    adjustDogAffection(amount);
    adjustHorseAffection(amount);

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {
        adjustFarmAnimalAffection(i, amount);
    }
    
}

inline void adjustDogAffection(s8 amount) {
    if (dogInfo.flags & DOG_ACTIVE) {
        dogInfo.affection += adjustValue(dogInfo.affection, amount, MAX_AFFECTION);
    }
}

inline void adjustHorseAffection(s8 amount) {
    if (horseInfo.flags & HORSE_ACTIVE) {
        horseInfo.affection += adjustValue(horseInfo.affection, amount, MAX_AFFECTION);
    }
}

void adjustFarmAnimalAffection(u8 animalIndex, s8 amount) {
    FarmAnimal *farmAnimal = &gFarmAnimals[animalIndex];

    
    s8 adjusted;
    
    if (farmAnimal->flags & FARM_ANIMAL_ACTIVE) {
    
        switch (farmAnimal->type) {

            case BABY_COW:
            case CALF:
            case PREGNANT_COW:
            case BABY_SHEEP:
                adjusted = amount;
                break;

            case ADULT_COW:

                switch (farmAnimal->condition) {
                    
                    case COW_NORMAL:
                        adjusted = amount;
                        break;

                    case COW_MAD:
                        adjusted = (amount >= 0) ? (amount / 2) : (amount * 2);
                        break;
                    
                    case COW_HAPPY:
                        adjusted = (amount >= 0) ? (amount * 2) : (amount / 2);
                        break;

                    case COW_SICK:
                        adjusted = (amount >= 0) ? (amount / 2) : (amount * 2);
                        break;
                    
                }

                break;

            case SHEARED_SHEEP:
                
                switch (farmAnimal->condition) {

                    case SHEEP_NORMAL:
                        adjusted = amount;
                        break;
                
                    case SHEEP_SICK:
                        adjusted = (amount >= 0) ? (amount / 2) : (amount * 2);
                        break;
                
                }
                
                break;

            case ADULT_SHEEP:
                
                switch (farmAnimal->condition) {
                    
                    case SHEEP_NORMAL:
                        adjusted = amount;
                        break;
                        
                    case SHEEP_SICK:
                        adjusted = (amount >= 0) ? (amount / 2) : (amount * 2);
                        break;
            
                }

                break;

        }

        farmAnimal->affection += adjustValue(farmAnimal->affection, adjusted, MAX_AFFECTION);
    
    }
    
}

inline u16 getMilkHeldItemIndex(u8 animalIndex, u8 infoIndex) {
    FarmAnimal *farmAnimal = &gFarmAnimals[animalIndex];


    u16 res;

    if (farmAnimal->cowFestivalPlacement == 0) {

        res = goldenMilkInfo[infoIndex];

    } else {

        if (farmAnimal->affection <= 150) {
            res = smallMilkInfo[infoIndex];
        }

        if (150 < farmAnimal->affection && farmAnimal->affection < 221) {
            res = mediumMilkInfo[infoIndex];
        }

        if (farmAnimal->affection >= 221) {
            res = largeMilkInfo[infoIndex];
        }
        
    }

    return res;

}

inline u16 getWoolHeldItemIndex(u8 animalIndex, u8 infoIndex) {
    FarmAnimal *farmAnimal = &gFarmAnimals[animalIndex];


    u16 res;

    if (farmAnimal->affection < 100) {
        res = sheepWoolInfo.lowAffection[infoIndex];
    }

    if (99 < farmAnimal->affection && farmAnimal->affection < 200) {
        res = sheepWoolInfo.mediumAffection[infoIndex];
    }

    if (farmAnimal->affection >= 200) {
        res = sheepWoolInfo.highAffection[infoIndex];
    }
    
    return res;
    
}

bool handlePlayerAnimalInteraction(void) {
    Dog *dog = &dogInfo;
    Horse *horse = &horseInfo;


    Vec3f projectedPosition;

    bool set = FALSE;
    u8 i = 0; // not initialized in the original, where the register happens to hold 0
    
    u16 textIndex;
    u16 tempFlags;
    u8 groundObjectIndex;

    if (!(gPlayer.flags & PLAYER_RIDING_HORSE)) {

        if (gPlayer.heldItem == 0) {

            if ((dog->flags & DOG_ENTITY_LOADED) && entities[dog->entityIndex].entityCollidedWithIndex == ENTITY_PLAYER && entities[dog->entityIndex].buttonPressed == BUTTON_A) {

                // ???
                if (!i) {
                    gPlayer.heldItem = DOG_HELD_ITEM;
                } else {
                    gPlayer.heldItem = PUPPY_1_HELD_ITEM;
                }
                
                deactivateEntity(dog->entityIndex);
                setPlayerAction(PICKING_UP_ITEM, ANIM_PICKING_UP_ITEM);

                dog->flags &= ~(DOG_ENTITY_LOADED | DOG_FOLLOWING);
                dog->flags |= DOG_HELD;

                if (!(dog->flags & DOG_HELD_DAILY)) {

                    adjustDogAffection(1);

                    dog->flags |= DOG_HELD_DAILY;
                    
                }
                
                set = TRUE;
                
            }

            for (i = 0; i < MAX_CHICKENS && !set; i++) {
        Chicken *chicken = &gChickens[i];


                if ((chicken->flags & CHICKEN_ENTITY_LOADED) && entities[chicken->entityIndex].entityCollidedWithIndex == ENTITY_PLAYER && entities[chicken->entityIndex].buttonPressed == BUTTON_A) {

                    if (checkDailyEventBit(ANIMAL_SALE_IN_PROGRESS) && getLevelFlags(chicken->location) & LEVEL_FARM) {

                        if (chicken->type == ADULT_CHICKEN) {

                            setGameVariableString(13, chicken->name, 6);
                            showDialogueTextBox(DIALOGUE_MENU_RANCH_STORE_ANIMAL_SELL_CONFIRM);
                            
                            selectedAnimalType = CHICKEN_TYPE;
                            gSelectedAnimalIndex = i;

                            setAnimalSalePrice();

} else {
                            showTextBox(TEXT_BOX_WITH_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, 92, 0, TEXT_RENDER_MODE_INSTANT);
                        }
                        
                        set = TRUE;
                        
                    } else {

                        switch (chicken->type) {

                            case ADULT_CHICKEN:
                                gPlayer.heldItem = CHICKEN_HELD_ITEM;
                                chicken->flags |= CHICKEN_HELD;
                                set = TRUE;
                                break;
                            
                            case CHICK:
                                gPlayer.heldItem = CHICK_HELD_ITEM;
                                chicken->flags |= CHICKEN_HELD;
                                set = TRUE;
                                break;
                            
                            case CHICKEN_EGG:

                                if (!(chicken->flags & CHICKEN_EGG_INCUBATING)) {
                                    set = TRUE;
                                    gPlayer.heldItem = EGG_HELD_ITEM;
                                    chicken->flags = 0;
                                }
                                
                                break;
                            
                        }

                        if (set) {
                            
                            deactivateEntity(chicken->entityIndex);
                            
                            setPlayerAction(PICKING_UP_ITEM, ANIM_PICKING_UP_ITEM);
                            gPlayer.heldAnimalIndex = i;
                            
                            chicken->flags &= ~CHICKEN_ENTITY_LOADED;
                            
                        }
                        
                    }
                    
                }

            }

            for (i = 0; i < MAX_FARM_ANIMALS && !set; i++) {
        FarmAnimal *farmAnimal = &gFarmAnimals[i];


                if ((farmAnimal->flags & FARM_ANIMAL_ENTITY_LOADED) && entities[farmAnimal->entityIndex].entityCollidedWithIndex == ENTITY_PLAYER) {

                    if (entities[farmAnimal->entityIndex].buttonPressed == BUTTON_A) {
                        
                        if (checkDailyEventBit(ANIMAL_SALE_IN_PROGRESS) && getLevelFlags(farmAnimal->location) & LEVEL_FARM) {

                            if ((farmAnimal->type == ADULT_COW || farmAnimal->type == ADULT_SHEEP) && (!(COW_HAPPY < farmAnimal->condition && farmAnimal->condition < COW_DEAD))) {
                                
                                setGameVariableString(13, farmAnimal->name, 6);
                                showDialogueTextBox(DIALOGUE_MENU_RANCH_STORE_ANIMAL_SELL_CONFIRM);
                                
                                if (farmAnimal->type == ADULT_COW) {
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
    
                            if (farmAnimal->type == ADULT_COW && !(COW_HAPPY < farmAnimal->condition && farmAnimal->condition < COW_DEAD)) {
                                
                                showDialogueTextBox(DIALOGUE_MENU_COW_FESTIVAL_ENTRY_CONFIRM);
                                
                                setGameVariableString(13, farmAnimal->name, 6);
                                gSelectedAnimalIndex = i;
                                
                            }  else {
                                showTextBox(TEXT_BOX_WITH_AVATAR, FESTIVALS_TEXT_INDEX, 53, 0, TEXT_RENDER_MODE_CHARACTER);
                            }
                            
                        } else {

                            setMessageBoxInterpolationWithFlags(0, -4, TEXT_RENDER_MODE_INSTANT);
                            setMessageBoxViewSpacePosition(0, 0.0f, -64.0f, 352.0f);
                            setMessageBoxSpriteIndices(0, 1, 0, 0);
                            
                            setGameVariableString(0xD, farmAnimal->name, 6);
    
                            switch (farmAnimal->condition) {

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
    
                            if (farmAnimal->type == PREGNANT_COW) {

                                convertNumberToGameVariableString(21, COW_PREGNANCY_DURATION - farmAnimal->typeCounter, STANDALONE);

                                switch (farmAnimal->typeCounter) {
                                    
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

                            farmAnimal->flags |= (FARM_ANIMAL_APPROACHING  | FARM_ANIMAL_FOLLOWING);
                            
                            if (!(farmAnimal->flags & FARM_ANIMAL_TALKED_TO)) {
                                
                                adjustFarmAnimalAffection(i, 1);
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, ANIMAL_STATE_UNCHANGED, FARM_ANIMAL_ACTION_HAPPY);

                                farmAnimal->flags |= FARM_ANIMAL_COLLISION_WITH_PLAYER;

                                showAnimalExpressionBubble(COW_TYPE, i, ANIMAL_EXPRESSION_HEART);

                                farmAnimal->flags |= FARM_ANIMAL_TALKED_TO;
                                
                            }
                            
                        }
    
                        farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
    
                    }

                    set = TRUE;
                    
                }
                
            }
            
            if (horse->flags & HORSE_ENTITY_LOADED && entities[horse->entityIndex].entityCollidedWithIndex == ENTITY_PLAYER && entities[horse->entityIndex].buttonPressed == BUTTON_A) {

                if (gPlayer.heldItem == 0) {

                    if (horse->grown == TRUE) {

                        if (!checkTerrainCollisionInDirection(ENTITY_PLAYER, 24, convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, gMainMapIndex)) 
                            && !checkTerrainCollisionInDirection(ENTITY_PLAYER, 16, convertScreenDirectionToWorldDirection(gPlayer.direction, gMainMapIndex))) {

                            projectedPosition = projectEntityPosition(ENTITY_PLAYER, 32, convertScreenDirectionToWorldDirection(gPlayer.direction, MAIN_MAP_INDEX));

                            groundObjectIndex = getGroundObjectIndexFromCoordinates(projectedPosition.x, projectedPosition.z);

                            if (groundObjectIndex == OUTSIDE_OF_FIELD || (getGroundObjectFlags(groundObjectIndex) & GROUND_OBJECT_PLACEABLE)) {

                                setPlayerAction(MOUNTING_HORSE, ANIM_MOUNT_HORSE);

                                horse->flags &= ~(HORSE_ENTITY_LOADED | HORSE_FOLLOWING);

                                if (!(horse->flags & HORSE_RODE_DAILY)) {
                                    adjustHorseAffection(1);
                                    horse->flags |= HORSE_RODE_DAILY;
                                }
                                
                                set = TRUE;
                                
                            }
                            
                        }
                        
                    } else {

                        setMessageBoxInterpolationWithFlags(0, -4, TEXT_RENDER_MODE_INSTANT);
                        setMessageBoxViewSpacePosition(0, 0.0f, -64.0f, 352.0f);
                        setMessageBoxSpriteIndices(0, 1, 0, 0);
                        setGameVariableString(3, horse->name, 6);
                        
                        if (horse->age == 0) {
                            showTextBox(TEXT_BOX_WITHOUT_AVATAR, ANIMAL_INTERACTIONS_TEXT_INDEX, 7, 0, TEXT_RENDER_MODE_INSTANT);
                        } else {
                            showTextBox(TEXT_BOX_WITHOUT_AVATAR, ANIMAL_INTERACTIONS_TEXT_INDEX, 8, 0, TEXT_RENDER_MODE_INSTANT);
                        }

                        horse->flags |= HORSE_FOLLOWING;
                            
                        if (!(horse->flags & HORSE_TALKED_TO_DAILY)) {

                            horse->actionState = HORSE_ACTION_HAPPY;

                            if (checkHaveKeyItem(STAMINA_CARROT)) {
                                adjustHorseAffection(2);
                            } else {
                                adjustHorseAffection(1);
                            }

                            horse->flags |= (HORSE_COLLISION_WITH_PLAYER | HORSE_TALKED_TO_DAILY);

                            showAnimalExpressionBubble(HORSE_TYPE, 0, ANIMAL_EXPRESSION_HEART);

                        }
                    
                        set = TRUE;
    
                    }
                    
                }
                
            }

            for (i = 0; i < MAX_MISC_ANIMALS && !set; i++) {
        MiscAnimal *miscAnimal = &gMiscAnimals[i];


                if (miscAnimal->flags & MISC_ANIMAL_ENTITY_LOADED) {

                    if (entities[miscAnimal->entityIndex].entityCollidedWithIndex == ENTITY_PLAYER && entities[miscAnimal->entityIndex].buttonPressed == BUTTON_A) {

                        switch (miscAnimal->animalType) {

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

                                if (!(15 < miscAnimal->actionState && miscAnimal->actionState < 18)) {
                                    gPlayer.heldItem = SQUIRREL_HELD_ITEM;
                                    set = TRUE;
                                }
                                
                                break;

                            case MISC_ANIMAL_MONKEY:

                                if (!(15 < miscAnimal->actionState && miscAnimal->actionState < 18)) {
                                    gPlayer.heldItem = MONKEY_HELD_ITEM;
                                    set = TRUE;
                                }
                                
                                break;

                            case MISC_ANIMAL_LADYBUG:

                                if (miscAnimal->actionState != INSECT_ACTION_RELEASED) {
                                    gPlayer.heldItem = LADYBUG_HELD_ITEM;
                                    set = TRUE;
                                }
                                
                                break;

                            case MISC_ANIMAL_CICADA:

                                if (miscAnimal->actionState != INSECT_ACTION_RELEASED) {
                                    gPlayer.heldItem = CICADA_HELD_ITEM;
                                    set = TRUE;
                                }
                                
                                break;

                            case MISC_ANIMAL_HORNED_BEETLE:

                                if (miscAnimal->actionState != INSECT_ACTION_RELEASED) {
                                    gPlayer.heldItem = HORNED_BEETLE_HELD_ITEM;
                                    set = TRUE;
                                }
                                
                                break;

                            case MISC_ANIMAL_STAG_BEETLE:

                                if (miscAnimal->actionState != INSECT_ACTION_RELEASED) {
                                    gPlayer.heldItem = STAG_BEETLE_HELD_ITEM;
                                    set = TRUE;
                                }
                                
                                break;

                            case MISC_ANIMAL_CRICKET:

                                if (miscAnimal->actionState != INSECT_ACTION_RELEASED) {
                                    gPlayer.heldItem = CRICKET_HELD_ITEM;
                                    set = TRUE;
                                }
                                
                                break;

                            case MISC_ANIMAL_WHITE_BUTTERFLY:

                                if (miscAnimal->actionState != INSECT_ACTION_RELEASED) {
                                    gPlayer.heldItem = BUTTERFLY_HELD_ITEM;
                                    set = TRUE;
                                }
                                
                                break;

                            case MISC_ANIMAL_DRAGONFLY:

                                if (miscAnimal->actionState != INSECT_ACTION_RELEASED) {
                                    gPlayer.heldItem = RED_DRAGONFLY_HELD_ITEM;
                                    set = TRUE;
                                }
                                
                                break;
                            
                        }

                        if (set) {

                            deactivateEntity(miscAnimal->entityIndex);
                            
                            setPlayerAction(PICKING_UP_ITEM, ANIM_PICKING_UP_ITEM);
                            gPlayer.heldAnimalIndex = i;

                            miscAnimal->flags = 0;
                            
                        }

                        if (!checkDailyEventBit(HELD_ANIMAL)) {

                            gHappiness += adjustValue(gHappiness, 1, MAX_HAPPINESS);
                            setDailyEventBit(HELD_ANIMAL);
                            
                        }
                            
                    } else {

                        if (entities[miscAnimal->entityIndex].proximityEntityIndex == ENTITY_PLAYER) {

                            switch (miscAnimal->animalType) {

                                case MISC_ANIMAL_SQUIRREL:

                                    if (15 < miscAnimal->actionState && miscAnimal->actionState < 18) {
                                        miscAnimal->actionState = MISC_ANIMAL_ACTION_ESCAPING_UPWARD;
                                    } else {
                                        miscAnimal->actionState = MISC_ANIMAL_ACTION_RUNNING_AWAY;
                                        miscAnimal->flags |= MISC_ANIMAL_RUNNING_AWAY;
                                    }
                                    
                                    break;

                                case MISC_ANIMAL_MONKEY:

                                    if (15 < miscAnimal->actionState && miscAnimal->actionState < 18) {
                                        miscAnimal->actionState = MISC_ANIMAL_ACTION_ESCAPING_UPWARD;
                                    } else {
                                        miscAnimal->actionState = MISC_ANIMAL_ACTION_RUNNING_AWAY;
                                        miscAnimal->flags |= MISC_ANIMAL_RUNNING_AWAY;
                                    }
                                    
                                    break;

                                case MISC_ANIMAL_FOX:
                                    miscAnimal->actionState = MISC_ANIMAL_ACTION_RUNNING_AWAY;
                                    miscAnimal->flags |= MISC_ANIMAL_RUNNING_AWAY;
                                    break;

                                case MISC_ANIMAL_BUNNY:
                                    miscAnimal->actionState = MISC_ANIMAL_ACTION_RUNNING_AWAY;
                                    miscAnimal->flags |= MISC_ANIMAL_RUNNING_AWAY;
                                    break;

                                case MISC_ANIMAL_SPARROW:
                                    miscAnimal->actionState = MISC_ANIMAL_ACTION_RUNNING_AWAY;
                                    miscAnimal->flags |= MISC_ANIMAL_RUNNING_AWAY;
                                    break;

                                case MISC_ANIMAL_BIRD:
                                    miscAnimal->actionState = MISC_ANIMAL_ACTION_RUNNING_AWAY;
                                    miscAnimal->flags |= MISC_ANIMAL_RUNNING_AWAY;
                                    break;

                                case MISC_ANIMAL_CRAB:
                                    miscAnimal->actionState = MISC_ANIMAL_ACTION_RUNNING_AWAY;
                                    miscAnimal->flags |= MISC_ANIMAL_RUNNING_AWAY;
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

void updateAnimalCoordinates(void) {
    Dog *dog = &dogInfo;
    Horse *horse = &horseInfo;


    u8 i = 0;

    if ((dog->flags & DOG_ENTITY_LOADED) && (dog->location == gBaseMapIndex)) {
        dog->coordinates.x = entities[dog->entityIndex].coordinates.x; 
        dog->coordinates.y = entities[dog->entityIndex].coordinates.y;
        dog->coordinates.z = entities[dog->entityIndex].coordinates.z;
    }

    for (i = 0; i < MAX_CHICKENS; i++) {
        Chicken *chicken = &gChickens[i];


        if ((chicken->flags & CHICKEN_ENTITY_LOADED) && (chicken->location == gBaseMapIndex)) {

            chicken->coordinates.x = entities[chicken->entityIndex].coordinates.x; 
            chicken->coordinates.y = entities[chicken->entityIndex].coordinates.y;
            chicken->coordinates.z = entities[chicken->entityIndex].coordinates.z;
            
        }
        
    }

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {
        FarmAnimal *farmAnimal = &gFarmAnimals[i];


        if ((farmAnimal->flags & FARM_ANIMAL_ENTITY_LOADED) && (farmAnimal->location == gBaseMapIndex)) {

            farmAnimal->coordinates.x = entities[farmAnimal->entityIndex].coordinates.x; 
            farmAnimal->coordinates.y = entities[farmAnimal->entityIndex].coordinates.y;
            farmAnimal->coordinates.z = entities[farmAnimal->entityIndex].coordinates.z;
            
        }
        
    }

    if ((horse->flags & HORSE_ENTITY_LOADED) && (horse->location == gBaseMapIndex)) {
        horse->coordinates.x = entities[horse->entityIndex].coordinates.x; 
        horse->coordinates.y = entities[horse->entityIndex].coordinates.y;
        horse->coordinates.z = entities[horse->entityIndex].coordinates.z;
    }
    
}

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

void feedAllAnimals(void) {

    u8 i;

    for (i = 0; i < MAX_CHICKENS; i++) {
        gChickens[i].flags |= CHICKEN_FED;
    }

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {
        gFarmAnimals[i].flags |= (FARM_ANIMAL_FED | FARM_ANIMAL_ATE_GRASS);
    }
    
}

void resetAnimalStatuses(void) {

    u8 i;
    
    updateDogAffectionIfFed();

    dogInfo.flags &= ~(DOG_HELD_DAILY | DOG_WHISTLED_FOR_DAILY);

    // a dog left in the bathroom could have walked off the map
    resetDogLocation(BATHROOM);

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

u8 initializeNewChicken(u8 animalType, u8 parentIndex) {
    Chicken *chicken = &gChickens[parentIndex];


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

            gChickens[chickenIndex].location = chicken->location;

            gChickens[chickenIndex].coordinates.x = chicken->coordinates.x;
            gChickens[chickenIndex].coordinates.y = chicken->coordinates.y;
            gChickens[chickenIndex].coordinates.z = chicken->coordinates.z;

        }

        setAnimalState(ANIMAL_CLASS_CHICKEN, chickenIndex, animalType, CHICKEN_NORMAL, ANIMAL_ACTION_IDLE);

        gChickens[chickenIndex].direction = DIRECTION_W;
        gChickens[chickenIndex].flags = CHICKEN_ACTIVE;

    }

    return chickenIndex;

}

void initializeChicken(u8 chickenIndex) {
    Chicken *chicken = &gChickens[chickenIndex];


    chicken->location = 0;

    chicken->actionState = ANIMAL_ACTION_IDLE;
    chicken->direction = 0;
    chicken->speed = 0;
    chicken->stateTimer = 0;
    chicken->unk_1B = 0;

    chicken->type = 0;
    chicken->condition = 0;
    chicken->typeCounter = 0;
    chicken->conditionCounter = 0;

    chicken->coordinates.x = 0;
    chicken->coordinates.y = 0;
    chicken->coordinates.z = 0;
    
    chicken->flags = 0;
    
    chicken->name[0] = 0;
    chicken->name[1] = 0;
    chicken->name[2] = 0;
    chicken->name[3] = 0;
    chicken->name[4] = 0;
    chicken->name[5] = 0;
    
}

u8 initializeNewFarmAnimal(u8 animalType, u8 motherIndex) {
    FarmAnimal *farmAnimal = &gFarmAnimals[motherIndex];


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

            gFarmAnimals[index].motherName[0] = farmAnimal->name[0];
            gFarmAnimals[index].motherName[1] = farmAnimal->name[1];
            gFarmAnimals[index].motherName[2] = farmAnimal->name[2];
            gFarmAnimals[index].motherName[3] = farmAnimal->name[3];
            gFarmAnimals[index].motherName[4] = farmAnimal->name[4];
            gFarmAnimals[index].motherName[5] = farmAnimal->name[5];
            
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

void initializeMrsManaCows(void) {

    mrsManaCow1Index = initializeNewFarmAnimal(CALF, 0);
    mrsManaCow2Index = initializeNewFarmAnimal(CALF, 0);
    mrsManaCow3Index = initializeNewFarmAnimal(CALF, 0);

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

}

// initialize watched cows from Doug
void initializeWatchedCows(void) {
    initializeFarmAnimal(mrsManaCow1Index);
    initializeFarmAnimal(mrsManaCow2Index);
    initializeFarmAnimal(mrsManaCow3Index);
}

void setFarmAnimalLocation(u8 animalIndex) {
    FarmAnimal *farmAnimal = &gFarmAnimals[animalIndex];


    farmAnimal->location = BARN;

    if (farmAnimal->type == PREGNANT_COW) {
        
        farmAnimal->coordinates.x = pregnantCowStartingCoordinates.x;
        farmAnimal->coordinates.y = pregnantCowStartingCoordinates.y;
        farmAnimal->coordinates.z = pregnantCowStartingCoordinates.z;
        farmAnimal->direction = DIRECTION_N;

    } else {

        farmAnimal->coordinates.x = farmAnimalStartingCoordinates[animalIndex].x;
        farmAnimal->coordinates.y = farmAnimalStartingCoordinates[animalIndex].y;
        farmAnimal->coordinates.z = farmAnimalStartingCoordinates[animalIndex].z;
        
        if (animalIndex >= 4) {
            farmAnimal->direction = DIRECTION_E;
        } else {
            farmAnimal->direction = DIRECTION_W;
        }

    }
}

void initializeFarmAnimal(u8 animalIndex) {
    FarmAnimal *farmAnimal = &gFarmAnimals[animalIndex];


    farmAnimal->location = 0;

    farmAnimal->actionState = ANIMAL_ACTION_IDLE;
    farmAnimal->direction = 0;
    farmAnimal->speed = 0;
    farmAnimal->stateTimer = 0;
    farmAnimal->unk_1E = 0;
    
    farmAnimal->type = 0;
    farmAnimal->condition = 0;
    farmAnimal->typeCounter = 0;
    farmAnimal->conditionCounter = 0;

    farmAnimal->coordinates.x = 0;
    farmAnimal->coordinates.y = 0;
    farmAnimal->coordinates.z = 0;

    farmAnimal->flags = 0;
    
    farmAnimal->name[0] = 0;
    farmAnimal->name[1] = 0;
    farmAnimal->name[2] = 0;
    farmAnimal->name[3] = 0;
    farmAnimal->name[4] = 0;
    farmAnimal->name[5] = 0;
    
}

void initializeDog(void) {
    Dog *dog = &dogInfo;


    dog->location = FARM;
    dog->coordinates.y = 0.0f;
    dog->actionState = ANIMAL_ACTION_IDLE;
    dog->direction = DIRECTION_S;
    dog->affection = 0; 
    dog->speed = 0;
    dog->stateTimer = 0;
    dog->unk_1B = 0;
    dog->flags = DOG_ACTIVE;
    dog->coordinates.x = -432.0f;
    dog->coordinates.z = 96.0f;
    
}

void initializeHorse(void) {
    Horse *horse = &horseInfo;

    
    horse->location = FARM;
    horse->coordinates.y = 0.0f;
    horse->actionState = ANIMAL_ACTION_IDLE;
    horse->direction = DIRECTION_S;
    horse->speed = 0;
    horse->stateTimer = 0;
    horse->unk_1B = 0;
    horse->grown = FALSE;
    horse->age = 0;
    horse->affection = 0;
    horse->flags = HORSE_ACTIVE;
    horse->coordinates.x = -240.0f;
    horse->coordinates.z = -384.0f;

}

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

void resetDogLocation(u8 mapIndex) {
    Dog *dog = &dogInfo;


    if (dog->flags & DOG_ACTIVE && (mapIndex == 0xFF || dog->location == mapIndex)) {
        dog->location = FARM;
        dog->coordinates.y = 0.0f;
        dog->direction = DIRECTION_S;
        dog->flags &= ~DOG_HELD;
        dog->coordinates.x = -432.0f;
        dog->coordinates.z = 96.0f;
    }

}

void resetHorseLocation(u8 mapIndex) {
    Horse *horse = &horseInfo;


    if (horse->flags & HORSE_ACTIVE && (mapIndex == 0xFF || horse->location == mapIndex)) {
        horse->coordinates.y = 0;
        horse->location = FARM;
        horse->direction = DIRECTION_S;
        horse->coordinates.x = -240.0f;
        horse->coordinates.z = -384.0f;
    }

}

void resetFarmAnimalLocation(u8 mapIndex, u8 animalIndex) {

    if ((gFarmAnimals[animalIndex].flags & FARM_ANIMAL_ACTIVE) && (mapIndex == 0xFF ||  gFarmAnimals[animalIndex].location == mapIndex)) {
        setFarmAnimalLocation(animalIndex);
    }
    
}

void resetChickenLocation(u8 mapIndex, u8 chickenIndex) {
    Chicken *chicken = &gChickens[chickenIndex];


    if ((chicken->flags & CHICKEN_ACTIVE) && (mapIndex == 0xFF || chicken->location == mapIndex)) {

        chicken->location = COOP;

        if (chicken->flags & CHICKEN_EGG_INCUBATING) {

            chicken->coordinates.x = 96.0f;
            chicken->coordinates.y = 0;
            chicken->coordinates.z = -144.0f;
            
        } else {

            chicken->coordinates.x = chickenStartingCoordinates[chickenIndex].x;
            chicken->coordinates.y = chickenStartingCoordinates[chickenIndex].y;
            chicken->coordinates.z = chickenStartingCoordinates[chickenIndex].z;
            
        }

        chicken->flags &= ~CHICKEN_HELD;
        
    }
    
}

void spawnMiscAnimals(void) {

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

u8 spawnMiscAnimal(u8 animalType, u8 direction, f32 x, f32 y, f32 z) {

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
        gMiscAnimals[slotIndex].verticalSpeed = 0;
        gMiscAnimals[slotIndex].flags = MISC_ANIMAL_ACTIVE;
        gMiscAnimals[slotIndex].coordinates.x = x;
        gMiscAnimals[slotIndex].coordinates.y = y;
        gMiscAnimals[slotIndex].coordinates.z = z;
        gMiscAnimals[slotIndex].entityIndex = ENTITY_MISC_ANIMAL_BASE_INDEX + slotIndex;
        gMiscAnimals[slotIndex].mapIndex = gBaseMapIndex;

    }

    return slotIndex;

}

void updateDogAffectionIfFed(void) {
    
    if (checkDailyEventBit(FED_DOG) && (dogInfo.flags & DOG_ACTIVE)) {
        dogInfo.affection += adjustValue(dogInfo.affection, 2, MAX_AFFECTION);
    }
    
}

void updateChickenStartOfDay(u8 index) {
    Chicken *chicken = &gChickens[index];

    
    if ((chicken->flags & CHICKEN_ACTIVE) && !(chicken->flags & CHICKEN_NEWBORN)) {

        if (chicken->flags & CHICKEN_RAINED_ON) {

            chicken->flags &= ~CHICKEN_FED;

        } else {

            if (chicken->location != COOP) {
                chicken->flags &= ~CHICKEN_FED;
            }

            if (chicken->location == FARM) {
                
                if (gSeason != WINTER) {
                    chicken->flags |= CHICKEN_FED;
                } 

            } 

        }

        switch (chicken->type) {
        
            case CHICKEN_EGG:
                
                if (chicken->flags & CHICKEN_EGG_INCUBATING) {
                    
                    chicken->typeCounter++;
                    
                    if (chicken->typeCounter == CHICKEN_EGG_INCUBATION_DURATION) {

                        bornChickenIndex = initializeNewChicken(CHICK, 0xFF);

                        if (bornChickenIndex != 0xFF) {

                            gChickens[bornChickenIndex].flags |= CHICKEN_NEWBORN;
                            chicken->flags &= ~CHICKEN_ACTIVE;

                            setLifeEventBit(CHICKEN_BORN);
                            
                        } else {                        
                            chicken->typeCounter--;
                        }
                        
                    }
                    
                }
                
                break;
            
            case CHICK:
                
                chicken->typeCounter++;
                
                if (chicken->typeCounter == CHICK_DURATION) {
                    setAnimalState(ANIMAL_CLASS_CHICKEN, index, ADULT_CHICKEN, CHICKEN_NORMAL, ANIMAL_ACTION_IDLE);
                }
                
                break;
            
            case ADULT_CHICKEN:
                
                switch (chicken->condition) {
                    
                    case CHICKEN_NORMAL:
                        
                        if ((chicken->flags & CHICKEN_FED)) {
                            initializeNewChicken(CHICKEN_EGG, index);
                        } else {
                            setAnimalState(ANIMAL_CLASS_CHICKEN, index, ANIMAL_STATE_UNCHANGED, CHICKEN_STARVED, ANIMAL_ACTION_IDLE);
                        }
                        
                        break;
                    
                    case CHICKEN_STARVED:
                        
                        if (chicken->flags & CHICKEN_FED) {
                            setAnimalState(ANIMAL_CLASS_CHICKEN, index, ANIMAL_STATE_UNCHANGED, CHICKEN_NORMAL, ANIMAL_ACTION_IDLE);
                        } else {
                            
                            chicken->conditionCounter++;
                            
                            if (chicken->conditionCounter == 3) {

                                setAnimalState(ANIMAL_CLASS_CHICKEN, index, ANIMAL_STATE_UNCHANGED, CHICKEN_DEAD, ANIMAL_STATE_UNCHANGED);

                                chicken->flags = 0;

                                setLifeEventBit(ANIMAL_DIED);
                                
                                gDeadAnimalName[0] = chicken->name[0];
                                gDeadAnimalName[1] = chicken->name[1];
                                gDeadAnimalName[2] = chicken->name[2];
                                gDeadAnimalName[3] = chicken->name[3];
                                gDeadAnimalName[4] = chicken->name[4];
                                gDeadAnimalName[5] = chicken->name[5];

                            }
                            
                        }
                        
                        break;
                    
                }

            break;
            
        }
        
    }
    
}

void updateFarmAnimalStartOfDay(u8 index) {
    FarmAnimal *farmAnimal = &gFarmAnimals[index];

    
    if ((farmAnimal->flags & FARM_ANIMAL_ACTIVE) && !(farmAnimal->flags & FARM_ANIMAL_NEWBORN)) {

        if (farmAnimal->flags & FARM_ANIMAL_RAINED_ON) {

            farmAnimal->flags &= ~(FARM_ANIMAL_FED | FARM_ANIMAL_ATE_GRASS);

        } else if (farmAnimal->location == FARM) {
            
            farmAnimal->flags &= ~(FARM_ANIMAL_FED | FARM_ANIMAL_ATE_GRASS);

            if (handleAnimalEatGrass()) {
                farmAnimal->flags |= (FARM_ANIMAL_FED | FARM_ANIMAL_ATE_GRASS);
            }
            
        } else {
            adjustFarmAnimalAffection(index, -1);
        }

        if (gCowFestivalEnteredCowIndex != 0xFF) {

            if (gCowFestivalEnteredCowIndex == index) {
                gFarmAnimals[gCowFestivalEnteredCowIndex].flags |= (FARM_ANIMAL_FED | FARM_ANIMAL_ATE_GRASS);
            }
            
        }

        switch (farmAnimal->type) {
            
            case BABY_COW:
                farmAnimal->typeCounter++;
                
                if (farmAnimal->typeCounter == COW_INFANCY_DURATION) {
                    setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, CALF, ANIMAL_STATE_UNCHANGED, ANIMAL_ACTION_IDLE);
                }
                
                break;
            
            case CALF:
                farmAnimal->typeCounter++;
                
                if (farmAnimal->typeCounter == COW_YOUTH_DURATION) {
                    setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ADULT_COW, ANIMAL_STATE_UNCHANGED, ANIMAL_ACTION_IDLE);
                }
                
                break;
            
            case ADULT_COW:
                
                switch (farmAnimal->condition) {
                    
                    case COW_NORMAL:
                        
                        if (!(farmAnimal->flags & FARM_ANIMAL_FED)) {
                            
                            adjustFarmAnimalAffection(index, -8);
                            
                            if (!(getRandomNumberInRange(0, 1))) {
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ANIMAL_STATE_UNCHANGED, COW_SICK, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(index, -30);
                                gHappiness += adjustValue(gHappiness, -10, MAX_HAPPINESS);
                            }
        
                        } else if (farmAnimal->location == FARM) {
                            
                            if (!(getRandomNumberInRange(0, 3))) {
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ANIMAL_STATE_UNCHANGED, COW_HAPPY, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(index, 30);
                                gHappiness += adjustValue(gHappiness, 5, MAX_HAPPINESS);
                            }
                            
                        }
                        
                        if (farmAnimal->flags & FARM_ANIMAL_PREGNANT) {
                            setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, PREGNANT_COW, ANIMAL_STATE_UNCHANGED, ANIMAL_ACTION_IDLE);
                        }
                        
                        break;

                    case COW_HAPPY:

                        farmAnimal->conditionCounter++;
                            
                        if (farmAnimal->conditionCounter == 3) {
                            setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ANIMAL_STATE_UNCHANGED, COW_NORMAL, ANIMAL_ACTION_IDLE);
                        }
                        
                        break;
                    
                    case COW_MAD:
                        
                        if (!(farmAnimal->flags & FARM_ANIMAL_FED)) {
                            adjustFarmAnimalAffection(index, -8);
                        }

                        // calms down fed or not: an unfed cow that stayed mad could never fall sick
                        farmAnimal->conditionCounter++;

                        if (farmAnimal->conditionCounter == 3) {
                            setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ANIMAL_STATE_UNCHANGED, COW_NORMAL, ANIMAL_ACTION_IDLE);
                        }
                        
                        break;

                    case COW_SICK:
                        
                        farmAnimal->conditionCounter++;
                        
                        if (farmAnimal->conditionCounter == ANIMAL_DEATH_COUNT) {

                            setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ANIMAL_STATE_UNCHANGED, COW_DEAD, ANIMAL_STATE_UNCHANGED);

                            farmAnimal->flags = 0;
                            
                            setLifeEventBit(ANIMAL_DIED);
                            
                            gDeadAnimalName[0] = farmAnimal->name[0];
                            gDeadAnimalName[1] = farmAnimal->name[1];
                            gDeadAnimalName[2] = farmAnimal->name[2];
                            gDeadAnimalName[3] = farmAnimal->name[3];
                            gDeadAnimalName[4] = farmAnimal->name[4];
                            gDeadAnimalName[5] = farmAnimal->name[5];
                            
                        }
                        
                        break;
                    
                }
            
                break;
            
            case PREGNANT_COW:
                
                farmAnimal->typeCounter++;
                
                if (farmAnimal->typeCounter == COW_PREGNANCY_DURATION) {

                    bornAnimalIndex = initializeNewFarmAnimal(BABY_COW, index);

                    if (bornAnimalIndex != 0xFF) {
    
                        gFarmAnimals[bornAnimalIndex].flags |= FARM_ANIMAL_NEWBORN;
                        gFarmAnimals[bornAnimalIndex].affection = farmAnimal->affection / 2;

                        setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ADULT_COW, ANIMAL_STATE_UNCHANGED, ANIMAL_ACTION_IDLE);
                        setLifeEventBit(FARM_ANIMAL_BORN);
                    
                    } else {
                        farmAnimal->typeCounter--;
                    }
                    
                }
                
                break;
            
            case BABY_SHEEP:
                
                farmAnimal->typeCounter++;
                
                if (farmAnimal->typeCounter == SHEEP_YOUTH_DURATION) {
                    setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ADULT_SHEEP, ANIMAL_STATE_UNCHANGED, ANIMAL_ACTION_IDLE);
                }
    
                break;
            
            case SHEARED_SHEEP:
                
                farmAnimal->typeCounter++;
                
                if (farmAnimal->typeCounter == WOOL_REGROW_DURATION) {
                    setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ADULT_SHEEP, ANIMAL_STATE_UNCHANGED, ANIMAL_ACTION_IDLE);
                }
                
                switch (farmAnimal->condition) {
                    
                    case SHEEP_NORMAL:
                        
                        if (!(farmAnimal->flags & FARM_ANIMAL_FED)) {
                            
                            adjustFarmAnimalAffection(index, -8);
                            
                            if (!(getRandomNumberInRange(0, 1))) {

                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ANIMAL_STATE_UNCHANGED, SHEEP_SICK, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(index, -30);

                                gHappiness += adjustValue(gHappiness, -10, MAX_HAPPINESS);

                            }
                            
                        }
                        
                        break;
                    
                    case SHEEP_SICK:
                        
                        farmAnimal->conditionCounter++;
                        
                        if (farmAnimal->conditionCounter == ANIMAL_DEATH_COUNT) {

                            setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ANIMAL_STATE_UNCHANGED, SHEEP_DEAD, ANIMAL_STATE_UNCHANGED);
                            farmAnimal->flags = 0;
                            
                            setLifeEventBit(ANIMAL_DIED);
                            
                            gDeadAnimalName[0] = farmAnimal->name[0];
                            gDeadAnimalName[1] = farmAnimal->name[1];
                            gDeadAnimalName[2] = farmAnimal->name[2];
                            gDeadAnimalName[3] = farmAnimal->name[3];
                            gDeadAnimalName[4] = farmAnimal->name[4];
                            gDeadAnimalName[5] = farmAnimal->name[5];
                            
                        }
                        
                        break;
                    
                }
                
                break;
            
            case ADULT_SHEEP:
                
                switch (farmAnimal->condition) {
                    
                    case SHEEP_NORMAL:

                        if (!(farmAnimal->flags & FARM_ANIMAL_FED)) {
                            
                            adjustFarmAnimalAffection(index, -8);
                            
                            if (!(getRandomNumberInRange(0, 1))) {

                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ANIMAL_STATE_UNCHANGED, SHEEP_SICK, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(index, -30);
                                gHappiness += adjustValue(gHappiness, -10, MAX_HAPPINESS);

                            }
                        }
                        
                        break;
    
                    case SHEEP_SICK:
                        
                        farmAnimal->conditionCounter++;
                        
                        if (farmAnimal->conditionCounter == ANIMAL_DEATH_COUNT) {

                            setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, index, ANIMAL_STATE_UNCHANGED, SHEEP_DEAD, ANIMAL_STATE_UNCHANGED);
                            farmAnimal->flags = 0;
                            
                            setLifeEventBit(ANIMAL_DIED);
                            
                            gDeadAnimalName[0] = farmAnimal->name[0];
                            gDeadAnimalName[1] = farmAnimal->name[1];
                            gDeadAnimalName[2] = farmAnimal->name[2];
                            gDeadAnimalName[3] = farmAnimal->name[3];
                            gDeadAnimalName[4] = farmAnimal->name[4];
                            gDeadAnimalName[5] = farmAnimal->name[5];
                            
                        }
                        
                        break;
                    
                }
    
                break;
            
        }
        
    }
    
}

void updateHorseAge(void) {
    Horse *horse = &horseInfo;


    if ((horse->flags & HORSE_ACTIVE) && horse->grown == FALSE) {
        
        horse->age++;

        if (horse->age == HORSE_YOUTH_DURATION) {
            horse->grown = TRUE;
            setLifeEventBit(HORSE_GROWN);
        }
    
    }
    
}

void initializeDogEntity(void) {
    Dog *dog = &dogInfo;

    
    if ((dog->flags & DOG_ACTIVE) && (dog->location == gBaseMapIndex) && !(dog->flags & DOG_HELD)) {

        dog->entityIndex = ENTITY_DOG;

        loadEntity(ENTITY_DOG, ENTITY_ASSET_PLAYER_DOG, TRUE);
        setEntityCollidable(dog->entityIndex, TRUE);
        setEntityYMovement(dog->entityIndex, TRUE);
        setCameraTrackingEntity(dog->entityIndex, FALSE);
        
        setEntityDirection(dog->entityIndex, convertWorldDirectionToScreenDirection(dog->direction, MAIN_MAP_INDEX));
        setEntityCoordinates(dog->entityIndex, dog->coordinates.x, dog->coordinates.y, dog->coordinates.z);

        dog->actionState = ANIMAL_ACTION_IDLE;
        dog->stateTimer = 0;
        dog->flags |= DOG_ENTITY_LOADED;
        
    }
    
    updateDog();
    
}

void initializeChickenEntity(u8 chickenIndex) {
    Chicken *chicken = &gChickens[chickenIndex];


    if ((chicken->flags & CHICKEN_ACTIVE) && (chicken->location == gBaseMapIndex) && !(chicken->flags & CHICKEN_HELD)) {

        chicken->entityIndex = chickenIndex + ENTITY_CHICKEN_BASE_INDEX;

        switch (chicken->type) {

            case ADULT_CHICKEN:
                initializeAnimalEntity(chickenIndex + ENTITY_CHICKEN_BASE_INDEX, (u16*)ENTITY_SLOTS_2_7_PALETTE, (AnimationFrameMetadata*)ENTITY_SLOTS_2_7_ANIM_METADATA, (u32*)ENTITY_SLOTS_2_7_TEXTURE_TO_PALETTE_LOOKUP, (u32*)ENTITY_SLOTS_2_7_SPRITESHEET_INDEX);
                loadEntity(chicken->entityIndex, ENTITY_ASSET_CHICKEN, TRUE);
                break;         
            
            case CHICK:
                initializeAnimalEntity(chickenIndex + ENTITY_CHICKEN_BASE_INDEX, (u16*)ENTITY_CHICK_PALETTE, (AnimationFrameMetadata*)ENTITY_CHICK_ANIM_METADATA, (u32*)ENTITY_CHICK_TEXTURE_TO_PALETTE_LOOKUP, (u32*)ENTITY_CHICK_SPRITESHEET_INDEX);
                loadEntity(chicken->entityIndex, ENTITY_ASSET_CHICK, TRUE);
                break;
            
            case CHICKEN_EGG:
                initializeAnimalEntity(chickenIndex + ENTITY_CHICKEN_BASE_INDEX, (u16*)ENTITY_SLOTS_8_13_PALETTE, (AnimationFrameMetadata*)ENTITY_SLOTS_8_13_ANIM_METADATA, (u32*)ENTITY_SLOTS_8_13_TEXTURE_TO_PALETTE_LOOKUP, (u32*)ENTITY_SLOTS_8_13_SPRITESHEET_INDEX);
                loadEntity(chicken->entityIndex, ENTITY_ASSET_STATIC_ITEM, TRUE);
                break;
            
            default:
                break;
            
        }

        setEntityCollidable(chicken->entityIndex, TRUE);
        setEntityYMovement(chicken->entityIndex, TRUE);
        setCameraTrackingEntity(chicken->entityIndex, FALSE);

        setEntityDirection(chicken->entityIndex, convertWorldDirectionToScreenDirection(chicken->direction, MAIN_MAP_INDEX));        
        setEntityCoordinates(chicken->entityIndex, chicken->coordinates.x, chicken->coordinates.y, chicken->coordinates.z);

        chicken->actionState = ANIMAL_ACTION_IDLE;
        chicken->flags |= CHICKEN_ENTITY_LOADED;
        
    }
    
    updateChicken(chickenIndex);
    
}

void initializeFarmAnimalEntity(u8 index) {
    FarmAnimal *farmAnimal = &gFarmAnimals[index];


    if ((farmAnimal->flags & FARM_ANIMAL_ACTIVE) && (gCowFestivalEnteredCowIndex != index) && (farmAnimal->location == gBaseMapIndex)) {

        farmAnimal->entityIndex = index + ENTITY_FARM_ANIMAL_BASE_INDEX;

        switch (farmAnimal->type) {

            case BABY_COW:
                initializeAnimalEntity(farmAnimal->entityIndex, (u16*)ENTITY_BABY_COW_PALETTE, (AnimationFrameMetadata*)ENTITY_BABY_COW_ANIM_METADATA, (u32*)ENTITY_BABY_COW_TEXTURE_TO_PALETTE_LOOKUP, (u32*)ENTITY_BABY_COW_SPRITESHEET_INDEX);
                loadEntity(farmAnimal->entityIndex, ENTITY_ASSET_CALF, TRUE);
                break;
            case CALF:
                initializeAnimalEntity(farmAnimal->entityIndex, (u16*)ENTITY_CALF_PALETTE, (AnimationFrameMetadata*)ENTITY_CALF_ANIM_METADATA, (u32*)ENTITY_CALF_TEXTURE_TO_PALETTE_LOOKUP, (u32*)ENTITY_CALF_SPRITESHEET_INDEX);
                loadEntity(farmAnimal->entityIndex, ENTITY_ASSET_YOUNG_COW, TRUE);
                break;
            case ADULT_COW:
                initializeAnimalEntity(farmAnimal->entityIndex, (u16*)ENTITY_SLOTS_21_28_PALETTE, (AnimationFrameMetadata*)ENTITY_SLOTS_21_28_ANIM_METADATA, (u32*)ENTITY_SLOTS_21_28_TEXTURE_TO_PALETTE_LOOKUP, (u32*)ENTITY_SLOTS_21_28_SPRITESHEET_INDEX);
                loadEntity(farmAnimal->entityIndex, ENTITY_ASSET_COW, TRUE);
                break;
            case PREGNANT_COW:
                initializeAnimalEntity(farmAnimal->entityIndex, (u16*)ENTITY_PREGNANT_COW_PALETTE, (AnimationFrameMetadata*)ENTITY_PREGNANT_COW_ANIM_METADATA, (u32*)ENTITY_PREGNANT_COW_TEXTURE_TO_PALETTE_LOOKUP, (u32*)ENTITY_PREGNANT_COW_SPRITESHEET_INDEX);
                loadEntity(farmAnimal->entityIndex, ENTITY_ASSET_COW_INDOORS, TRUE);
                break;
            case BABY_SHEEP:
                initializeAnimalEntity(farmAnimal->entityIndex, (u16*)ENTITY_BABY_SHEEP_PALETTE, (AnimationFrameMetadata*)ENTITY_BABY_SHEEP_ANIM_METADATA, (u32*)ENTITY_BABY_SHEEP_TEXTURE_TO_PALETTE_LOOKUP, (u32*)ENTITY_BABY_SHEEP_SPRITESHEET_INDEX);
                loadEntity(farmAnimal->entityIndex, ENTITY_ASSET_LAMB, TRUE);
                break;
            case ADULT_SHEEP:
            case SHEARED_SHEEP:
                initializeAnimalEntity(farmAnimal->entityIndex, (u16*)ENTITY_ADULT_SHEEP_PALETTE, (AnimationFrameMetadata*)ENTITY_ADULT_SHEEP_ANIM_METADATA, (u32*)ENTITY_ADULT_SHEEP_TEXTURE_TO_PALETTE_LOOKUP, (u32*)ENTITY_ADULT_SHEEP_SPRITESHEET_INDEX);
                loadEntity(farmAnimal->entityIndex, ENTITY_ASSET_SHEEP, TRUE);
                break;

        }

        if (farmAnimal->location == BARN) {
            setFarmAnimalLocation(index);
        }
        
        setEntityCollidable(farmAnimal->entityIndex, TRUE);
        setEntityYMovement(farmAnimal->entityIndex, TRUE);
        setCameraTrackingEntity(farmAnimal->entityIndex, FALSE);

        setEntityDirection(farmAnimal->entityIndex, convertWorldDirectionToScreenDirection(farmAnimal->direction, MAIN_MAP_INDEX));
        setEntityCoordinates(farmAnimal->entityIndex, farmAnimal->coordinates.x, farmAnimal->coordinates.y, farmAnimal->coordinates.z);
    
        setEntityHandlesMultipleCollisions(farmAnimal->entityIndex, FALSE);
    
        farmAnimal->flags |= FARM_ANIMAL_ENTITY_LOADED;
        farmAnimal->flags &= ~(FARM_ANIMAL_APPROACHING | FARM_ANIMAL_LINGERING);
        
        if ((gWeather == SUNNY) || !(getLevelFlags(farmAnimal->location) & LEVEL_OUTDOORS)) {
            farmAnimal->actionState = ANIMAL_ACTION_IDLE;
        } else {
            farmAnimal->actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;
        }
    
    }
    
    updateFarmAnimal(index);

}

void initializeHorseEntity(void) {
    Horse *horse = &horseInfo;


    if ((horse->flags & HORSE_ACTIVE) && (horse->location == gBaseMapIndex) && !(horse->flags & HORSE_BEING_RODE)) {

        horse->entityIndex = ENTITY_HORSE;

        switch (horse->grown) {                      
            case FALSE:
                loadEntity(ENTITY_HORSE, ENTITY_ASSET_HORSE_PONY, TRUE);
                break;
            case TRUE:
                loadEntity(ENTITY_HORSE, ENTITY_ASSET_HORSE_GROWN, TRUE);
                break;
        }
        
        setEntityCollidable(horse->entityIndex, TRUE);
        setEntityYMovement(horse->entityIndex, TRUE);
        setCameraTrackingEntity(horse->entityIndex, FALSE);
        
        setEntityDirection(horse->entityIndex, convertWorldDirectionToScreenDirection(horse->direction, MAIN_MAP_INDEX));
        setEntityCoordinates(horse->entityIndex, horse->coordinates.x, horse->coordinates.y, horse->coordinates.z);

        horse->actionState = ANIMAL_ACTION_IDLE;
        horse->flags |= HORSE_ENTITY_LOADED;

    }
    
    updateHorse();

}

void initializeMiscAnimalEntity(u8 index, u8 actionState) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];


    if ((miscAnimal->flags & MISC_ANIMAL_ACTIVE) && (index < MAX_MISC_ANIMALS)) {

        // initialize entity objects if needed
        switch (miscAnimal->animalType) {

            case MISC_ANIMAL_PLAYER_DOG:
                initializeAnimalEntity(miscAnimal->entityIndex, (u16*)ENTITY_SLOTS_1_20_PALETTE, (AnimationFrameMetadata*)ENTITY_SLOTS_1_20_ANIM_METADATA, (u32*)ENTITY_SLOTS_1_20_TEXTURE_TO_PALETTE_LOOKUP, (u32*)ENTITY_SLOTS_1_20_SPRITESHEET_INDEX);
                setEntityPaletteIndex(miscAnimal->entityIndex, 2);
                break;

            case MISC_ANIMAL_COW:
                initializeAnimalEntity(miscAnimal->entityIndex, (u16*)ENTITY_SLOTS_21_28_PALETTE, (AnimationFrameMetadata*)ENTITY_SLOTS_21_28_ANIM_METADATA, (u32*)ENTITY_SLOTS_21_28_TEXTURE_TO_PALETTE_LOOKUP, (u32*)ENTITY_SLOTS_21_28_SPRITESHEET_INDEX);
                break;

            default:

                switch (index) {

                    case 0:
                        initializeAnimalEntity(miscAnimal->entityIndex, (u16*)ENTITY_SLOT_14_PALETTE, (AnimationFrameMetadata*)ENTITY_SLOT_14_ANIM_METADATA, (u32*)ENTITY_SLOT_14_TEXTURE_TO_PALETTE_LOOKUP, (u32*)ENTITY_SLOT_14_SPRITESHEET_INDEX);
                        break;
                    case 1:
                        initializeAnimalEntity(miscAnimal->entityIndex, (u16*)ENTITY_SLOT_15_PALETTE, (AnimationFrameMetadata*)ENTITY_SLOT_15_ANIM_METADATA, (u32*)ENTITY_SLOT_15_TEXTURE_TO_PALETTE_LOOKUP, (u32*)ENTITY_SLOT_15_SPRITESHEET_INDEX);
                        break;
                    case 2:
                        initializeAnimalEntity(miscAnimal->entityIndex, (u16*)ENTITY_SLOT_16_PALETTE, (AnimationFrameMetadata*)ENTITY_SLOT_16_ANIM_METADATA, (u32*)ENTITY_SLOT_16_TEXTURE_TO_PALETTE_LOOKUP, (u32*)ENTITY_SLOT_16_SPRITESHEET_INDEX);
                        break;
                    case 3:
                        initializeAnimalEntity(miscAnimal->entityIndex, (u16*)ENTITY_SLOT_17_PALETTE, (AnimationFrameMetadata*)ENTITY_SLOT_17_ANIM_METADATA, (u32*)ENTITY_SLOT_17_TEXTURE_TO_PALETTE_LOOKUP, (u32*)ENTITY_SLOT_17_SPRITESHEET_INDEX);
                        break;
                    case 4:
                        initializeAnimalEntity(miscAnimal->entityIndex, (u16*)ENTITY_SLOT_18_PALETTE, (AnimationFrameMetadata*)ENTITY_SLOT_18_ANIM_METADATA, (u32*)ENTITY_SLOT_18_TEXTURE_TO_PALETTE_LOOKUP, (u32*)ENTITY_SLOT_18_SPRITESHEET_INDEX);
                        break;

                }

                // set different palette for horse 2
                if (miscAnimal->animalType == MISC_ANIMAL_HORSE_2) {
                    setEntityPaletteIndex(miscAnimal->entityIndex, 0);
                }

                break;

        }
        
        switch (miscAnimal->animalType) {

            case MISC_ANIMAL_PLAYER_DOG:
                loadEntity(miscAnimal->entityIndex, ENTITY_ASSET_PLAYER_DOG, TRUE);
                break;
            case MISC_ANIMAL_NPC_DOG:
                loadEntity(miscAnimal->entityIndex, ENTITY_ASSET_DOG_VILLAGE, TRUE);
                break;
            case MISC_ANIMAL_CAT:
                loadEntity(miscAnimal->entityIndex, ENTITY_ASSET_CAT, TRUE);
                break;
            case MISC_ANIMAL_HORSE:
            case MISC_ANIMAL_HORSE_2:
                loadEntity(miscAnimal->entityIndex, ENTITY_ASSET_HORSE_UNBRIDLED, TRUE);
                break;
            case MISC_ANIMAL_SHEEP:
                loadEntity(miscAnimal->entityIndex, ENTITY_ASSET_SHEEP, TRUE);
                break;
            case MISC_ANIMAL_COW:
                loadEntity(miscAnimal->entityIndex, ENTITY_ASSET_COW, TRUE);
                break;
            case MISC_ANIMAL_FOX:
                loadEntity(miscAnimal->entityIndex, ENTITY_ASSET_FOX, TRUE);
                break;
            case MISC_ANIMAL_BUNNY:
                loadEntity(miscAnimal->entityIndex, ENTITY_ASSET_BUNNY, TRUE);
                break;
            case MISC_ANIMAL_SQUIRREL:
                loadEntity(miscAnimal->entityIndex, ENTITY_ASSET_SQUIRREL, TRUE);
                break;
            case MISC_ANIMAL_MONKEY:
                loadEntity(miscAnimal->entityIndex, ENTITY_ASSET_MONKEY, TRUE);
                break;
            case MISC_ANIMAL_SPARROW:
                loadEntity(miscAnimal->entityIndex, ENTITY_ASSET_BIRD, TRUE);
                setEntityPaletteIndex(miscAnimal->entityIndex, 0);
                break;
            case MISC_ANIMAL_BIRD:
                loadEntity(miscAnimal->entityIndex, ENTITY_ASSET_BIRD, TRUE);
                break;
            case MISC_ANIMAL_CRAB:
                loadEntity(miscAnimal->entityIndex, ENTITY_ASSET_CRAB, TRUE);
                break;
            case MISC_ANIMAL_SNAKE:
                loadEntity(miscAnimal->entityIndex, ENTITY_ASSET_SNAKE, TRUE);
                break;
            case MISC_ANIMAL_WHITE_BUTTERFLY:
                loadEntity(miscAnimal->entityIndex, ENTITY_ASSET_WHITE_BUTTERFLY, TRUE);
                break;
            case MISC_ANIMAL_LADYBUG:
                loadEntity(miscAnimal->entityIndex, ENTITY_ASSET_LADYBUG, TRUE);
                break;
            case MISC_ANIMAL_CICADA:
                loadEntity(miscAnimal->entityIndex, ENTITY_ASSET_CICADA, TRUE);
                break;
            case MISC_ANIMAL_HORNED_BEETLE:
                loadEntity(miscAnimal->entityIndex, ENTITY_ASSET_HORNED_BEETLE, TRUE);
                break;
            case MISC_ANIMAL_STAG_BEETLE:
                loadEntity(miscAnimal->entityIndex, ENTITY_ASSET_STAG_BEETLE, TRUE);
                break;
            case MISC_ANIMAL_DRAGONFLY:
                loadEntity(miscAnimal->entityIndex, ENTITY_ASSET_DRAGONFLY, TRUE);
                break;
            case MISC_ANIMAL_CRICKET:
                loadEntity(miscAnimal->entityIndex, ENTITY_ASSET_BELL_RING_CRICKET, TRUE);
                break;
        }

        setEntityCollidable(miscAnimal->entityIndex, TRUE);
        setEntityYMovement(miscAnimal->entityIndex, TRUE);
        setCameraTrackingEntity(miscAnimal->entityIndex, FALSE);
        
        setEntityDirection(miscAnimal->entityIndex, convertWorldDirectionToScreenDirection(miscAnimal->direction, MAIN_MAP_INDEX));
        setEntityCoordinates(miscAnimal->entityIndex, miscAnimal->coordinates.x, miscAnimal->coordinates.y, miscAnimal->coordinates.z);
        setEntityHandlesMultipleCollisions(miscAnimal->entityIndex, FALSE);

        miscAnimal->actionState = actionState;
        miscAnimal->flags |= MISC_ANIMAL_ENTITY_LOADED;
    
    }
    
    updateMiscAnimal(index);
    
}

void updateDog(void) {
    Dog *dog = &dogInfo;


    Vec3f movementVector;
    Vec3f lookAhead;

    if ((dog->flags & DOG_ACTIVE) && (dog->flags & DOG_ENTITY_LOADED)) {
        
        if (checkEntityAnimationStateChanged(dog->entityIndex) || dog->flags & DOG_COLLISION_WITH_PLAYER) {

            if (dog->stateTimer == 0) {
                updateDogActionState();
            } else {
                dog->stateTimer--;
            }
            
            dog->flags &= ~DOG_COLLISION_WITH_PLAYER;
            
        }
        
        setEntityDirection(dog->entityIndex, convertWorldDirectionToScreenDirection(dog->direction, MAIN_MAP_INDEX));
        movementVector = getMovementVectorFromDirection(dog->speed, dog->direction, 0.0f);

        // don't walk off the map
        if (dog->speed != 0) {

            lookAhead = getMovementVectorFromDirection(24.0f, dog->direction, 0.0f);

            if (checkTileEmpty(MAIN_MAP_INDEX, entities[dog->entityIndex].coordinates.x + lookAhead.x, entities[dog->entityIndex].coordinates.z + lookAhead.z)) {
                movementVector.x = 0.0f;
                movementVector.z = 0.0f;
            }

        }

        setEntityMovementVector(dog->entityIndex, movementVector.x, movementVector.y, movementVector.z, dog->speed);

    } 
    
}

void updateDogActionState(void) {
    Dog *dog = &dogInfo;


    u16 randomValue;

    switch (dog->actionState) {

        case ANIMAL_ACTION_IDLE:

            dog->speed = 0;
            dog->stateTimer = 10;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0);
            
            if (dog->flags & DOG_FOLLOWING) {
                
                dog->direction = calculateAnimalDirectionToPlayer(entities[dog->entityIndex].coordinates.x, entities[dog->entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);
                dog->actionState = DOG_ACTION_RUNNING;

            } else {

                if (getRandomNumberInRange(0, 60) < 40) {
                    dog->actionState = ANIMAL_ACTION_IDLE;
                } else {

                    randomValue = getRandomNumberInRange(0, 20);

                    if (randomValue < 7) {
                        dog->direction = randomValue;
                    }

                    randomValue = getRandomNumberInRange(0, 10);

                    if (randomValue == 0) {
                        dog->actionState = ANIMAL_ACTION_WALKING;
                    }
                    if (randomValue == 1) {
                        dog->actionState = DOG_ACTION_SITTING_DOWN;
                    }
                    if (randomValue == 2) {
                        dog->actionState = DOG_ACTION_STANDING_2;
                    }
                    if (randomValue == 3) {
                        dog->actionState = DOG_ACTION_RUNNING;
                    }
                    if (randomValue == 4) {
                        dog->actionState = DOG_ACTION_BARKING_1;
                    }
                    if (randomValue == 5) {
                        dog->actionState = DOG_ACTION_EATING;
                    }
                    if (randomValue == 6) {
                        dog->actionState = DOG_ACTION_SNIFFING;
                    }
                    if (randomValue == 7) {
                        dog->actionState = DOG_ACTION_URINATING;
                    }
                    if (randomValue == 8) {
                        dog->actionState = DOG_ACTION_DIGGING;
                    }
                    if (randomValue == 9) {
                        dog->actionState = DOG_ACTION_LOOKING;
                    }
                    if (randomValue == 10) {
                        dog->actionState = DOG_ACTION_BARKING_2;
                    }
                    
                }
                    
            } 

            dog->flags |= DOG_STATE_CHANGED;
            
            break;

        case ANIMAL_ACTION_WALKING:

            dog->speed = 1;
            dog->stateTimer = 10;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 8);

            randomValue = getRandomNumberInRange(0, 19);

            if (randomValue < 10) {
                dog->actionState = ANIMAL_ACTION_WALKING;
            } else if (randomValue >= 15) {
                dog->actionState = DOG_ACTION_RUNNING;
            } else {
                dog->actionState = ANIMAL_ACTION_IDLE;
            }

            dog->flags |= DOG_STATE_CHANGED;
            
            break;

        case DOG_ACTION_SITTING_DOWN:

            dog->speed = 0;
            dog->stateTimer = 0;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 48);
            dog->actionState = DOG_ACTION_SITTING;

            dog->flags |= DOG_STATE_CHANGED;
            
            break;

        case DOG_ACTION_STANDING_2:

            dog->speed = 0;
            dog->stateTimer = 10;
            dog->unk_1B = 0;

            setEntityDirectionalAnimation(dog->entityIndex, 32);

            randomValue = getRandomNumberInRange(0, 20);

            if (randomValue < 10) {

                dog->actionState = DOG_ACTION_STANDING_2;

            } else {

                if (9 < randomValue && randomValue < 12) {
                    dog->actionState = ANIMAL_ACTION_IDLE;
                }

                if (11 < randomValue && randomValue < 14) {
                    dog->actionState = DOG_ACTION_SITTING_BRIEFLY;
                }

                if (13 < randomValue && randomValue < 16) {
                    dog->actionState = DOG_ACTION_ON_BELLY;
                }

                if (15 < randomValue && randomValue < 18) {
                    dog->actionState = DOG_ACTION_EAR_FLAPPING;
                }

                if (17 < randomValue && randomValue < 20) {
                    dog->actionState = DOG_ACTION_SITTING_SNIFFING;
                }
               
            }
            
            dog->flags |= DOG_STATE_CHANGED;

            break;

        case DOG_ACTION_RUNNING:

            dog->speed = 2;
            dog->stateTimer = 0;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0x10);
            
            if (dog->flags & DOG_FOLLOWING) {
                
                dog->direction = calculateAnimalDirectionToPlayer(entities[dog->entityIndex].coordinates.x, entities[dog->entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);
                
                if (!(getRandomNumberInRange(0, 20))) {
                    dog->flags &= ~DOG_FOLLOWING;
                }
                
            } else {

                randomValue = getRandomNumberInRange(0, 19);

                if (randomValue < 10) {

                    dog->actionState = DOG_ACTION_RUNNING;

                } else {

                    if (9 < randomValue && randomValue < 13) {
                        dog->actionState = ANIMAL_ACTION_IDLE;
                    }

                    if (12 < randomValue && randomValue < 16) {
                        dog->actionState = ANIMAL_ACTION_WALKING;
                    }

                    if (15 < randomValue && randomValue < 19) {
                        dog->actionState = DOG_ACTION_JUMPING_1;
                    }
                   
                }
            
            }
            
            dog->flags |= DOG_STATE_CHANGED;

            break;

        case DOG_ACTION_BARKING_1:

            dog->speed = 0;
            dog->stateTimer = 0;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0x90);
            
            if (!getRandomNumberInRange(0, 2)) {
                dog->actionState = DOG_ACTION_BARKING_1;
            } else {
                dog->actionState = DOG_ACTION_STANDING_2;
            }
    
            dog->flags |= DOG_STATE_CHANGED;

            break;

case DOG_ACTION_EATING:

            dog->speed = 0;
            dog->stateTimer = 0;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0xA0);
            
            if (!getRandomNumberInRange(0, 2)) {
                dog->actionState = DOG_ACTION_EATING;
            } else {
                dog->actionState = ANIMAL_ACTION_IDLE;
            }
    
            dog->flags |= DOG_STATE_CHANGED;
            
            break;

        case DOG_ACTION_SNIFFING:

            dog->speed = 0;
            dog->stateTimer = 0;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0xA8);
            
            if (!getRandomNumberInRange(0, 2)) {
                dog->actionState = DOG_ACTION_SNIFFING;
            } else {
                dog->actionState = ANIMAL_ACTION_IDLE;
            }
    
            dog->flags |= DOG_STATE_CHANGED;
            
            break;

        case DOG_ACTION_URINATING:

            dog->speed = 0;
            dog->stateTimer = 0;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0xB0);
            
            if (getRandomNumberInRange(0, 2)) {
                dog->actionState = ANIMAL_ACTION_IDLE;
            } else {
                dog->actionState = DOG_ACTION_URINATING;
            }
    
            dog->flags |= DOG_STATE_CHANGED;
            
            break;
        
        // unimplemented/cut
        case 9:
            
            dog->speed = 0;
            dog->stateTimer = 0;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0xB8);
            
            dog->actionState = 26;
            
            break;

        case DOG_ACTION_DIGGING:

            dog->speed = 0;
            dog->stateTimer = 10;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0xC8);

            if (!getRandomNumberInRange(0, 2)) {
                dog->actionState = DOG_ACTION_DIGGING;
            } else {
                dog->actionState = ANIMAL_ACTION_IDLE;
            }

            dog->flags |= DOG_STATE_CHANGED;
            
            break;

        case DOG_ACTION_SITTING_BRIEFLY:

            dog->speed = 0;
            dog->stateTimer = 10;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0x28);

            if (!getRandomNumberInRange(0, 2)) {
                dog->actionState = DOG_ACTION_SITTING_BRIEFLY;
            } else {
                dog->actionState = DOG_ACTION_STANDING_2;
            }

            dog->flags |= DOG_STATE_CHANGED;
            
            break;

        case DOG_ACTION_ON_BELLY:

            dog->speed = 0;
            dog->stateTimer = 10;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0x50);

            if (!getRandomNumberInRange(0, 2)) {
                dog->actionState = DOG_ACTION_ON_BELLY;
            } else {
                dog->actionState = DOG_ACTION_STANDING_2;
            }

            dog->flags |= DOG_STATE_CHANGED;
            
            break;

        case DOG_ACTION_EAR_FLAPPING:

            dog->speed = 0;
            dog->stateTimer = 0;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0x58);

            if (!getRandomNumberInRange(0, 2)) {
                dog->actionState = DOG_ACTION_EAR_FLAPPING;
            } else {
                dog->actionState = DOG_ACTION_STANDING_2;
            }

            dog->flags |= DOG_STATE_CHANGED;
            
            break;

        case DOG_ACTION_SITTING_SNIFFING:

            dog->speed = 0;
            dog->stateTimer = 0;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0x60);

            if (!getRandomNumberInRange(0, 2)) {
                dog->actionState = DOG_ACTION_SITTING_SNIFFING;
            } else {
                dog->actionState = DOG_ACTION_STANDING_2;
            }

            dog->flags |= DOG_STATE_CHANGED;
            
            break;

        case DOG_ACTION_SITTING:

            dog->speed = 0;
            dog->stateTimer = 10;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0x28);

            randomValue = getRandomNumberInRange(0, 14);

            if (randomValue < 10) {
                dog->actionState = DOG_ACTION_SITTING;
            }
            if (randomValue == 10) {
                dog->actionState = DOG_ACTION_STANDING_UP;
            }
            if (randomValue == 11) {
                dog->actionState = DOG_ACTION_SITTING_HAPPY;
            }
            if (randomValue == 12) {
                dog->actionState = DOG_ACTION_SLEEPING;
            }
            if (randomValue == 13) {
                dog->actionState = DOG_ACTION_SCRATCHING;
            }
            if (randomValue == 14) {
                dog->actionState = DOG_ACTION_SITTING_LOOKING;
            }

            dog->flags |= DOG_STATE_CHANGED;
            
            break;

        case DOG_ACTION_SITTING_HAPPY:

            dog->speed = 0;
            dog->stateTimer = 0;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0x68);

            if (!getRandomNumberInRange(0, 2)) {
                dog->actionState = DOG_ACTION_SITTING_HAPPY;
            } else {
                dog->actionState = DOG_ACTION_SITTING;
            }

            dog->flags |= DOG_STATE_CHANGED;
            
            break;

        case DOG_ACTION_SLEEPING:

            dog->speed = 0;
            dog->stateTimer = 0;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0x70);

            if (!getRandomNumberInRange(0, 2)) {
                dog->actionState = DOG_ACTION_SLEEPING;
            } else {
                dog->actionState = DOG_ACTION_SITTING;
            }

            dog->flags |= DOG_STATE_CHANGED;
            
            break;

        case DOG_ACTION_SCRATCHING:

            dog->speed = 0;
            dog->stateTimer = 0;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0x78);

            if (!getRandomNumberInRange(0, 2)) {
                dog->actionState = DOG_ACTION_SCRATCHING;
            } else {
                dog->actionState = DOG_ACTION_SITTING;
            }

            dog->flags |= DOG_STATE_CHANGED;
            
            break;

case DOG_ACTION_SITTING_LOOKING:

            dog->speed = 0;
            dog->stateTimer = 10;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0x80);

            if (!getRandomNumberInRange(0, 2)) {
                dog->actionState = DOG_ACTION_SITTING_LOOKING;
            } else {
                dog->actionState = DOG_ACTION_SITTING;
            }

            dog->flags |= DOG_STATE_CHANGED;
            
            break;

        case DOG_ACTION_JUMPING_1:

            dog->speed = 1;
            dog->stateTimer = 0;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0x38);

            dog->actionState = DOG_ACTION_JUMPING_2;
            dog->flags |= DOG_STATE_CHANGED;
            
            break;        

        case DOG_ACTION_JUMPING_2:

            dog->speed = 2;
            dog->stateTimer = 0;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0x40);

            dog->actionState = DOG_ACTION_RUNNING_2;
            dog->flags |= DOG_STATE_CHANGED;
            
            break;     

        case DOG_ACTION_RUNNING_2:

            dog->speed = 1;
            dog->stateTimer = 0;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0x48);

            dog->actionState = ANIMAL_ACTION_IDLE;
            dog->flags |= DOG_STATE_CHANGED;
            
            break;     

        case DOG_ACTION_LOOKING:

            dog->speed = 0;
            dog->stateTimer = 0;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0x88);

            if (!getRandomNumberInRange(0, 2)) {
                dog->actionState = DOG_ACTION_LOOKING;
            } else {
                dog->actionState = ANIMAL_ACTION_IDLE;
            }

            dog->flags |= DOG_STATE_CHANGED;
            
            break;

        case DOG_ACTION_BARKING_2:

            dog->speed = 0;
            dog->stateTimer = 0;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0x98);

            if (!getRandomNumberInRange(0, 2)) {
                dog->actionState = DOG_ACTION_BARKING_2;
            } else {
                dog->actionState = ANIMAL_ACTION_IDLE;
            }

            dog->flags |= DOG_STATE_CHANGED;
            
            break;

        // unimplemented/cut
        case 26:
            
            dog->speed = 0;
            dog->stateTimer = 0;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0xC0);

            dog->actionState = ANIMAL_ACTION_IDLE;
            dog->flags |= DOG_STATE_CHANGED;
            
            break;     

        case DOG_ACTION_STANDING_UP:

            dog->speed = 0;
            dog->stateTimer = 0;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 48);

            dog->actionState = ANIMAL_ACTION_IDLE;
            dog->flags |= DOG_STATE_CHANGED;
            
            break;     

        case DOG_ACTION_COLLISION:

            dog->speed = 0;
            dog->stateTimer = 0;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0);
            
            dog->flags |= DOG_STATE_CHANGED;
            
            break;     

        case DOG_ACTION_HIT:
            dog->speed = 0;
            dog->stateTimer = 0;
            dog->unk_1B = 0;
            
            setEntityDirectionalAnimation(dog->entityIndex, 0x98);

            dog->actionState = ANIMAL_ACTION_IDLE;
            dog->flags |= DOG_STATE_CHANGED;

            playSfx(DOG_HIT_SFX);

            break;
        
    }
    
}

void updateChicken(u8 index) {
    Chicken *chicken = &gChickens[index];


    Vec3f movementVector;

    if (chicken->flags & CHICKEN_ACTIVE && chicken->flags & CHICKEN_ENTITY_LOADED) {
    
        if ((checkEntityAnimationStateChanged(chicken->entityIndex) || chicken->flags & CHICKEN_COLLISION_WITH_PLAYER)) {
    
            switch(chicken->type) {
    
                case ADULT_CHICKEN:
    
                    switch(chicken->condition) {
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

            chicken->flags &= ~CHICKEN_COLLISION_WITH_PLAYER;
    
        }

        setEntityDirection(chicken->entityIndex, convertWorldDirectionToScreenDirection(chicken->direction, MAIN_MAP_INDEX));

        movementVector = getMovementVectorFromDirection(chicken->speed, chicken->direction, 0);
        setEntityMovementVector(chicken->entityIndex, movementVector.x, movementVector.y, movementVector.z, chicken->speed);

    }

}

void updateAdultChickenNormal(u8 index) {
    Chicken *chicken = &gChickens[index];


    u16 randomValue;

    switch (chicken->actionState) {

        case ANIMAL_ACTION_IDLE:

            chicken->speed = 0;
            chicken->stateTimer = 0;
            chicken->unk_1B = 0;

            setEntityDirectionalAnimation(chicken->entityIndex, 0);

            if (getRandomNumberInRange(0, 100) < 40) {
                chicken->actionState = ANIMAL_ACTION_IDLE;
            } else {

                randomValue = getRandomNumberInRange(0, 10);

                if (randomValue < 7) {
                    chicken->direction = randomValue;
                }

                randomValue = getRandomNumberInRange(0, 60);

                if (randomValue < 20) {
                    chicken->actionState = ANIMAL_ACTION_WALKING;
                }
                if (19 < randomValue && randomValue < 40) {
                    chicken->actionState = 2;
                }
                if (39 < randomValue && randomValue < 60) {
                    chicken->actionState = 3;
                }
            
            }

            chicken->flags |= CHICKEN_STATE_CHANGED;
            
            break;

        case ANIMAL_ACTION_WALKING:
            chicken->speed  = 1;
            chicken->stateTimer = 0;
            chicken->unk_1B = 0;
            
            setEntityDirectionalAnimation(chicken->entityIndex, 8);
            
            if (getRandomNumberInRange(0, 20) < 10) {
                chicken->actionState = ANIMAL_ACTION_WALKING;
            } else {
                chicken->actionState = ANIMAL_ACTION_IDLE;
            }
            
            chicken->flags |= CHICKEN_STATE_CHANGED;
            playSfx(CHICKEN_CLUCK);

            break;

        case 2:
            chicken->speed = 0;
            chicken->stateTimer = 0;
            chicken->unk_1B = 0;

            setEntityDirectionalAnimation(chicken->entityIndex, 16);

            chicken->actionState = ANIMAL_ACTION_IDLE;
            chicken->flags |= CHICKEN_STATE_CHANGED;
            
            break;

        case 3:

            chicken->speed = 0;
            chicken->stateTimer = 0;
            chicken->unk_1B = 0;

            setEntityDirectionalAnimation(chicken->entityIndex, 32);

            if (getRandomNumberInRange(0,19) < 10) {
                chicken->actionState = ANIMAL_ACTION_IDLE;
            } else {
                chicken->actionState = 4;
            }

            chicken->flags |= CHICKEN_STATE_CHANGED;
            
            break;

        case 4:
            chicken->speed = 0;
            chicken->stateTimer = 0;
            chicken->unk_1B = 0;

            setEntityDirectionalAnimation(chicken->entityIndex, 24);

            if (getRandomNumberInRange(0, 19) < 10) {
                chicken->actionState = 4;
            } else {
                chicken->actionState = 3;
            }
        
            chicken->flags |= CHICKEN_STATE_CHANGED;
            
            break;

        case CHICKEN_ACTION_COLLISION:
            chicken->speed = 0;
            chicken->stateTimer = 0;
            chicken->unk_1B = 0;

            setEntityDirectionalAnimation(chicken->entityIndex, 0);
            
            chicken->flags |= CHICKEN_STATE_CHANGED;

            break;

        case CHICKEN_ACTION_HIT:
            chicken->speed = 0;
            chicken->stateTimer = 0;
            chicken->unk_1B = 0;

            setEntityDirectionalAnimation(chicken->entityIndex, 48);

            chicken->actionState = ANIMAL_ACTION_IDLE;
            chicken->flags |= CHICKEN_STATE_CHANGED;

            playSfx(CHICKEN_HIT_SFX);

            break;
        
    }

}

void updateAdultChickenStarved(u8 chickenIndex) {
    Chicken *chicken = &gChickens[chickenIndex];


    u16 randomValue;

    chicken->speed = 0;
    chicken->stateTimer = 0;
    chicken->unk_1B = 0;

    setEntityDirectionalAnimation(chicken->entityIndex, 40);

    randomValue = getRandomNumberInRange(0, 1000);

    if (randomValue < 7) {
        chicken->direction = randomValue;
    }

    chicken->actionState = ANIMAL_ACTION_IDLE;
    chicken->flags |= CHICKEN_STATE_CHANGED;
    
}

void updateChick(u8 index) {
    Chicken *chicken = &gChickens[index];


    u16 randomValue ;

    switch (chicken->actionState) {

        case ANIMAL_ACTION_IDLE:
            chicken->speed = 0;
            chicken->stateTimer = 0;
            chicken->unk_1B = 0;

            setEntityDirectionalAnimation(chicken->entityIndex, 0);

            if (getRandomNumberInRange(0, 100) < 40) {
                chicken->actionState = ANIMAL_ACTION_IDLE;
            } else {

                randomValue = getRandomNumberInRange(0, 10);

                if (randomValue  < 7) {
                    chicken->direction = randomValue;
                }

                randomValue = getRandomNumberInRange(0, 40);

                if (randomValue  < 20) {
                    chicken->actionState = ANIMAL_ACTION_WALKING;
                }
                if (19 < randomValue  && randomValue  < 40) {
                    chicken->actionState = 2;
                }
            }
            
            chicken->flags |= CHICKEN_STATE_CHANGED;

            break;

        case ANIMAL_ACTION_WALKING:
            chicken->speed = 1;
            chicken->stateTimer = 0;
            chicken->unk_1B = 0;
            
            setEntityDirectionalAnimation(chicken->entityIndex, 8);
            
            if (getRandomNumberInRange(0, 20) < 10) {
                chicken->actionState = ANIMAL_ACTION_WALKING;
            } else {
                chicken->actionState = ANIMAL_ACTION_IDLE;
            }
            
            chicken->flags |= CHICKEN_STATE_CHANGED;

            playSfx(BIRD_CHIRP);

            break;

        case 2:
            chicken->speed = 0;
            chicken->stateTimer = 0;
            chicken->unk_1B = 0;
        
            setEntityDirectionalAnimation(chicken->entityIndex, 16);

            chicken->actionState = ANIMAL_ACTION_IDLE;
            chicken->flags |= CHICKEN_STATE_CHANGED;
        
            break;

        case CHICKEN_ACTION_COLLISION:
            chicken->speed = 0;
            chicken->stateTimer = 0;
            chicken->unk_1B = 0;
            
            setEntityDirectionalAnimation(chicken->entityIndex, 0);

            chicken->flags |= CHICKEN_STATE_CHANGED;
        
            break;
        
    }

}

void updateChickenEgg(u8 chickenIndex) {
    Chicken *chicken = &gChickens[chickenIndex];


    switch (chicken->actionState) {

        case ANIMAL_ACTION_IDLE:
        case CHICKEN_ACTION_COLLISION:
            chicken->speed = 0;
            chicken->stateTimer = 0;
            chicken->unk_1B = 0;
            setEntityAnimation(chicken->entityIndex, 19);
            chicken->flags |= CHICKEN_STATE_CHANGED;
            
    }
    
}

void updateFarmAnimal(u8 index) {
    FarmAnimal *farmAnimal = &gFarmAnimals[index];


    Vec3f movementVector;
    u8 levelInteractionIndex;

    if ((farmAnimal->flags & FARM_ANIMAL_ACTIVE) && (farmAnimal->flags & FARM_ANIMAL_ENTITY_LOADED)) {

        if ((checkEntityAnimationStateChanged(farmAnimal->entityIndex)) || (farmAnimal->flags & FARM_ANIMAL_COLLISION_WITH_PLAYER)) {

            if (entities[farmAnimal->entityIndex].proximityEntityIndex == ENTITY_PLAYER) {

                if (!(farmAnimal->flags & FARM_ANIMAL_FOLLOWING)) {

                    farmAnimal->direction = gPlayer.direction;
                    farmAnimal->actionState = 1;

                    farmAnimal->flags &= ~(FARM_ANIMAL_APPROACHING);
                    farmAnimal->flags |= (FARM_ANIMAL_LINGERING | FARM_ANIMAL_FOLLOWING);

                }

            }
            
            switch (farmAnimal->type) {

                case BABY_COW:
                    updateBabyCow(index);
                    break;

                case CALF:
                    updateCalf(index);
                    break;

                case ADULT_COW:

                    switch(farmAnimal->condition) {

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

                    switch(farmAnimal->condition) {

                        case SHEEP_NORMAL:
                            updateAdultSheepNormal(index);
                            break;

                        case SHEEP_SICK:
                            updateAdultSheepSick(index);
                            break;

                    }
    
                    break;

                case SHEARED_SHEEP:

                    switch(farmAnimal->condition) {

                        case SHEEP_NORMAL:
                            updateShearedSheepNormal(index);
                            break;

                        case SHEEP_SICK:
                            updateShearedSheepSick(index);
                            break;

                    }
    
                    break;

                }

            farmAnimal->flags &= ~(FARM_ANIMAL_FOLLOWING | FARM_ANIMAL_COLLISION_WITH_PLAYER);

        }
       
        setEntityDirection(farmAnimal->entityIndex, convertWorldDirectionToScreenDirection(farmAnimal->direction, MAIN_MAP_INDEX));

        movementVector = getMovementVectorFromDirection(farmAnimal->speed, farmAnimal->direction, 0.0f);
        setEntityMovementVector(farmAnimal->entityIndex, movementVector.x, movementVector.y, movementVector.z, farmAnimal->speed);

        levelInteractionIndex = getLevelInteractionIndexFromEntityPosition(farmAnimal->entityIndex, 0, 32);
        
        switch(farmAnimal->location) {

            case FARM_SPRING:

                if (levelInteractionIndex == 6) {

                    farmAnimal->location = BARN;
                    deactivateEntity(farmAnimal->entityIndex);

                    farmAnimal->flags &= ~FARM_ANIMAL_ENTITY_LOADED;
                    activateMapAddition(MAIN_MAP_INDEX, 27, 0);

                }
                
                break;

            case BARN:

                if (levelInteractionIndex == 1) {

                    farmAnimal->location = FARM_SPRING;
                    deactivateEntity(farmAnimal->entityIndex);
                    farmAnimal->flags &= ~FARM_ANIMAL_ENTITY_LOADED;

                    farmAnimal->coordinates.x = -128.0f;
                    farmAnimal->coordinates.y = 0.0f;
                    farmAnimal->coordinates.z = -288.0f;

                }
                
                break;

        }

    }

}

void updateAdultCowNormal(u8 index) {
    FarmAnimal *farmAnimal = &gFarmAnimals[index];


    u16 randomValue;

    switch (farmAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;
            
            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0);
            
            if ((farmAnimal->flags & FARM_ANIMAL_APPROACHING) || (farmAnimal->flags & FARM_ANIMAL_LINGERING)) {
                
                farmAnimal->direction = calculateAnimalDirectionToPlayer(entities[farmAnimal->entityIndex].coordinates.x, entities[farmAnimal->entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);
                farmAnimal->actionState = ANIMAL_ACTION_WALKING;

            } else {
                
                if (getRandomNumberInRange(0, 60) < 40) {
                    farmAnimal->actionState = ANIMAL_ACTION_IDLE;
                } else {

                    randomValue = getRandomNumberInRange(0, 20);

                    if (randomValue < 7) {
                        farmAnimal->direction = randomValue;
                    }

                    randomValue = getRandomNumberInRange(0, 5);

                    if (randomValue == 0) {
                        farmAnimal->actionState = ANIMAL_ACTION_WALKING;
                    }

                    if (randomValue == 1) {
                        farmAnimal->actionState = 2;
                    }

                    if (randomValue == 2) {
                        farmAnimal->actionState = 3;
                    }

                    if (randomValue == 3) {
                        farmAnimal->actionState = 4;
                    }

                    if (randomValue == 4) {
                        farmAnimal->actionState = 5;
                    }

                    if (randomValue == 5) {
                        farmAnimal->actionState = 6;
                    }
                    
                }
                    
            }
                
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
                
            break;

        case ANIMAL_ACTION_WALKING:

            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;
            farmAnimal->speed = 1.0f;
            
            setEntityDirectionalAnimation(farmAnimal->entityIndex, 8);
            
            if (farmAnimal->flags & FARM_ANIMAL_APPROACHING) {
            
                farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
                farmAnimal->direction = calculateAnimalDirectionToPlayer(entities[farmAnimal->entityIndex].coordinates.x, entities[farmAnimal->entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);
                
                if (!(getRandomNumberInRange(0, 20))) {
                    farmAnimal->flags &= ~(FARM_ANIMAL_APPROACHING);
                }
                
            } else if (farmAnimal->flags & FARM_ANIMAL_LINGERING) {
                
                if (!(getRandomNumberInRange(0, 40))) {
                    farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);
                }
                
            } else {
                
                if (getRandomNumberInRange(0, 20) < 10) {
                    farmAnimal->actionState = ANIMAL_ACTION_WALKING;
                } else {
                    farmAnimal->actionState = ANIMAL_ACTION_IDLE;
                }
            
            }
            
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
            
        case 2:
            
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;
            
            setEntityDirectionalAnimation(farmAnimal->entityIndex, 32);

            randomValue = getRandomNumberInRange(0, 2);

            if (randomValue == 0) {
                farmAnimal->actionState = 2;
            }

            if (randomValue == 1) {
                farmAnimal->actionState = ANIMAL_ACTION_IDLE;
            }

            if (randomValue == 2) {
                farmAnimal->actionState = 9;
            }
            
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
            
        case 3:
            
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 16);

            farmAnimal->actionState = 7;
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
            
        case 4:
            
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;
            
            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0x38);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
            
        case 5:
            
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 64);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
            
        case 6:
            
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 72);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
            
        case 7:
            
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 24);

            randomValue = getRandomNumberInRange(0, 11);

            if (randomValue < 10) {
                farmAnimal->actionState = 7;
            }
            if (randomValue == 10) {
                farmAnimal->actionState = 8;
            }
            if (randomValue == 11) {
                farmAnimal->actionState = 10;
            }
            
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
            
        case 8:
            
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 40);

            if (getRandomNumberInRange(0, 4) < 4) {
                farmAnimal->actionState = 8;
            } else {
                farmAnimal->actionState = 7;
            }
            
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
            
        case 9:
            
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;
            
            setEntityDirectionalAnimation(farmAnimal->entityIndex, 48);
            
            farmAnimal->actionState = 2;
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
            
        case 10:
            
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 16);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;

        case FARM_ANIMAL_ACTION_COLLISION:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;
            
            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0);
            
            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
            
            break;

        case FARM_ANIMAL_ACTION_HAPPY:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 80);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;
            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;

            playSfx(COW_HAPPY_SFX);

            break;

        case FARM_ANIMAL_ACTION_HIT:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 88);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;

            playSfx(COW_HIT_SFX);

            break;

        case FARM_ANIMAL_ACTION_BAD_WEATHER:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 96);

            farmAnimal->actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;
            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
            
            break;
        
    }
    
}

void updateAdultCowHappy(u8 index) {
    FarmAnimal *farmAnimal = &gFarmAnimals[index];


    u16 randomValue;
    u16 tempDirection;
    
    switch (farmAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 176);

            if ((farmAnimal->flags & FARM_ANIMAL_APPROACHING) || (farmAnimal->flags & FARM_ANIMAL_LINGERING)) {

                farmAnimal->direction = calculateAnimalDirectionToPlayer(
                    entities[farmAnimal->entityIndex].coordinates.x,
                    entities[farmAnimal->entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                farmAnimal->actionState = ANIMAL_ACTION_WALKING;

            } else {
        
                if (getRandomNumberInRange(0, 60) < 40) {

                    farmAnimal->actionState = ANIMAL_ACTION_IDLE;

                } else {

                    tempDirection = getRandomNumberInRange(0, 20);

                    if (tempDirection < 7) {
                        farmAnimal->direction = tempDirection;
                    }

                    randomValue = getRandomNumberInRange(0, 5);

                    if (randomValue == 0) {
                        farmAnimal->actionState = ANIMAL_ACTION_WALKING;
                    }

                    if (randomValue == 1) {
                        farmAnimal->actionState = 2;
                    }

                    if (randomValue == 2) {
                        farmAnimal->actionState = 3;
                    }

                    if (randomValue == 3) {
                        farmAnimal->actionState = 4;
                    }

                    if (randomValue == 4) {
                        farmAnimal->actionState = 5;
                    }

                    if (randomValue == 5) {
                        farmAnimal->actionState = 6;
                    }

                }
                
            }
        
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case ANIMAL_ACTION_WALKING:

            farmAnimal->speed = 1.0f;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 184);

            if (farmAnimal->flags & FARM_ANIMAL_APPROACHING) {

                farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;

                farmAnimal->direction = calculateAnimalDirectionToPlayer(
                    entities[farmAnimal->entityIndex].coordinates.x,
                    entities[farmAnimal->entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                if (getRandomNumberInRange(0, 20) == 0) {
                    farmAnimal->flags &= ~FARM_ANIMAL_APPROACHING;
                } 
                
            } else if (farmAnimal->flags & FARM_ANIMAL_LINGERING) {

                 if (getRandomNumberInRange(0, 40) == 0) {
                    farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
                } 
                
            } else {

                if (getRandomNumberInRange(0, 20) < 10) {
                    farmAnimal->actionState = ANIMAL_ACTION_WALKING;
                } else {
                    farmAnimal->actionState = ANIMAL_ACTION_IDLE;
                }
                
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;            
            break;

        case 2:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 208);

            randomValue = getRandomNumberInRange(0, 2);

            if (randomValue == 0) {
                farmAnimal->actionState = 2;
            } 
            if (randomValue == 1) {
                farmAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            if (randomValue == 2) {
                farmAnimal->actionState = 9;
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 3:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 192);

            farmAnimal->actionState = 7;
            
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 4:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 232);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 5:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 240);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 6:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 248);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 7:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 200);

            randomValue = getRandomNumberInRange(0, 11);

            if (randomValue < 10) {
                farmAnimal->actionState = 7;
            }

            if (randomValue == 10) {
                farmAnimal->actionState = 8;
            }

            if (randomValue == 11) {
                farmAnimal->actionState = 10;
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 8:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 216);

            if (getRandomNumberInRange(0, 4) >= 4) {
                farmAnimal->actionState = 7;
            } else {
                farmAnimal->actionState = 8;
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;

        case 9:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 224);

            farmAnimal->actionState = 2;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 10:
                    
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 192);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case FARM_ANIMAL_ACTION_COLLISION:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 176);

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;

        case FARM_ANIMAL_ACTION_HAPPY:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 80);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(COW_HAPPY_SFX);

            break;

        case FARM_ANIMAL_ACTION_HIT:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 256);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(COW_HIT_SFX);

            break;

        case FARM_ANIMAL_ACTION_BAD_WEATHER:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 96);

            farmAnimal->actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
    }
    
}

void updateAdultCowMad(u8 index) {
    FarmAnimal *farmAnimal = &gFarmAnimals[index];


    u16 randomValue;
    u16 tempDirection;
    
    switch (farmAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 104);

            randomValue = getRandomNumberInRange(0, 60);

            if ((farmAnimal->flags & FARM_ANIMAL_APPROACHING) || (farmAnimal->flags & FARM_ANIMAL_LINGERING)) {

                farmAnimal->direction = calculateAnimalDirectionToPlayer(
                    entities[farmAnimal->entityIndex].coordinates.x,
                    entities[farmAnimal->entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                farmAnimal->actionState = ANIMAL_ACTION_WALKING;

            } else {

                if (randomValue < 40) {

                    farmAnimal->actionState = ANIMAL_ACTION_IDLE;

                } else {

                    tempDirection = getRandomNumberInRange(0, 20);

                    if (tempDirection < 7) {
                        farmAnimal->direction = tempDirection;
                    }

                    randomValue = getRandomNumberInRange(0, 5);

                    if (randomValue == 0) {
                        farmAnimal->actionState = ANIMAL_ACTION_WALKING;
                    }

                    if (randomValue == 1) {
                        farmAnimal->actionState = 2;
                    }

                    if (randomValue == 2) {
                        farmAnimal->actionState = 3;
                    }

                    if (randomValue == 3) {
                        farmAnimal->actionState = 4;
                    }

                }
                
            }
        
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

case ANIMAL_ACTION_WALKING:

            farmAnimal->speed = 0.5f;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 112);

            if (farmAnimal->flags & FARM_ANIMAL_APPROACHING) {

                farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;

                farmAnimal->direction = calculateAnimalDirectionToPlayer(
                    entities[farmAnimal->entityIndex].coordinates.x,
                    entities[farmAnimal->entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                if (getRandomNumberInRange(0, 20) == 0) {
                    farmAnimal->flags &= ~FARM_ANIMAL_APPROACHING;
                } 
                
            } else if (farmAnimal->flags & FARM_ANIMAL_LINGERING) {

                 if (getRandomNumberInRange(0, 40) == 0) {
                    farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
                } 
                
            } else {

                if (getRandomNumberInRange(0, 20) < 10) {
                    farmAnimal->actionState = ANIMAL_ACTION_WALKING;
                } else {
                    farmAnimal->actionState = ANIMAL_ACTION_IDLE;
                }
                
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;            
            break;

        case 2:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 136);

            randomValue = getRandomNumberInRange(0, 2);

            if (randomValue == 0) {
                farmAnimal->actionState = 2;
            } 
            if (randomValue == 1) {
                farmAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            if (randomValue == 2) {
                farmAnimal->actionState = 7;
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 3:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 120);

            farmAnimal->actionState = 5;
            
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 4:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 168);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 5:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 128);

            randomValue = getRandomNumberInRange(0, 11);

            if (randomValue < 10) {
                farmAnimal->actionState = 5;
            }

            if (randomValue == 10) {
                farmAnimal->actionState = 6;
            }

            if (randomValue == 11) {
                farmAnimal->actionState = 8;
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 6:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 144);

            if (getRandomNumberInRange(0, 4) >= 4) {
                farmAnimal->actionState = 5;
            } else {
                farmAnimal->actionState = 6;
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 7:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 152);

            farmAnimal->actionState = 2;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 8:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 120);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;

        case FARM_ANIMAL_ACTION_COLLISION:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 104);

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;

        case FARM_ANIMAL_ACTION_HAPPY:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 80);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(COW_HAPPY_SFX);

            break;

        case FARM_ANIMAL_ACTION_HIT:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 160);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(COW_HIT_SFX);

            break;

        case FARM_ANIMAL_ACTION_BAD_WEATHER:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 96);

            farmAnimal->actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
    }
    
}

void updateAdultCowSick(u8 index) {
    FarmAnimal *farmAnimal = &gFarmAnimals[index];


    u16 randomValue;
    u16 tempDirection;
    
    switch (farmAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 264);

            if ((farmAnimal->flags & FARM_ANIMAL_APPROACHING) || (farmAnimal->flags & FARM_ANIMAL_LINGERING)) {

                farmAnimal->direction = calculateAnimalDirectionToPlayer(
                    entities[farmAnimal->entityIndex].coordinates.x,
                    entities[farmAnimal->entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                farmAnimal->actionState = ANIMAL_ACTION_WALKING;

            } else {
        
                if (getRandomNumberInRange(0, 60) < 40) {

                    farmAnimal->actionState = ANIMAL_ACTION_IDLE;

                } else {

                    tempDirection = getRandomNumberInRange(0, 20);

                    if (tempDirection < 7) {
                        farmAnimal->direction = tempDirection;
                    }

                    randomValue = getRandomNumberInRange(0, 5);

                    if (randomValue == 0) {
                        farmAnimal->actionState = ANIMAL_ACTION_WALKING;
                    }

                    if (randomValue == 1) {
                        farmAnimal->actionState = 2;
                    }

                    if (randomValue == 2) {
                        farmAnimal->actionState = 3;
                    }

                    if (randomValue == 3) {
                        farmAnimal->actionState = 4;
                    }

                }
                
            }
        
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

case ANIMAL_ACTION_WALKING:

            farmAnimal->speed = 0.5f;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 272);

            if (farmAnimal->flags & FARM_ANIMAL_APPROACHING) {

                farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;

                farmAnimal->direction = calculateAnimalDirectionToPlayer(
                    entities[farmAnimal->entityIndex].coordinates.x,
                    entities[farmAnimal->entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                if (getRandomNumberInRange(0, 20) == 0) {
                    farmAnimal->flags &= ~FARM_ANIMAL_APPROACHING;
                } 
                
            } else if (farmAnimal->flags & FARM_ANIMAL_LINGERING) {

                 if (getRandomNumberInRange(0, 40) == 0) {
                    farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
                } 
                
            } else {

                if (getRandomNumberInRange(0, 20) < 10) {
                    farmAnimal->actionState = ANIMAL_ACTION_WALKING;
                } else {
                    farmAnimal->actionState = ANIMAL_ACTION_IDLE;
                }
                
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;            
            break;

        case 2:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 296);

            randomValue = getRandomNumberInRange(0, 2);

            if (randomValue == 0) {
                farmAnimal->actionState = 2;
            } 
            if (randomValue == 1) {
                farmAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            if (randomValue == 2) {
                farmAnimal->actionState = 6;
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 3:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 280);

            farmAnimal->actionState = 5;
            
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;  
            
            break;

        case 4:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 312);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 5:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 288);

            randomValue = getRandomNumberInRange(0, 11);

            if (randomValue < 10) {
                farmAnimal->actionState = 5;
            }

            if (randomValue == 10) {
                farmAnimal->actionState = 6;
            }

            if (randomValue == 11) {
                farmAnimal->actionState = 7;
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 6:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 304);

            farmAnimal->actionState = 2;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 7:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 280);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case FARM_ANIMAL_ACTION_COLLISION:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 264);

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;

        case FARM_ANIMAL_ACTION_HAPPY:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 80);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(COW_HAPPY_SFX);

            break;

        case FARM_ANIMAL_ACTION_HIT:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 264);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);

            break;

        case FARM_ANIMAL_ACTION_BAD_WEATHER:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 96);

            farmAnimal->actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
    }
    
}

void updateCalf(u8 index) {
    FarmAnimal *farmAnimal = &gFarmAnimals[index];


    u16 randomValue;
    u16 tempDirection;
    
    switch (farmAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0);

            if ((farmAnimal->flags & FARM_ANIMAL_APPROACHING) || (farmAnimal->flags & FARM_ANIMAL_LINGERING)) {

                farmAnimal->direction = calculateAnimalDirectionToPlayer(
                    entities[farmAnimal->entityIndex].coordinates.x,
                    entities[farmAnimal->entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                farmAnimal->actionState = ANIMAL_ACTION_WALKING;

            } else {
        
                if (getRandomNumberInRange(0, 60) < 40) {
                    farmAnimal->actionState = ANIMAL_ACTION_IDLE;
                } else {

                    tempDirection = getRandomNumberInRange(0, 20);

                    if (tempDirection < 7) {
                        farmAnimal->direction = tempDirection;
                    }

                    randomValue = getRandomNumberInRange(0, 5);

                    if (randomValue == 0) {
                        farmAnimal->actionState = ANIMAL_ACTION_WALKING;
                    }

                    if (randomValue == 1) {
                        farmAnimal->actionState = 2;
                    }

                    if (randomValue == 2) {
                        farmAnimal->actionState = 3;
                    }

                    if (randomValue == 3) {
                        farmAnimal->actionState = 4;
                    }

                    if (randomValue == 4) {
                        farmAnimal->actionState = 5;
                    }

                    if (randomValue == 5) {
                        farmAnimal->actionState = 6;
                    }

                }
                
            }
        
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

case ANIMAL_ACTION_WALKING:

            farmAnimal->speed = 1.0f;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 8);

            if (farmAnimal->flags & FARM_ANIMAL_APPROACHING) {

                farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;

                farmAnimal->direction = calculateAnimalDirectionToPlayer(
                    entities[farmAnimal->entityIndex].coordinates.x,
                    entities[farmAnimal->entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                if (getRandomNumberInRange(0, 20) == 0) {
                    farmAnimal->flags &= ~FARM_ANIMAL_APPROACHING;
                } 
                
            } else if (farmAnimal->flags & FARM_ANIMAL_LINGERING) {

                 if (getRandomNumberInRange(0, 40) == 0) {
                    farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
                } 
                
            } else {

                if (getRandomNumberInRange(0, 20) < 10) {
                    farmAnimal->actionState = ANIMAL_ACTION_WALKING;
                } else {
                    farmAnimal->actionState = ANIMAL_ACTION_IDLE;
                }
                
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;            
            break;

        case 2:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 16);

            randomValue = getRandomNumberInRange(0, 2);

            if (randomValue == 0) {
                farmAnimal->actionState = 2;
            } 
            if (randomValue == 1) {
                farmAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            if (randomValue == 2) {
                farmAnimal->actionState = 8;
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 3:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 24);

            randomValue = getRandomNumberInRange(0, 2);

            if (randomValue == 0) {
                farmAnimal->actionState = 3;
            } 
            if (randomValue == 1) {
                farmAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            if (randomValue == 2) {
                farmAnimal->actionState = 7;
            }
            
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;  
            
            break;

        case 4:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 48);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 5:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0x38);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 6:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 64);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 7:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 32);

            if (getRandomNumberInRange(0, 4) >= 4) {
                farmAnimal->actionState = 3;
            } else {
                farmAnimal->actionState = 7;
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 8:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 40);

            farmAnimal->actionState = 2;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case FARM_ANIMAL_ACTION_COLLISION:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0);

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;

        case FARM_ANIMAL_ACTION_HAPPY:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 72);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(COW_HAPPY_SFX);

            break;

        case FARM_ANIMAL_ACTION_HIT:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 80);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(COW_HIT_SFX);

            break;

        case FARM_ANIMAL_ACTION_BAD_WEATHER:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 88);

            farmAnimal->actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
    }
    
}

void updateBabyCow(u8 index) {
    FarmAnimal *farmAnimal = &gFarmAnimals[index];


    u16 randomValue;
    u16 tempDirection;
    
    switch (farmAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0);

            if ((farmAnimal->flags & FARM_ANIMAL_APPROACHING) || (farmAnimal->flags & FARM_ANIMAL_LINGERING)) {

                farmAnimal->direction = calculateAnimalDirectionToPlayer(
                    entities[farmAnimal->entityIndex].coordinates.x,
                    entities[farmAnimal->entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                farmAnimal->actionState = ANIMAL_ACTION_WALKING;

            } else {
        
                if (getRandomNumberInRange(0, 60) < 40) {
                    farmAnimal->actionState = ANIMAL_ACTION_IDLE;
                } else {

                    tempDirection = getRandomNumberInRange(0, 20);

                    if (tempDirection < 7) {
                        farmAnimal->direction = tempDirection;
                    }

                    randomValue = getRandomNumberInRange(0, 5);

                    if (randomValue == 0) {
                        farmAnimal->actionState = ANIMAL_ACTION_WALKING;
                    }

                    if (randomValue == 1) {
                        farmAnimal->actionState = 2;
                    }

                    if (randomValue == 2) {
                        farmAnimal->actionState = 3;
                    }

                    if (randomValue == 3) {
                        farmAnimal->actionState = 4;
                    }

                    if (randomValue == 4) {
                        farmAnimal->actionState = 5;
                    }

                    if (randomValue == 5) {
                        farmAnimal->actionState = 6;
                    }

                }
                
            }
        
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

case ANIMAL_ACTION_WALKING:

            farmAnimal->speed = 1.0f;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 8);

            if (farmAnimal->flags & FARM_ANIMAL_APPROACHING) {

                farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;

                farmAnimal->direction = calculateAnimalDirectionToPlayer(
                    entities[farmAnimal->entityIndex].coordinates.x,
                    entities[farmAnimal->entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                if (getRandomNumberInRange(0, 20) == 0) {
                    farmAnimal->flags &= ~FARM_ANIMAL_APPROACHING;
                } 
                
            } else if (farmAnimal->flags & FARM_ANIMAL_LINGERING) {

                 if (getRandomNumberInRange(0, 40) == 0) {
                    farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
                } 
                
            } else {

                if (getRandomNumberInRange(0, 20) < 10) {
                    farmAnimal->actionState = ANIMAL_ACTION_WALKING;
                } else {
                    farmAnimal->actionState = ANIMAL_ACTION_IDLE;
                }
                
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;            
            break;

        case 2:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 16);

            randomValue = getRandomNumberInRange(0, 2);

            if (randomValue == 0) {
                farmAnimal->actionState = 2;
            } 
            if (randomValue == 1) {
                farmAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            if (randomValue == 2) {
                farmAnimal->actionState = 8;
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 3:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 24);

            randomValue = getRandomNumberInRange(0, 2);

            if (randomValue == 0) {
                farmAnimal->actionState = 3;
            } 
            if (randomValue == 1) {
                farmAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            if (randomValue == 2) {
                farmAnimal->actionState = 7;
            }
            
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;  
            
            break;

        case 4:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 48);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 5:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0x38);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 6:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 64);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 7:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 32);

            if (getRandomNumberInRange(0, 4) >= 4) {
                farmAnimal->actionState = 3;
            } else {
                farmAnimal->actionState = 7;
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 8:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 40);

            farmAnimal->actionState = 2;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case FARM_ANIMAL_ACTION_COLLISION:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0);

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;

        case FARM_ANIMAL_ACTION_HAPPY:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 72);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(COW_HAPPY_SFX);

            break;

        case FARM_ANIMAL_ACTION_HIT:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 80);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(COW_HIT_SFX);

            break;

        case FARM_ANIMAL_ACTION_BAD_WEATHER:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 88);

            farmAnimal->actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
    }
    
}

void updatePregnantCow(u8 index) {
    FarmAnimal *farmAnimal = &gFarmAnimals[index];


    u16 randomValue;
    u16 tempDirection;
    
    switch (farmAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0);

            if ((farmAnimal->flags & FARM_ANIMAL_APPROACHING) || (farmAnimal->flags & FARM_ANIMAL_LINGERING)) {

                farmAnimal->direction = calculateAnimalDirectionToPlayer(
                    entities[farmAnimal->entityIndex].coordinates.x,
                    entities[farmAnimal->entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                farmAnimal->actionState = ANIMAL_ACTION_WALKING;

            } else {
        
                if (getRandomNumberInRange(0, 60) < 40) {
                    farmAnimal->actionState = ANIMAL_ACTION_IDLE;
                } else {

                    tempDirection = getRandomNumberInRange(0, 20);

                    if (tempDirection < 7) {
                        farmAnimal->direction = tempDirection;
                    }

                    randomValue = getRandomNumberInRange(0, 5);

                    if (randomValue == 0) {
                        farmAnimal->actionState = ANIMAL_ACTION_WALKING;
                    }

                    if (randomValue == 1) {
                        farmAnimal->actionState = 2;
                    }

                    if (randomValue == 2) {
                        farmAnimal->actionState = 3;
                    }

                    if (randomValue == 3) {
                        farmAnimal->actionState = 4;
                    }

                    if (randomValue == 4) {
                        farmAnimal->actionState = 5;
                    }

                    if (randomValue == 5) {
                        farmAnimal->actionState = 6;
                    }

                }
                
            }
        
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case ANIMAL_ACTION_WALKING:

            farmAnimal->speed = 0.5f;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 8);

            if (farmAnimal->flags & FARM_ANIMAL_APPROACHING) {

                farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;

                farmAnimal->direction = calculateAnimalDirectionToPlayer(
                    entities[farmAnimal->entityIndex].coordinates.x,
                    entities[farmAnimal->entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                if (getRandomNumberInRange(0, 20) == 0) {
                    farmAnimal->flags &= ~FARM_ANIMAL_APPROACHING;
                } 
                
            } else if (farmAnimal->flags & FARM_ANIMAL_LINGERING) {

                 if (getRandomNumberInRange(0, 40) == 0) {
                    farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
                } 
                
            } else {

                if (getRandomNumberInRange(0, 20) < 10) {
                    farmAnimal->actionState = ANIMAL_ACTION_WALKING;
                } else {
                    farmAnimal->actionState = ANIMAL_ACTION_IDLE;
                }
                
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;            
            break;

        case 2:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 32);

            randomValue = getRandomNumberInRange(0, 2);

            if (randomValue == 0) {
                farmAnimal->actionState = 2;
            } 
            if (randomValue == 1) {
                farmAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            if (randomValue == 2) {
                farmAnimal->actionState = 8;
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 3:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 16);

            farmAnimal->actionState = 9;
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;  
            
            break;

        case 4:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0x38);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 5:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 64);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 6:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 72);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 7:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 40);

            if (getRandomNumberInRange(0, 4) >= 4) {
                farmAnimal->actionState = 3;
            } else {
                farmAnimal->actionState = 7;
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 8:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 48);

            farmAnimal->actionState = 2;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;
        
        case 9:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 24);

            randomValue = getRandomNumberInRange(0, 2);

            if (randomValue == 0) {
                farmAnimal->actionState = 9;
            } 
            if (randomValue == 1) {
                farmAnimal->actionState = 3;
            }
            if (randomValue == 2) {
                farmAnimal->actionState = 7;
            }
            
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case FARM_ANIMAL_ACTION_COLLISION:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0);

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;

        case FARM_ANIMAL_ACTION_HAPPY:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 80);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(COW_HAPPY_SFX);

            break;

        case FARM_ANIMAL_ACTION_HIT:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 88);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(COW_HIT_SFX);

            break;

        case FARM_ANIMAL_ACTION_BAD_WEATHER:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 96);

            farmAnimal->actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
    }
    
}

void updateAdultSheepNormal(u8 index) {
    FarmAnimal *farmAnimal = &gFarmAnimals[index];


    u16 randomValue;
    u16 tempDirection;
    
    switch (farmAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0);

            if ((farmAnimal->flags & FARM_ANIMAL_APPROACHING) || (farmAnimal->flags & FARM_ANIMAL_LINGERING)) {

                farmAnimal->direction = calculateAnimalDirectionToPlayer(
                    entities[farmAnimal->entityIndex].coordinates.x,
                    entities[farmAnimal->entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                farmAnimal->actionState = ANIMAL_ACTION_WALKING;

            } else {
        
                if (getRandomNumberInRange(0, 60) < 40) {
                    farmAnimal->actionState = ANIMAL_ACTION_IDLE;
                } else {

                    tempDirection = getRandomNumberInRange(0, 20);

                    if (tempDirection < 7) {
                        farmAnimal->direction = tempDirection;
                    }

                    randomValue = getRandomNumberInRange(0, 2);

                    if (randomValue == 0) {
                        farmAnimal->actionState = ANIMAL_ACTION_WALKING;
                    }

                    if (randomValue == 1) {
                        farmAnimal->actionState = 2;
                    }

                    if (randomValue == 2) {
                        farmAnimal->actionState = 3;
                    }

                }
                
            }
        
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case ANIMAL_ACTION_WALKING:

            farmAnimal->speed = 1.0f;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 8);

            if (farmAnimal->flags & FARM_ANIMAL_APPROACHING) {

                farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;

                farmAnimal->direction = calculateAnimalDirectionToPlayer(
                    entities[farmAnimal->entityIndex].coordinates.x,
                    entities[farmAnimal->entityIndex].coordinates.z,
                    entities[ENTITY_PLAYER].coordinates.x, 
                    entities[ENTITY_PLAYER].coordinates.z);

                if (getRandomNumberInRange(0, 20) == 0) {
                    farmAnimal->flags &= ~FARM_ANIMAL_APPROACHING;
                } 
                
            } else if (farmAnimal->flags & FARM_ANIMAL_LINGERING) {

                 if (getRandomNumberInRange(0, 40) == 0) {
                    farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
                } 
                
            } else {

                if (getRandomNumberInRange(0, 20) < 10) {
                    farmAnimal->actionState = ANIMAL_ACTION_WALKING;
                } else {
                    farmAnimal->actionState = ANIMAL_ACTION_IDLE;
                }
                
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;            
            break;

        case 2:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 16);

            if (getRandomNumberInRange(0, 2) == 0) {
                farmAnimal->actionState = 2;
            } else {
                farmAnimal->actionState = ANIMAL_ACTION_IDLE;
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;  

            break;

        case 3:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 24);

            farmAnimal->actionState = 4;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;  
            
            break;

case 4:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 32);

            randomValue = getRandomNumberInRange(0, 11);

            if (randomValue < 10) {
                farmAnimal->actionState = 4;
            }

            if (randomValue == 10) {
                farmAnimal->actionState = 4;
            }

            if (randomValue == 11) {
                farmAnimal->actionState = 6;
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;  
            break;

        case 5:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 40);

            if (getRandomNumberInRange(0, 4) >= 4) {
                farmAnimal->actionState = 4;
            } else {
                farmAnimal->actionState = 5;
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 6:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 24);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case FARM_ANIMAL_ACTION_COLLISION:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0);

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;

        case FARM_ANIMAL_ACTION_HAPPY:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(SHEEP_SFX);

            break;

        case FARM_ANIMAL_ACTION_HIT:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 48);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);

            playSfx(SHEEP_SFX);

            break;

        case FARM_ANIMAL_ACTION_BAD_WEATHER:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 48);

            farmAnimal->actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
        
    }
    
}

void updateAdultSheepSick(u8 index) {
    FarmAnimal *farmAnimal = &gFarmAnimals[index];


    switch (farmAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 40);

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;

        case FARM_ANIMAL_ACTION_COLLISION:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0);

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;

        case FARM_ANIMAL_ACTION_HAPPY:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;

        case FARM_ANIMAL_ACTION_HIT:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 48);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;

        case FARM_ANIMAL_ACTION_BAD_WEATHER:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 48);

            farmAnimal->actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~(FARM_ANIMAL_LINGERING);
            
            break;
    
    }
    
}

void updateShearedSheepNormal(u8 index) {
    FarmAnimal *farmAnimal = &gFarmAnimals[index];


    u16 randomValue;

    switch(farmAnimal->actionState) {
        
        case 0:
            
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;
            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0x38);

            if (farmAnimal->flags & FARM_ANIMAL_APPROACHING || farmAnimal->flags & FARM_ANIMAL_LINGERING) {
                
                farmAnimal->direction = calculateAnimalDirectionToPlayer(entities[farmAnimal->entityIndex].coordinates.x, entities[farmAnimal->entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);
                farmAnimal->actionState = ANIMAL_ACTION_WALKING;

            } else if (getRandomNumberInRange(0, 60) < 40) {

                farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            } else {

                randomValue = getRandomNumberInRange(0, 20);

                if (randomValue < 7) {
                    farmAnimal->direction = randomValue;
                }

                randomValue = getRandomNumberInRange(0, 2);

                if (randomValue == 0) {
                    farmAnimal->actionState = ANIMAL_ACTION_WALKING;
                } 

                if (randomValue == 1) {
                    farmAnimal->actionState = 2;
                } 

                if (randomValue == 2) {
                    farmAnimal->actionState = 3;
                }
                
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;

        case 1:
            
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;
            farmAnimal->speed = 1.0f;
            setEntityDirectionalAnimation(farmAnimal->entityIndex, 64);

            if (farmAnimal->flags & FARM_ANIMAL_APPROACHING) {

                farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
                farmAnimal->direction = calculateAnimalDirectionToPlayer(entities[farmAnimal->entityIndex].coordinates.x, entities[farmAnimal->entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);

                if (!getRandomNumberInRange(0, 20)) {
                    farmAnimal->flags &= ~FARM_ANIMAL_APPROACHING;
                }
                
            } else if (farmAnimal->flags & FARM_ANIMAL_LINGERING) {

                if (!getRandomNumberInRange(0, 40)) {
                    farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
                }
                
            } else {
                if (getRandomNumberInRange(0, 20) < 10) {
                    farmAnimal->actionState = ANIMAL_ACTION_WALKING;
                } else {
                    farmAnimal->actionState = ANIMAL_ACTION_IDLE;
                }
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;

        case 2:
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;
            setEntityDirectionalAnimation(farmAnimal->entityIndex, 72);

            if (!getRandomNumberInRange(0, 2)) {
                farmAnimal->actionState = 2;
            } else {
                farmAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
        
            break;

        case 3:
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;
            setEntityDirectionalAnimation(farmAnimal->entityIndex, 80);
            farmAnimal->actionState = 4;
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            break;

        case 4:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;
            setEntityDirectionalAnimation(farmAnimal->entityIndex, 88);

            randomValue = getRandomNumberInRange(0, 11);

            if (randomValue < 10) {
                farmAnimal->actionState = 4;
            } 

            if (randomValue == 10) {
                farmAnimal->actionState = 4;
            } 

            if (randomValue == 11) {
                farmAnimal->actionState = 6;
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;

        case 5:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;
            setEntityDirectionalAnimation(farmAnimal->entityIndex, 96);

            if (getRandomNumberInRange(0, 4) >= 4) {
                farmAnimal->actionState = 4;
            } else {
                farmAnimal->actionState = 5;
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;

            break;

        case 6:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;
            setEntityDirectionalAnimation(farmAnimal->entityIndex, 80);
            farmAnimal->actionState = ANIMAL_ACTION_IDLE;
            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;

        case 16:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;
            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0x38);
            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
            break;

        case 17:

            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;
            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0x38);
            farmAnimal->actionState = ANIMAL_ACTION_IDLE;
            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
            playSfx(SHEEP_SFX);

            break;

        case 18:
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;
            setEntityDirectionalAnimation(farmAnimal->entityIndex, 104);
            farmAnimal->actionState = ANIMAL_ACTION_IDLE;
            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
            playSfx(SHEEP_SFX);
            break;

        case 19:
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;
            setEntityDirectionalAnimation(farmAnimal->entityIndex, 104);
            farmAnimal->actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;
            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
            break;

    }
    
}

void updateShearedSheepSick(u8 farmAnimalIndex) {
    FarmAnimal *farmAnimal = &gFarmAnimals[farmAnimalIndex];


    u16 randomValue;

    switch (farmAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 96);

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;

            break;

        case FARM_ANIMAL_ACTION_COLLISION:
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 96);

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
            
            break;

        case FARM_ANIMAL_ACTION_HAPPY:
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 96);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
            
            break;

        case FARM_ANIMAL_ACTION_HIT:
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 104);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
            
            break;

        case FARM_ANIMAL_ACTION_BAD_WEATHER:
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 104);

            farmAnimal->actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
            
            break;

    }
    
}

void updateBabySheep(u8 farmAnimalIndex) {
    FarmAnimal *farmAnimal = &gFarmAnimals[farmAnimalIndex];


    u16 randomValue;

    switch (farmAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0);

            if (farmAnimal->flags & FARM_ANIMAL_APPROACHING || farmAnimal->flags & FARM_ANIMAL_LINGERING) {

                farmAnimal->direction = calculateAnimalDirectionToPlayer(entities[farmAnimal->entityIndex].coordinates.x, 
                                   entities[farmAnimal->entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);

                farmAnimal->actionState = ANIMAL_ACTION_WALKING;

            } else if (getRandomNumberInRange(0, 60) < 40) {

                farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            } else {

                randomValue = getRandomNumberInRange(0, 20);

                if (randomValue < 7) {
                    farmAnimal->direction = randomValue;
                }

                randomValue = getRandomNumberInRange(0, 2);

                if (randomValue == 0) {
                    farmAnimal->actionState = ANIMAL_ACTION_WALKING;
                }

                if (randomValue == 1) {
                    farmAnimal->actionState = 2;
                }

                if (randomValue == 2) {
                    farmAnimal->actionState = 3;
                }
                
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;

            break;

        case ANIMAL_ACTION_WALKING:
            farmAnimal->speed = 1.0f;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 8);

            if (farmAnimal->flags & FARM_ANIMAL_APPROACHING) {

                farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;

                farmAnimal->direction = calculateAnimalDirectionToPlayer(entities[farmAnimal->entityIndex].coordinates.x, 
                                   entities[farmAnimal->entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);

                if (!getRandomNumberInRange(0, 20)) {
                    farmAnimal->flags &= ~FARM_ANIMAL_APPROACHING;
                }
                
            } else if (farmAnimal->flags & FARM_ANIMAL_LINGERING) {

                if (!getRandomNumberInRange(0, 40)) {
                    farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
                }
                
            } else {

                if (getRandomNumberInRange(0, 20) < 10) {
                    farmAnimal->actionState = ANIMAL_ACTION_WALKING;
                } else {
                    farmAnimal->actionState = ANIMAL_ACTION_IDLE;
                }
                
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;

            break;

        case 2:    
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 16);

            if (!getRandomNumberInRange(0, 2)) {
                farmAnimal->actionState = 2;
            } else {
                farmAnimal->actionState = ANIMAL_ACTION_IDLE;
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
        
        case 3:    
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 32);

            farmAnimal->actionState = 4;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
        
        case 4:    
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 40);

            randomValue = getRandomNumberInRange(0, 11);

            if (randomValue < 10) {
                farmAnimal->actionState = 4;
            } 

            if (randomValue == 10) {
                farmAnimal->actionState = 4;
            } 

            if (randomValue == 11) {
                farmAnimal->actionState = 6;
            } 

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;
    
        case 5:    
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 24);

            if (getRandomNumberInRange(0, 4) < 4) {
                farmAnimal->actionState = 5;
            } else {
                farmAnimal->actionState = 4;
            }

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;

        case 6:    
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;

            setEntityDirectionalAnimation(farmAnimal->entityIndex, 32);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= FARM_ANIMAL_STATE_CHANGED;
            
            break;

        case FARM_ANIMAL_ACTION_COLLISION:
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;
    
            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0);

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
            
            break;

        case FARM_ANIMAL_ACTION_HAPPY:
        case FARM_ANIMAL_ACTION_HIT:
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;
    
            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0);

            farmAnimal->actionState = ANIMAL_ACTION_IDLE;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
            playSfx(SHEEP_SFX);

            break;

        case FARM_ANIMAL_ACTION_BAD_WEATHER:
            farmAnimal->speed = 0;
            farmAnimal->stateTimer = 0;
            farmAnimal->unk_1E = 0;
    
            setEntityDirectionalAnimation(farmAnimal->entityIndex, 0);

            farmAnimal->actionState = FARM_ANIMAL_ACTION_BAD_WEATHER;

            farmAnimal->flags |= (FARM_ANIMAL_STATE_CHANGED | FARM_ANIMAL_FOLLOWING);
            farmAnimal->flags &= ~FARM_ANIMAL_LINGERING;
            
            break;

    }
    
}

void updateHorse(void) {
    Horse *horse = &horseInfo;


    Vec3f movementVector;

    if ((horse->flags & HORSE_ACTIVE) && (horse->flags & HORSE_ENTITY_LOADED)) {

        if (checkEntityAnimationStateChanged(horse->entityIndex) || horse->flags & HORSE_COLLISION_WITH_PLAYER) {
            
            switch (horse->grown) {
                case FALSE:
                    updateHorseNotGrown();
                    break;                    
                case TRUE:
                    updateHorseGrown();
                    break;
            }
            
            horse->flags &= ~(HORSE_COLLISION_WITH_PLAYER  | 0x80);
            
        }
        
        setEntityDirection(horse->entityIndex, convertWorldDirectionToScreenDirection(horse->direction, MAIN_MAP_INDEX));
        movementVector = getMovementVectorFromDirection(horse->speed, horse->direction, 0.0f);
        setEntityMovementVector(horse->entityIndex, movementVector.x, movementVector.y, movementVector.z, horse->speed);

    } 
}

void updateHorseGrown(void) {
    Horse *horse = &horseInfo;


    u16 tempDirection;
    u16 randomValue;

    switch (horse->actionState) {

        case ANIMAL_ACTION_IDLE:

            horse->speed = 0;
            horse->stateTimer = 0;
            horse->unk_1B = 0;
            
            setEntityDirectionalAnimation(horse->entityIndex, 0);
            
            if (horse->flags & HORSE_FOLLOWING) {

                horse->direction = calculateAnimalDirectionToPlayer(entities[horse->entityIndex].coordinates.x, entities[horse->entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);
                horse->actionState = HORSE_ACTION_RUNNING;

            } else {

                if (getRandomNumberInRange(0, 60) < 40)  {

                    horse->actionState = ANIMAL_ACTION_IDLE;

                } else {
                        
                    tempDirection = getRandomNumberInRange(0, 20);

                    if (tempDirection < 7) {
                        horse->direction = tempDirection;
                    }

                    randomValue = getRandomNumberInRange(0, 5);

                    if (randomValue == 0) {
                        horse->actionState = ANIMAL_ACTION_WALKING;
                    }

                    if (randomValue == 1) {
                        horse->actionState = HORSE_GROWN_ACTION_EATING;
                    }

                    if (randomValue == 2) {
                        horse->actionState = HORSE_GROWN_ACTION_LOWERING_HEAD;
                    }

                    if (randomValue == 3) {
                        horse->actionState = HORSE_ACTION_RUNNING;
                    }

                    if (randomValue == 4) {
                        horse->actionState = HORSE_GROWN_ACTION_STANDING_2;
                    }

                    if (randomValue == 5) {
                        horse->actionState = HORSE_GROWN_ACTION_CHEWING;
                    }
                    
                }

            } 
            
            horse->flags |= HORSE_STATE_CHANGED;
            break;

        case ANIMAL_ACTION_WALKING:

            horse->speed = 1;
            horse->stateTimer = 0;
            horse->unk_1B = 0;
            
            setEntityDirectionalAnimation(horse->entityIndex, 8);
            
            if (getRandomNumberInRange(0, 20) < 10) {
                horse->actionState = ANIMAL_ACTION_WALKING;
            } else {
                horse->actionState = ANIMAL_ACTION_IDLE;
            }

            horse->flags |= HORSE_STATE_CHANGED;
            break;

        case HORSE_GROWN_ACTION_EATING:

            horse->speed = 0;
            horse->stateTimer = 0;
            horse->unk_1B = 0;
            
            setEntityDirectionalAnimation(horse->entityIndex, 0x20);

            if (getRandomNumberInRange(0, 2) == 0) {
                horse->actionState = HORSE_GROWN_ACTION_EATING;
            } else {   
                horse->actionState = ANIMAL_ACTION_IDLE;
            }       
            
            horse->flags |= HORSE_STATE_CHANGED;
            break;

        case HORSE_GROWN_ACTION_LOWERING_HEAD:

            horse->speed = 0;
            horse->stateTimer = 0;
            horse->unk_1B = 0;
            
            setEntityDirectionalAnimation(horse->entityIndex, 0x18);

            horse->actionState = HORSE_GROWN_ACTION_EATING_2;
            horse->flags |= HORSE_STATE_CHANGED;
            
            break;

        case HORSE_ACTION_RUNNING:

            horse->speed = 2;
            horse->stateTimer = 0;
            horse->unk_1B = 0;
            
            setEntityDirectionalAnimation(horse->entityIndex, 0x10);

            if (horse->flags & HORSE_FOLLOWING) {
                
                horse->direction = calculateAnimalDirectionToPlayer(entities[horse->entityIndex].coordinates.x, entities[horse->entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);
                
                if (getRandomNumberInRange(0, 20) == 0) {
                    horse->flags &= ~(HORSE_FOLLOWING);
                }
                
            } else {
                
                if (getRandomNumberInRange(0, 19) < 10) {
                    horse->actionState = HORSE_ACTION_RUNNING;
                } else {                
                    horse->actionState = ANIMAL_ACTION_IDLE;
                }
                
            }
        
            horse->flags |= HORSE_STATE_CHANGED;
            break;

        case HORSE_GROWN_ACTION_STANDING_2:

            horse->speed = 0;
            horse->stateTimer = 0;
            horse->unk_1B = 0;
            
            setEntityDirectionalAnimation(horse->entityIndex, 0x48);

            if (getRandomNumberInRange(0, 2) == 0) {
                horse->actionState = HORSE_GROWN_ACTION_STANDING_2;
            } else {   
                horse->actionState = ANIMAL_ACTION_IDLE;
            }
           
            horse->flags |= HORSE_STATE_CHANGED;
            break;

        case HORSE_GROWN_ACTION_CHEWING:

            horse->speed = 0;
            horse->stateTimer = 0;
            horse->unk_1B = 0;
            
            setEntityDirectionalAnimation(horse->entityIndex, 0x50);

            if (getRandomNumberInRange(0, 2) == 0) {
                horse->actionState = HORSE_GROWN_ACTION_CHEWING;
            } else {
                horse->actionState = ANIMAL_ACTION_IDLE;
            }
           
            horse->flags |= HORSE_STATE_CHANGED;
            break;

        case HORSE_GROWN_ACTION_EATING_2:

            horse->speed = 0;
            horse->stateTimer = 0;
            horse->unk_1B = 0;
            
            setEntityDirectionalAnimation(horse->entityIndex, 0x28);

            if (getRandomNumberInRange(0, 2) == 0) {
                horse->actionState = HORSE_GROWN_ACTION_EATING_2;
            } else {
                horse->actionState = ANIMAL_ACTION_IDLE;
            }
           
            horse->flags |= HORSE_STATE_CHANGED;
            break;

        // unimplemented/cut
        case 8:
            
            horse->speed = 0;
            horse->stateTimer = 0;
            horse->unk_1B = 0;
            
            setEntityDirectionalAnimation(horse->entityIndex, 48);

            if (getRandomNumberInRange(0, 2) == 0) {
                horse->actionState = 8;
            } else {
                horse->actionState = ANIMAL_ACTION_IDLE;
            }
           
            horse->flags |= HORSE_STATE_CHANGED;
            break;

case HORSE_ACTION_COLLISION:

            horse->speed = 0;
            horse->stateTimer = 0;
            horse->unk_1B = 0;
            
            setEntityDirectionalAnimation(horse->entityIndex, 0);
            
            horse->flags |= (HORSE_STATE_CHANGED | 0x80); 
            horse->flags &= ~(0x40);
            
            break;

        case HORSE_ACTION_HAPPY:

            horse->speed = 0;
            horse->stateTimer = 0;
            horse->unk_1B = 0;
            
            setEntityDirectionalAnimation(horse->entityIndex, 0x48);

            horse->actionState = ANIMAL_ACTION_IDLE;
            horse->flags |= (HORSE_STATE_CHANGED | 0x80); 
            horse->flags &= ~(0x40);

            playSfx(HORSE_HAPPY_SFX);

            break;

        case HORSE_ACTION_HIT:

            horse->speed = 0;
            horse->stateTimer = 0;
            horse->unk_1B = 0;
            
            setEntityDirectionalAnimation(horse->entityIndex, 0);

            horse->actionState = ANIMAL_ACTION_IDLE;
            horse->flags |= (HORSE_STATE_CHANGED | 0x80); 
            horse->flags &= ~(0x40);

            playSfx(HORSE_NEIGH);

            break;

        default:
            break;
        
    }
    
}

void updateHorseNotGrown(void) {
    Horse *horse = &horseInfo;


    u16 tempDirection;
    u16 randomValue;

    switch (horse->actionState) {

        case ANIMAL_ACTION_IDLE:

            horse->speed = 0;
            horse->stateTimer = 0;
            horse->unk_1B = 0;
            
            setEntityDirectionalAnimation(horse->entityIndex, 0);
            
            if (horse->flags & HORSE_FOLLOWING) {

                horse->direction = calculateAnimalDirectionToPlayer(entities[horse->entityIndex].coordinates.x, entities[horse->entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);
                horse->actionState = HORSE_ACTION_RUNNING;

            } else {

                if (getRandomNumberInRange(0, 60) < 40)  {

                    horse->actionState = ANIMAL_ACTION_IDLE;

                } else {
                        
                    tempDirection = getRandomNumberInRange(0, 20);

                    if (tempDirection < 7) {
                        horse->direction = tempDirection;
                    }

                    randomValue = getRandomNumberInRange(0, 5);

                    if (randomValue == 0) {
                        horse->actionState = ANIMAL_ACTION_WALKING;
                    }

                    if (randomValue == 1) {
                        horse->actionState = 2;
                    }

                    if (randomValue == 2) {
                        horse->actionState = 3;
                    }

                    if (randomValue == 3) {
                        horse->actionState = HORSE_ACTION_RUNNING;
                    }

                    if (randomValue == 4) {
                        horse->actionState = 5;
                    }
                    
                }

            } 
            
            horse->flags |= HORSE_STATE_CHANGED;
            break;

        case ANIMAL_ACTION_WALKING:

            horse->speed = 1;
            horse->stateTimer = 0;
            horse->unk_1B = 0;
            
            setEntityDirectionalAnimation(horse->entityIndex, 8);
            
            if (getRandomNumberInRange(0, 20) < 10) {
                horse->actionState = ANIMAL_ACTION_WALKING;
            } else {
                horse->actionState = ANIMAL_ACTION_IDLE;
            }

            horse->flags |= HORSE_STATE_CHANGED;
            break;

        case 2:

            horse->speed = 0;
            horse->stateTimer = 0;
            horse->unk_1B = 0;

            setEntityDirectionalAnimation(horse->entityIndex, 32);

            if (getRandomNumberInRange(0, 2) == 0) {
                horse->actionState = 2;
            } else {   
                horse->actionState = ANIMAL_ACTION_IDLE;
            }       
            
            horse->flags |= HORSE_STATE_CHANGED;
            break;

        case 3:

            horse->speed = 0;
            horse->stateTimer = 0;
            horse->unk_1B = 0;

            setEntityDirectionalAnimation(horse->entityIndex, 24);

            horse->actionState = 6;
            horse->flags |= HORSE_STATE_CHANGED;
            
            break;

        case HORSE_ACTION_RUNNING:

            horse->speed = 2;
            horse->stateTimer = 0;
            horse->unk_1B = 0;

            setEntityDirectionalAnimation(horse->entityIndex, 16);

            if (horse->flags & HORSE_FOLLOWING) {
                
                horse->direction = calculateAnimalDirectionToPlayer(entities[horse->entityIndex].coordinates.x, entities[horse->entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);
                
                if (getRandomNumberInRange(0, 20) == 0) {
                    horse->flags &= ~HORSE_FOLLOWING;
                }
                
            } else {
                
                if (getRandomNumberInRange(0, 2) == 0) {
                    horse->actionState = HORSE_ACTION_RUNNING;
                } else {                
                    horse->actionState = ANIMAL_ACTION_IDLE;
                }
                
            }
        
            horse->flags |= HORSE_STATE_CHANGED;
            break;

        case 5:

            horse->speed = 0;
            horse->stateTimer = 0;
            horse->unk_1B = 0;
            
            setEntityDirectionalAnimation(horse->entityIndex, 48);

            if (getRandomNumberInRange(0, 2) == 0) {
                horse->actionState = 5;
            } else {   
                horse->actionState = ANIMAL_ACTION_IDLE;
            }
           
            horse->flags |= HORSE_STATE_CHANGED;
            break;

        case 6:

            horse->speed = 0;
            horse->stateTimer = 0;
            horse->unk_1B = 0;

            setEntityDirectionalAnimation(horse->entityIndex, 40);

            if (getRandomNumberInRange(0, 2) == 0) {
                horse->actionState = 6;
            } else {
                horse->actionState = ANIMAL_ACTION_IDLE;
            }
           
            horse->flags |= HORSE_STATE_CHANGED;
            break;

        case HORSE_ACTION_COLLISION:

            horse->speed = 0;
            horse->stateTimer = 0;
            horse->unk_1B = 0;
            
            setEntityDirectionalAnimation(horse->entityIndex, 0);
            
            horse->flags |= (HORSE_STATE_CHANGED | 0x80); 
            horse->flags &= ~(0x40);
            
            break;

        case HORSE_ACTION_HAPPY:

            horse->speed = 0;
            horse->stateTimer = 0;
            horse->unk_1B = 0;
            
            setEntityDirectionalAnimation(horse->entityIndex, 48);

            horse->actionState = ANIMAL_ACTION_IDLE;
            horse->flags |= (HORSE_STATE_CHANGED | 0x80); 
            horse->flags &= ~(0x40);

            playSfx(HORSE_HAPPY_SFX);

            break;

        case HORSE_ACTION_HIT:

            horse->speed = 0;
            horse->stateTimer = 0;
            horse->unk_1B = 0;
            
            setEntityDirectionalAnimation(horse->entityIndex, 0);

            horse->actionState = ANIMAL_ACTION_IDLE;
            horse->flags |= (HORSE_STATE_CHANGED | 0x80); 
            horse->flags &= ~(0x40);

            playSfx(HORSE_NEIGH);

            break;

        default:
            break;
        
    }
    
}

void updateMiscAnimal(u8 index) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];


    Vec3f movementVector;

    if ((miscAnimal->flags & MISC_ANIMAL_ACTIVE) && (miscAnimal->flags & MISC_ANIMAL_ENTITY_LOADED)) {

        if (checkEntityAnimationStateChanged(miscAnimal->entityIndex) || miscAnimal->actionState == MISC_ANIMAL_ACTION_RUNNING_AWAY) {

            switch (miscAnimal->animalType) {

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
                    updateRanchSheep(index);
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
         
        setEntityDirection(miscAnimal->entityIndex, convertWorldDirectionToScreenDirection(miscAnimal->direction, MAIN_MAP_INDEX));

        movementVector = getMovementVectorFromDirection(miscAnimal->speed, miscAnimal->direction, 0.0f);
        movementVector.y = miscAnimal->verticalSpeed;

        setEntityMovementVector(miscAnimal->entityIndex, movementVector.x, movementVector.y, movementVector.z, miscAnimal->speed);

    }
    
}

void updateMiscDog(u8 index) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];


    u16 randomValue;

    switch (miscAnimal->actionState) {

         case ANIMAL_ACTION_IDLE:

            miscAnimal->speed = 0;
            miscAnimal->timer = 10;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_STANDING_1_DIRECTIONAL);

             if (getRandomNumberInRange(0, 60) < 40) {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            } else {

                randomValue = getRandomNumberInRange(0, 20);

                if (randomValue < 7) {
                    miscAnimal->direction = randomValue;
                }

                randomValue = getRandomNumberInRange(0, 11);

                if (randomValue == 0) {
                    miscAnimal->actionState = ANIMAL_ACTION_WALKING;
                }

                if (randomValue == 1) {
                    miscAnimal->actionState = DOG_ACTION_SITTING_DOWN;
                }

                if (randomValue == 2) {
                    miscAnimal->actionState = DOG_ACTION_STANDING_2;
                }

                if (randomValue == 3) {
                    miscAnimal->actionState = DOG_ACTION_RUNNING;
                }

                if (randomValue == 4) {
                    miscAnimal->actionState = DOG_ACTION_BARKING_1;
                }

                if (randomValue == 5) {
                    miscAnimal->actionState = DOG_ACTION_EATING;
                }

                if (randomValue == 6) {
                    miscAnimal->actionState = DOG_ACTION_SNIFFING;
                }

                if (randomValue == 9) {
                    miscAnimal->actionState = DOG_ACTION_DIGGING;
                }

                if (randomValue == 10) {
                    miscAnimal->actionState = DOG_ACTION_LOOKING;
                }

                if (randomValue == 11) {
                    miscAnimal->actionState = DOG_ACTION_BARKING_2;
                }             
                 
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case ANIMAL_ACTION_WALKING:
            miscAnimal->speed = 1;
            miscAnimal->timer = 10;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_WALKING_DIRECTIONAL);

            randomValue = getRandomNumberInRange(0, 19);

            if (randomValue < 10) {
                miscAnimal->actionState = ANIMAL_ACTION_WALKING;
            } else if (randomValue < 15) {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            } else {
                miscAnimal->actionState = DOG_ACTION_RUNNING;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case DOG_ACTION_SITTING_DOWN:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_SITTING_2_DIRECTIONAL);

            miscAnimal->actionState = DOG_ACTION_SITTING;

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case DOG_ACTION_STANDING_2:
            miscAnimal->speed = 0;
            miscAnimal->timer = 10;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_STANDING_2_DIRECTIONAL);

            randomValue = getRandomNumberInRange(0, 20);

            if (randomValue < 10) {

                miscAnimal->actionState = DOG_ACTION_STANDING_2;

            } else {

                if (9 < randomValue && randomValue < 12) {
                    miscAnimal->actionState = ANIMAL_ACTION_IDLE;
                }
                if (11 < randomValue && randomValue < 14) {
                    miscAnimal->actionState = DOG_ACTION_SITTING_BRIEFLY;
                }
                if (13 < randomValue && randomValue < 16) {
                    miscAnimal->actionState = DOG_ACTION_ON_BELLY;
                }
                if (15 < randomValue && randomValue < 18) {
                    miscAnimal->actionState = DOG_ACTION_EAR_FLAPPING;
                }
                if (17 < randomValue && randomValue < 20) {
                    miscAnimal->actionState = DOG_ACTION_SITTING_SNIFFING;
                }

            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_RUNNING:
            miscAnimal->speed = 2;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_RUNNING_DIRECTIONAL);

            randomValue = getRandomNumberInRange(0, 19);

            if (randomValue >= 10) {

                if (9 < randomValue && randomValue < 13) {
                    miscAnimal->actionState = ANIMAL_ACTION_IDLE;
                }
                if (12 < randomValue && randomValue < 16) {
                    miscAnimal->actionState = ANIMAL_ACTION_WALKING;
                }
                if (15 < randomValue && randomValue < 19) {
                    miscAnimal->actionState = DOG_ACTION_JUMPING_1;
                }

            } else {
                miscAnimal->actionState = DOG_ACTION_RUNNING;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case DOG_ACTION_BARKING_1:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_BARKING_1_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = DOG_ACTION_BARKING_1;
            } else {
                miscAnimal->actionState = DOG_ACTION_STANDING_2;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_EATING:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_EATING_DIRECTIONAL);

            if (getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            } else {
                miscAnimal->actionState = DOG_ACTION_EATING;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_SNIFFING:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_SNIFFING_DIRECTIONAL);

            if (getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            } else {
                miscAnimal->actionState = DOG_ACTION_SNIFFING;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_URINATING:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_URINATING_DIRECTIONAL);

            if (getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            } else {
                miscAnimal->actionState = DOG_ACTION_URINATING;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 9:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_184_DIRECTIONAL);

            miscAnimal->actionState = 26;

            break;

        case DOG_ACTION_DIGGING:
            miscAnimal->speed = 0;
            miscAnimal->timer = 10;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_DIGGING_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = DOG_ACTION_DIGGING;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_SITTING_BRIEFLY:
            miscAnimal->speed = 0;
            miscAnimal->timer = 10;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_SITTING_1_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = DOG_ACTION_SITTING_BRIEFLY;
            } else {
                miscAnimal->actionState = DOG_ACTION_STANDING_2;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_ON_BELLY:
            miscAnimal->speed = 0;
            miscAnimal->timer = 10;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_ON_BELLY_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = DOG_ACTION_ON_BELLY;
            } else {
                miscAnimal->actionState = DOG_ACTION_STANDING_2;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case DOG_ACTION_EAR_FLAPPING:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_EAR_FLAPPING_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = DOG_ACTION_EAR_FLAPPING;
            } else {
                miscAnimal->actionState = DOG_ACTION_STANDING_2;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_SITTING_SNIFFING:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_SITTING_SNIFFING_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = DOG_ACTION_SITTING_SNIFFING;
            } else {
                miscAnimal->actionState = DOG_ACTION_STANDING_2;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_SITTING:
            miscAnimal->speed = 0;
            miscAnimal->timer = 10;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_SITTING_1_DIRECTIONAL);

            randomValue = getRandomNumberInRange(0, 14);

            if (randomValue < 10) {
                miscAnimal->actionState = DOG_ACTION_SITTING;
            }
            if (randomValue == 10) {
                miscAnimal->actionState = DOG_ACTION_STANDING_UP;
            }
            if (randomValue == 11) {
                miscAnimal->actionState = DOG_ACTION_SITTING_HAPPY;
            }
            if (randomValue == 12) {
                miscAnimal->actionState = DOG_ACTION_SLEEPING;
            }
            if (randomValue == 13) {
                miscAnimal->actionState = DOG_ACTION_SCRATCHING;
            }
            if (randomValue == 14) {
                miscAnimal->actionState = DOG_ACTION_SITTING_LOOKING;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_SITTING_HAPPY:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_SITTING_HAPPY_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = DOG_ACTION_SITTING_HAPPY;
            } else {
                miscAnimal->actionState = DOG_ACTION_SITTING;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_SLEEPING:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_SLEEPING_2_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = DOG_ACTION_SLEEPING;
            } else {
                miscAnimal->actionState = DOG_ACTION_SITTING;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_SCRATCHING:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_SCRATCHING_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = DOG_ACTION_SCRATCHING;
            } else {
                miscAnimal->actionState = DOG_ACTION_SITTING;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_SITTING_LOOKING:
            miscAnimal->speed = 0;
            miscAnimal->timer = 10;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_SITTING_LOOKING_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = DOG_ACTION_SITTING_LOOKING;
            } else {
                miscAnimal->actionState = DOG_ACTION_SITTING;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_JUMPING_1:
            miscAnimal->speed = 1;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_JUMPING_1_DIRECTIONAL);

            miscAnimal->actionState = DOG_ACTION_JUMPING_2;

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_JUMPING_2:
            miscAnimal->speed = 2;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_JUMPING_2_DIRECTIONAL);

            miscAnimal->actionState = DOG_ACTION_RUNNING_2;

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_RUNNING_2:
            miscAnimal->speed = 1;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_RUNNING_2_DIRECTIONAL);

            miscAnimal->actionState = ANIMAL_ACTION_IDLE;

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_LOOKING:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_LOOKING_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = DOG_ACTION_LOOKING;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_BARKING_2:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_BARKING_2_DIRECTIONAL);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = DOG_ACTION_BARKING_2;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 26:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_192_DIRECTIONAL);

            miscAnimal->actionState = ANIMAL_ACTION_IDLE;

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case DOG_ACTION_STANDING_UP:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, DOG_ANIMATION_SITTING_2_DIRECTIONAL);

            miscAnimal->actionState = ANIMAL_ACTION_IDLE;

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

     }

}

void updateVillageDog(u8 index) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];


    u16 randomValue;

    switch (miscAnimal->actionState) {

         case ANIMAL_ACTION_IDLE:

            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 0);

             if (getRandomNumberInRange(0, 60) < 40) {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            } else {

                randomValue = getRandomNumberInRange(0, 20);

                if (randomValue < 7) {
                    miscAnimal->direction = randomValue;
                }

                randomValue = getRandomNumberInRange(0, 8);

                if (randomValue == 0) {
                    miscAnimal->actionState = ANIMAL_ACTION_WALKING;
                }

                if (randomValue == 1) {
                    miscAnimal->actionState = 2;
                }

                if (randomValue == 2) {
                    miscAnimal->actionState = 3;
                }

                if (randomValue == 3) {
                    miscAnimal->actionState = 4;
                }

                if (randomValue == 4) {
                    miscAnimal->actionState = 5;
                }

                if (randomValue == 5) {
                    miscAnimal->actionState = 6;
                }

                if (randomValue == 6) {
                    miscAnimal->actionState = 7;
                }

                if (randomValue == 7) {
                    miscAnimal->actionState = 8;
                }

                if (randomValue == 8) {
                    miscAnimal->actionState = 9;
                }

            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case ANIMAL_ACTION_WALKING:
            miscAnimal->speed = 1;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 8);

            randomValue = getRandomNumberInRange(0, 19);

            if (randomValue < 10) {
                miscAnimal->actionState = ANIMAL_ACTION_WALKING;
            } else if (randomValue < 15) {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            } else {
                miscAnimal->actionState = 4;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            break;
        
        case 2:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 48);

            miscAnimal->actionState = 12;

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case 3:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 32);

            randomValue = getRandomNumberInRange(0, 20);

            if (randomValue >= 10) {

                if (9 < randomValue && randomValue < 13) {
                    miscAnimal->actionState = ANIMAL_ACTION_IDLE;
                } 
                if (13 < randomValue && randomValue < 17) {
                    miscAnimal->actionState = 10;
                }
                if (16 < randomValue && randomValue < 20) {
                    miscAnimal->actionState = 11;
                }

            } else {
                miscAnimal->actionState = 3;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 4:
            miscAnimal->speed = 2;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 16);

            randomValue = getRandomNumberInRange(0, 19);

            if (randomValue < 10) {
                miscAnimal->actionState = 4;
            } else if (randomValue < 15) {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_WALKING;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case 5:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 80);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = 5;
            } else {
                miscAnimal->actionState = 3;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 6:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 88);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = 6;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
        case 7:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 96);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = 7;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 8:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 112);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = 8;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 9:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 104);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = 9;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 10:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 24);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = 10;
            } else {
                miscAnimal->actionState = 3;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 11:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 0x38);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = 11;
            } else {
                miscAnimal->actionState = 3;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 12:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 40);

            randomValue = getRandomNumberInRange(0, 12);

            if (randomValue < 10) {
                miscAnimal->actionState = 12;
            } 
            if (randomValue == 10) {
                miscAnimal->actionState = 15;
            } 
            if (randomValue == 11) {
                miscAnimal->actionState = 13;
            }  
            if (randomValue == 12) {
                miscAnimal->actionState = 14;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            break;
     
        case 13:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 64);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = 13;
            } else {
                miscAnimal->actionState = 14;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
        case 14:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 72);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = 14;
            } else {
                miscAnimal->actionState = 15;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 15:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 48);

            miscAnimal->actionState = ANIMAL_ACTION_IDLE;

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
     }
    
}

void updateCat(u8 index) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];


    u32 randomValue;
    u16 randomValue2;
    u16 randomValue3;
    u8 tempDirection;
    
    switch (miscAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 0);

            if (getRandomNumberInRange(0, 60) < 40) {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            } else {

                randomValue = getRandomNumberInRange(0, 10);

                if (randomValue < 7) {
                    randomValue &= 0xFFFE;
                    randomValue2 = randomValue;
                    miscAnimal->direction = randomValue2;
                }

                randomValue = getRandomNumberInRange(0, 4);

                if (randomValue == 0) {
                    miscAnimal->actionState = ANIMAL_ACTION_WALKING;
                }

                if (randomValue == 1) {
                    miscAnimal->actionState = 2;
                }

                if (randomValue == 2) {
                    miscAnimal->actionState = 3;
                }

                if (randomValue == 3) {
                    miscAnimal->actionState = 4;
                }

            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case ANIMAL_ACTION_WALKING:
            miscAnimal->speed = 1;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 8);

            randomValue2 = getRandomNumberInRange(0, 19);

            if (randomValue2 < 10) {
                miscAnimal->actionState = ANIMAL_ACTION_WALKING;
            } else if (randomValue2 < 15) {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            } else {
                miscAnimal->actionState = 5;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            playSfx(CAT_MEOW);
            break;

        case 2:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 32);

            randomValue3 = getRandomNumberInRange(0, 20);

            if (randomValue3 >= 10) {

                if (9 < randomValue3 && randomValue3 < 13) {
                    miscAnimal->actionState = ANIMAL_ACTION_IDLE;
                } 
                if (13 < randomValue3 && randomValue3 < 17) {
                    miscAnimal->actionState = 6;
                }
                if (16 < randomValue3 && randomValue3 < 20) {
                    miscAnimal->actionState = 7;   
                }
                
            } else {
                miscAnimal->actionState = 2;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 3:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 24);

            randomValue = getRandomNumberInRange(0, 19);

            if (randomValue >= 10) {

                if (randomValue >= 15) {
                    miscAnimal->actionState = 2;
                } else {
                    miscAnimal->actionState = ANIMAL_ACTION_IDLE;
                }
                
            } else {
                miscAnimal->actionState = 3;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
        case 4:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityAnimation(miscAnimal->entityIndex, 0x38);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = 4;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
        case 5:
            miscAnimal->speed = 1;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 16);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = 5;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_WALKING;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
       case 6:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 48);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = 6;
            } else {
                miscAnimal->actionState = 2;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;     

        case 7:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityAnimation(miscAnimal->entityIndex, 0x39);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = 7;
            } else {
                miscAnimal->actionState = 2;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

    }
    
}

void updateRanchHorse(u8 index) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];


    u16 randomValue;

    switch (miscAnimal->actionState) {

         case ANIMAL_ACTION_IDLE:

            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 0);

             if (getRandomNumberInRange(0, 60) < 56) {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            } else {

                randomValue = getRandomNumberInRange(0, 8);

                if (randomValue < 7) {
                    miscAnimal->direction = randomValue;
                }

                 miscAnimal->actionState = ANIMAL_ACTION_WALKING;

            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case ANIMAL_ACTION_WALKING:
            miscAnimal->speed = 1;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 8);
            
            if (getRandomNumberInRange(0, 19) < 4) {
                miscAnimal->actionState = ANIMAL_ACTION_WALKING;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

     }
    
}

void updateRanchSheep(u8 index) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];


    u16 randomValue;
    u8 tempDirection;
    
    switch (miscAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 0);

            if (getRandomNumberInRange(0, 60) < 40) {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            } else {

                randomValue = getRandomNumberInRange(0, 20);

                if (randomValue < 7) {
                    miscAnimal->direction = randomValue;
                }

                randomValue = getRandomNumberInRange(0, 2);

                if (randomValue == 0) {
                    miscAnimal->actionState = ANIMAL_ACTION_WALKING;
                }

                if (randomValue == 1) {
                    miscAnimal->actionState = 2;
                }

                if (randomValue == 2) {
                    miscAnimal->actionState = 3;
                }

            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case ANIMAL_ACTION_WALKING:
            miscAnimal->speed = 1;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 8);

            if (getRandomNumberInRange(0, 20) < 10) {
                miscAnimal->actionState = ANIMAL_ACTION_WALKING;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case 2:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 16);

            if (!getRandomNumberInRange(0, 2)) {
                miscAnimal->actionState = 2;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 3:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 24);

            miscAnimal->actionState = 4;
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
        case 4:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 32);

            randomValue = getRandomNumberInRange(0, 11);

            if (randomValue < 10) {
                miscAnimal->actionState = 4;
            }

            if (randomValue == 10) {
                miscAnimal->actionState = 4;
            }

            if (randomValue == 11) {
                miscAnimal->actionState = 6;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
        case 5:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 40);

            if (getRandomNumberInRange(0, 4) < 4) {
                miscAnimal->actionState = 5;
            } else {
                miscAnimal->actionState = 4;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
       case 6:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 24);

            miscAnimal->actionState = ANIMAL_ACTION_IDLE;

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;     

    }
    
}

void updateRanchCow(u8 index) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];


    u16 randomValue;
    u8 tempDirection;
    
    switch (miscAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 0);

            if (getRandomNumberInRange(0, 60) < 40) {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            } else {

                randomValue = getRandomNumberInRange(0, 20);

                if (randomValue < 7) {
                    miscAnimal->direction = randomValue;
                }

                randomValue = getRandomNumberInRange(0, 5);

                if (randomValue == 0) {
                    miscAnimal->actionState = ANIMAL_ACTION_WALKING;
                }

                if (randomValue == 1) {
                    miscAnimal->actionState = 2;
                }

                if (randomValue == 2) {
                    miscAnimal->actionState = 3;
                }

                if (randomValue == 3) {
                    miscAnimal->actionState = 4;
                }

                if (randomValue == 4) {
                    miscAnimal->actionState = 5;
                }

                if (randomValue == 5) {
                    miscAnimal->actionState = 6;
                }
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case ANIMAL_ACTION_WALKING:
            miscAnimal->speed = 1;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 8);

            if (getRandomNumberInRange(0, 20) < 10) {
                miscAnimal->actionState = ANIMAL_ACTION_WALKING;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case 2:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 32);

            randomValue = getRandomNumberInRange(0, 2);

            if (randomValue == 0) {
                miscAnimal->actionState = 2;
            }

            if (randomValue == 1) {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }

            if (randomValue == 2) {
                miscAnimal->actionState = 9;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 3:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 16);

            miscAnimal->actionState = 7;
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
        case 4:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 0x38);

            miscAnimal->actionState = ANIMAL_ACTION_IDLE;

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
        case 5:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 64);

            miscAnimal->actionState = ANIMAL_ACTION_IDLE;

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
        
       case 6:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 72);

            miscAnimal->actionState = ANIMAL_ACTION_IDLE;

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;     

        case 7:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 24);

            randomValue = getRandomNumberInRange(0, 11);

            if (randomValue < 10) {
                miscAnimal->actionState = 7;
            }

            if (randomValue == 10) {
                miscAnimal->actionState = 8;
            }

            if (randomValue == 11) {
                miscAnimal->actionState = 10;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            
            break;

        case 8:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 40);

            if (getRandomNumberInRange(0, 4) < 4) {
                 miscAnimal->actionState = 8;
            } else {
                 miscAnimal->actionState = 7;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
       
        case 9:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 48);

            miscAnimal->actionState = 2;
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 10:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 16);

            miscAnimal->actionState = ANIMAL_ACTION_IDLE;

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

}
    
}

void updateFox(u8 index) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];


    u16 randomValue;
    u8 tempDirection;
    
    switch (miscAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 0);

            if (getRandomNumberInRange(0, 60) < 40) {

                miscAnimal->actionState = ANIMAL_ACTION_IDLE;

            } else {
                randomValue = getRandomNumberInRange(0, 10);

                if (randomValue < 7) {
                    miscAnimal->direction = randomValue;
                }

                randomValue = getRandomNumberInRange(0, 2);

                if (randomValue == 0) {
                    miscAnimal->actionState = ANIMAL_ACTION_WALKING;
                }

                if (randomValue == 1) {
                    miscAnimal->actionState = 2;
                }

                if (randomValue == 2) {
                    miscAnimal->actionState = 3;
                }
                
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case ANIMAL_ACTION_WALKING:
            miscAnimal->speed = 1;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 8);

            if (getRandomNumberInRange(0, 19) < 10) {
                miscAnimal->actionState = ANIMAL_ACTION_WALKING;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case 2:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 16);

            if (getRandomNumberInRange(0, 20) < 10) {
                miscAnimal->actionState = 2;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 3:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 24);

            if (getRandomNumberInRange(0, 19) < 10) {
                miscAnimal->actionState = 3;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case MISC_ANIMAL_ACTION_RUNNING_AWAY:
            miscAnimal->speed = 4;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 8);

            tempDirection = calculateAnimalDirectionToPlayer(entities[miscAnimal->entityIndex].coordinates.x, entities[miscAnimal->entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);

            miscAnimal->direction = (tempDirection + 4) % 8;
            
            if (!getRandomNumberInRange(0, 30)) {
                miscAnimal->flags &= ~MISC_ANIMAL_RUNNING_AWAY;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            
            break;

    }
    
}

void updateBunny(u8 index) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];


    u16 randomValue;
    u8 tempDirection;
    
    switch (miscAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, BUNNY_ANIMATION_STANDING_DIRECTIONAL);

            if (getRandomNumberInRange(0, 60) < 40) {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            } else {

                randomValue = getRandomNumberInRange(0, 10);

                if (randomValue < 7) {
                    miscAnimal->direction = randomValue;
                }

                randomValue = getRandomNumberInRange(0, 2);

                if (randomValue == 0) {
                    miscAnimal->actionState = ANIMAL_ACTION_WALKING;
                }

                if (randomValue == 1) {
                    miscAnimal->actionState = 2;
                }

                if (randomValue == 2) {
                    miscAnimal->actionState = 3;
                }
                
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case ANIMAL_ACTION_WALKING:
            miscAnimal->speed = 1;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, BUNNY_ANIMATION_HOPPING_DIRECTIONAL);

            if (getRandomNumberInRange(0, 19) < 10) {
                miscAnimal->actionState = ANIMAL_ACTION_WALKING;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

        case 2:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, BUNNY_ANIMATION_STANDING_2_DIRECTIONAL);

            if (getRandomNumberInRange(0, 20) < 10) {
                miscAnimal->actionState = 2;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case 3:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            if (getRandomNumberInRange(0, 1)) {
                setEntityAnimation(miscAnimal->entityIndex, BUNNY_ANIMATION_LOOK_AROUND_SW);
            } else {
                setEntityAnimation(miscAnimal->entityIndex, BUNNY_ANIMATION_LOOK_AROUND_SE);
            }

            miscAnimal->actionState = ANIMAL_ACTION_IDLE;

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

        case MISC_ANIMAL_ACTION_RUNNING_AWAY:
            miscAnimal->speed = 4;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityDirectionalAnimation(miscAnimal->entityIndex, BUNNY_ANIMATION_HOPPING_DIRECTIONAL);

            tempDirection = calculateAnimalDirectionToPlayer(entities[miscAnimal->entityIndex].coordinates.x, entities[miscAnimal->entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);

            miscAnimal->direction = (tempDirection + 4) % 8;
            
            if (!getRandomNumberInRange(0, 30)) {
                miscAnimal->flags &= ~MISC_ANIMAL_RUNNING_AWAY;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            
            break;

    }
    
}

void updateSquirrel(u8 index) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];


    u16 randomValue;
    u8 tempDirection;
    
    switch (miscAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 0);

            if (getRandomNumberInRange(0, 60) < 40) {

                miscAnimal->actionState = ANIMAL_ACTION_IDLE;

            } else {

                randomValue = getRandomNumberInRange(0, 10);

                if (randomValue < 7) {
                    miscAnimal->direction = randomValue;
                }

                randomValue = getRandomNumberInRange(0, 1);

                if (randomValue == 0) {
                    miscAnimal->actionState = ANIMAL_ACTION_WALKING;
                }

                if (randomValue == 1) {
                    miscAnimal->actionState = 2;
                }
                
            } 
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

case ANIMAL_ACTION_WALKING:
            miscAnimal->speed = 1;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 8);

            if (getRandomNumberInRange(0, 19) < 10) {
                miscAnimal->actionState = ANIMAL_ACTION_WALKING;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            
            break;
        
        case 2:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 16);

            if (getRandomNumberInRange(0, 20) < 10) {
                miscAnimal->actionState = 2;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

case 16:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 0);

            miscAnimal->actionState = 16;
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            
            break;

        case MISC_ANIMAL_ACTION_ESCAPING_UPWARD:
            setEntityCollidable(miscAnimal->entityIndex, FALSE);
            setEntityYMovement(miscAnimal->entityIndex, FALSE);
            setEntityShadow(miscAnimal->entityIndex, NO_SHADOW_SPRITE);

            miscAnimal->speed = 0;
            miscAnimal->verticalSpeed = 2;

            setEntityAnimation(miscAnimal->entityIndex, 25);

            miscAnimal->timer++;
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            if (miscAnimal->timer == 6) {
                deactivateEntity(miscAnimal->entityIndex);
                miscAnimal->flags = 0;
            }
            
            break;

       case MISC_ANIMAL_ACTION_RUNNING_AWAY:
            miscAnimal->speed = 4;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 8);
            
            tempDirection = calculateAnimalDirectionToPlayer(entities[miscAnimal->entityIndex].coordinates.x, entities[miscAnimal->entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);

            miscAnimal->direction = (tempDirection + 4) % 8;
            
            if (!getRandomNumberInRange(0, 30)) {
                miscAnimal->flags &= ~MISC_ANIMAL_RUNNING_AWAY;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

    }
    
}

void updateMonkey(u8 index) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];


    u16 randomValue;
    u8 tempDirection;
    
    switch (miscAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 0);

            if (getRandomNumberInRange(0, 60) >= 40) {

                randomValue = getRandomNumberInRange(0, 10);

                if (randomValue < 7) {
                    miscAnimal->direction = randomValue;
                }

                randomValue = getRandomNumberInRange(0, 2);

                if (randomValue == 0) {
                    miscAnimal->actionState = ANIMAL_ACTION_WALKING;
                }

                if (randomValue == 1) {
                    miscAnimal->actionState = 2;
                }

                if (randomValue == 2) {
                    miscAnimal->actionState = 3;
                }
                
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
        
            break;

case ANIMAL_ACTION_WALKING:
            miscAnimal->speed = 1;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 8);

            if (getRandomNumberInRange(0, 19) < 10) {
                miscAnimal->actionState = ANIMAL_ACTION_WALKING;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

case 2:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 16);

            if (getRandomNumberInRange(0, 20) < 10) {
                miscAnimal->actionState = 2;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            playSfx(MONKEY_SFX);

            break;

case 3:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityAnimation(miscAnimal->entityIndex, 34);

            miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;
    
        case 16:
            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 0);

            miscAnimal->actionState = 16;
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            
            break;

        case MISC_ANIMAL_ACTION_ESCAPING_UPWARD:

            setEntityCollidable(miscAnimal->entityIndex, FALSE);
            setEntityYMovement(miscAnimal->entityIndex, FALSE);
            setEntityShadow(miscAnimal->entityIndex, NO_SHADOW_SPRITE);

            miscAnimal->speed = 0;
            miscAnimal->verticalSpeed = 2;

            setEntityAnimation(miscAnimal->entityIndex, 29);

            miscAnimal->timer++;
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            if (miscAnimal->timer == 6) {
                deactivateEntity(miscAnimal->entityIndex);
                miscAnimal->flags = 0;
            }
            
            break;

       case MISC_ANIMAL_ACTION_RUNNING_AWAY:
            miscAnimal->speed = 4;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 8);
            
            tempDirection = calculateAnimalDirectionToPlayer(entities[miscAnimal->entityIndex].coordinates.x, entities[miscAnimal->entityIndex].coordinates.z, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);

            miscAnimal->direction = (tempDirection + 4) % 8;
            
            if (!getRandomNumberInRange(0, 30)) {
                miscAnimal->flags &= ~MISC_ANIMAL_RUNNING_AWAY;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            break;

}
    
}

void updateSparrow(u8 index) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];


    u16 randomValue;

    switch (miscAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:

            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 0);
            
            if (getRandomNumberInRange(0, 60) < 40) {

                miscAnimal->actionState = ANIMAL_ACTION_IDLE;

            } else {

                randomValue = getRandomNumberInRange(0, 10);

                if (randomValue < 7) {
                    miscAnimal->direction = randomValue;
                }

                if (getRandomNumberInRange(0, 30) >= 28) {
                    miscAnimal->actionState = MISC_ANIMAL_ACTION_RUNNING_AWAY;
                } else {
                    miscAnimal->actionState = 1;
                }
                
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case 1:

            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            randomValue = getRandomNumberInRange(0, 3);

            switch (randomValue) {

                case 0:
                    setEntityAnimation(miscAnimal->entityIndex, 16);
                    break;
                case 1:
                    setEntityAnimation(miscAnimal->entityIndex, 17);
                    break;
                case 2:
                    setEntityAnimation(miscAnimal->entityIndex, 18);
                    break;
                
                case 3:
                    setEntityAnimation(miscAnimal->entityIndex, 19);
                    break;
            } 
                
            if (getRandomNumberInRange(0, 60) < 40) {
                miscAnimal->actionState = 1;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            playSfx(BIRD_CHIRP_2);

            break;

        case MISC_ANIMAL_ACTION_RUNNING_AWAY:

            setEntityCollidable(miscAnimal->entityIndex, FALSE);
            setEntityTracksCollisions(miscAnimal->entityIndex, FALSE);
            enableEntityMovement(miscAnimal->entityIndex, FALSE);
            setEntityYMovement(miscAnimal->entityIndex, FALSE);
            setEntityShadow(miscAnimal->entityIndex, NO_SHADOW_SPRITE);

            entities[miscAnimal->entityIndex].yOffset = 0;
            
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 8);
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            if (miscAnimal->timer < 129) {
                miscAnimal->speed = 4;
                miscAnimal->verticalSpeed = 2;
                miscAnimal->timer++;
            } else {
                deactivateEntity(miscAnimal->entityIndex);
                miscAnimal->flags = 0;
            }
            
    }
    
}

void updateBird(u8 index) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];


    u16 randomValue;

    switch (miscAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:

            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 0);
            
            if (getRandomNumberInRange(0, 60) < 40) {

                miscAnimal->actionState = ANIMAL_ACTION_IDLE;

            } else {

                randomValue = getRandomNumberInRange(0, 10);

                if (randomValue < 7) {
                    miscAnimal->direction = randomValue;
                }

                if (getRandomNumberInRange(0, 30) >= 28) {
                    miscAnimal->actionState = MISC_ANIMAL_ACTION_RUNNING_AWAY;
                } else {
                    miscAnimal->actionState = 1;
                }
                
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case 1:

            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            randomValue = getRandomNumberInRange(0, 3);

            switch (randomValue) {

                case 0:
                    setEntityAnimation(miscAnimal->entityIndex, 16);
                    break;
                case 1:
                    setEntityAnimation(miscAnimal->entityIndex, 17);
                    break;
                case 2:
                    setEntityAnimation(miscAnimal->entityIndex, 18);
                    break;
                
                case 3:
                    setEntityAnimation(miscAnimal->entityIndex, 19);
                    break;
            } 
                
            if (getRandomNumberInRange(0, 60) < 40) {
                miscAnimal->actionState = 1;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            if (!getRandomNumberInRange(0, 1)) {
                playSfx(BIRD_1_SFX);
            } else {
                playSfx(BIRD_2_SFX);
            }
            
            break;

        case MISC_ANIMAL_ACTION_RUNNING_AWAY:

            setEntityCollidable(miscAnimal->entityIndex, FALSE);
            setEntityTracksCollisions(miscAnimal->entityIndex, FALSE);
            enableEntityMovement(miscAnimal->entityIndex, FALSE);
            setEntityYMovement(miscAnimal->entityIndex, FALSE);
            setEntityShadow(miscAnimal->entityIndex, NO_SHADOW_SPRITE);
            entities[miscAnimal->entityIndex].yOffset = 0;
            
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 8);

            miscAnimal->speed = 4;
            miscAnimal->verticalSpeed = 2;
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            miscAnimal->timer++;
                    
            break;

    }
    
}

void updateCrab(u8 index) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];


    u32 randomValue;
    u16 randomValue2;

    switch (miscAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:

            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 0);
            
            if (getRandomNumberInRange(0, 60) >= 40) {

                randomValue = getRandomNumberInRange(0, 10);

                if (randomValue < 7) {
                    // ???
                    randomValue &= ~3;
                    randomValue2 = randomValue;
                    miscAnimal->direction = randomValue2;
                } 

                miscAnimal->actionState = ANIMAL_ACTION_WALKING;

            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case ANIMAL_ACTION_WALKING:

            miscAnimal->speed = 1;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 8);

            if (getRandomNumberInRange(0, 19) < 10) {
                miscAnimal->actionState = ANIMAL_ACTION_WALKING;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case MISC_ANIMAL_ACTION_RUNNING_AWAY:

            setEntityCollidable(miscAnimal->entityIndex, FALSE);
            setEntityYMovement(miscAnimal->entityIndex, FALSE);
            miscAnimal->direction = DIRECTION_E;
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 8);
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            if (miscAnimal->timer < 17) {
                miscAnimal->speed = 4;
                miscAnimal->verticalSpeed = 0;
                miscAnimal->timer++;
            } else {
                deactivateEntity(miscAnimal->entityIndex);
                miscAnimal->flags = 0;
            }
                    
            break;
            
    }
}

void updateSnake(u8 index) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];


    u16 randomValue;

    switch (miscAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:

            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 0);
            
            if (getRandomNumberInRange(0, 60) >= 40) {

                randomValue = getRandomNumberInRange(0, 10);

                if (randomValue < 7) {
                    miscAnimal->direction = randomValue;
                }

                miscAnimal->actionState = ANIMAL_ACTION_WALKING;

            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case ANIMAL_ACTION_WALKING:

            miscAnimal->speed = 1;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
            
            setEntityDirectionalAnimation(miscAnimal->entityIndex, 8);

            if (getRandomNumberInRange(0, 19) < 10) {
                miscAnimal->actionState = ANIMAL_ACTION_WALKING;
            } else {
                miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            }
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case MISC_ANIMAL_ACTION_RUNNING_AWAY:

            setEntityDirectionalAnimation(miscAnimal->entityIndex, 8);
            
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            if (miscAnimal->timer < 33) {
                miscAnimal->speed = 4;
                miscAnimal->verticalSpeed = 0;
                miscAnimal->timer++;
            } else {
                deactivateEntity(miscAnimal->entityIndex);
                miscAnimal->flags = 0;
            }
                    
            break;
            
    }
    
}

void updateWhiteButterfly(u8 index) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];


    switch (miscAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:
        case INSECT_ACTION_RELEASED:

            setEntityCollidable(miscAnimal->entityIndex, FALSE);
            setEntityTracksCollisions(miscAnimal->entityIndex, FALSE);

            entities[miscAnimal->entityIndex].yOffset = 32;

            miscAnimal->speed = 1;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
    
            setEntityAnimation(miscAnimal->entityIndex, 2);
    
            miscAnimal->direction = getRandomNumberInRange(0, 7);
            miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            
            break;
        
        default:
            break;
        
    }
    
}

void updateLadybug(u8 index) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];


    switch (miscAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:
        case INSECT_ACTION_RELEASED:

            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;
    
            setEntityAnimation(miscAnimal->entityIndex, 0);

            miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            break;
        
        default:
            break;
    
    }
    
}

void updateCicada(u8 index) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];


    switch (miscAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:

            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityAnimation(miscAnimal->entityIndex, 0);

            entities[miscAnimal->entityIndex].yOffset = 64;

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            if (!(5 < gHour && gHour < 16)) {
                playSfx(CICADA_2_SFX);
            } else {
                playSfx(CICADA_1_SFX);
            }
            
            break;

        case INSECT_ACTION_RELEASED:

            setEntityCollidable(miscAnimal->entityIndex, FALSE);
            setEntityTracksCollisions(miscAnimal->entityIndex, FALSE);
            enableEntityMovement(miscAnimal->entityIndex, FALSE);
            setEntityYMovement(miscAnimal->entityIndex, FALSE);
            setEntityShadow(miscAnimal->entityIndex, NO_SHADOW_SPRITE);

            entities[miscAnimal->entityIndex].yOffset = 0;

            setEntityAnimation(miscAnimal->entityIndex, 2);

            miscAnimal->speed = 4;
            miscAnimal->verticalSpeed = 2;

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            miscAnimal->timer++;
            
            break;    
        
    }
    
}

void updateHornedBeetle(u8 index) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];


     switch (miscAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:

            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityAnimation(miscAnimal->entityIndex, 0);

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case INSECT_ACTION_RELEASED:

            setEntityCollidable(miscAnimal->entityIndex, FALSE);
            setEntityTracksCollisions(miscAnimal->entityIndex, FALSE);
            enableEntityMovement(miscAnimal->entityIndex, FALSE);
            setEntityYMovement(miscAnimal->entityIndex, FALSE);
            setEntityShadow(miscAnimal->entityIndex, NO_SHADOW_SPRITE);

            entities[miscAnimal->entityIndex].yOffset = 0;

            setEntityAnimation(miscAnimal->entityIndex, 4);

            miscAnimal->speed = 4;
            miscAnimal->verticalSpeed = 2;

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            miscAnimal->timer++;
            
            break;    
        
    }
    
}

void updateStagBeetle(u8 index) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];


    switch (miscAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:

            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityAnimation(miscAnimal->entityIndex, 0);

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case INSECT_ACTION_RELEASED:

            setEntityCollidable(miscAnimal->entityIndex, FALSE);
            setEntityTracksCollisions(miscAnimal->entityIndex, FALSE);
            enableEntityMovement(miscAnimal->entityIndex, FALSE);
            setEntityYMovement(miscAnimal->entityIndex, FALSE);
            setEntityShadow(miscAnimal->entityIndex, NO_SHADOW_SPRITE);

            entities[miscAnimal->entityIndex].yOffset = 0;

            setEntityAnimation(miscAnimal->entityIndex, 4);

            miscAnimal->speed = 4;
            miscAnimal->verticalSpeed = 2;

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            miscAnimal->timer++;
            
            break;    
        
    }
    
}

void updateDragonfly(u8 index) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];


    u16 randomValue;

    switch (miscAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:
        case INSECT_ACTION_RELEASED:

            setEntityCollidable(miscAnimal->entityIndex, FALSE);
            setEntityTracksCollisions(miscAnimal->entityIndex, FALSE);

            entities[miscAnimal->entityIndex].yOffset = 32;

            miscAnimal->speed = 1;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityAnimation(miscAnimal->entityIndex, 2);

            randomValue = getRandomNumberInRange(0, 20);

            if (randomValue < 7) {
                miscAnimal->direction = randomValue;
            }

            miscAnimal->actionState = ANIMAL_ACTION_IDLE;
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;
            
            break;    
        
    }
    
}

void updateCricket(u8 index) {
    MiscAnimal *miscAnimal = &gMiscAnimals[index];

    
    switch (miscAnimal->actionState) {

        case ANIMAL_ACTION_IDLE:

            miscAnimal->speed = 0;
            miscAnimal->timer = 0;
            miscAnimal->unk_14 = 0;

            setEntityAnimation(miscAnimal->entityIndex, 0);

            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            break;

        case INSECT_ACTION_RELEASED:

            setEntityAnimation(miscAnimal->entityIndex, 2);
            miscAnimal->flags |= MISC_ANIMAL_STATE_CHANGED;

            if (miscAnimal->timer < 33) {
                miscAnimal->speed = 2;
                miscAnimal->verticalSpeed = 0;
                miscAnimal->timer++;
            } else {
                deactivateEntity(miscAnimal->entityIndex);
                miscAnimal->flags = 0;
            }
            
            break;    
        
    }
    
}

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

void handleDogPlayerCollision(void) {
    Dog *dog = &dogInfo;


    checkEntityProximity(ENTITY_PLAYER, 0.0f, 8.0f, 0);
    
    if ((dog->flags & DOG_ENTITY_LOADED) && (entities[dog->entityIndex].entityCollidedWithIndex == ENTITY_PLAYER)) {
        dog->actionState = DOG_ACTION_COLLISION;
        dog->flags |= DOG_COLLISION_WITH_PLAYER;
    }
    
}

bool handleHorsePlayerInteraction(void) {
    Horse *horse = &horseInfo;

    
    bool result;

    checkEntityProximity(ENTITY_PLAYER, 0.0f, 8.0f, 0);
    
    result = FALSE;

    if ((horse->flags & HORSE_ENTITY_LOADED) && (entities[horse->entityIndex].entityCollidedWithIndex == ENTITY_PLAYER)) {
        result = TRUE;
        horse->actionState = HORSE_ACTION_COLLISION;
        horse->flags |= HORSE_COLLISION_WITH_PLAYER;
    }
    
    return result;
    
}

bool handleHorseGrownPlayerInteraction(void) {
    Horse *horse = &horseInfo;

    
    bool result = FALSE;

    if ((horse->flags & HORSE_ENTITY_LOADED) && (horse->grown == TRUE) && (entities[horse->entityIndex].entityCollidedWithIndex == ENTITY_PLAYER)) {
        horse->actionState = HORSE_ACTION_COLLISION;
        horse->flags |=  HORSE_COLLISION_WITH_PLAYER;
        result = TRUE;
    }
    
    return result;

}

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

bool handleBrushHorse(void) {
    Horse *horse = &horseInfo;


    bool result = FALSE;
    
    if (horse->flags & HORSE_ENTITY_LOADED) {

        if (horse->actionState == HORSE_ACTION_COLLISION) {

            horse->actionState = ANIMAL_ACTION_IDLE;

            if (!(horse->flags & HORSE_BRUSHED_DAILY)) {

                horse->actionState = HORSE_ACTION_HAPPY;

                adjustHorseAffection(2);
            
                horse->flags |= (HORSE_COLLISION_WITH_PLAYER | HORSE_BRUSHED_DAILY);
                showAnimalExpressionBubble(HORSE_TYPE, 0, ANIMAL_EXPRESSION_HEART);
                result = TRUE;
            
            }
                    
        }
    }
    
    return result;
    
}

bool handleHorseShippingItem(void) {
    Horse *horse = &horseInfo;


    bool result = FALSE;

    if ((horse->flags & HORSE_ENTITY_LOADED) && (horse->actionState == HORSE_ACTION_COLLISION)) {

        horse->actionState = ANIMAL_ACTION_IDLE;
        horse->flags |= HORSE_COLLISION_WITH_PLAYER;
        showAnimalExpressionBubble(HORSE_TYPE, 0, ANIMAL_EXPRESSION_EXCLAMATION);

        result = TRUE;
    
    }

    return result;
    
}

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

                    // a sick cow stays sick
                    if (gFarmAnimals[i].type == ADULT_COW && gFarmAnimals[i].condition != COW_SICK) {
                        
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

bool handleHitDogWithTool(void) {
    Dog *dog = &dogInfo;


    bool result = FALSE;
    
    if (dog->flags & DOG_ENTITY_LOADED) {

        if (dog->actionState == DOG_ACTION_COLLISION) {

            dog->actionState = DOG_ACTION_HIT;

            adjustDogAffection(-8);

            dog->flags |= DOG_COLLISION_WITH_PLAYER;
            showAnimalExpressionBubble(DOG_TYPE, 0, ANIMAL_EXPRESSION_ANGER);
            result = TRUE;
            
        }
        
    }

    return result;
    
}

bool handleHitHorseWithTool(void) {
    Horse *horse = &horseInfo;

    
    bool result = FALSE;
    
    if (horse->flags & HORSE_ENTITY_LOADED) {

        if (horse->actionState == HORSE_ACTION_COLLISION) {

            horse->actionState = HORSE_ACTION_HIT;

            adjustHorseAffection(-8);

            horse->flags |= HORSE_COLLISION_WITH_PLAYER;
            showAnimalExpressionBubble(HORSE_TYPE, 0, ANIMAL_EXPRESSION_ANGER);
            result = TRUE;
            
        }
        
    }

    return result;
    
}

void handleWhistleForDog(void) {
    Dog *dog = &dogInfo;


    if (dog->flags & DOG_ENTITY_LOADED) {
        dog->flags |= DOG_FOLLOWING;
        dog->actionState = ANIMAL_ACTION_IDLE;
        playSfx(DOG_BARK_1_SFX);
    }

    if (!(dog->flags & DOG_WHISTLED_FOR_DAILY)) {
        adjustDogAffection(1);
        dog->flags |= DOG_WHISTLED_FOR_DAILY;
    }
    
}

void handleWhistleForHorse(void) {
    Horse *horse = &horseInfo;

    
    if (horse->flags & HORSE_ENTITY_LOADED) {
        horse->flags |= HORSE_FOLLOWING;
        horse->actionState = ANIMAL_ACTION_IDLE;
        playSfx(HORSE_NEIGH);
    }
    
    if (!(horse->flags & HORSE_WHISTLED_DAILY)) {
        adjustHorseAffection(1);
        horse->flags |= HORSE_WHISTLED_DAILY;
    }
    
}

void handleCallFarmAnimalsWithCowBell(void) {

    u8 i;

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {

        if (gFarmAnimals[i].flags & FARM_ANIMAL_ENTITY_LOADED) {
            gFarmAnimals[i].flags |= (FARM_ANIMAL_APPROACHING | FARM_ANIMAL_FOLLOWING);
            gFarmAnimals[i].actionState = ANIMAL_ACTION_IDLE;
        }
        
    }
    
}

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

u8 getCowWithHighestAffection(void) {

    u8 i;
    u8 cowIndex = 0xFF;
    u8 highestAffection = 0;

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {
        FarmAnimal *farmAnimal = &gFarmAnimals[i];

        
        if ((farmAnimal->flags & FARM_ANIMAL_ACTIVE) && farmAnimal->type == ADULT_COW) {

            if (farmAnimal->affection >= highestAffection) {
                cowIndex = i;
                highestAffection = farmAnimal->affection;
            }
    
        }
    }

    return cowIndex;

}

u8 getTotalSheepCount(void) {

    u8 i;
    u8 count = 0;

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {
        FarmAnimal *farmAnimal = &gFarmAnimals[i];

        
        if (farmAnimal->flags & FARM_ANIMAL_ACTIVE) {
            
            if (PREGNANT_COW < farmAnimal->type && farmAnimal->type < SHEARED_SHEEP || farmAnimal->type == SHEARED_SHEEP) {
                count++;
            }
    
        }
    }
    
    return count;
    
}

u8 getTotalChickenCount(void) {

    u8 i;
    u8 count = 0;

    for (i = 0; i < MAX_CHICKENS; i++) {
        Chicken *chicken = &gChickens[i];


        if (chicken->flags & CHICKEN_ACTIVE) {

            if (chicken->type == CHICK || chicken->type == ADULT_CHICKEN) {
                count++;
            }

            if (chicken->type == CHICKEN_EGG && (chicken->flags & CHICKEN_EGG_INCUBATING)) {
                count++;
            }
            
        }  

    }
    
    return count;
    
}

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

u8 checkCowOnFarmWithGrass(u8 festivalWinnersOnly) {

    u8 i;
    u8 count = 0;
    
    for (i = 0; i < MAX_FARM_ANIMALS; i++) {
        FarmAnimal *farmAnimal = &gFarmAnimals[i];


        if (farmAnimal->flags & FARM_ANIMAL_ACTIVE) {

            if (farmAnimal->type == CALF || farmAnimal->type == ADULT_COW || farmAnimal->type == BABY_COW || farmAnimal->type == PREGNANT_COW) {

                if (farmAnimal->location == FARM) {

                    if (festivalWinnersOnly == FALSE) {
                        count++;
                    } else if (farmAnimal->cowFestivalPlacement == 0) {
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

void generateMilkTypeString(u8 index) {
    FarmAnimal *farmAnimal = &gFarmAnimals[index];


    u16 milkHeldItem;

    if (CALF < farmAnimal->type && farmAnimal->type < BABY_SHEEP) {

        if (farmAnimal->cowFestivalPlacement == 0) {

            milkHeldItem = goldenMilkInfo[ANIMAL_INFO_HELD_ITEM];

        } else {

            if (farmAnimal->affection < 151) {
                milkHeldItem = smallMilkInfo[ANIMAL_INFO_HELD_ITEM];
            }
            
            if (150 < farmAnimal->affection && farmAnimal->affection < 221) {
                milkHeldItem = mediumMilkInfo[ANIMAL_INFO_HELD_ITEM];
            }

            if (farmAnimal->affection >= 221) {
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

// same as setCowFestivalPlacementString
// unused
// void clearCowFestivalPlacementString(void) {
//     gCowFestivalPlacementString[0] = 0xF6;
//     gCowFestivalPlacementString[1] = 0xF6;
//     gCowFestivalPlacementString[2] = 0xF6;
//     gCowFestivalPlacementString[3] = 0xF6;
//     gCowFestivalPlacementString[4] = 0xF6;
//     gCowFestivalPlacementString[5] = 0xF6;
// }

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

u8 getDogBestRacePlacement(void) {
    return dogInfo.bestRacePlacement;
}

u8 getHorseBestRacePlacement(void) {
    return horseInfo.bestRacePlacement;
}

void randomizeMiscAnimalSpawnVariants(void) {

    u8 i;

    for (i = 0; i < MAX_MISC_ANIMALS; i++) {
        gMiscAnimals[i].spawnVariant = getRandomNumberInRange(0, 3);
    }
    
}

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