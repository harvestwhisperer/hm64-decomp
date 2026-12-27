#include "common.h"

#include "game/gameStatus.h"
#include "system/math.h"

#include "game/animals.h"
#include "game/game.h"
#include "game/level.h"
#include "game/groundObjects.h"
#include "game/npc.h"
#include "game/overlayScreens.h"
#include "game/player.h"
#include "game/time.h"

#include "assetIndices/maps.h"

#include "data/fieldTileMaps/fieldTiles.h"

// bss
u32 dailyEventBits[32];
u32 lifeEventBits[32];
u32 specialDialogueBits[16];
u32 readMailBits[3];
u32 mailboxBits[3];
u32 recipesBits[1];
u32 albumBits;
u32 acquiredPowerNutBits;

// forward declaration
void clearSpecialDialogueBit(u16);
void handleWifeHelpsWeeding(void);
void handleWifeCratesEggs(void);
void handleWifeHelpsWatering(void);
void handleWifeFeedsChickens(void);

// same as adjustValue from game.c
static inline int adjustValue2(int initial, int value, int max) {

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

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", handleWifeMorningHelp);

void handleWifeMorningHelp(void) {

    u8 randomChoice;

    clearSpecialDialogueBit(WIFE_HELPS_CRATE_EGGS_DIALOGUE);
    clearSpecialDialogueBit(WIFE_HELPS_FEED_CHICKENS_DIALOGUE);
    clearSpecialDialogueBit(WIFE_HELPS_WEEDING_DIALOGUE);
    clearSpecialDialogueBit(WIFE_HELPS_WATERING_DIALOGUE);

    randomChoice = getRandomNumberInRange(0, 1);

    switch (gWife) {

        case MARIA:

            if (!getRandomNumberInRange(0,  (5 - npcAffection[MARIA] / 50))) {
                if (randomChoice) {
                    handleWifeHelpsWeeding();
                } else {
                    handleWifeCratesEggs();
                }
            } 
            break;

        case POPURI:

            if (!getRandomNumberInRange(0,  (5 - npcAffection[POPURI] / 50))) {
                if (randomChoice) {
                    handleWifeHelpsWatering();
                } else {
                    handleWifeCratesEggs();
                }
            } 
            break;

        case ELLI:

            if (!getRandomNumberInRange(0,  (5 - npcAffection[ELLI] / 50))) {
                if (randomChoice) {
                    handleWifeFeedsChickens();
                } else {
                    handleWifeCratesEggs();
                }
            } 
            break;       

        case ANN:

            if (!getRandomNumberInRange(0,  (5 - npcAffection[ANN] / 50))) {
                if (randomChoice) {
                    handleWifeFeedsChickens();
                    break;
                } else {
                    handleWifeCratesEggs();
                }
            } 
            break;

        case KAREN:

            if (!getRandomNumberInRange(0,  (5 - npcAffection[KAREN] / 50))) {
                if (randomChoice) {
                    handleWifeCratesEggs();
                }
            } 
            break;

        default:
            break;
    }
}


//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", handleWifeHelpsWeeding);

void handleWifeHelpsWeeding(void) {
    
    u8 i;
    u8 j;

    if (gSeason != WINTER) {

        for (i = 0; i < FIELD_HEIGHT; i++) {
            for (j = 0; j < FIELD_WIDTH; j++) {
                if (farmFieldTiles[i][j] == WEED) {
                    setSpecialDialogueBit(WIFE_HELPS_WEEDING_DIALOGUE);
                    setFieldTile(FARM, BASE_TILE, j, i);
                } 
            }
        } 
        
    }
}
 
//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", handleWifeCratesEggs);

void handleWifeCratesEggs(void) {

    u8 i = 0;
 
    for (i = 0; i < MAX_CHICKENS; i++) {
        
        if (gChickens[i].flags & CHICKEN_ACTIVE && gChickens[i].type == CHICKEN_EGG && !(gChickens[i].flags & CHICKEN_EGG_INCUBATING)) {
            
            setSpecialDialogueBit(WIFE_HELPS_CRATE_EGGS_DIALOGUE);
            gChickens[i].flags = 0;

            dailyShippingBinValue += adjustValue2(dailyShippingBinValue, EGG_VALUE, MAX_TOTAL_SHIPPING);

            gTotalEggsShipped += adjustValue2(gTotalEggsShipped, 1, MAX_ANIMAL_ITEM_SHIPPED);
            
        }
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", handleWifeHelpsWatering);

void handleWifeHelpsWatering(void) {

    u8 i, j;
    u8 tile;
    
    if (gSeason != WINTER) {

        for (i = 0; i < FIELD_HEIGHT; i++) {
            for (j = 0; j < FIELD_WIDTH; j++) {
                tile = farmFieldTiles[i][j];
                if (farmFieldTiles[i][j] && (getGroundObjectToolInteractionFlags(tile) & GROUND_OBJECT_WATERABLE) && !(getRandomNumberInRange(0, 3))) {
                    setSpecialDialogueBit(WIFE_HELPS_WATERING_DIALOGUE);
                    tile++;
                    setFieldTile(FARM, tile, j, i);
                }
            }
        }   

    }

}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", handleWifeFeedsChickens);

void handleWifeFeedsChickens(void) {

    u8 i;

    for (i = 0; i < MAX_CHICKENS; i++) {
        if ((gChickens[i].flags & CHICKEN_ACTIVE) && gChickens[i].type == ADULT_CHICKEN && gChickens[i].location == COOP) {
            setSpecialDialogueBit(WIFE_HELPS_FEED_CHICKENS_DIALOGUE);
            gChickens[i].flags |= CHICKEN_FED;
        }
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", updateFarmStatusRain);

void updateFarmStatusRain(void) {

    u8 i;

    randomlyBreakLogPieces(16);

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {

        if ((gFarmAnimals[i].flags & FARM_ANIMAL_ACTIVE) && (getLevelFlags(gFarmAnimals[i].location) & LEVEL_OUTDOORS)) {

            gFarmAnimals[i].flags |= FARM_ANIMAL_RAINED_ON;
            
            switch (gFarmAnimals[i].type) {

                case BABY_COW:
                    adjustFarmAnimalAffection(i, -20);
                    break;
                
                case CALF:
                    adjustFarmAnimalAffection(i, -20);
                    break;
                
                case ADULT_COW:

                    switch (gFarmAnimals[i].condition) {

                        case COW_NORMAL:
                        case COW_HAPPY:
                        case COW_MAD:

                            if (!getRandomNumberInRange(0, 3)) {
                                
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, COW_MAD, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(i, -20);

                                gHappiness += adjustValue2(gHappiness, -5, MAX_HAPPINESS);
                                
                            }
                            
                            if (!getRandomNumberInRange(0, 7)) {
                                
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, COW_SICK, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(i, -30);
                        
                                gHappiness += adjustValue2(gHappiness, -10, MAX_HAPPINESS);
                                
                            } 
                            
                            break;
                                                
                        case COW_SICK:
                            adjustFarmAnimalAffection(i, -20);
                            break;

                        default:
                            break;
                        
                    }
                    
                    break;
                
                case PREGNANT_COW:
                    adjustFarmAnimalAffection(i, -20);
                    break;
                
                case BABY_SHEEP:
                    adjustFarmAnimalAffection(i, -20);
                    break;
                
                case ADULT_SHEEP:

                    switch (gFarmAnimals[i].condition) {

                        case SHEEP_NORMAL:
                            
                            if (!getRandomNumberInRange(0, 7)) {
                            
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, SHEEP_SICK, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(i, -30);
                                
                                gHappiness += adjustValue2(gHappiness, -10, MAX_HAPPINESS);
                                
                            }
                            
                            break;

                        case SHEEP_SICK:
                            adjustFarmAnimalAffection(i, -20);
                            break;
                            
                    }

                    break;
                
                case SHEARED_SHEEP:

                    switch (gFarmAnimals[i].condition) {

                        case SHEEP_NORMAL:
                            
                            if (!getRandomNumberInRange(0, 7)) {
                                    
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, SHEEP_SICK, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(i, -30);
                                
                                gHappiness += adjustValue2(gHappiness, -10, MAX_HAPPINESS);
                                
                            } 
                            
                            break;

                        case SHEEP_SICK:
                            adjustFarmAnimalAffection(i, -20);
                            break;
                        
                    }


                    break;
                
            }
            
        }
        
    }

    for (i = 0; i < MAX_CHICKENS; i++) {

        if ((gChickens[i].flags & CHICKEN_ACTIVE) && getLevelFlags(gChickens[i].location) & LEVEL_OUTDOORS) {

            gChickens[i].flags |= CHICKEN_RAINED_ON;

            switch (gChickens[i].type) {

                case CHICK:
                    break;
                case ADULT_CHICKEN:
                    if (gChickens[i].condition == CHICKEN_NORMAL) {
                        setAnimalState(ANIMAL_CLASS_CHICKEN, i, ANIMAL_STATE_UNCHANGED, CHICKEN_STARVED, ANIMAL_ACTION_IDLE);
                    }
                case CHICKEN_EGG:
                    break;
                
            } 

        }
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", updateFarmStatusSnow);

// snow
void updateFarmStatusSnow(void) {
    
    u8 i;

    randomlyBreakLogPieces(8);

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {

        if ((gFarmAnimals[i].flags & FARM_ANIMAL_ACTIVE) && getLevelFlags(gFarmAnimals[i].location) & LEVEL_OUTDOORS) {

            switch (gFarmAnimals[i].type) {

                case BABY_COW:
                    adjustFarmAnimalAffection(i, -20);
                    break;
                
                case CALF:
                    adjustFarmAnimalAffection(i, -20);
                    break;
                
                case ADULT_COW:

                    switch (gFarmAnimals[i].condition) {

                        case COW_NORMAL:
                        case COW_HAPPY:
                        case COW_MAD:

                            if (!getRandomNumberInRange(0, 1)) {
                                
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, COW_MAD, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(i, -20);

                                gHappiness += adjustValue2(gHappiness, -5, MAX_HAPPINESS);
                                
                            }
                            
                            if (!getRandomNumberInRange(0, 3)) {
                                
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, COW_SICK, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(i, -30);
                        
                                gHappiness += adjustValue2(gHappiness, -10, MAX_HAPPINESS);
                                
                            } 
                            
                            break;
                                                
                        case COW_SICK:
                            adjustFarmAnimalAffection(i, -20);
                            break;

                        default:
                            break;
                        
                    }
                    
                    break;
                
                case PREGNANT_COW:
                    adjustFarmAnimalAffection(i, -20);
                    break;
                
                case BABY_SHEEP:
                    adjustFarmAnimalAffection(i, -20);
                    break;
                
                case ADULT_SHEEP:

                    switch (gFarmAnimals[i].condition) {

                        case SHEEP_NORMAL:
                            
                            if (!getRandomNumberInRange(0, 3)) {
                            
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, SHEEP_SICK, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(i, -30);
                                
                                gHappiness += adjustValue2(gHappiness, -10, MAX_HAPPINESS);
                                
                            }
                            
                            break;

                        case SHEEP_SICK:
                            adjustFarmAnimalAffection(i, -20);
                            break;
                            
                    }

                    break;
                
                case SHEARED_SHEEP:

                    switch (gFarmAnimals[i].condition) {

                        case SHEEP_NORMAL:
                            
                            if (!getRandomNumberInRange(0, 3)) {
                                    
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, SHEEP_SICK, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(i, -30);
                                
                                gHappiness += adjustValue2(gHappiness, -10, MAX_HAPPINESS);
                                
                            } 
                            
                            break;

                        case SHEEP_SICK:
                            adjustFarmAnimalAffection(i, -20);
                            break;
                        
                    }


                    break;
                
            }
            
        }
        
    }

    for (i = 0; i < MAX_CHICKENS; i++) {

        if ((gChickens[i].flags & CHICKEN_ACTIVE) && getLevelFlags(gChickens[i].location) & LEVEL_OUTDOORS) {

            switch (gChickens[i].type) {

                case CHICK:
                    break;
                case ADULT_CHICKEN:
                    if (gChickens[i].condition == CHICKEN_NORMAL) {
                        setAnimalState(ANIMAL_CLASS_CHICKEN, i, ANIMAL_STATE_UNCHANGED, CHICKEN_STARVED, ANIMAL_ACTION_IDLE);
                    }
                case CHICKEN_EGG:
                    break;
                
            } 

        }
        
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", updateFarmStatusTyphoon);

void updateFarmStatusTyphoon(void) {

    u8 i;

    randomlyBreakLogPieces(8);
    randomlyCutGrass(4);
    randomlyDestroyCrops(8);

    if (checkLifeEventBit(HAVE_GREENHOUSE)) {

        if (!getRandomNumberInRange(0, 3)) {

            memcpy(greenhouseFieldTiles, greenhouseResetFieldTiles, FIELD_HEIGHT * FIELD_WIDTH);

            setLifeEventBit(GREENHOUSE_DESTROYED);
            clearLifeEventBit(HAVE_GREENHOUSE);
            setAnimalLocations(GREENHOUSE);
            
        }
        
    }

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {

        if ((gFarmAnimals[i].flags & FARM_ANIMAL_ACTIVE) && getLevelFlags(gFarmAnimals[i].location) & LEVEL_OUTDOORS) {

            switch (gFarmAnimals[i].type) {

                case BABY_COW:
                    adjustFarmAnimalAffection(i, -30);
                    break;
                
                case CALF:
                    adjustFarmAnimalAffection(i, -30);
                    break;
                
                case ADULT_COW:

                    switch (gFarmAnimals[i].condition) {

                        case COW_NORMAL:
                        case COW_HAPPY:
                        case COW_MAD:

                            if (!getRandomNumberInRange(0, 1)) {
                                
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, COW_MAD, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(i, -20);

                                gHappiness += adjustValue2(gHappiness, -5, MAX_HAPPINESS);
                                
                            }
                            
                            if (!getRandomNumberInRange(0, 1)) {
                                
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, COW_SICK, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(i, -30);
                        
                                gHappiness += adjustValue2(gHappiness, -10, MAX_HAPPINESS);
                                
                            } 
                            
                            break;
                                                
                        case COW_SICK:
                            adjustFarmAnimalAffection(i, -30);
                            break;

                        default:
                            break;
                        
                    }
                    
                    break;
                
                case PREGNANT_COW:
                    adjustFarmAnimalAffection(i, -30);
                    break;
                
                case BABY_SHEEP:
                    adjustFarmAnimalAffection(i, -30);
                    break;
                
                case ADULT_SHEEP:

                    switch (gFarmAnimals[i].condition) {

                        case SHEEP_NORMAL:
                            
                            if (!getRandomNumberInRange(0, 1)) {
                            
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, SHEEP_SICK, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(i, -30);
                                
                                gHappiness += adjustValue2(gHappiness, -10, MAX_HAPPINESS);
                                
                            }
                            
                            break;

                        case SHEEP_SICK:
                            adjustFarmAnimalAffection(i, -30);
                            break;
                            
                    }

                    break;
                
                case SHEARED_SHEEP:

                    switch (gFarmAnimals[i].condition) {

                        case SHEEP_NORMAL:
                            
                            if (!getRandomNumberInRange(0, 1)) {
                                    
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, SHEEP_SICK, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(i, -30);
                                
                                gHappiness += adjustValue2(gHappiness, -10, MAX_HAPPINESS);
                                
                            } 
                            
                            break;

                        case SHEEP_SICK:
                            adjustFarmAnimalAffection(i, -30);
                            break;
                        
                    }


                    break;
                
            }
            
        }
        
    }

    for (i = 0; i < MAX_CHICKENS; i++) {

        if ((gChickens[i].flags & CHICKEN_ACTIVE) && getLevelFlags(gChickens[i].location) & LEVEL_OUTDOORS) {

            switch (gChickens[i].type) {

                case CHICK:

                    setAnimalState(ANIMAL_CLASS_CHICKEN, i, ANIMAL_STATE_UNCHANGED, CHICKEN_DEAD, ANIMAL_STATE_UNCHANGED);

                    gChickens[i].flags = 0;

                    setLifeEventBit(ANIMAL_DIED);
                    
                    gDeadAnimalName[0] = gChickens[i].name[0];
                    gDeadAnimalName[1] = gChickens[i].name[1];
                    gDeadAnimalName[2] = gChickens[i].name[2];
                    gDeadAnimalName[3] = gChickens[i].name[3];
                    gDeadAnimalName[4] = gChickens[i].name[4];
                    gDeadAnimalName[5] = gChickens[i].name[5];

                    break;

                case ADULT_CHICKEN:

                    switch (gChickens[i].condition) {

                        case CHICKEN_NORMAL:
                        case CHICKEN_STARVED:
                        
                            setAnimalState(ANIMAL_CLASS_CHICKEN, i, ANIMAL_STATE_UNCHANGED, CHICKEN_DEAD, ANIMAL_STATE_UNCHANGED);
        
                            gChickens[i].flags = 0;
        
                            setLifeEventBit(ANIMAL_DIED);
                            
                            gDeadAnimalName[0] = gChickens[i].name[0];
                            gDeadAnimalName[1] = gChickens[i].name[1];
                            gDeadAnimalName[2] = gChickens[i].name[2];
                            gDeadAnimalName[3] = gChickens[i].name[3];
                            gDeadAnimalName[4] = gChickens[i].name[4];
                            gDeadAnimalName[5] = gChickens[i].name[5];
        
                            break;

                    }

                case CHICKEN_EGG:
                    break;
                
            }

        }
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", updateFarmStatusEarthquake);

// earthquake
void updateFarmStatusEarthquake(void) {
    
    u8 i;

    randomlyBreakLogPieces(16);
    randomlyResetGreenhouseTiles(8);

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {

        if ((gFarmAnimals[i].flags & FARM_ANIMAL_ACTIVE) && getLevelFlags(gFarmAnimals[i].location) & LEVEL_OUTDOORS) {

            switch (gFarmAnimals[i].type) {

                case BABY_COW:
                    adjustFarmAnimalAffection(i, -10);
                    break;
                
                case CALF:
                    adjustFarmAnimalAffection(i, -10);
                    break;
                
                case ADULT_COW:

                    switch (gFarmAnimals[i].condition) {

                        case COW_NORMAL:
                        case COW_HAPPY:
                        case COW_MAD:

                            if (!getRandomNumberInRange(0, 3)) {
                                
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, COW_MAD, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(i, -20);

                                gHappiness += adjustValue2(gHappiness, -5, MAX_HAPPINESS);
                                
                            }
                            
                            if (!getRandomNumberInRange(0, 7)) {
                                
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, COW_SICK, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(i, -30);
                        
                                gHappiness += adjustValue2(gHappiness, -10, MAX_HAPPINESS);
                                
                            } 
                            
                            break;
                                                
                        case COW_SICK:
                            adjustFarmAnimalAffection(i, -10);
                            break;

                        default:
                            break;
                        
                    }
                    
                    break;
                
                case PREGNANT_COW:
                    adjustFarmAnimalAffection(i, -10);
                    break;
                
                case BABY_SHEEP:
                    adjustFarmAnimalAffection(i, -10);
                    break;
                
                case ADULT_SHEEP:

                    switch (gFarmAnimals[i].condition) {

                        case SHEEP_NORMAL:
                            
                            if (!getRandomNumberInRange(0, 7)) {
                            
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, SHEEP_SICK, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(i, -30);
                                
                                gHappiness += adjustValue2(gHappiness, -10, MAX_HAPPINESS);
                                
                            }
                            
                            break;

                        case SHEEP_SICK:
                            adjustFarmAnimalAffection(i, -10);
                            break;
                            
                    }

                    break;
                
                case SHEARED_SHEEP:

                    switch (gFarmAnimals[i].condition) {

                        case SHEEP_NORMAL:
                            
                            if (!getRandomNumberInRange(0, 7)) {
                                    
                                setAnimalState(ANIMAL_CLASS_FARM_ANIMAL, i, ANIMAL_STATE_UNCHANGED, SHEEP_SICK, ANIMAL_ACTION_IDLE);
                                adjustFarmAnimalAffection(i, -30);
                                
                                gHappiness += adjustValue2(gHappiness, -10, MAX_HAPPINESS);
                                
                            } 
                            
                            break;

                        case SHEEP_SICK:
                            adjustFarmAnimalAffection(i, -10);
                            break;
                        
                    }


                    break;
                
            }
            
        }
        
    }

    for (i = 0; i < MAX_CHICKENS; i++) {

        if ((gChickens[i].flags & CHICKEN_ACTIVE) && getLevelFlags(gChickens[i].location) & LEVEL_OUTDOORS) {

            switch (gChickens[i].type) {

                case CHICK:
                    break;
                case ADULT_CHICKEN:
                    if (gChickens[i].condition == CHICKEN_NORMAL && !getRandomNumberInRange(0, 3)) {
                        setAnimalState(ANIMAL_CLASS_CHICKEN, i, ANIMAL_STATE_UNCHANGED, CHICKEN_STARVED, ANIMAL_ACTION_IDLE);
                    }
                    break;
                case CHICKEN_EGG:
                    break;
                
            } 

        }
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", setDailyEventBit);

void setDailyEventBit(u16 bitIndex) {
    u32 bit = bitIndex;
    dailyEventBits[bit / 32] |= 1 << (bit & 0x1F);
}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", clearDailyEventBit);

void clearDailyEventBit(u16 bitIndex) {
    u32 bit = bitIndex;
    dailyEventBits[bit / 32] &= ~(1 << (bit & 0x1F));
}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", checkDailyEventBit);

u32 checkDailyEventBit(u16 bitIndex) {
    u32 bit = bitIndex;
    return dailyEventBits[bit / 32] & (1 << (bit & 0x1F));
}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", setLifeEventBit);

void setLifeEventBit(u16 bitIndex) {
    u32 bit = bitIndex;
    lifeEventBits[bit / 32] |= 1 << (bit & 0x1F);
}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", clearLifeEventBit);

void clearLifeEventBit(u16 bitIndex) {
    u32 bit = bitIndex;
    lifeEventBits[bit / 32] &= ~(1 << (bit & 0x1F));
}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", checkLifeEventBit);

u32 checkLifeEventBit(u16 bitIndex) {
    u32 bit = bitIndex;
    return lifeEventBits[bit / 32] & (1 << (bit & 0x1F));
}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", setSpecialDialogueBit);

void setSpecialDialogueBit(u16 bitIndex) {
    u32 bit = bitIndex;
    specialDialogueBits[bit / 32] |= 1 << (bit & 0x1F);
}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", clearSpecialDialogueBit);

void clearSpecialDialogueBit(u16 bitIndex) {
    u32 bit = bitIndex;
    specialDialogueBits[bit / 32] &= ~(1 << (bit & 0x1F));
}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", checkSpecialDialogueBit);

u32 checkSpecialDialogueBit(u16 bitIndex) {
    u32 bit = bitIndex;
    return specialDialogueBits[bit / 32] & (1 << (bit & 0x1F));
}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", addToReadMail);

// unused
void addToReadMail(u16 bitIndex) {
    u32 bit = bitIndex;
    readMailBits[bit / 32] |= (1 << (bit & 0x1F));
}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", clearReadLetterBit);

void clearReadLetterBit(u16 bitIndex) {
    u32 bit = bitIndex;
    readMailBits[bit / 32] &= ~(1 << (bit & 0x1F));
}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", checkMailRead);

u32 checkMailRead(u16 bitIndex) {
    u32 bit = bitIndex;
    return readMailBits[bit / 32] & (1 << (bit & 0x1F));
}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", setMail);

void setMail(u16 bitIndex) {
    u32 bit = bitIndex;
    mailboxBits[bit / 32] |= (1 << (bit & 0x1F));
}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", readLetter);

// unused
void readLetter(u16 bitIndex) {
    u32 bit = bitIndex;
    mailboxBits[bit / 32] &= ~(1 << (bit & 0x1F));
}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", checkLetterInMailBox);

// unused
inline u32 checkLetterInMailBox(u16 bitIndex) {
    u32 bit = bitIndex;
    return mailboxBits[bit / 32] & (1 << (bit & 0x1F));
}

static inline void toggleLetterBit(u32 i, u32 letterBit) {
    mailboxBits[i / 32] &= ~letterBit;
}

static inline void setReadMail(u32 i, u32 letterBit) {
    readMailBits[i / 32] |= letterBit;
}

static inline u32 getLetterBit(u32 letterIndex) {
    return (1 << (letterIndex & 0x1F));
}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", readMail);

// get first unread leter index
u8 readMail(void) {
    
    u8 result = 0xFF;
    u8 i;
    
    u32 mailBox;
    u32 letterBit;
    
    for (i = 0; i < MAX_LETTERS && result == 0xFF; i++) {

        mailBox = mailboxBits[i / 32];
        letterBit = getLetterBit(i);
        
        if (mailBox & letterBit) {

            toggleLetterBit(i, letterBit);
            setReadMail(i, letterBit);
            
            result = i;
            
        }

    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", setAlbumPictureFromLetter);

void setAlbumPictureFromLetter(u8 letterIndex) {
    
    switch (letterIndex) {
        case MAIL_WEDDING_MARIA:
        case MAIL_WEDDING_POPURI:
        case MAIL_WEDDING_ELLI:
        case MAIL_WEDDING_ANN:
        case MAIL_WEDDING_KAREN:
            albumBits |= PHOTO_WEDDING;
            break;
        case MAIL_BIRTH_MARIA:
        case MAIL_BIRTH_POPURI:
        case MAIL_BIRTH_ELLI:
        case MAIL_BIRTH_ANN:
        case MAIL_BIRTH_KAREN:
            albumBits |= PHOTO_BIRTH;
            break;
        case MAIL_PHOTO_SOWING_FESTIVAL:
            albumBits |= PHOTO_SOWING_FESTIVAL;
            break;
        case MAIL_PHOTO_HORSE_RACE:
            albumBits |= PHOTO_HORSE_RACE;
            break;
        case MAIL_PHOTO_SEA_FESTIVAL:
            albumBits |= PHOTO_SEA_FESTIVAL;
            break;
        case MAIL_PHOTO_DOG_RACE:
            albumBits |= PHOTO_DOG_RACE;
            break;
        case MAIL_PHOTO_HOT_SPRINGS:
            albumBits |= PHOTO_HOT_SPRINGS;
            break;
        case MAIL_PHOTO_HOME_EXTENSIONS:
            albumBits |= PHOTO_HOME_EXTENSIONS;
            break;
        case MAIL_PHOTO_COW_FESTIVAL:
            albumBits |= PHOTO_COW_FESTIVAL;
            break;
        case MAIL_PHOTO_MARIA_FIREFLIES:
            albumBits |= PHOTO_MARIA_FIREFLIES;
            break;
        case MAIL_PHOTO_POPURI_BLUE_MIST:
            albumBits |= PHOTO_POPURI_BLUE_MIST;
            break;
        case MAIL_PHOTO_ELLI_ESSENCE_OF_MOONDROP:
            albumBits |= PHOTO_ELLI_ESSENCE_OF_MOONDROP;
            break;
        case MAIL_PHOTO_ANN_PIKA_BUNNY:
            albumBits |= PHOTO_ANN_RABBIT;
            break;
        case MAIL_PHOTO_KAREN_KEIFU_FAIRIES:
            albumBits |= PHOTO_KAREN_KEIFU_FAIRIES;
            break;
        }

}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", getAcquiredRecipesTotal);

u8 getAcquiredRecipesTotal(void) {

    u8 result = 0;

    result = checkRecipe(RECIPE_CREAM_OF_TURNIP_STEW) != 0;

    if (checkRecipe(RECIPE_EASY_TOMATO_SOUP)) {
        result++;
    }

    if (checkRecipe(RECIPE_TOMATO_RICE)) {
        result++;
    }

    if (checkRecipe(RECIPE_TOMATO_SOUP)) {
        result++;
    }

    if (checkRecipe(RECIPE_CORN_FRITTER)) {
        result++;
    }

    if (checkRecipe(RECIPE_CORN_PASTA)) {
        result++;
    }

    if (checkRecipe(RECIPE_MASHED_POTATO)) {
        result++;
    }

    if (checkRecipe(RECIPE_FRIED_POTATOES_AND_BACON)) {
        result++;
    }

    if (checkRecipe(RECIPE_VEGETABLE_TOMATO_STEW)) {
        result++;
    }

    if (checkRecipe(RECIPE_GARLIC_POTATO_BEEF)) {
        result++;
    }

    if (checkRecipe(RECIPE_EGGPLANT_WITH_MISO_PASTE)) {
        result++;
    }

    if (checkRecipe(RECIPE_ROLLED_CABBAGE)) {
        result++;
    }

    if (checkRecipe(RECIPE_STUFFED_OMELET)) {
        result++;
    }

    if (checkRecipe(RECIPE_SPA_POACHED_EGG)) {
        result++;
    }

    if (checkRecipe(RECIPE_HANDMADE_BUTTER)) {
        result++;
    }

    if (checkRecipe(RECIPE_MUSHROOM_RICE)) {
        result++;
    }

    if (checkRecipe(RECIPE_FRIED_CHAR)) {
        result++;
    }

    if (checkRecipe(RECIPE_GRILLED_TROUT_CHEESE)) {
        result++;
    }

    if (checkRecipe(RECIPE_MUSHROOM_STUFFED_CHAR)) {
        result++;
    }

    if (checkRecipe(RECIPE_STEAMED_CLAM_WITH_WINE)) {
        result++;
    }

    if (checkRecipe(RECIPE_MISO_SOUP_WITH_SPROUTS)) {
        result++;
    }

    if (checkRecipe(RECIPE_SESAME_DANDELION_GREENS)) {
        result++;
    }
    if (checkRecipe(RECIPE_MUSHROOM_SALSA)) {
        result++;
    }

    if (checkRecipe(RECIPE_STRAWBERRY_DOG)) {
        result++;
    }

    if (checkRecipe(RECIPE_WALNUT_CAKE)) {
        result++;
    }

    if (checkRecipe(RECIPE_BREAD_PUDDING)) {
        result++;
    }

    if (checkRecipe(RECIPE_HERB_RICE_CAKE)) {
        result++;
    }

    if (checkRecipe(RECIPE_POTATO_PANCAKE)) {
        result++;
    }
    if (checkRecipe(RECIPE_STRAWBERRY_JAM)) {
        result++;
    }

    if (checkRecipe(RECIPE_STRAWBERRY_CHAMPAGNE)) {
        result++;
    }

    if (checkRecipe(RECIPE_VERYBERRY_WINE)) {
        result++;
    }

    if (checkRecipe(RECIPE_SPICE_TEA)) {
        result++;
    }

    if (checkRecipe(RECIPE_HOT_SPICY_WINE)) {
        result++;
    }

    if (checkRecipe(RECIPE_CINNAMON_MILK_TEA)) {
        result++;
    }

    if (checkRecipe(RECIPE_PICKLED_TURNIPS_AND_CABBAGE)) {
        result++;
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/game/gameStatus", getSumNpcAffection);

s32 getSumNpcAffection(void) {

    u16 result = 0;
    u8 i;

    for (i = 0; i < MAX_NPCS; i++) {
        result += npcAffection[i];
    }

    return result;
    
}

// empty function
void func_800657AC(void) {}

// main loop callback function
// empty function
void func_800657B4(void) {}

// empty function
void func_800657BC(void) {}

// main loop callback function
// empty function
void func_800657C4(void) {}
