#ifndef _GAME_H_
#define _GAME_H_

#include "common.h"

#define MAX_GOLD 999999
#define MAX_LUMBER 999
#define MAX_FODDER 999
#define MAX_ITEM_SHIPPING_VALUE 999
#define MAX_ANIMAL_ITEM_SHIPPED 9999
#define MAX_TOTAL_CROPS_SHIPPED 99999
#define MAX_TOTAL_SHIPPING 999999
#define MAX_FISH_CAUGHT 999
#define MAX_SEEDS 20
#define MAX_CHICKEN_FEED 999
#define MAX_BLUE_MIST_SEEDS 1
#define MAX_FLOWER_SHOP_POINTS 100
#define MAX_BAKERY_CARD_POINTS 100
#define MAX_AFFECTION 255
#define MAX_ALCOHOL_TOLERANCE 255
#define MAX_SICK_DAYS 999

#define TOTAL_GAME_VARIABLES 80

#define MARRIAGE_READY_AFFECTION_THRESHOLD 220

#define EGG_VALUE 50

/* showTextBox, showMessageBox */
#define TEXT_BOX_WITH_AVATAR 0
#define TEXT_BOX_WITHOUT_AVATAR 1

/* gHarvestKing, gHarvestCoinFinder, setHarvestKingName */
#define HARVEST_KING_PLAYER 0
#define HARVEST_KING_HARRIS 1
#define HARVEST_KING_GRAY 2
#define HARVEST_KING_JEFF 3
#define HARVEST_KING_CLIFF 4
#define HARVEST_KING_KAI 5

/* gHouseExtensionSelection */
#define HOUSE_EXTENSION_KITCHEN 0
#define HOUSE_EXTENSION_BATHROOM 1
#define HOUSE_EXTENSION_STAIRS 2
#define HOUSE_EXTENSION_GREENHOUSE 3
#define HOUSE_EXTENSION_LOG_TERRACE 4
#define HOUSE_EXTENSION_BABY_BED 5

typedef struct {
    u16 callbackIndex;
    u16 frameCount;
    u16 delayedFramesCount;
    u8 dialogueMenuIndex;
} MainLoopCallbackInfo;

extern inline int adjustValue(int initial, int value, int max);

void resetDailyBits();
extern bool checkSunnyWeatherForced(u8 season, u8 dayOfMonth, u8 dayOfWeek);
extern u8 getEndOfDayCallbackIndex(void);
extern void setFestivalDailyBits(void);      
void setSpecialDialogues();             
void setLetters();  

extern void setDefaultBabyName(u8 wife);
extern void setWifeNameString(u8 wife);   

extern u8 getBacholeretteWithHighestAffection(u8 affectionLevel);

extern void setHarvestKingName(u8 harvestKing);
extern void setFlowerFestivalGoddess();
extern u8 handleHouseConstruction(u8 houseExtensionIndex);   

extern void handleDailyShipment();   

extern void updateFamilyStates();    
extern void decrementFamilyAndPetAffection();      
extern void clearNPCAlternateLocationDialogueBits();  
extern void showDialogueTextBox(u8 dialogueMenuIndex);   
extern void showTextBox(u16 messageBoxType, u16 textBankIndex, u16 textIndex, u32 flag, u16 flags);
extern void showMessageBox(u16 messageBoxType, u16 dialogueBytecodeAddressesIndex, u16 dialogueIndex, u32 flag, u16 messageBoxFlags);
extern void setLevelLighting(s16 rate, u16 callbackIndex);
extern void handleExitLevel(u16 unused, u16 callbackIndex); 
extern void loadOverlayScreen(u16 delayedFramesCount, u16 callbackFunctionIndex);   
extern void syncDialogueBitsToGameState(); 
extern u8 calculateAnimalDirectionToPlayer(f32 animalX, f32 animalZ, f32 playerX, f32 playerZ);
extern void clearHeldItemsAtEndOfDay(void);
extern bool checkBacheloretteReadyForMarriage(void);
extern void setCowFestivalPlacementString(u8 cowFestivalPlacement);
extern u8 handlePurchaseHouseExtension(u8 houseExtensionIndex);  
extern u16 getTextIndexFromLetterIndex(u8 index);

// main loop callback functions
extern void setMapAudioAndLighting();
extern void levelLoadCallback();
extern void exitLevelCallback();
extern void setOverlayScreenCallbackWithDelay();
extern void handleRotationCallback();
extern void handleDialogueCallback();
extern void messageBoxCallback();
extern void endCutsceneCallback();
extern void loadNamingScreenCallback();
extern void mapLoadCallback();
extern void dialogueMenuCallback();
extern void waitForAudioFinishCallback();
extern void dreamCutscenesCallback();
extern void endOfFestivalDayCallback1();
extern void endOfFestivalDayCallback2();
extern void endOfDayCallback1();
extern void endOfDayCallback2();

extern MainLoopCallbackInfo gameLoopContext;

extern Vec4f D_8016F8A0;
extern Vec4f globalLightingRGBA;

extern u32 gGold;
extern u16 gLumber;

extern u32 dailyShippingBinValue;
extern u32 gTotalCropsShipped;
extern u32 gTotalEggsShipped;
extern u32 gTotalMilkShipped;

extern u32 totalFishCaught;

extern u8 gWife;
extern u8 gWifeConceptionCounter;
extern u8 gWifePregnancyCounter;
extern u8 gBabyAge;

extern u8 gElliGrievingCounter;

extern u8 gHarvestKing;
extern u8 gHarvestCoinFinder;
extern u8 gFlowerFestivalGoddess;
extern u8 gVoteForFlowerFestivalGoddess;

extern u8 babyBirthdaySeason;
extern u8 babyBirthdayDate;

extern u8 houseExtensionConstructionCounter;

// only used by load.c and initialize.c 
extern u16 gTotalGrassTiles;
extern u16 gTotalPinkCatMintFlowersGrowing;

extern u8 spiritFestivalAssistant2;
extern u8 spiritFestivalAssistant1;
extern u8 spiritFestivalAssistant3;  

extern u16 gCutsceneVariable2;

extern u8 gFarmName[6];
extern u8 gWifeName[6];
extern u8 gBabyName[6];
extern u8 gHarvestKingName[6];

extern u8 gHappiness;

extern u8 mariaHarrisNewlywedCounter;
extern u8 mariaHarrisPregnancyCounter;
extern u8 mariaHarrisBabyAge;
extern u8 popuriGrayNewlywedCounter;
extern u8 popuriGrayPregnancyCounter;
extern u8 popuriGrayBabyAge;
extern u8 elliJeffNewlywedCounter;
extern u8 elliJeffPregnancyCounter;
extern u8 elliJeffBabyAge;
extern u8 karenKaiBabyAge;
extern u8 karenKaiNewlywedCounter;
extern u8 karenPregnancyCounter;
extern u8 annCliffBabyAge;
extern u8 annCliffNewlywedCounter;
extern u8 annPregnancyCounter;

extern u8 numberOfSpiritFestivalAssistantsRecruited;
extern u8 spiritFestivalAssistant1;
extern u8 spiritFestivalAssistant2;
extern u8 spiritFestivalAssistant3;  

extern u8 mountainConstructionWorkDays;

extern u8 anniversarySeason;
extern u8 anniversaryDate;

extern u8 gHouseExtensionSelection;

extern Vec4f previousLightingRGBA;

extern u8 gSumGirlsWithHighAffection;
extern u8 gAverageFarmAnimalAffection;

extern u8 D_8017044B;
extern u8 D_80180712;
extern u8 D_801890D8;
extern u8 D_80189A48;
extern u8 D_801C3B64;
extern u8 D_801C4214;

// unused strings
extern u8 gItemUsesString[3];
extern u8 gFlowerShopPointsString[3];
extern u8 gBakeryCardPointsString[3];
extern u8 D_80170268[6];
extern u8 D_801806C8[2];
extern u8 gAffectionStrings[11][3];
extern u8 gPriceString[8];
extern u8 D_801FB5C4[6];
extern u8 gDayNumberString[2];
extern u8 D_801FC156[6];
extern u8 D_80204B3C[6];
extern u8 gFodderQuantityString[3];
extern u8 gMedalBalanceString[4];
extern u8 gCowNameString[6];
extern u8 gLumberQuantityString[3];

static inline void resetGlobalLighting() {

    globalLightingRGBA.r = 0;
    globalLightingRGBA.g = 0;
    globalLightingRGBA.b = 0;
    globalLightingRGBA.a = 0;

    // dialogue icon struct
    previousLightingRGBA.r = 0;
    previousLightingRGBA.g = 0;
    previousLightingRGBA.b = 0;
    previousLightingRGBA.a = 0;

}

#endif