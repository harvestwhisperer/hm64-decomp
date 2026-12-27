#include "common.h"

#include "game/overlayScreens.h"

#include "system/audio.h"
#include "system/controller.h"
#include "system/dialogue.h"
#include "system/entity.h"
#include "system/globalSprites.h"
#include "system/math.h"
#include "system/message.h"
#include "system/numberSprites.h"
#include "system/sprite.h"

#include "game/animals.h"
#include "game/cutscenes.h"
#include "game/game.h"
#include "game/gameAudio.h"
#include "game/gameStatus.h"
#include "game/initialize.h"
#include "game/level.h"
#include "game/transition.h"
#include "game/items.h"
#include "game/gameFile.h"
#include "game/npc.h"
#include "game/player.h"
#include "game/shop.h"
#include "game/time.h"
#include "game/tv.h"

#include "mainLoop.h"

#include "assetIndices/dialogues.h"
#include "assetIndices/maps.h"
#include "assetIndices/sfxs.h"
#include "assetIndices/sprites.h"

#include "buffers/buffers.h"

#include "data/animation/entityAnimationScripts/entityAnimationScripts.h"

#include "ld_symbols.h"

// bss
OverlayScreenTable overlayScreenTable;
u32 raceBettingGold;

u8 calendarStickers[10];
u8 calendarStickerGrid[5][7];
u32 medalBalance;
u8 freezerItemSlots[32];

// shared bss
u8 cabinetItemSlots[32];

// data

f32 pauseScreenToolXPositions[] = {
    PAUSE_GRID_X(0),
    PAUSE_GRID_X(1),
    PAUSE_GRID_X(2),
    PAUSE_GRID_X(3),
};

f32 pauseScreenCurrentToolXPosition = UI_CURRENT_TOOL_X;

f32 pauseScreenToolYPositions[] = {
    UI_ROW_TOP,
    UI_ROW_UPPER
};

f32 pauseScreenCurrentToolYPosition = UI_HELD_ITEM_Y;

f32 pauseScreenBelongingsXPosition[] = {
    PAUSE_GRID_X(0),
    PAUSE_GRID_X(1),
    PAUSE_GRID_X(2),
    PAUSE_GRID_X(3)
};

f32 pauseScreenHeldItemXPosition = UI_HELD_ITEM_X;

f32 pauseScreenBelongingsYPosition[] = {
    UI_ROW_LOWER,
    UI_ROW_BOTTOM
};

f32 pauseScreenHeldItemYPosition = UI_HELD_ITEM_Y;
f32 pauseScreenKeyItemsXPosition[] = {
    KEY_ITEMS_X(0),
    KEY_ITEMS_X(1),
};

f32 pauseScreenKeyItemsYPosition[] = {
    KEY_ITEMS_Y(0),
    KEY_ITEMS_Y(1),
    KEY_ITEMS_Y(2),
    KEY_ITEMS_Y(3),
};

f32 toolboxToolSlotsXPosition[] = {
    STORAGE_GRID_X(0),
    STORAGE_GRID_X(1),
    STORAGE_GRID_X(2),
    STORAGE_GRID_X(3)
};

f32 toolboxToolSlotsYPosition[] = {
    UI_ROW_LOWER,
    UI_ROW_BOTTOM,
};

f32 toolboxPlayerToolSlotsXPosition[] = {
    STORAGE_GRID_X(0),
    STORAGE_GRID_X(1),
    STORAGE_GRID_X(2),
    STORAGE_GRID_X(3),
};

f32 toolboxCurrentToolXPosition = UI_STORAGE_HELD_X;

f32 toolboxPlayerToolSlotsYPosition[] = {
    UI_ROW_TOP,
    UI_ROW_UPPER,
};

f32 toolboxCurrentToolYPosition = UI_HELD_ITEM_Y;

f32 freezerSlotsXCoordinates[] = {
    STORAGE_GRID_X(0),
    STORAGE_GRID_X(1),
    STORAGE_GRID_X(2),
    STORAGE_GRID_X(3),
};

f32 freezerSlotsYCoordinates[] = {
    UI_ROW_TOP,
    UI_ROW_UPPER,
};

f32 freezerBelongingsSlotsXCoordinates[] = {
    STORAGE_GRID_X(0),
    STORAGE_GRID_X(1),
    STORAGE_GRID_X(2),
    STORAGE_GRID_X(3),
};

f32 freezerHeldItemXCoordinate = UI_STORAGE_HELD_X;

f32 freezerBelongingsSlotsYCoordinates[] = {
    UI_ROW_LOWER,
    UI_ROW_BOTTOM,
};

f32 freezerHeldItemYCoordinate = UI_HELD_ITEM_Y;

f32 cabinetSlotsXCoordinates[] = {
    STORAGE_GRID_X(0),
    STORAGE_GRID_X(1),
    STORAGE_GRID_X(2),
    STORAGE_GRID_X(3),
};

f32 cabinetSlotsYCoordinates[] = {
    UI_ROW_TOP,
    UI_ROW_UPPER
};

f32 cabinetBelongingsSlotsXCoordinates[] = {
    STORAGE_GRID_X(0),
    STORAGE_GRID_X(1),
    STORAGE_GRID_X(2),
    STORAGE_GRID_X(3)
};

f32 cabinetHeldItemXCoordinate = UI_STORAGE_HELD_X;

f32 cabinetBelongingsSlotsYCoordinates[] = {
    UI_ROW_LOWER,
    UI_ROW_BOTTOM,
};

f32 cabinetHeldItemYCoordinate = UI_HELD_ITEM_Y;

f32 loadGameScreenCursorHandXPositionsGameSelect[] = {
    LOAD_GAME_CURSOR_X_SELECT,
    LOAD_GAME_CURSOR_X_SELECT,
    LOAD_GAME_CURSOR_X_SELECT,
    LOAD_GAME_CURSOR_X_SELECT,
};

f32 loadGameScreenCursorHandYPositionsGameSelect[] = {
    LOAD_GAME_Y(0),
    LOAD_GAME_Y(1),
    LOAD_GAME_Y(2),
    LOAD_GAME_Y(3)
};

f32 loadGameScreenCursorHandXPositionsActionSelect[] = {
    LOAD_GAME_CURSOR_X_ACTION,
    LOAD_GAME_CURSOR_X_ACTION,
    LOAD_GAME_CURSOR_X_ACTION,
    LOAD_GAME_CURSOR_X_ACTION,
};

f32 loadGameScreenCursorHandYPositionsActionSelect[] = {
    52.0f,
    20.0f,
    -12.0f,
    -92.0f,
};

f32 farmRankingsCursorHandXPositions[5] = {
    FARM_RANK_CURSOR_X,
    FARM_RANK_CURSOR_X,
    FARM_RANK_CURSOR_X,
    FARM_RANK_CURSOR_X,
    FARM_RANK_CURSOR_X,
};

f32 farmRankingsCursorHandYPositions[5] = {
    FARM_RANK_Y(0),
    FARM_RANK_Y(1),
    FARM_RANK_Y(2),
    FARM_RANK_Y(3),
    FARM_RANK_Y(4),
};

f32 houseExtensionCursorHandXPositions[] = {
    HOUSE_EXT_CURSOR_X,
    HOUSE_EXT_CURSOR_X,
    HOUSE_EXT_CURSOR_X,
    HOUSE_EXT_CURSOR_X,
    HOUSE_EXT_CURSOR_X,
    HOUSE_EXT_CURSOR_X,
};

f32 houseExtensionCursorHandYPositions[] = {
    HOUSE_EXT_Y(0),
    HOUSE_EXT_Y(1),
    HOUSE_EXT_Y(2),
    HOUSE_EXT_Y(3),
    HOUSE_EXT_Y(4),
    HOUSE_EXT_Y(5),
};

f32 kitchenPicturePowerNutsXCoordinates[] = {
    POWER_NUT_X(0),
    POWER_NUT_X(1),
    POWER_NUT_X(2),
    POWER_NUT_X(3),
    POWER_NUT_X(4),
    POWER_NUT_X(5),
    POWER_NUT_X(6),
    POWER_NUT_X(7),
    POWER_NUT_X(8),
    POWER_NUT_X(9),
};

f32 kitchenPicturePowerNutsYCoordinates[] = {
    0.0f,
    48.0f,
    16.0f,
    32.0f,
    8.0f,
    56.0f,
    24.0f,
    40.0f,
    -16.0f,
    20.0f,
};

f32 calendarStickersXCoordinates[] = {
    CALENDAR_STICKER_X_LEFT,
    CALENDAR_STICKER_X_RIGHT,
    CALENDAR_STICKER_X_LEFT,
    CALENDAR_STICKER_X_RIGHT,
    CALENDAR_STICKER_X_LEFT,
    CALENDAR_STICKER_X_RIGHT,
    CALENDAR_STICKER_X_LEFT,
    CALENDAR_STICKER_X_RIGHT,
    CALENDAR_STICKER_X_LEFT,
    CALENDAR_STICKER_X_RIGHT,
};

f32 calendarStickersYCoordinates[] = {
    CALENDAR_STICKER_Y(0),
    CALENDAR_STICKER_Y(0),
    CALENDAR_STICKER_Y(1),
    CALENDAR_STICKER_Y(1),
    CALENDAR_STICKER_Y(2),
    CALENDAR_STICKER_Y(2),
    CALENDAR_STICKER_Y(3),
    CALENDAR_STICKER_Y(3),
    CALENDAR_STICKER_Y(4),
    CALENDAR_STICKER_Y(4),
};


volatile u16 toolAnimationIndices[] = {
     0xFFFF,
     0,
     3,
     6,
     9,
     12,
     15,
     16,
     17,
     18,
     19,
     20,
     21,
     22,
     23,
     24,
     25,
     26,
     27,
     28,
     29,
     30,
     31,
     32,
     33,
     34,
     35,
     36,
     37,
     38,
};

volatile u16 keyItemAnimationIndices[] = {
     0xFFFF,
     53,
     114,
     115,
     144,
     145,
     146,
     50,
     147,
     148,
     149,
     150,
     151,
     152,
     153,
     154,
     126,
     127,
     128,
     129,
     32,
     232,
     0,
     0,
};


static u32 powerNutBits[] = {
    FARM_POWER_NUT,
    HARVEST_SPRITES_POWER_NUT,
    FISHING_POWER_NUT,
    KAPPA_POWER_NUT,
    MOUNTAIN_BOULDER_POWER_NUT,
    MINE_POWER_NUT,
    HARVEST_GODDESS_POWER_NUT,
    FLOWER_FESTIVAL_POWER_NUT,
    EGG_FESTIVAL_POWER_NUT,
    BASIL_POWER_NUT,
};

u16 toolDescriptionTextIndices[] = {
    0,
    47,
    48,
    49,
    50,
    51,
    64,
    63,
    65,
    74,
    52,
    54,
    53,
    55,
    56,
    57,
    18,
    58,
    59,
    60,
    62,
    75,
    77,
    82,
    76,
    80,
    78,
    61,
    81,
    66,
};

u16 heldItemDescriptionTextIndices[] = {
    0,
    133,
    132,
    127,
    101,
    102,
    0,
    103,
    104,
    105,
    0,
    0,
    0,
    83,
    85,
    87,
    89,
    91,
    93,
    95,
    96,
    97,
    98,
    99,
    100,
    106,
    107,
    108,
    109,
    110,
    111,
    112,
    134,
    0,
    113,
    115,
    116,
    117,
    118,
    119,
    114,
    120,
    121,
    124,
    123,
    122,
    128,
    130,
    129,
    131,
    126,
    0,
    0,
    0,
    0,
    0,
    0,
    79,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    153,
    153,
    153,
    153,
    153,
    153,
    153,
    153,
    173,
    173,
    173,
    173,
    173,
    173,
    173,
    173,
    174,
    174,
    174,
    174,
    174,
    174,
    174,
    174,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    168,
    168,
    168,
    168,
    168,
    168,
    168,
    168,
    165,
    165,
    165,
    165,
    165,
    165,
    165,
    165,
    164,
    164,
    164,
    164,
    164,
    164,
    164,
    164,
    166,
    166,
    166,
    166,
    166,
    166,
    166,
    166,
    163,
    163,
    163,
    163,
    163,
    163,
    163,
    163,
    167,
    167,
    167,
    167,
    167,
    167,
    167,
    167,
    169,
    169,
    169,
    169,
    169,
    169,
    169,
    169,
    159,
    160,
    158,
    155,
    156,
    161,
    162,
    177,
    177,
    177,
    177,
    177,
    177,
    177,
    177,
    178,
    178,
    178,
    178,
    178,
    178,
    178,
    178,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
};

u16 keyItemDescriptionTextIndices[] = {
    0,
    170,
    135,
    136,
    137,
    138,
    139,
    140,
    141,
    142,
    143,
    144,
    145,
    146,
    147,
    148,
    149,
    150,
    151,
    152,
    172,
    171,
    0,
    0,
    0,
    0,
    0,
    0,
};


// forward declarations
void loadClockSprites(void);
void updateShopBuyAnimation(void);
void initializePauseScreenBackground(void);
void loadPauseScreenSprites(void);
void loadPauseScreenItemSprites(void);
void updatePauseScreenSelectionHighlight(void);
void fadeOutPauseScreenSprites(void);
void fadeInPauseScreenSprites(void);
f32 getPauseScreenItemXCoordinate(u8 screenState, u8 cellIndex);
f32 getPauseScreenItemYCoordinate(u8 screenState, u8 cellIndex);
void resetPauseScreenSpriteColors(void);
void swapPauseScreenItems(void);
void loadToolboxScreenSprites(void);
void loadToolboxToolSprites(void);
void updateToolboxSelectionHighlight(void);
void fadeInToolboxSprites(void);
void fadeOutToolboxSprites(void);
void resetToolboxSpriteColors(void);  
void swapToolboxTools(void);
void loadFreezerScreenSprites(void);
void loadFreezerItemSprites(void);
void updateFreezerSelectionHighlight(void);
void fadeInFreezerSprites(void);
void fadeOutFreezerSprites(void);
f32 getFreezerItemXCoordinate(u8 screenState, u8 cellIndex);                          
f32 getFreezerItemYCoordinate(u8 screenState, u8 cellIndex);
void resetFreezerSpriteColors(void);           
bool isFreezerItemSwappable(void);
void swapFreezerItems(void);
void loadCabinetScreenSprites(void);
void loadCabinetItemSprites(void);
void updateCabinetSelectionHighlight(void);
void fadeInCabinetSprites(void);
void fadeOutCabinetSprites(void);
f32 getCabinetItemXCoordinate(u8 screenState, u8 cellIndex);             
f32 getCabinetItemYCoordinate(u8 screenState, u8 cellIndex);    
void resetCabinetSpriteColors(void);
bool isCabinetItemSwappable(void);
void swapCabinetItems(void);
u8 getToolLevelForAnimation(u8 tool);
void loadHouseExtensionsScreenSprites(void);
void fadeInHouseExtensionsSelectionSprites(void);
void loadEstimateScreenSprites(void);
void fadeInEstimateSprites(void);
void fadeOutEstimateSprites(void);
void loadKitchenPictureScreenSprites(void);
void loadPowerNutTreeSprites(void);
void updatePowerNutCellAnimations(void);

// findPowerNutCellIndex search modes
#define POWER_NUT_FROM_CELL 0
#define POWER_NUT_AFTER_CELL 1
#define POWER_NUT_BEFORE_CELL 2

u8 findPowerNutCellIndex(u8 cellIndex, u8 searchMode);
inline void fadeInKitchenPictureSprites(void);
void fadeOutKitchenPictureSprites(void);
void loadCalendarScreenSprites(void);
void loadCalendarStickers(void);
void loadCalendarDateNumbers(u8 year, u8 season, u8 dayOfMonth);
void fadeInCalendarSprites(void);
void fadeOutCalendarSprites(void);
void loadRecipeBookScreenSprites(void);
void loadRecipeBookLabels(void);
void fadeInRecipeBookSprites(void);
void fadeOutRecipeBookSprites(void);
void loadAlbumScreenSprites(void);
void loadAlbumPhotos(void);
void fadeInAlbumSprites(void);
f32 getToolboxItemXCoordinate(u8 screenState, u8 cellIndex);
f32 getToolboxItemYCoordinate(u8 screenState, u8 cellIndex);
void loadNavigationArrows(void);
void showDownArrow(f32 x, f32 y);
void showUpArrow(f32 x, f32 y);
void showLeftArrow(f32 x, f32 y);      
void showRightArrow(f32 x, f32 y);  
void hideDownArrow(void);
void hideUpArrow(void);
void hideLeftArrow(void);
void hideRightArrow(void);
void loadDialogueArrowSprites(void);
void showDialogueDownArrow(f32 x, f32 y);
void showDialogueUpArrow(f32 x, f32 y);
void hideDialogueDownArrow(void);
void hideDialogueUpArrow(void);
void setItemDescriptionVariable(u8 type, u8 itemOrToolIndex);
void initializeRaceBettingMessageBoxes(void);
void fadeInRaceBettingSprites(void);
void loadRaceResultsScreenSprites(void);
void initializeRaceResultsMessageBoxes(void);
void fadeInRaceResultsSprites(void);
void loadRaceGiftsScreenSprites(void);
void fadeInRaceGiftsSprites(void);
void handleGetDogRacePrize(u8 prize);
void handleGetHorseRacePrize(u8 prize);
void loadLotteryScreenSprites(void);
void fadeInLotterySprites(void);
bool checkAlreadyHaveFlowerShopPrize(u8 prize);
void handleGetFlowerShopPrize(u8 prize);
bool checkAlreadyHaveBakeryPrize(u8 prize);
void handleGetBakeryPrize(u8 prize);
u32 checkRecipe(u16 bitIndex);


//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", closeOverlayScreen);

// close overlay screen
// TODO: seems to be static inline calls (repeated deactivations)
void closeOverlayScreen(void) {

    u8 i, j, k;

    hideDialogueDownArrow();
    
    i = 0;
    
    hideDialogueUpArrow();
    hideDownArrow();
    hideUpArrow();
    hideRightArrow();
    hideLeftArrow();

    deactivateSprite(130);
    deactivateSprite(131);
    deactivateSprite(132);
    deactivateSprite(133);
    deactivateSprite(134);
    deactivateSprite(135);
    deactivateSprite(136);
    deactivateSprite(129);

    resetAnimationState(CURSOR_HAND);

    
    deactivateSprite(CLOCK);
    deactivateSprite(MINUTE_HAND);
    deactivateSprite(HOUR_HAND);
    deactivateSprite(SEASON_NAME);
    deactivateSprite(DAY_OF_WEEK);
    deactivateNumberSprites(0);

    deactivateSprite(MONEY_BACKGROUND);
    deactivateNumberSprites(1);
    
    deactivateSprite(134);
    deactivateSprite(130);
    deactivateSprite(131);
    deactivateSprite(132);
    deactivateSprite(133);

    deactivateSprite(185);
    deactivateSprite(186);
    deactivateSprite(187);
    deactivateSprite(188);
    deactivateSprite(189);
    deactivateSprite(190);

    deactivateSprite(130);
    deactivateSprite(131);
    deactivateSprite(132);
    deactivateSprite(133);
    deactivateSprite(134);
    
    deactivateNumberSprites(0);
    deactivateNumberSprites(2);
    deactivateNumberSprites(3);
    deactivateNumberSprites(4);
    deactivateNumberSprites(5);
    deactivateNumberSprites(6);
    deactivateNumberSprites(2);
    deactivateNumberSprites(3);
    deactivateNumberSprites(4);
    deactivateNumberSprites(5);
    deactivateNumberSprites(6);
    deactivateNumberSprites(7);
    deactivateNumberSprites(8);
    deactivateNumberSprites(9);
    deactivateNumberSprites(10);
    deactivateNumberSprites(11);
    deactivateNumberSprites(12);
    deactivateNumberSprites(13);
    deactivateNumberSprites(14);

    for (i = 0; i < 40; i++) {
        deactivateSprite(163 + i);
    }

    for (j = 0; j < 30; j++) {
        deactivateSprite(143 + j);
    }

    for (k = 0; k < 10; k++) {
        deactivateSprite(173 + k);
    }

}
 
//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadClockSprites);

void loadClockSprites(void) {

    // clock and background
    dmaSprite(CLOCK, (u32)&_timeUITextureSegmentRomStart, (u32)&_timeUITextureSegmentRomEnd, (u32)&_timeUIAssetsIndexSegmentRomStart, (u32)&_timeUIAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_CLOCK_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_CLOCK_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_CLOCK_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_CLOCK_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(CLOCK, 0.0f, 0.0f, 256.0f);
    setBilinearFiltering(CLOCK, TRUE);
    setSpriteColor(CLOCK, 255, 255, 255, 0);
    setSpriteBlendMode(CLOCK, SPRITE_BLEND_ALPHA_MODULATED);

    if (checkLifeEventBit(HAVE_CUTE_CLOCK)) {
        // cow skin background
        startSpriteAnimation(CLOCK, 6, 0);
    } else {
        startSpriteAnimation(CLOCK, 0, 0);
    }

    // minute hand
    dmaSprite(MINUTE_HAND, (u32)&_timeUITextureSegmentRomStart, (u32)&_timeUITextureSegmentRomEnd, (u32)&_timeUIAssetsIndexSegmentRomStart, (u32)&_timeUIAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_CLOCK_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_CLOCK_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_CLOCK_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_CLOCK_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(MINUTE_HAND, -79.0f, 81.0f, 256.0f);
    setSpriteRotation(MINUTE_HAND, 0.0f, 0.0f, (360 - (gMinutes * 6)));
    setBilinearFiltering(MINUTE_HAND, TRUE);
    setSpriteColor(MINUTE_HAND, 255, 255, 255, 0);
    setSpriteBlendMode(MINUTE_HAND, SPRITE_BLEND_ALPHA_MODULATED);
    startSpriteAnimation(MINUTE_HAND, 4, 0);
    
    // hour hand
    dmaSprite(HOUR_HAND, (u32)&_timeUITextureSegmentRomStart, (u32)&_timeUITextureSegmentRomEnd, (u32)&_timeUIAssetsIndexSegmentRomStart, (u32)&_timeUIAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_CLOCK_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_CLOCK_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_CLOCK_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_CLOCK_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(HOUR_HAND, -80.0f, 80.0f, 256.0f);
    setSpriteRotation(HOUR_HAND, 0.0f, 0.0f, ((360 - (gHour * 30)) - (gMinutes * 0.5)));
    setBilinearFiltering(HOUR_HAND, TRUE);
    setSpriteColor(HOUR_HAND, 255, 255, 255, 0);
    setSpriteBlendMode(HOUR_HAND, SPRITE_BLEND_ALPHA_MODULATED);
    startSpriteAnimation(HOUR_HAND, 5, 0);
    
    // season name
    dmaSprite(SEASON_NAME, (u32)&_timeUITextureSegmentRomStart, (u32)&_timeUITextureSegmentRomEnd, (u32)&_timeUIAssetsIndexSegmentRomStart, (u32)&_timeUIAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_CLOCK_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_CLOCK_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_CLOCK_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_CLOCK_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(SEASON_NAME, 0.0f, 0.0f, 256.0f);
    setBilinearFiltering(SEASON_NAME, TRUE);
    setSpriteColor(SEASON_NAME, 255, 255, 255, 0);
    setSpriteBlendMode(SEASON_NAME, SPRITE_BLEND_ALPHA_MODULATED);
    startSpriteAnimation(SEASON_NAME, 1, gSeason - 1);
    
    // day of week
    dmaSprite(DAY_OF_WEEK, (u32)&_timeUITextureSegmentRomStart, (u32)&_timeUITextureSegmentRomEnd, (u32)&_timeUIAssetsIndexSegmentRomStart, (u32)&_timeUIAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_CLOCK_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_CLOCK_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_CLOCK_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_CLOCK_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(DAY_OF_WEEK, 0.0f, 0.0f, 256.0f);
    setBilinearFiltering(DAY_OF_WEEK, TRUE);
    setSpriteColor(DAY_OF_WEEK, 255, 255, 255, 0);
    setSpriteBlendMode(DAY_OF_WEEK, SPRITE_BLEND_ALPHA_MODULATED);
    startSpriteAnimation(DAY_OF_WEEK, 3, gDayOfWeek);
    setNumberSprites(0, 143, (u32)&_timeUITextureSegmentRomStart, (u32)&_timeUITextureSegmentRomEnd, (u32)&_timeUIAssetsIndexSegmentRomStart, (u32)&_timeUIAssetsIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_CLOCK_TEXTURE_BUFFER, (u16*)OVERLAY_SCREEN_CLOCK_PALETTE_BUFFER, (void*)OVERLAY_SCREEN_CLOCK_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_CLOCK_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 2, 0, 0.0f, 0.0f, 256.0f, 8);
    
    dmaNumberSprites(0, (u32)gDayOfMonth, 1, 3);
    setNumberSpritesRGBA(0, 255, 255, 255, 255);
    
}

static inline void fadeInClock() {
    updateSpriteAlpha(CLOCK, 255, 24);
    updateSpriteAlpha(MINUTE_HAND, 255, 24);
    updateSpriteAlpha(HOUR_HAND, 255, 24);
    updateSpriteAlpha(SEASON_NAME, 255, 24);
    updateSpriteAlpha(DAY_OF_WEEK, 255, 24);
    updateSpriteAlpha(MONEY_BACKGROUND, 255, 24);
}

static inline void fadeOutClock() {
    updateSpriteAlpha(CLOCK, 0, 24);
    updateSpriteAlpha(MINUTE_HAND, 0, 24);
    updateSpriteAlpha(HOUR_HAND, 0, 24);
    updateSpriteAlpha(SEASON_NAME, 0, 24);
    updateSpriteAlpha(DAY_OF_WEEK, 0, 24);
    updateSpriteAlpha(MONEY_BACKGROUND, 0, 24);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadMoneySprites);

// unused or inline
void loadMoneySprites(f32 x, f32 y, f32 z, u16 blendMode, u32 gold) {

    // background and "g"
    dmaSprite(MONEY_BACKGROUND, (u32)&_moneyTextureSegmentRomStart, (u32)&_moneyTextureSegmentRomEnd, (u32)&_moneyAssetsIndexSegmentRomStart, (u32)&_moneyAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)GOLD_UI_TEXTURE_BUFFER, NULL, (u16*)GOLD_UI_PALETTE_BUFFER, (AnimationFrameMetadata*)GOLD_UI_ANIMATION_FRAME_METADATA_BUFFER, (u32*)GOLD_UI_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(MONEY_BACKGROUND, x, y, z);
    setBilinearFiltering(MONEY_BACKGROUND, TRUE);
    setSpriteColor(MONEY_BACKGROUND, 255, 255, 255, 0);
    setSpriteBlendMode(MONEY_BACKGROUND, blendMode);
    startSpriteAnimation(MONEY_BACKGROUND, 0, 0);

    setNumberSprites(1, 145, (u32)&_moneyTextureSegmentRomStart, (u32)&_moneyTextureSegmentRomEnd, (u32)&_moneyAssetsIndexSegmentRomStart, (u32)&_moneyAssetsIndexSegmentRomEnd, 
        (u8*)GOLD_UI_TEXTURE_BUFFER, (u16*)GOLD_UI_PALETTE_BUFFER, (AnimationFrameMetadata*)GOLD_UI_ANIMATION_FRAME_METADATA_BUFFER, (u32*)GOLD_UI_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 
        0, 1, 0, 
        x, y, z + 64.0f, 
        10);

    dmaNumberSprites(1, gold, 5, 3);
    setNumberSpritesRGBA(1, 255, 255, 255, 255);

}


/* TV functions */

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadTVCButtonIcons);

void loadTVCButtonIcons(void) {

    dmaSprite(C_BUTTONS_CENTER, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(C_BUTTONS_CENTER, 80.0f, 32.0f, 256.0f);
    setBilinearFiltering(C_BUTTONS_CENTER, TRUE);
    setSpriteColor(C_BUTTONS_CENTER, 255, 255, 255, 255);
    startSpriteAnimation(C_BUTTONS_CENTER, 0, 0);
    
    dmaSprite(C_BUTTON_1, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(C_BUTTON_1, 80.0f, 32.0f, 256.0f);
    setBilinearFiltering(C_BUTTON_1, TRUE);
    setSpriteColor(C_BUTTON_1, 255, 255, 255, 255);
    startSpriteAnimation(C_BUTTON_1, 0, 1);
    
    dmaSprite(C_BUTTON_2, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(C_BUTTON_2, 80.0f, 32.0f, 256.0f);
    setBilinearFiltering(C_BUTTON_2, TRUE);
    setSpriteColor(C_BUTTON_2, 255, 255, 255, 255);
    startSpriteAnimation(C_BUTTON_2, 0, 3);
    
    dmaSprite(C_BUTTON_3, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(C_BUTTON_3, 80.0f, 32.0f, 256.0f);
    setBilinearFiltering(C_BUTTON_3, TRUE);
    setSpriteColor(C_BUTTON_3, 255, 255, 255, 255);
    startSpriteAnimation(C_BUTTON_3, 0, 5);
    
    dmaSprite(C_BUTTON_4, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(C_BUTTON_4, 80.0f, 32.0f, 256.0f);
    setBilinearFiltering(C_BUTTON_4, TRUE);
    setSpriteColor(C_BUTTON_4, 255, 255, 255, 255);
    startSpriteAnimation(C_BUTTON_4, 0, 7);
    
    updateTVCButtonsByChannel();

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", updateTVCButtonsByChannel);

// update C buttons based on channel currently being watched
void updateTVCButtonsByChannel(void) {

    resetAnimationState(C_BUTTON_1);
    resetAnimationState(C_BUTTON_2);
    resetAnimationState(C_BUTTON_3);
    resetAnimationState(C_BUTTON_4);
    
    switch (tvContext.channelIndex) {  

        case WEATHER_CHANNEL:
            startSpriteAnimation(C_BUTTON_1, 0, 2);
            startSpriteAnimation(C_BUTTON_2, 0, 3);
            startSpriteAnimation(C_BUTTON_3, 0, 5);
            startSpriteAnimation(C_BUTTON_4, 0, 7);
            break;
        case NEWS_CHANNEL:
            startSpriteAnimation(C_BUTTON_1, 0, 1);
            startSpriteAnimation(C_BUTTON_2, 0, 4);
            startSpriteAnimation(C_BUTTON_3, 0, 5);
            startSpriteAnimation(C_BUTTON_4, 0, 7);
            break;
        case EDUCATION_CHANNEL:
            startSpriteAnimation(C_BUTTON_1, 0, 1);
            startSpriteAnimation(C_BUTTON_2, 0, 3);
            startSpriteAnimation(C_BUTTON_3, 0, 6);
            startSpriteAnimation(C_BUTTON_4, 0, 7);
            break;
        case STATIC_CHANNEL:
            startSpriteAnimation(C_BUTTON_1, 0, 1);
            startSpriteAnimation(C_BUTTON_2, 0, 3);
            startSpriteAnimation(C_BUTTON_3, 0, 5);
            startSpriteAnimation(C_BUTTON_4, 0, 8);
            break;
        }

}

/* end TV functions */


// set background plus + "g"
static inline void setMoneySprites() {

    u32 gold = gGold;

    dmaSprite(MONEY_BACKGROUND, (u32)&_moneyTextureSegmentRomStart, (u32)&_moneyTextureSegmentRomEnd, (u32)&_moneyAssetsIndexSegmentRomStart, (u32)&_moneyAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)GOLD_UI_TEXTURE_BUFFER, 0, (u16*)GOLD_UI_PALETTE_BUFFER, (u32*)GOLD_UI_ANIMATION_FRAME_METADATA_BUFFER, (u32*)GOLD_UI_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(MONEY_BACKGROUND, 0, 0, 256.0f);
    setBilinearFiltering(MONEY_BACKGROUND, TRUE);
    setSpriteColor(MONEY_BACKGROUND, 255, 255, 255, 0);
    setSpriteBlendMode(MONEY_BACKGROUND, SPRITE_BLEND_ALPHA_MODULATED);
    startSpriteAnimation(MONEY_BACKGROUND, 0, 0);

    setNumberSprites(1, 145, 
        (u32)&_moneyTextureSegmentRomStart, (u32)&_moneyTextureSegmentRomEnd, (u32)&_moneyAssetsIndexSegmentRomStart, (u32)&_moneyAssetsIndexSegmentRomEnd, 
        (u8*)GOLD_UI_TEXTURE_BUFFER, (u16*)GOLD_UI_PALETTE_BUFFER, (AnimationFrameMetadata*)GOLD_UI_ANIMATION_FRAME_METADATA_BUFFER, (u32*)GOLD_UI_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 
        0, 1, 0, 
        0.0f, 0.0f, 320.0f, 
        10
    );
    
    dmaNumberSprites(1, gold, 5, 3);
    setNumberSpritesRGBA(1, 255, 255, 255, 255);

}


/* shop functions */

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadShopIcons);

void loadShopIcons(void) {
    
    u32 gold = gGold;

    setMoneySprites();
    
    setSpriteAlpha(MONEY_BACKGROUND, 255);
    
    // base/neutral player
    dmaSprite(SHOP_YES_ICON, (u32)&_shopIconsTextureSegmentRomStart, (u32)&_shopIconsTextureSegmentRomEnd, (u32)&_shopIconsAssetsIndexSegmentRomStart, (u32)&_shopIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)SHOP_ICONS_TEXTURE_BUFFER, NULL, (u16*)SHOP_ICONS_PALETTE_BUFFER, (AnimationFrameMetadata*)SHOP_ICONS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)SHOP_ICONS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(SHOP_YES_ICON, -96.0f, 64.0f, 256.0f);
    setBilinearFiltering(SHOP_YES_ICON, TRUE);
    setSpriteColor(SHOP_YES_ICON, 255, 255, 255, 255);
    startSpriteAnimation(SHOP_YES_ICON, 0, 0);
    
    // head shaking no
    dmaSprite(SHOP_NO_ICON, (u32)&_shopIconsTextureSegmentRomStart, (u32)&_shopIconsTextureSegmentRomEnd, (u32)&_shopIconsAssetsIndexSegmentRomStart, (u32)&_shopIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)SHOP_ICONS_TEXTURE_BUFFER, NULL, (u16*)SHOP_ICONS_PALETTE_BUFFER, (AnimationFrameMetadata*)SHOP_ICONS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)SHOP_ICONS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(SHOP_NO_ICON, -56.0f, 64.0f, 256.0f);
    setBilinearFiltering(SHOP_NO_ICON, TRUE);
    setSpriteColor(SHOP_NO_ICON, 255, 255, 255, 255);
    startSpriteAnimation(SHOP_NO_ICON, 1, 0);
    
    dmaSprite(SHOP_YES_NO_LABELS, (u32)&_shopIconsTextureSegmentRomStart, (u32)&_shopIconsTextureSegmentRomEnd, (u32)&_shopIconsAssetsIndexSegmentRomStart, (u32)&_shopIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)SHOP_ICONS_TEXTURE_BUFFER, NULL, (u16*)SHOP_ICONS_PALETTE_BUFFER, (AnimationFrameMetadata*)SHOP_ICONS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)SHOP_ICONS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setBilinearFiltering(SHOP_YES_NO_LABELS, TRUE);
    setSpriteColor(SHOP_YES_NO_LABELS, 255, 255, 255, 255);
    
    // quantity arrows
    dmaSprite(SHOP_QUANTITY_UP_ARROW, (u32)&_shopIconsTextureSegmentRomStart, (u32)&_shopIconsTextureSegmentRomEnd, (u32)&_shopIconsAssetsIndexSegmentRomStart, (u32)&_shopIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)SHOP_ICONS_TEXTURE_BUFFER, NULL, (u16*)SHOP_ICONS_PALETTE_BUFFER, (AnimationFrameMetadata*)SHOP_ICONS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)SHOP_ICONS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(SHOP_QUANTITY_UP_ARROW, -12.0f, 13.0f, 256.0f);
    setBilinearFiltering(SHOP_QUANTITY_UP_ARROW, TRUE);
    setSpriteColor(SHOP_QUANTITY_UP_ARROW, 255, 255, 255, 255);
    
    dmaSprite(SHOP_QUANTITY_DOWN_ARROW, (u32)&_shopIconsTextureSegmentRomStart, (u32)&_shopIconsTextureSegmentRomEnd, (u32)&_shopIconsAssetsIndexSegmentRomStart, (u32)&_shopIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)SHOP_ICONS_TEXTURE_BUFFER, NULL, (u16*)SHOP_ICONS_PALETTE_BUFFER, (AnimationFrameMetadata*)SHOP_ICONS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)SHOP_ICONS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(SHOP_QUANTITY_DOWN_ARROW, -12.0f, 13.0f, 256.0f);
    setBilinearFiltering(SHOP_QUANTITY_DOWN_ARROW, TRUE);
    setSpriteColor(SHOP_QUANTITY_DOWN_ARROW, 255, 255, 255, 255);
    
    // background
    dmaSprite(SHOP_QUANTITY_BACKGROUND, (u32)&_shopIconsTextureSegmentRomStart, (u32)&_shopIconsTextureSegmentRomEnd, (u32)&_shopIconsAssetsIndexSegmentRomStart, (u32)&_shopIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)SHOP_ICONS_TEXTURE_BUFFER, NULL, (u16*)SHOP_ICONS_PALETTE_BUFFER, (AnimationFrameMetadata*)SHOP_ICONS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)SHOP_ICONS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(SHOP_QUANTITY_BACKGROUND, -16.0f, 11.0f, 224.0f);
    setBilinearFiltering(SHOP_QUANTITY_BACKGROUND, TRUE);
    setSpriteColor(SHOP_QUANTITY_BACKGROUND, 255, 255, 255, 255);

    updateShopBuyAnimation();
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", updateShopBuyAnimation);

void updateShopBuyAnimation(void) {

    if (!shopContext.buySelected) {
        resetAnimationState(SHOP_YES_ICON);
        resetAnimationState(SHOP_NO_ICON);
        resetAnimationState(SHOP_YES_NO_LABELS);
        setSpriteViewSpacePosition(SHOP_YES_NO_LABELS, -96.0f, 64.0f, 256.0f);
        startSpriteAnimation(SHOP_YES_ICON, 7, SPRITE_ANIMATION_MODE_LOOP);
        startSpriteAnimation(SHOP_NO_ICON, 1, 0);
        startSpriteAnimation(SHOP_YES_NO_LABELS, 5, 0);
    } else {
        resetAnimationState(SHOP_YES_ICON);
        resetAnimationState(SHOP_NO_ICON);
        resetAnimationState(SHOP_YES_NO_LABELS);
        setSpriteViewSpacePosition(SHOP_YES_NO_LABELS, -56.0f, 64.0f, 256.0f);
        startSpriteAnimation(SHOP_YES_ICON, 0, 0);
        startSpriteAnimation(SHOP_NO_ICON, 8, SPRITE_ANIMATION_MODE_LOOP);
        startSpriteAnimation(SHOP_YES_NO_LABELS, 6, 0);
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", updateShopQuantityArrows);

void updateShopQuantityArrows(u8 maxQuantity) {
    
    // background
    startSpriteAnimation(SHOP_QUANTITY_BACKGROUND, 9, SPRITE_ANIMATION_MODE_LOOP);
    
    if (shopContext.quantity != 0 && shopContext.quantity < maxQuantity) {
        startSpriteAnimation(SHOP_QUANTITY_UP_ARROW, 3, 0);
    } else {
        resetAnimationState(SHOP_QUANTITY_UP_ARROW);
    }
    
    if (shopContext.quantity >= 2 && maxQuantity >= shopContext.quantity) {
        startSpriteAnimation(SHOP_QUANTITY_DOWN_ARROW, 4, 0);
    } else {
        resetAnimationState(SHOP_QUANTITY_DOWN_ARROW);
    }
    
}

/* end shop functions */


/* load game/select game functions */

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadDiarySelectScreen);

void loadDiarySelectScreen(void) {

    dmaSprite(CHECKERBOARD_BACKGROUND, (u32)&_checkerboardBackgroundTextureSegmentRomStart, (u32)&_checkerboardBackgroundTextureSegmentRomEnd, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomStart, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_BACKGROUND_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_BACKGROUND_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(CHECKERBOARD_BACKGROUND, 0.0f, 0.0f, 0.0f);
    setSpriteScale(CHECKERBOARD_BACKGROUND, 2.0f, 2.0f, 1.0f);
    setBilinearFiltering(CHECKERBOARD_BACKGROUND, TRUE);
    setSpriteColor(CHECKERBOARD_BACKGROUND, 0, 0, 0, 0);
    startSpriteAnimation(CHECKERBOARD_BACKGROUND, 0, 0);
    
    if (loadGameScreenContext.showControllerPakScreen == FALSE) {
        
        // select a diary
        dmaSprite(SELECT_A_DIARY, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(SELECT_A_DIARY, 0.0f, 0.0f, 8.0f);
        setSpriteColor(SELECT_A_DIARY, 0, 0, 0, 0);
        setSpriteBlendMode(SELECT_A_DIARY, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(SELECT_A_DIARY, TRUE);
        startSpriteAnimation(SELECT_A_DIARY, 0, 0);
        
        // DELETE button
        dmaSprite(DELETE_BUTTON, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(DELETE_BUTTON, 0.0f, 0.0f, 8.0f);
        setSpriteColor(DELETE_BUTTON, 0, 0, 0, 0);
        setSpriteBlendMode(DELETE_BUTTON, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(DELETE_BUTTON, TRUE);
        startSpriteAnimation(DELETE_BUTTON, 3, 0);
        
        // MOVE button
        dmaSprite(MOVE_BUTTON, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(MOVE_BUTTON, 0.0f, 0.0f, 8.0f);
        setSpriteColor(MOVE_BUTTON, 0, 0, 0, 0);
        setSpriteBlendMode(MOVE_BUTTON, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(MOVE_BUTTON, TRUE);
        startSpriteAnimation(MOVE_BUTTON, 1, 0);

#ifdef _JP
        dmaSprite(FARM_RANKING_BUTTON, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(FARM_RANKING_BUTTON, 0.0f, 0.0f, 8.0f);
        setSpriteColor(FARM_RANKING_BUTTON, 0, 0, 0, 0);
        setSpriteBlendMode(FARM_RANKING_BUTTON, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(FARM_RANKING_BUTTON, TRUE);
        startSpriteAnimation(FARM_RANKING_BUTTON, 6, 0);
#endif
        
        // diary book 1
        dmaSprite(DIARY_1_ICON, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(DIARY_1_ICON, 0.0f, 0.0f, 8.0f);
        setSpriteColor(DIARY_1_ICON, 0, 0, 0, 0);
        setSpriteBlendMode(DIARY_1_ICON, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(DIARY_1_ICON, TRUE);
        setSpritePaletteIndex(DIARY_1_ICON, 2);
        startSpriteAnimation(DIARY_1_ICON, 4, 0);
        
        // diary book
        dmaSprite(DIARY_2_ICON, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(DIARY_2_ICON, 0.0f, -44.0f, 8.0f);
        setSpriteColor(DIARY_2_ICON, 0, 0, 0, 0);
        setSpriteBlendMode(DIARY_2_ICON, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(DIARY_2_ICON, TRUE);
        setSpritePaletteIndex(DIARY_2_ICON, 3);
        startSpriteAnimation(DIARY_2_ICON, 4, 0);
        
        // diary book
        dmaSprite(DIARY_3_ICON, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(DIARY_3_ICON, 0.0f, -88.0f, 8.0f);
        setSpriteColor(DIARY_3_ICON, 0, 0, 0, 0);
        setSpriteBlendMode(DIARY_3_ICON, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(DIARY_3_ICON, TRUE);
        setSpritePaletteIndex(DIARY_3_ICON, 4);
        startSpriteAnimation(DIARY_3_ICON, 4, 0);
        
        // diary book
        dmaSprite(DIARY_4_ICON, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(DIARY_4_ICON, 0.0f, -132.0f, 8.0f);
        setSpriteColor(DIARY_4_ICON, 0, 0, 0, 0);
        setSpriteBlendMode(DIARY_4_ICON, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(DIARY_4_ICON, TRUE);
        setSpritePaletteIndex(DIARY_4_ICON, 5);
        startSpriteAnimation(DIARY_4_ICON, 4, 0);
        
        // numbers
        dmaSprite(DIARY_1_NUMBER, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(DIARY_1_NUMBER, 0.0f, 0.0f, 16.0f);
        setSpriteColor(DIARY_1_NUMBER, 0, 0, 0, 0);
        setSpriteBlendMode(DIARY_1_NUMBER, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(DIARY_1_NUMBER, TRUE);
        startSpriteAnimation(DIARY_1_NUMBER, 5, 0);
        
        // numbers
        dmaSprite(DIARY_2_NUMBER, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(DIARY_2_NUMBER, 0.0f, 0.0f, 16.0f);
        setSpriteColor(DIARY_2_NUMBER, 0, 0, 0, 0);
        setSpriteBlendMode(DIARY_2_NUMBER, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(DIARY_2_NUMBER, TRUE);
        startSpriteAnimation(DIARY_2_NUMBER, 5, 2);
        
        // numbers
        dmaSprite(DIARY_3_NUMBER, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(DIARY_3_NUMBER, 0.0f, 0.0f, 16.0f);
        setSpriteColor(DIARY_3_NUMBER, 0, 0, 0, 0);
        setSpriteBlendMode(DIARY_3_NUMBER, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(DIARY_3_NUMBER, TRUE);
        startSpriteAnimation(DIARY_3_NUMBER, 5, 4);

        // numbers
        dmaSprite(DIARY_4_NUMBER, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(DIARY_4_NUMBER, 0.0f, 0.0f, 16.0f);
        setSpriteColor(DIARY_4_NUMBER, 0, 0, 0, 0);
        setSpriteBlendMode(DIARY_4_NUMBER, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(DIARY_4_NUMBER, TRUE);
        startSpriteAnimation(DIARY_4_NUMBER, 5, 6);

        // row background
        dmaSprite(DIARY_1_ROW_BACKGROUND, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(DIARY_1_ROW_BACKGROUND, 0.0f, 0.0f, 4.0f);
        setSpriteColor(DIARY_1_ROW_BACKGROUND, 0, 0, 0, 0);
        setSpriteBlendMode(DIARY_1_ROW_BACKGROUND, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(DIARY_1_ROW_BACKGROUND, TRUE);
        setSpritePaletteIndex(DIARY_1_ROW_BACKGROUND, 1);
        startSpriteAnimation(DIARY_1_ROW_BACKGROUND, 2, 0);
        
        // row background
        dmaSprite(DIARY_2_ROW_BACKGROUND, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(DIARY_2_ROW_BACKGROUND, 0.0f, -44.0f, 4.0f);
        setSpriteColor(DIARY_2_ROW_BACKGROUND, 0, 0, 0, 0);
        setSpriteBlendMode(DIARY_2_ROW_BACKGROUND, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(DIARY_2_ROW_BACKGROUND, TRUE);
        setSpritePaletteIndex(DIARY_2_ROW_BACKGROUND, 1);
        startSpriteAnimation(DIARY_2_ROW_BACKGROUND, 2, 0);
        
        // row background
        dmaSprite(DIARY_3_ROW_BACKGROUND, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(DIARY_3_ROW_BACKGROUND, 0.0f, -88.0f, 4.0f);
        setSpriteColor(DIARY_3_ROW_BACKGROUND, 0, 0, 0, 0);
        setSpriteBlendMode(DIARY_3_ROW_BACKGROUND, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(DIARY_3_ROW_BACKGROUND, TRUE);
        setSpritePaletteIndex(DIARY_3_ROW_BACKGROUND, 1);
        startSpriteAnimation(DIARY_3_ROW_BACKGROUND, 2, 0);
        
        // row background
        dmaSprite(DIARY_4_ROW_BACKGROUND, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(DIARY_4_ROW_BACKGROUND, 0.0f, -132.0f, 4.0f);
        setSpriteColor(DIARY_4_ROW_BACKGROUND, 0, 0, 0, 0);
        setSpriteBlendMode(DIARY_4_ROW_BACKGROUND, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(DIARY_4_ROW_BACKGROUND, TRUE);
        setSpritePaletteIndex(DIARY_4_ROW_BACKGROUND, 1);
        startSpriteAnimation(DIARY_4_ROW_BACKGROUND, 2, 0);
        
        dmaSprite(CURSOR_HAND, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(CURSOR_HAND, 0.0f, 0.0f, 32.0f);
        setBilinearFiltering(CURSOR_HAND, TRUE);
        setSpriteColor(CURSOR_HAND, 255, 255, 255, 255);
        setSpriteBlendMode(CURSOR_HAND, SPRITE_BLEND_ALPHA_DECAL);
        
        dmaSprite(SECOND_CURSOR_HAND, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(SECOND_CURSOR_HAND, 0.0f, 0.0f, 32.0f);
        setBilinearFiltering(SECOND_CURSOR_HAND, TRUE);
        setSpriteColor(SECOND_CURSOR_HAND, 255, 255, 255, 128);
        setSpriteBlendMode(SECOND_CURSOR_HAND, SPRITE_BLEND_ALPHA_MODULATED);

        dmaSprite(172, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(172, 0.0f, 0.0f, 32.0f);
        setBilinearFiltering(172, TRUE);
        setSpriteColor(172, 255, 255, 255, 255);
        setSpriteBlendMode(172, SPRITE_BLEND_ALPHA_DECAL);
        
        loadNavigationArrows();
        
    } else {
        
        // "data" book icon
        dmaSprite(CONTROLLER_PAK_LABEL, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(CONTROLLER_PAK_LABEL, 0.0f, 0.0f, 8.0f);
        setSpriteColor(CONTROLLER_PAK_LABEL, 0, 0, 0, 0);
        setSpriteBlendMode(CONTROLLER_PAK_LABEL, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(CONTROLLER_PAK_LABEL, TRUE);
        startSpriteAnimation(CONTROLLER_PAK_LABEL, 7, 0);
        
        // DELETE button
        dmaSprite(DELETE_BUTTON, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(DELETE_BUTTON, 0.0f, 0.0f, 8.0f);
        setSpriteColor(DELETE_BUTTON, 0, 0, 0, 0);
        setSpriteBlendMode(DELETE_BUTTON, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(DELETE_BUTTON, TRUE);
        startSpriteAnimation(DELETE_BUTTON, 3, 0);
        
        // MOVE button
        dmaSprite(MOVE_BUTTON, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(MOVE_BUTTON, 0.0f, 0.0f, 8.0f);
        setSpriteColor(MOVE_BUTTON, 0, 0, 0, 0);
        setSpriteBlendMode(MOVE_BUTTON, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(MOVE_BUTTON, TRUE);
        startSpriteAnimation(MOVE_BUTTON, 1, 0);

#ifdef _JP
        dmaSprite(FARM_RANKING_BUTTON, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(FARM_RANKING_BUTTON, 0.0f, 0.0f, 8.0f);
        setSpriteColor(FARM_RANKING_BUTTON, 0, 0, 0, 0);
        setSpriteBlendMode(FARM_RANKING_BUTTON, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(FARM_RANKING_BUTTON, TRUE);
        startSpriteAnimation(FARM_RANKING_BUTTON, 6, 0);
#endif
        
        // data book icons

        dmaSprite(DIARY_1_ICON, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(DIARY_1_ICON, 0.0f, 0.0f, 8.0f);
        setSpriteColor(DIARY_1_ICON, 0, 0, 0, 0);
        setSpriteBlendMode(DIARY_1_ICON, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(DIARY_1_ICON, TRUE);
        setSpritePaletteIndex(DIARY_1_ICON, 2);
        startSpriteAnimation(DIARY_1_ICON, 8, 0);
        
        dmaSprite(DIARY_2_ICON, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(DIARY_2_ICON, 0.0f, -44.0f, 8.0f);
        setSpriteColor(DIARY_2_ICON, 0, 0, 0, 0);
        setSpriteBlendMode(DIARY_2_ICON, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(DIARY_2_ICON, TRUE);
        setSpritePaletteIndex(DIARY_2_ICON, 3);
        startSpriteAnimation(DIARY_2_ICON, 8, 0);
        
        // numbers

        dmaSprite(DIARY_1_NUMBER, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(DIARY_1_NUMBER, 0.0f, 0.0f, 16.0f);
        setSpriteColor(DIARY_1_NUMBER, 0, 0, 0, 0);
        setSpriteBlendMode(DIARY_1_NUMBER, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(DIARY_1_NUMBER, TRUE);
        startSpriteAnimation(DIARY_1_NUMBER, 5, 0);
        
        dmaSprite(DIARY_2_NUMBER, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(DIARY_2_NUMBER, 0.0f, 0.0f, 16.0f);
        setSpriteColor(DIARY_2_NUMBER, 0, 0, 0, 0);
        setSpriteBlendMode(DIARY_2_NUMBER, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(DIARY_2_NUMBER, TRUE);
        startSpriteAnimation(DIARY_2_NUMBER, 5, 2);
        
        // extra rows for game pak
        dmaSprite(DIARY_1_ROW_BACKGROUND, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(DIARY_1_ROW_BACKGROUND, 0.0f, 0.0f, 4.0f);
        setSpriteColor(DIARY_1_ROW_BACKGROUND, 0, 0, 0, 0);
        setSpriteBlendMode(DIARY_1_ROW_BACKGROUND, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(DIARY_1_ROW_BACKGROUND, TRUE);
        setSpritePaletteIndex(DIARY_1_ROW_BACKGROUND, 1);
        startSpriteAnimation(DIARY_1_ROW_BACKGROUND, 2, 0);
        
        dmaSprite(DIARY_2_ROW_BACKGROUND, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(DIARY_2_ROW_BACKGROUND, 0.0f, -44.0f, 4.0f);
        setSpriteColor(DIARY_2_ROW_BACKGROUND, 0, 0, 0, 0);
        setSpriteBlendMode(DIARY_2_ROW_BACKGROUND, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(DIARY_2_ROW_BACKGROUND, TRUE);
        setSpritePaletteIndex(DIARY_2_ROW_BACKGROUND, 1);
        startSpriteAnimation(DIARY_2_ROW_BACKGROUND, 2, 0);
        
        // "game will not start" message
        dmaSprite(CONTROLLER_PAK_NOTICE, (u32)&_loadGameScreenTextureSegmentRomStart, (u32)&_loadGameScreenTextureSegmentRomEnd, (u32)&_loadGameScreenAssetsIndexSegmentRomStart, (u32)&_loadGameScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(CONTROLLER_PAK_NOTICE, 0.0f, 0.0f, 8.0f);
        setSpriteColor(CONTROLLER_PAK_NOTICE, 0, 0, 0, 0);
        setSpriteBlendMode(CONTROLLER_PAK_NOTICE, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(CONTROLLER_PAK_NOTICE, TRUE);
        startSpriteAnimation(CONTROLLER_PAK_NOTICE, 9, 0);
        
        dmaSprite(CURSOR_HAND, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(CURSOR_HAND, 0.0f, 0.0f, 32.0f);
        setBilinearFiltering(CURSOR_HAND, TRUE);
        setSpriteColor(CURSOR_HAND, 255, 255, 255, 255);
        setSpriteBlendMode(CURSOR_HAND, SPRITE_BLEND_ALPHA_DECAL);
        
        dmaSprite(SECOND_CURSOR_HAND, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(SECOND_CURSOR_HAND, 0.0f, 0.0f, 32.0f);
        setBilinearFiltering(SECOND_CURSOR_HAND, TRUE);
        setSpriteColor(SECOND_CURSOR_HAND, 255, 255, 255, 128);
        setSpriteBlendMode(SECOND_CURSOR_HAND, SPRITE_BLEND_ALPHA_MODULATED);

        dmaSprite(172, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(172, 0.0f, 0.0f, 32.0f);
        setBilinearFiltering(172, TRUE);
        setSpriteColor(172, 255, 255, 255, 255);
        setSpriteBlendMode(172, SPRITE_BLEND_ALPHA_DECAL);
        
        loadNavigationArrows();
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeInLoadGameScreen);

void fadeInLoadGameScreen(void) {
    updateSpriteRGBA(CHECKERBOARD_BACKGROUND, 255, 255, 255, 255, 24);
    updateSpriteRGBA(SELECT_A_DIARY, 255, 255, 255, 255, 24);
    updateSpriteRGBA(DELETE_BUTTON, 255, 255, 255, 255, 24);
    updateSpriteRGBA(MOVE_BUTTON, 255, 255, 255, 255, 24);
    updateSpriteRGBA(DIARY_1_ICON, 255, 255, 255, 255, 24);
    updateSpriteRGBA(DIARY_2_ICON, 255, 255, 255, 255, 24);
    updateSpriteRGBA(DIARY_3_ICON, 255, 255, 255, 255, 24);
    updateSpriteRGBA(DIARY_4_ICON, 255, 255, 255, 255, 24);
    updateSpriteRGBA(DIARY_1_NUMBER, 255, 255, 255, 255, 24);
    updateSpriteRGBA(DIARY_2_NUMBER, 255, 255, 255, 255, 24);
    updateSpriteRGBA(DIARY_3_NUMBER, 255, 255, 255, 255, 24);
    updateSpriteRGBA(DIARY_4_NUMBER, 255, 255, 255, 255, 24);
    updateSpriteRGBA(DIARY_1_ROW_BACKGROUND, 255, 255, 255, 255, 24);
    updateSpriteRGBA(DIARY_2_ROW_BACKGROUND, 255, 255, 255, 255, 24);
    updateSpriteRGBA(DIARY_3_ROW_BACKGROUND, 255, 255, 255, 255, 24);
    updateSpriteRGBA(DIARY_4_ROW_BACKGROUND, 255, 255, 255, 255, 24);
    updateSpriteRGBA(CONTROLLER_PAK_NOTICE, 255, 255, 255, 255, 24);
    updateSpriteRGBA(FARM_RANKING_BUTTON, 255, 255, 255, 255, 24);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", setLoadGameScreenFullAlpha);

void setLoadGameScreenFullAlpha(void) {
    setSpriteColor(CHECKERBOARD_BACKGROUND, 255, 255, 255, 255);
    setSpriteColor(SELECT_A_DIARY, 255, 255, 255, 255);
    setSpriteColor(DELETE_BUTTON, 255, 255, 255, 255);
    setSpriteColor(MOVE_BUTTON, 255, 255, 255, 255);
    setSpriteColor(DIARY_1_ICON, 255, 255, 255, 255);
    setSpriteColor(DIARY_2_ICON, 255, 255, 255, 255);
    setSpriteColor(DIARY_3_ICON, 255, 255, 255, 255);
    setSpriteColor(DIARY_4_ICON, 255, 255, 255, 255);
    setSpriteColor(DIARY_1_NUMBER, 255, 255, 255, 255);
    setSpriteColor(DIARY_2_NUMBER, 255, 255, 255, 255);
    setSpriteColor(DIARY_3_NUMBER, 255, 255, 255, 255);
    setSpriteColor(DIARY_4_NUMBER, 255, 255, 255, 255);
    setSpriteColor(DIARY_1_ROW_BACKGROUND, 255, 255, 255, 255);
    setSpriteColor(DIARY_2_ROW_BACKGROUND, 255, 255, 255, 255);
    setSpriteColor(DIARY_3_ROW_BACKGROUND, 255, 255, 255, 255);
    setSpriteColor(DIARY_4_ROW_BACKGROUND, 255, 255, 255, 255);
    setSpriteColor(CONTROLLER_PAK_NOTICE, 255, 255, 255, 255);
    setSpriteColor(FARM_RANKING_BUTTON, 255, 255, 255, 255);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeOutLoadGameScreen);

void fadeOutLoadGameScreen(void) {
    updateSpriteRGBA(CHECKERBOARD_BACKGROUND, 0, 0, 0, 0, 24);
    updateSpriteRGBA(SELECT_A_DIARY, 0, 0, 0, 0, 24);
    updateSpriteRGBA(DELETE_BUTTON, 0, 0, 0, 0, 24);
    updateSpriteRGBA(MOVE_BUTTON, 0, 0, 0, 0, 24);
    updateSpriteRGBA(DIARY_1_ICON, 0, 0, 0, 0, 24);
    updateSpriteRGBA(DIARY_2_ICON, 0, 0, 0, 0, 24);
    updateSpriteRGBA(DIARY_3_ICON, 0, 0, 0, 0, 24);
    updateSpriteRGBA(DIARY_4_ICON, 0, 0, 0, 0, 24);
    updateSpriteRGBA(DIARY_1_NUMBER, 0, 0, 0, 0, 24);
    updateSpriteRGBA(DIARY_2_NUMBER, 0, 0, 0, 0, 24);
    updateSpriteRGBA(DIARY_3_NUMBER, 0, 0, 0, 0, 24);
    updateSpriteRGBA(DIARY_4_NUMBER, 0, 0, 0, 0, 24);
    updateSpriteRGBA(DIARY_1_ROW_BACKGROUND, 0, 0, 0, 0, 24);
    updateSpriteRGBA(DIARY_2_ROW_BACKGROUND, 0, 0, 0, 0, 24);
    updateSpriteRGBA(DIARY_3_ROW_BACKGROUND, 0, 0, 0, 0, 24);
    updateSpriteRGBA(DIARY_4_ROW_BACKGROUND, 0, 0, 0, 0, 24);
    updateSpriteRGBA(CONTROLLER_PAK_NOTICE, 0, 0, 0, 0, 24);
    updateSpriteRGBA(FARM_RANKING_BUTTON, 0, 0, 0, 0, 24);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", setDiaryCursorPosition);

void setDiaryCursorPosition(u8 cursorIndex, u8 diaryHighlighted, u8 actionColumnHighlighted) {

    switch (cursorIndex) {

        case 0:
            if (diaryHighlighted != 0xFF) {
                setSpriteViewSpacePosition(CURSOR_HAND, loadGameScreenCursorHandXPositionsGameSelect[diaryHighlighted], loadGameScreenCursorHandYPositionsGameSelect[diaryHighlighted], 32.0f);
            }

            if (actionColumnHighlighted != 0xFF) {
                setSpriteViewSpacePosition(CURSOR_HAND, loadGameScreenCursorHandXPositionsActionSelect[actionColumnHighlighted], loadGameScreenCursorHandYPositionsActionSelect[actionColumnHighlighted], 32.0f);
            }
            
            startSpriteAnimation(CURSOR_HAND, 3, 0);

            break;

        case 1:
            if (diaryHighlighted != 0xFF) {
                setSpriteViewSpacePosition(SECOND_CURSOR_HAND, loadGameScreenCursorHandXPositionsGameSelect[diaryHighlighted], loadGameScreenCursorHandYPositionsGameSelect[diaryHighlighted], 32.0f);
            }

            if (actionColumnHighlighted != 0xFF) {
                setSpriteViewSpacePosition(SECOND_CURSOR_HAND, actionColumnHighlighted, actionColumnHighlighted, 32.0f);
            }
            
            startSpriteAnimation(SECOND_CURSOR_HAND, 3, 0);

            break;

        }

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", updateDiaryHighlighted);

void updateDiaryHighlighted(u8 diaryHighlighted, u8 actionColumnHighlighted, bool highlighted) {

    if (loadGameScreenContext.showControllerPakScreen == FALSE) {

        if (diaryHighlighted != 0xFF) {

            resetAnimationState(DIARY_1_ICON + diaryHighlighted);
            resetAnimationState(DIARY_1_NUMBER + diaryHighlighted);

            if (highlighted) {

                startSpriteAnimation(DIARY_1_ICON + diaryHighlighted, 4, 1);
                setSpritePaletteIndex(DIARY_1_ROW_BACKGROUND + diaryHighlighted, 0);

                switch (diaryHighlighted) {

                    case 0:
                        startSpriteAnimation(DIARY_1_NUMBER, 5, 1);
                        break;
                    case 1:
                        startSpriteAnimation(DIARY_2_NUMBER, 5, 3);
                        break;
                    case 2:
                        startSpriteAnimation(DIARY_3_NUMBER, 5, 5);
                        break;
                    case 3:
                        startSpriteAnimation(DIARY_4_NUMBER, 5, 7);
                        break;
                    
                }
                
            } else {

                startSpriteAnimation(DIARY_1_ICON + diaryHighlighted, 4, 0);
                setSpritePaletteIndex(DIARY_1_ROW_BACKGROUND + diaryHighlighted, 1);

                switch (diaryHighlighted) {

                    case 0:
                        startSpriteAnimation(DIARY_1_NUMBER, 5, 0);
                        break;
                    case 1:
                        startSpriteAnimation(DIARY_2_NUMBER, 5, 2);
                        break;
                    case 2:
                        startSpriteAnimation(DIARY_3_NUMBER, 5, 4);
                        break;
                    case 3:
                        startSpriteAnimation(DIARY_4_NUMBER, 5, 6);
                        break;
                    
                }
                
            }
            
        }

        if (loadGameScreenContext.controllerPakEnabled) {
            showDownArrow(64.0f, -108.0f);
        } else {
            hideDownArrow();
        }
        
    } else {

        if (diaryHighlighted != 0xFF)  {

            resetAnimationState(DIARY_1_ICON + diaryHighlighted);
            resetAnimationState(DIARY_1_NUMBER + diaryHighlighted);

            if (highlighted) {
                
                startSpriteAnimation(DIARY_1_ICON + diaryHighlighted, 8, 1);
                setSpritePaletteIndex(DIARY_1_ROW_BACKGROUND + diaryHighlighted, 0);

                switch (diaryHighlighted) {

                    case 0:
                        startSpriteAnimation(DIARY_1_NUMBER, 5, 1);
                        break;
                    case 1:
                        startSpriteAnimation(DIARY_2_NUMBER, 5, 3);
                        break;
                    
                }
                
            } else {

                startSpriteAnimation(DIARY_1_ICON + diaryHighlighted, 8, 0);
                setSpritePaletteIndex(DIARY_1_ROW_BACKGROUND + diaryHighlighted, 1);

                switch (diaryHighlighted) {

                    case 0:
                        startSpriteAnimation(DIARY_1_NUMBER, 5, 0);
                        break;
                    case 1:
                        startSpriteAnimation(DIARY_2_NUMBER, 5, 2);
                        break;
                    
                }
                
            }

        }
        
        if (loadGameScreenContext.controllerPakEnabled) {
            showUpArrow(64.0f, 80.0f);
        } else {
            hideUpArrow();
        }

    }
    
    if (actionColumnHighlighted != 0xFF) {

        if (highlighted) {

            switch (actionColumnHighlighted) {
                
                case 0:
                    resetAnimationState(DELETE_BUTTON);
                    startSpriteAnimation(DELETE_BUTTON, 3, 1);
                    break;

                case 1:
                    resetAnimationState(MOVE_BUTTON);
                    startSpriteAnimation(MOVE_BUTTON, 1, 1);
                    break;

                case 2:
                    resetAnimationState(FARM_RANKING_BUTTON);
                    startSpriteAnimation(FARM_RANKING_BUTTON, 6, 1);
                    break;

            }
            
        } else {

            switch (actionColumnHighlighted) {
                
                case 0:
                    resetAnimationState(DELETE_BUTTON);
                    startSpriteAnimation(DELETE_BUTTON, 3, 0);
                    break;

                case 1:
                    resetAnimationState(MOVE_BUTTON);
                    startSpriteAnimation(MOVE_BUTTON, 1, 0);
                    break;

                case 2:
                    resetAnimationState(FARM_RANKING_BUTTON);
                    startSpriteAnimation(FARM_RANKING_BUTTON, 6, 0);
                    break;

            }
            
        }
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", animateDiarySelected);

void animateDiarySelected(u8 diaryHighlighted, u8 actionColumnHighlighted) {

    if (!loadGameScreenContext.showControllerPakScreen) {

        if (diaryHighlighted != 0xFF) {

            resetAnimationState(DIARY_1_ICON + diaryHighlighted);
            startSpriteAnimation(DIARY_1_ICON + diaryHighlighted, 4, SPRITE_ANIMATION_MODE_ONCE);
            
            switch (diaryHighlighted) {

                case 0:
                    resetAnimationState(DIARY_1_NUMBER);
                    break; 
                case 1:
                    resetAnimationState(DIARY_2_NUMBER);
                    break;
                case 2:
                    resetAnimationState(DIARY_3_NUMBER);
                    break;
                case 3:
                    resetAnimationState(DIARY_4_NUMBER);
                    break;
                
            }
            
        }
        
    } else {

        if (diaryHighlighted != 0xFF) {

            resetAnimationState(DIARY_1_ICON + diaryHighlighted);
            startSpriteAnimation(DIARY_1_ICON + diaryHighlighted, 8, SPRITE_ANIMATION_MODE_ONCE);
            
            switch (diaryHighlighted) {

                case 0:
                    resetAnimationState(DIARY_1_NUMBER);
                    break; 
                case 1:
                    resetAnimationState(DIARY_2_NUMBER);
                    break;

            }
            
        }
        
    }

    if (actionColumnHighlighted != 0xFF) {
        
        switch (actionColumnHighlighted) {
            case 0:
                resetAnimationState(DELETE_BUTTON);
                startSpriteAnimation(DELETE_BUTTON, 3, 2);
                break;
            case 1:
                resetAnimationState(MOVE_BUTTON);
                startSpriteAnimation(MOVE_BUTTON, 1, 2);
                break;    
            case 2:
                resetAnimationState(FARM_RANKING_BUTTON);
                startSpriteAnimation(FARM_RANKING_BUTTON, 6, 2);
                break; 
        }
        
    }
    
}


/* farm ranking functions */

// INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadFarmRankingsListScreen);

void loadFarmRankingsListScreen(void) {
    
    // cloud text backdrop
    dmaSprite(FARM_RANKINGS_BACKGROUND, (u32)&_namingScreenBackgroundTextureSegmentRomStart, (u32)&_namingScreenBackgroundTextureSegmentRomEnd, (u32)&_namingScreenBackgroundAssetsIndexSegmentRomStart, (u32)&_namingScreenBackgroundAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_BACKGROUND_PALETTE_BUFFER, (u32*)OVERLAY_SCREEN_BACKGROUND_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(FARM_RANKINGS_BACKGROUND, 0.0f, 0.0f, 0.0f);
    setSpriteScale(FARM_RANKINGS_BACKGROUND, 2.0f, 2.0f, 1.0f);
    setBilinearFiltering(FARM_RANKINGS_BACKGROUND, TRUE);
    setSpriteColor(FARM_RANKINGS_BACKGROUND, 0, 0, 0, 0);
    startSpriteAnimation(FARM_RANKINGS_BACKGROUND, 0, 0);
    
    // "Farm ranking" and background
    dmaSprite(FARM_RANKINGS_TITLE, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(FARM_RANKINGS_TITLE, 0.0f, 0.0f, 8.0f);
    setSpriteColor(FARM_RANKINGS_TITLE, 0, 0, 0, 0);
    setSpriteBlendMode(FARM_RANKINGS_TITLE, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(FARM_RANKINGS_TITLE, TRUE);
    startSpriteAnimation(FARM_RANKINGS_TITLE, 0, 0);
    
    // slots
    dmaSprite(FARM_RANKINGS_SLOT_1, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(FARM_RANKINGS_SLOT_1, 0.0f, 40.0f, 8.0f);
    setSpriteColor(FARM_RANKINGS_SLOT_1, 0, 0, 0, 0);
    setSpriteBlendMode(FARM_RANKINGS_SLOT_1, SPRITE_BLEND_ALPHA_DECAL);
    setBilinearFiltering(FARM_RANKINGS_SLOT_1, TRUE);
    startSpriteAnimation(FARM_RANKINGS_SLOT_1, 1, 0);
    
    dmaSprite(FARM_RANKINGS_SLOT_2, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(FARM_RANKINGS_SLOT_2, 0.0f, 8.0f, 8.0f);
    setSpriteColor(FARM_RANKINGS_SLOT_2, 0, 0, 0, 0);
    setSpriteBlendMode(FARM_RANKINGS_SLOT_2, SPRITE_BLEND_ALPHA_DECAL);
    setBilinearFiltering(FARM_RANKINGS_SLOT_2, TRUE);
    startSpriteAnimation(FARM_RANKINGS_SLOT_2, 1, 1);
    
    dmaSprite(FARM_RANKINGS_SLOT_3, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(FARM_RANKINGS_SLOT_3, 0.0f, -24.0f, 8.0f);
    setSpriteColor(FARM_RANKINGS_SLOT_3, 0, 0, 0, 0);
    setSpriteBlendMode(FARM_RANKINGS_SLOT_3, SPRITE_BLEND_ALPHA_DECAL);
    setBilinearFiltering(FARM_RANKINGS_SLOT_3, TRUE);
    startSpriteAnimation(FARM_RANKINGS_SLOT_3, 1, 2);
    
    dmaSprite(FARM_RANKINGS_SLOT_4, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(FARM_RANKINGS_SLOT_4, 0.0f, -56.0f, 8.0f);
    setSpriteColor(FARM_RANKINGS_SLOT_4, 0, 0, 0, 0);
    setSpriteBlendMode(FARM_RANKINGS_SLOT_4, SPRITE_BLEND_ALPHA_DECAL);
    setBilinearFiltering(FARM_RANKINGS_SLOT_4, TRUE);
    startSpriteAnimation(FARM_RANKINGS_SLOT_4, 1, 3);
    
    dmaSprite(FARM_RANKINGS_SLOT_5, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(FARM_RANKINGS_SLOT_5, 0.0f, -88.0f, 8.0f);
    setSpriteColor(FARM_RANKINGS_SLOT_5, 0, 0, 0, 0);
    setSpriteBlendMode(FARM_RANKINGS_SLOT_5, SPRITE_BLEND_ALPHA_DECAL);
    setBilinearFiltering(FARM_RANKINGS_SLOT_5, TRUE);
    startSpriteAnimation(FARM_RANKINGS_SLOT_5, 1, 4);

    // if slot has active game, load sprite

    if (gFarmRankingData.flags[0] & RANKING_FLAG_ACTIVE) {
        dmaSprite(GAME_1_SEASON, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(GAME_1_SEASON, -4.0f, 40.0f, 16.0f);
        setSpriteColor(GAME_1_SEASON, 0, 0, 0, 0);
        setSpriteBlendMode(GAME_1_SEASON, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(GAME_1_SEASON, TRUE);
        startSpriteAnimation(GAME_1_SEASON, 7, gFarmRankingData.seasons[0] - 1);
    }
    
    if (gFarmRankingData.flags[1] & RANKING_FLAG_ACTIVE) {
        dmaSprite(GAME_2_SEASON, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(GAME_2_SEASON, -4.0f, 8.0f, 16.0f);
        setSpriteColor(GAME_2_SEASON, 0, 0, 0, 0);
        setSpriteBlendMode(GAME_2_SEASON, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(GAME_2_SEASON, TRUE);
        startSpriteAnimation(GAME_2_SEASON, 7, gFarmRankingData.seasons[1] - 1);
    }
    
    if (gFarmRankingData.flags[2] & RANKING_FLAG_ACTIVE) {
        dmaSprite(GAME_3_SEASON, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(GAME_3_SEASON, -4.0f, -24.0f, 16.0f);
        setSpriteColor(GAME_3_SEASON, 0, 0, 0, 0);
        setSpriteBlendMode(GAME_3_SEASON, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(GAME_3_SEASON, TRUE);
        startSpriteAnimation(GAME_3_SEASON, 7, gFarmRankingData.seasons[2] - 1);
    }
    
    if (gFarmRankingData.flags[3] & RANKING_FLAG_ACTIVE) {
        dmaSprite(GAME_4_SEASON, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(GAME_4_SEASON, -4.0f, -56.0f, 16.0f);
        setSpriteColor(GAME_4_SEASON, 0, 0, 0, 0);
        setSpriteBlendMode(GAME_4_SEASON, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(GAME_4_SEASON, TRUE);
        startSpriteAnimation(GAME_4_SEASON, 7, gFarmRankingData.seasons[3] - 1);
    }
    
    if (gFarmRankingData.flags[4] & RANKING_FLAG_ACTIVE) {
        dmaSprite(GAME_5_SEASON, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(GAME_5_SEASON, -4.0f, -88.0f, 16.0f);
        setSpriteColor(GAME_5_SEASON, 0, 0, 0, 0);
        setSpriteBlendMode(GAME_5_SEASON, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(GAME_5_SEASON, TRUE);
        startSpriteAnimation(GAME_5_SEASON, 7, gFarmRankingData.seasons[4] - 1);
    }
    
    dmaSprite(CURSOR_HAND, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(CURSOR_HAND, 0.0f, 0.0f, 32.0f);
    setBilinearFiltering(CURSOR_HAND, TRUE);
    setSpriteColor(CURSOR_HAND, 255, 255, 255, 255);
    setSpriteBlendMode(CURSOR_HAND, SPRITE_BLEND_ALPHA_DECAL);
    
}

// INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadIndividualRankingScreen);

// individual ranking screen
void loadIndividualRankingScreen(u8 slot) {

    // slot
    dmaSprite(FARM_RANKING_SLOT, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(FARM_RANKING_SLOT, 0.0f, 80.0f, 8.0f);
    setSpriteColor(FARM_RANKING_SLOT, 255, 255, 255, 255);
    setSpriteBlendMode(FARM_RANKING_SLOT, SPRITE_BLEND_ALPHA_DECAL);
    setBilinearFiltering(FARM_RANKING_SLOT, TRUE);
    startSpriteAnimation(FARM_RANKING_SLOT, 1, slot);
    
    // "Farm ranking" and background
    dmaSprite(129, (u32)&_photoLargeTextureSegmentRomStart, (u32)&_photoLargeTextureSegmentRomEnd, (u32)&_photoLargeAssetsIndexSegmentRomStart, (u32)&_photoLargeAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_SNAPSHOT_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_SNAPSHOT_PALETTE, (u16*)OVERLAY_SCREEN_SNAPSHOT_ANIM_METADATA, (u32*)OVERLAY_SCREEN_SNAPSHOT_TEXTURE_TO_PALETTE_LOOKUP, NULL, 0, FALSE);
    setSpriteViewSpacePosition(129, 0.0f, -16.0f, 8.0f);
    setSpriteColor(129, 255, 255, 255, 255);
    setSpriteBlendMode(129, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(129, TRUE);
    startSpriteAnimation(129, 0, 0);
    
    // player icon
    dmaSprite(PLAYER_ICON, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(PLAYER_ICON, 0.0f, 0.0f, 8.0f);
    setSpriteColor(PLAYER_ICON, 255, 255, 255, 255);
    setSpriteBlendMode(PLAYER_ICON, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(PLAYER_ICON, TRUE);
    startSpriteAnimation(PLAYER_ICON, 2, 0);

    if (gFarmRankingData.flags[slot] & RANKING_FLAG_MARRIED) {
        
        dmaSprite(WIFE_ICON, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(WIFE_ICON, 0.0f, 0.0f, 8.0f);
        setSpriteColor(WIFE_ICON, 255, 255, 255, 255);
        setSpriteBlendMode(WIFE_ICON, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(WIFE_ICON, TRUE);
        // get frame based on wife
        startSpriteAnimation(WIFE_ICON, 3, gFarmRankingData.wife[slot]);
        
        dmaSprite(WIFE_AFFECTION_LEVEL, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(WIFE_AFFECTION_LEVEL, 0.0f, 32.0f, 8.0f);
        setSpriteColor(WIFE_AFFECTION_LEVEL, 255, 255, 255, 255);
        setSpriteBlendMode(WIFE_AFFECTION_LEVEL, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(WIFE_AFFECTION_LEVEL, TRUE);
        
        if (gFarmRankingData.wifeAffection[slot] == 0xFF) {
            startSpriteAnimation(WIFE_AFFECTION_LEVEL, 6, SPRITE_ANIMATION_MODE_LOOP);
        } else {
            startSpriteAnimation(WIFE_AFFECTION_LEVEL, 5, (gFarmRankingData.wifeAffection[slot] * 9) / 255);
        }
        
    }

    if (gFarmRankingData.flags[slot] & RANKING_FLAG_HAVE_BABY) {
        
        // baby icon
        dmaSprite(BABY_ICON, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(BABY_ICON, 0.0f, 0.0f, 8.0f);
        setSpriteColor(BABY_ICON, 255, 255, 255, 255);
        setSpriteBlendMode(BABY_ICON, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(BABY_ICON, TRUE);
        startSpriteAnimation(BABY_ICON, 3, 5);
        
        // heart
        dmaSprite(BABY_AFFECTION_LEVEL, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(BABY_AFFECTION_LEVEL, 0.0f, 16.0f, 8.0f);
        setSpriteColor(BABY_AFFECTION_LEVEL, 255, 255, 255, 255);
        setSpriteBlendMode(BABY_AFFECTION_LEVEL, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(BABY_AFFECTION_LEVEL, TRUE);

        if (gFarmRankingData.babyAffection[slot] == 0xFF) {
            startSpriteAnimation(BABY_AFFECTION_LEVEL, 6, SPRITE_ANIMATION_MODE_LOOP);
        } else {
            startSpriteAnimation(BABY_AFFECTION_LEVEL, 5, (gFarmRankingData.babyAffection[slot] * 9) / 255);
        }
    
    }

    if (gFarmRankingData.flags[slot] & RANKING_FLAG_HAVE_HORSE) {
        
        // horse icon
        dmaSprite(HORSE_ICON, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(HORSE_ICON, 0.0f, 0.0f, 8.0f);
        setSpriteColor(HORSE_ICON, 255, 255, 255, 255);
        setSpriteBlendMode(HORSE_ICON, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(HORSE_ICON, TRUE);
        startSpriteAnimation(HORSE_ICON, 3, 6);
        
        // heart
        dmaSprite(HORSE_AFFECTION_LEVEL, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(HORSE_AFFECTION_LEVEL, 0.0f, -16.0f, 8.0f);
        setSpriteColor(HORSE_AFFECTION_LEVEL, 255, 255, 255, 255);
        setSpriteBlendMode(HORSE_AFFECTION_LEVEL, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(HORSE_AFFECTION_LEVEL, TRUE);
        
        // hearts
        if (gFarmRankingData.horseAffection[slot] == 0xFF) {
            // "MAX" heart
            startSpriteAnimation(HORSE_AFFECTION_LEVEL, 6, SPRITE_ANIMATION_MODE_LOOP);
        } else {
            // get number of hearts
            startSpriteAnimation(HORSE_AFFECTION_LEVEL, 5, (gFarmRankingData.horseAffection[slot] * 9) / 255);
        }
        
    }
    
    dmaSprite(DOG_AFFECTION_LEVEL, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(DOG_AFFECTION_LEVEL, 0.0f, 0.0f, 8.0f);
    setSpriteColor(DOG_AFFECTION_LEVEL, 255, 255, 255, 255);
    setSpriteBlendMode(DOG_AFFECTION_LEVEL, SPRITE_BLEND_ALPHA_DECAL);
    setBilinearFiltering(DOG_AFFECTION_LEVEL, TRUE);
    
    if (gFarmRankingData.dogAffection[slot] == 0xFF) {
        startSpriteAnimation(DOG_AFFECTION_LEVEL, 6, SPRITE_ANIMATION_MODE_LOOP);
    } else {
        startSpriteAnimation(DOG_AFFECTION_LEVEL, 5, (gFarmRankingData.dogAffection[slot] * 9) / 255);
    }

    if (gFarmRankingData.flags[slot] & RANKING_FLAG_ACTIVE) {
        dmaSprite(FARM_RANKING_SEASON, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(FARM_RANKING_SEASON, -4.0f, 80.0f, 16.0f);
        setSpriteColor(FARM_RANKING_SEASON, 255, 255, 255, 255);
        setSpriteBlendMode(FARM_RANKING_SEASON, SPRITE_BLEND_ALPHA_DECAL);
        setBilinearFiltering(FARM_RANKING_SEASON, TRUE);
        startSpriteAnimation(FARM_RANKING_SEASON, 7, gFarmRankingData.seasons[slot] - 1);
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeInFarmRankingScreen);

void fadeInFarmRankingScreen(void) {
    updateSpriteRGBA(FARM_RANKINGS_BACKGROUND, 255, 255, 255, 255, 24);
    updateSpriteRGBA(FARM_RANKINGS_TITLE, 255, 255, 255, 255, 24);
    updateSpriteRGBA(FARM_RANKINGS_SLOT_1, 255, 255, 255, 255, 24);
    updateSpriteRGBA(FARM_RANKINGS_SLOT_2, 255, 255, 255, 255, 24);
    updateSpriteRGBA(FARM_RANKINGS_SLOT_3, 255, 255, 255, 255, 24);
    updateSpriteRGBA(FARM_RANKINGS_SLOT_4, 255, 255, 255, 255, 24);
    updateSpriteRGBA(FARM_RANKINGS_SLOT_5, 255, 255, 255, 255, 24);
    updateSpriteRGBA(GAME_1_SEASON, 255, 255, 255, 255, 24);
    updateSpriteRGBA(GAME_2_SEASON, 255, 255, 255, 255, 24);
    updateSpriteRGBA(GAME_3_SEASON, 255, 255, 255, 255, 24);
    updateSpriteRGBA(GAME_4_SEASON, 255, 255, 255, 255, 24);
    updateSpriteRGBA(GAME_5_SEASON, 255, 255, 255, 255, 24);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeOutFarmRankingScreen);

void fadeOutFarmRankingScreen(void) {
    updateSpriteRGBA(FARM_RANKINGS_BACKGROUND, 0, 0, 0, 0, 24);
    updateSpriteRGBA(FARM_RANKINGS_TITLE, 0, 0, 0, 0, 24);
    updateSpriteRGBA(FARM_RANKINGS_SLOT_1, 0, 0, 0, 0, 24);
    updateSpriteRGBA(FARM_RANKINGS_SLOT_2, 0, 0, 0, 0, 24);
    updateSpriteRGBA(FARM_RANKINGS_SLOT_3, 0, 0, 0, 0, 24);
    updateSpriteRGBA(FARM_RANKINGS_SLOT_4, 0, 0, 0, 0, 24);
    updateSpriteRGBA(FARM_RANKINGS_SLOT_5, 0, 0, 0, 0, 24);
    updateSpriteRGBA(GAME_1_SEASON, 0, 0, 0, 0, 24);
    updateSpriteRGBA(GAME_2_SEASON, 0, 0, 0, 0, 24);
    updateSpriteRGBA(GAME_3_SEASON, 0, 0, 0, 0, 24);
    updateSpriteRGBA(GAME_4_SEASON, 0, 0, 0, 0, 24);
    updateSpriteRGBA(GAME_5_SEASON, 0, 0, 0, 0, 24);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", setFarmRankingScreenFullAlpha);

void setFarmRankingScreenFullAlpha(void) {
    setSpriteColor(FARM_RANKINGS_BACKGROUND, 255, 255, 255, 255);
    setSpriteColor(FARM_RANKINGS_TITLE, 255, 255, 255, 255);
    setSpriteColor(FARM_RANKINGS_SLOT_1, 255, 255, 255, 255);
    setSpriteColor(FARM_RANKINGS_SLOT_2, 255, 255, 255, 255);
    setSpriteColor(FARM_RANKINGS_SLOT_3, 255, 255, 255, 255);
    setSpriteColor(FARM_RANKINGS_SLOT_4, 255, 255, 255, 255);
    setSpriteColor(FARM_RANKINGS_SLOT_5, 255, 255, 255, 255);
    setSpriteColor(GAME_1_SEASON, 255, 255, 255, 255);
    setSpriteColor(GAME_2_SEASON, 255, 255, 255, 255);
    setSpriteColor(GAME_3_SEASON, 255, 255, 255, 255);
    setSpriteColor(GAME_4_SEASON, 255, 255, 255, 255);
    setSpriteColor(GAME_5_SEASON, 255, 255, 255, 255);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", setFarmRankingCursorPosition);

void setFarmRankingCursorPosition(u8 slot) {

    if (slot != 0xFF) {
        setSpriteViewSpacePosition(CURSOR_HAND, farmRankingsCursorHandXPositions[slot], farmRankingsCursorHandYPositions[slot], 32.0f);
    }

    startSpriteAnimation(CURSOR_HAND, 3, 0);

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", setFarmRankingItemPalette);

void setFarmRankingItemPalette(u8 slot, u8 arg1) {

    if (slot != 0xFF) {
        if (arg1) {
            setSpritePaletteIndex(FARM_RANKINGS_SLOT_1 + slot, 1);
        } else {
            setSpritePaletteIndex(FARM_RANKINGS_SLOT_1 + slot, 15);
        }
    }

}



static inline void initializeOverlayScreenTable(void) {

    overlayScreenTable.cellIndex = 0;
    overlayScreenTable.previousCellIndex = 0;
    overlayScreenTable.pageNumber = 0;
    overlayScreenTable.selectedCellIndex = NO_CELL_SELECTED;
    overlayScreenTable.screenState = OVERLAY_STATE_LOAD;

}


/* main loop load screen callbacks */

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadEstimateScreenCallback);
 
void loadEstimateScreenCallback(void) {
    
    openOverlayScreen();

    dmaSprite(CHECKERBOARD_BACKGROUND, (u32)&_checkerboardBackgroundTextureSegmentRomStart, (u32)&_checkerboardBackgroundTextureSegmentRomEnd, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomStart, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_BACKGROUND_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_BACKGROUND_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(CHECKERBOARD_BACKGROUND, 0, 0, 0);
    setSpriteScale(CHECKERBOARD_BACKGROUND, 2.0f, 2.0f, 1.0f);
    setBilinearFiltering(CHECKERBOARD_BACKGROUND, TRUE);
    setSpriteColor(CHECKERBOARD_BACKGROUND, 255, 255, 255, 255);
    startSpriteAnimation(CHECKERBOARD_BACKGROUND, 0, 0); 
     
    initializeOverlayScreenTable();
    
    setMainLoopCallbackFunctionIndex(ESTIMATE);

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadKitchenPictureCallback);

void loadKitchenPictureCallback(void) {

    openOverlayScreen();

    dmaSprite(CHECKERBOARD_BACKGROUND, (u32)&_checkerboardBackgroundTextureSegmentRomStart, (u32)&_checkerboardBackgroundTextureSegmentRomEnd, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomStart, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_BACKGROUND_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_BACKGROUND_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(CHECKERBOARD_BACKGROUND, 0.0f, 0.0f, 0.0f);
    setSpriteScale(CHECKERBOARD_BACKGROUND, 2.0f, 2.0f, 1.0f);
    setBilinearFiltering(CHECKERBOARD_BACKGROUND, TRUE);
    setSpriteColor(CHECKERBOARD_BACKGROUND, 255, 255, 255, 255);
    startSpriteAnimation(CHECKERBOARD_BACKGROUND, 0, 0);

    overlayScreenTable.cellIndex = findPowerNutCellIndex(0, POWER_NUT_FROM_CELL);
    overlayScreenTable.previousCellIndex = 0;
    overlayScreenTable.pageNumber = 0;
    overlayScreenTable.selectedCellIndex = NO_CELL_SELECTED;
    overlayScreenTable.screenState = OVERLAY_STATE_LOAD;
    
    setMainLoopCallbackFunctionIndex(KITCHEN_PICTURE);

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadHouseExtensionsSelectionCallback);

void loadHouseExtensionsSelectionCallback(void) {

    openOverlayScreen();

    dmaSprite(CHECKERBOARD_BACKGROUND, (u32)&_checkerboardBackgroundTextureSegmentRomStart, (u32)&_checkerboardBackgroundTextureSegmentRomEnd, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomStart, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_BACKGROUND_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_BACKGROUND_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(CHECKERBOARD_BACKGROUND, 0.0f, 0.0f, 0.0f);
    setSpriteScale(CHECKERBOARD_BACKGROUND, 2.0f, 2.0f, 1.0f);
    setBilinearFiltering(CHECKERBOARD_BACKGROUND, TRUE);
    setSpriteColor(CHECKERBOARD_BACKGROUND, 255, 255, 255, 255);
    startSpriteAnimation(CHECKERBOARD_BACKGROUND, 0, 0);

    initializeOverlayScreenTable();
    
    setMainLoopCallbackFunctionIndex(HOME_EXTENSIONS_SELECT);

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadCalendarScreenCallback);

void loadCalendarScreenCallback(void) {

    openOverlayScreen();
    dmaSprite(CHECKERBOARD_BACKGROUND, (u32)&_checkerboardBackgroundTextureSegmentRomStart, (u32)&_checkerboardBackgroundTextureSegmentRomEnd, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomStart, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_BACKGROUND_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_BACKGROUND_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(CHECKERBOARD_BACKGROUND, 0.0f, 0.0f, 0.0f);
    setSpriteScale(CHECKERBOARD_BACKGROUND, 2.0f, 2.0f, 1.0f);
    setBilinearFiltering(CHECKERBOARD_BACKGROUND, TRUE);
    setSpriteColor(CHECKERBOARD_BACKGROUND, 255, 255, 255, 255);
    startSpriteAnimation(CHECKERBOARD_BACKGROUND, 0, 0);

    initializeOverlayScreenTable();

    overlayScreenTable.cursorColumn = 0;
    overlayScreenTable.cursorRow = 0;
    overlayScreenTable.calendarColumn = 0;
    overlayScreenTable.calendarRow = 0;

    setMainLoopCallbackFunctionIndex(CALENDAR);

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadRecipeBookScreenCallback);

void loadRecipeBookScreenCallback(void) {
    
    openOverlayScreen();
    dmaSprite(CHECKERBOARD_BACKGROUND, (u32)&_checkerboardBackgroundTextureSegmentRomStart, (u32)&_checkerboardBackgroundTextureSegmentRomEnd, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomStart, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_BACKGROUND_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_BACKGROUND_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(CHECKERBOARD_BACKGROUND, 0.0f, 0.0f, 0.0f);
    setSpriteScale(CHECKERBOARD_BACKGROUND, 2.0f, 2.0f, 1.0f);
    setBilinearFiltering(CHECKERBOARD_BACKGROUND, TRUE);
    setSpriteColor(CHECKERBOARD_BACKGROUND, 255, 255, 255, 255);
    startSpriteAnimation(CHECKERBOARD_BACKGROUND, 0, 0);

    initializeOverlayScreenTable();

    overlayScreenTable.cursorColumn = 0;
    overlayScreenTable.cursorRow = 0;
    overlayScreenTable.calendarColumn = 0;
    overlayScreenTable.calendarRow = 0;

    setMainLoopCallbackFunctionIndex(RECIPE_BOOK);

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadAlbumScreenCallback);

void loadAlbumScreenCallback(void) {
    
    openOverlayScreen();
    
    dmaSprite(CHECKERBOARD_BACKGROUND, (u32)&_checkerboardBackgroundTextureSegmentRomStart, (u32)&_checkerboardBackgroundTextureSegmentRomEnd, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomStart, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_BACKGROUND_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_BACKGROUND_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    
    setSpriteViewSpacePosition(CHECKERBOARD_BACKGROUND, 0.0f, 0.0f, 0.0f);
    setSpriteScale(CHECKERBOARD_BACKGROUND, 2.0f, 2.0f, 1.0f);
    setBilinearFiltering(CHECKERBOARD_BACKGROUND, TRUE);
    setSpriteColor(CHECKERBOARD_BACKGROUND, 255, 255, 255, 255);
    startSpriteAnimation(CHECKERBOARD_BACKGROUND, 0, 0);
    
    overlayScreenTable.cellIndex = 0;
    overlayScreenTable.previousCellIndex = 0;
    overlayScreenTable.pageNumber = 0;
    overlayScreenTable.selectedCellIndex = NO_CELL_SELECTED;
    overlayScreenTable.screenState = OVERLAY_STATE_LOAD;
    overlayScreenTable.cursorColumn = 0;
    overlayScreenTable.cursorRow = 0;
    overlayScreenTable.calendarColumn = 0;
    overlayScreenTable.calendarRow = 0;
    
    setMainLoopCallbackFunctionIndex(ALBUM);
    
}



/* pause screen functions */

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadPauseScreenCallback);

// pause screen load callback
void loadPauseScreenCallback(void) {
    openOverlayScreen();
    initializePauseScreenBackground();
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", initializePauseScreenBackground);

void initializePauseScreenBackground(void) {
    
    dmaSprite(CHECKERBOARD_BACKGROUND, (u32)&_checkerboardBackgroundTextureSegmentRomStart, (u32)&_checkerboardBackgroundTextureSegmentRomEnd, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomStart, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_BACKGROUND_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_BACKGROUND_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(CHECKERBOARD_BACKGROUND, 0.0f, 0.0f, 0.0f);
    setSpriteScale(CHECKERBOARD_BACKGROUND, 2.0f, 2.0f, 1.0f);
    setBilinearFiltering(CHECKERBOARD_BACKGROUND, TRUE);
    setSpriteColor(CHECKERBOARD_BACKGROUND, 255, 255, 255, 255);
    startSpriteAnimation(CHECKERBOARD_BACKGROUND, 0, 0);
    
    overlayScreenTable.cellIndex = 0;
    overlayScreenTable.previousCellIndex = 0;
    overlayScreenTable.pageNumber = 0;
    overlayScreenTable.selectedCellIndex = NO_CELL_SELECTED;
    overlayScreenTable.screenState = OVERLAY_STATE_LOAD;
    
    setMainLoopCallbackFunctionIndex(PAUSE_SCREEN);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadPauseScreenSprites);

void loadPauseScreenSprites(void) {

    // update misc. game state
    syncDialogueBitsToGameState();

    loadClockSprites();
    setMoneySprites();

    // tool/item slots
    dmaSprite(INVENTORY_TOP_SLOTS, (u32)&_inventoryScreenTextureSegmentRomStart, (u32)&_inventoryScreenTextureSegmentRomEnd, (u32)&_inventoryScreenAssetsIndexSegmentRomStart, (u32)&_inventoryScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(INVENTORY_TOP_SLOTS, 0.0f, 0.0f, 8.0f);
    setSpriteColor(INVENTORY_TOP_SLOTS, 255, 255, 255, 0);
    setSpriteBlendMode(INVENTORY_TOP_SLOTS, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(INVENTORY_TOP_SLOTS, TRUE);
    startSpriteAnimation(INVENTORY_TOP_SLOTS, 0, 0);

    // tool/item slots
    dmaSprite(INVENTORY_BOTTOM_SLOTS, (u32)&_inventoryScreenTextureSegmentRomStart, (u32)&_inventoryScreenTextureSegmentRomEnd, (u32)&_inventoryScreenAssetsIndexSegmentRomStart, (u32)&_inventoryScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(INVENTORY_BOTTOM_SLOTS, 0.0f, -80.0f, 8.0f);
    setSpriteColor(INVENTORY_BOTTOM_SLOTS, 128, 128, 128, 0);
    setSpriteBlendMode(INVENTORY_BOTTOM_SLOTS, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(INVENTORY_BOTTOM_SLOTS, TRUE);
    startSpriteAnimation(INVENTORY_BOTTOM_SLOTS, 0, 0);
    
    // key item slots
    dmaSprite(INVENTORY_KEY_ITEM_SLOTS, (u32)&_inventoryScreenTextureSegmentRomStart, (u32)&_inventoryScreenTextureSegmentRomEnd, (u32)&_inventoryScreenAssetsIndexSegmentRomStart, (u32)&_inventoryScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(INVENTORY_KEY_ITEM_SLOTS, 0.0f, 0.0f, 8.0f);
    setSpriteColor(INVENTORY_KEY_ITEM_SLOTS, 128, 128, 128, 0);
    setSpriteBlendMode(INVENTORY_KEY_ITEM_SLOTS, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(INVENTORY_KEY_ITEM_SLOTS, TRUE);
    startSpriteAnimation(INVENTORY_KEY_ITEM_SLOTS, 1, 0);
    
    // tool and belongings labels
    dmaSprite(TOOL_AND_BELONGINGS_LABELS, (u32)&_inventoryScreenTextureSegmentRomStart, (u32)&_inventoryScreenTextureSegmentRomEnd, (u32)&_inventoryScreenAssetsIndexSegmentRomStart, (u32)&_inventoryScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(TOOL_AND_BELONGINGS_LABELS, 0.0f, 0.0f, 16.0f);
    setSpriteColor(TOOL_AND_BELONGINGS_LABELS, 255, 255, 255, 0);
    setSpriteBlendMode(TOOL_AND_BELONGINGS_LABELS, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(TOOL_AND_BELONGINGS_LABELS, TRUE);
    startSpriteAnimation(TOOL_AND_BELONGINGS_LABELS, 5, 0);
    
    // highlighted square borders
    dmaSprite(INVENTORY_CURRENT_ITEM_BORDER_1, (u32)&_inventoryScreenTextureSegmentRomStart, (u32)&_inventoryScreenTextureSegmentRomEnd, (u32)&_inventoryScreenAssetsIndexSegmentRomStart, (u32)&_inventoryScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(INVENTORY_CURRENT_ITEM_BORDER_1, -28.0f, 80.0f, 8.0f);
    setSpriteColor(INVENTORY_CURRENT_ITEM_BORDER_1, 255, 255, 255, 0);
    setSpriteBlendMode(INVENTORY_CURRENT_ITEM_BORDER_1, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(INVENTORY_CURRENT_ITEM_BORDER_1, TRUE);
    startSpriteAnimation(INVENTORY_CURRENT_ITEM_BORDER_1, 2, 0);
    setSpritePaletteIndex(INVENTORY_CURRENT_ITEM_BORDER_1, 3);
    
    dmaSprite(INVENTORY_CURRENT_ITEM_BORDER_2, (u32)&_inventoryScreenTextureSegmentRomStart, (u32)&_inventoryScreenTextureSegmentRomEnd, (u32)&_inventoryScreenAssetsIndexSegmentRomStart, (u32)&_inventoryScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(INVENTORY_CURRENT_ITEM_BORDER_2, 20.0f, 80.0f, 8.0f);
    setSpriteColor(INVENTORY_CURRENT_ITEM_BORDER_2, 255, 255, 255, 0);
    setSpriteBlendMode(INVENTORY_CURRENT_ITEM_BORDER_2, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(INVENTORY_CURRENT_ITEM_BORDER_2, TRUE);
    startSpriteAnimation(INVENTORY_CURRENT_ITEM_BORDER_2, 2, 0);
    setSpritePaletteIndex(INVENTORY_CURRENT_ITEM_BORDER_2, 2);
    
    dmaSprite(CURSOR_HAND, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setBilinearFiltering(CURSOR_HAND, TRUE);
    setSpriteColor(CURSOR_HAND, 255, 255, 255, 255);
    
    // selected tool/item
    dmaSprite(INVENTORY_SELECTION_HIGHLIGHT, (u32)&_inventoryScreenTextureSegmentRomStart, (u32)&_inventoryScreenTextureSegmentRomEnd, (u32)&_inventoryScreenAssetsIndexSegmentRomStart, (u32)&_inventoryScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(INVENTORY_SELECTION_HIGHLIGHT, 0.0f, 0.0f, 24.0f);
    setBilinearFiltering(INVENTORY_SELECTION_HIGHLIGHT, TRUE);
    setSpriteColor(INVENTORY_SELECTION_HIGHLIGHT, 255, 255, 255, 255);
    
    loadNavigationArrows();
    loadPauseScreenItemSprites();
    fadeInPauseScreenSprites();
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadPauseScreenItemSprites);

void loadPauseScreenItemSprites(void) {

    u8 i;
    
    for (i = 0; i < 9; i++) {
        resetAnimationState(TOOL_SPRITES_BASE + i);
    }

    for (i = 0; i < 8; i++) {

        if (gPlayer.toolSlots[i]) {
             
            dmaSprite(TOOL_SPRITES_BASE + i, (u32)&_toolsTextureSegmentRomStart, (u32)&_toolsTextureSegmentRomEnd, (u32)&_toolsAssetsIndexSegmentRomStart, (u32)&_toolsAssetsIndexSegmentRomEnd, (u32) &_toolsSpritesheetIndexSegmentRomStart, (u32)&_toolsSpritesheetIndexSegmentRomEnd, (i * (OVERLAY_SCREEN_TOOL_SPRITES_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_TOOL_SPRITES_TEXTURE_1_BASE, (i * (OVERLAY_SCREEN_TOOL_SPRITES_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_TOOL_SPRITES_TEXTURE_2_BASE, (u16*)OVERLAY_SCREEN_TOOL_SPRITES_PALETTE, (u16*)OVERLAY_SCREEN_TOOL_SPRITES_ANIM_METADATA, (u8*)OVERLAY_SCREEN_TOOL_SPRITES_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_TOOL_SPRITES_SPRITESHEET_INDEX, 1, 0);
            
            setSpriteViewSpacePosition(TOOL_SPRITES_BASE + i, pauseScreenToolXPositions[i % 4], pauseScreenToolYPositions[i / 4], 256.0f);

            setSpriteColor(TOOL_SPRITES_BASE + i, 255, 255, 255, 0);
            setSpriteBlendMode(TOOL_SPRITES_BASE + i, SPRITE_BLEND_ALPHA_MODULATED);
            setBilinearFiltering(TOOL_SPRITES_BASE + i, TRUE);
            startSpriteAnimation(TOOL_SPRITES_BASE + i, getAnimationOffsetFromScript(toolsAnimationScripts, toolAnimationIndices[gPlayer.toolSlots[i]] + getToolLevelForAnimation(gPlayer.toolSlots[i])), 0);
        
        }
        
    }

    if (gPlayer.currentTool) {

        dmaSprite(TOOL_SPRITES_BASE + i, (u32)&_toolsTextureSegmentRomStart, (u32)&_toolsTextureSegmentRomEnd, (u32)&_toolsAssetsIndexSegmentRomStart, (u32)&_toolsAssetsIndexSegmentRomEnd, (u32) &_toolsSpritesheetIndexSegmentRomStart, (u32)&_toolsSpritesheetIndexSegmentRomEnd, (i * (OVERLAY_SCREEN_TOOL_SPRITES_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_TOOL_SPRITES_TEXTURE_1_BASE, (i * (OVERLAY_SCREEN_TOOL_SPRITES_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_TOOL_SPRITES_TEXTURE_2_BASE, (u16*)OVERLAY_SCREEN_TOOL_SPRITES_PALETTE, (u16*)OVERLAY_SCREEN_TOOL_SPRITES_ANIM_METADATA, (u8*)OVERLAY_SCREEN_TOOL_SPRITES_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_TOOL_SPRITES_SPRITESHEET_INDEX, 1, 0);
        setSpriteViewSpacePosition(TOOL_SPRITES_BASE + i, pauseScreenCurrentToolXPosition, pauseScreenCurrentToolYPosition, 256.0f);
        setSpriteColor(TOOL_SPRITES_BASE + i, 255, 255, 255, 0);
        setSpriteBlendMode(TOOL_SPRITES_BASE + i, SPRITE_BLEND_ALPHA_MODULATED);
        setBilinearFiltering(TOOL_SPRITES_BASE + i, TRUE);
        
        startSpriteAnimation(TOOL_SPRITES_BASE + i, getAnimationOffsetFromScript(toolsAnimationScripts, toolAnimationIndices[gPlayer.currentTool] + getToolLevelForAnimation(gPlayer.currentTool)), 0);

    }
    
    for (i = 0; i < 9; i++) {
        resetAnimationState(HOLDABLE_ITEMS_BASE + i);
    }

    for (i = 0; i < 8; i++) {

        if (gPlayer.belongingsSlots[i]) {
            
            dmaSprite(HOLDABLE_ITEMS_BASE + i, (u32)&_holdableItemsTextureSegmentRomStart, (u32)&_holdableItemsTextureSegmentRomEnd, (u32)&_holdableItemsAssetsIndexSegmentRomStart, (u32)&_holdableItemsAssetsIndexSegmentRomEnd, (u32) &_holdableItemsSpritesheetIndexSegmentRomStart, (u32)&_holdableItemsSpritesheetIndexSegmentRomEnd, (i * (OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_1_BASE, (i * (OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_2_BASE, (u16*)OVERLAY_SCREEN_ITEMS_GRID_PALETTE, (u16*)OVERLAY_SCREEN_ITEMS_GRID_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ITEMS_GRID_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ITEMS_GRID_SPRITESHEET_INDEX, 1, 0);
            
            setSpriteViewSpacePosition(HOLDABLE_ITEMS_BASE + i, pauseScreenBelongingsXPosition[i % 4], pauseScreenBelongingsYPosition[i / 4], 256.0f);

            setSpriteColor(HOLDABLE_ITEMS_BASE + i, 255, 255, 255, 0);
            setSpriteBlendMode(HOLDABLE_ITEMS_BASE + i, SPRITE_BLEND_ALPHA_MODULATED);
            setBilinearFiltering(HOLDABLE_ITEMS_BASE + i, TRUE);
            startSpriteAnimation(HOLDABLE_ITEMS_BASE + i, getAnimationOffsetFromScript(heldItemsAnimationScripts, getItemAnimationIndex(gPlayer.belongingsSlots[i])), 0);
        
        }
        
    }

    if (gPlayer.heldItem) {
        dmaSprite(HOLDABLE_ITEMS_BASE + i, (u32)&_holdableItemsTextureSegmentRomStart, (u32)&_holdableItemsTextureSegmentRomEnd, (u32)&_holdableItemsAssetsIndexSegmentRomStart, (u32)&_holdableItemsAssetsIndexSegmentRomEnd, (u32) &_holdableItemsSpritesheetIndexSegmentRomStart, (u32)&_holdableItemsSpritesheetIndexSegmentRomEnd, (i * (OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_1_BASE, (i * (OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_2_BASE, (u16*)OVERLAY_SCREEN_ITEMS_GRID_PALETTE, (u16*)OVERLAY_SCREEN_ITEMS_GRID_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ITEMS_GRID_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ITEMS_GRID_SPRITESHEET_INDEX, 1, 0);
        setSpriteViewSpacePosition(HOLDABLE_ITEMS_BASE + i, pauseScreenHeldItemXPosition, pauseScreenHeldItemYPosition, 256.0f);
        setSpriteColor(HOLDABLE_ITEMS_BASE + i, 255, 255, 255, 0);
        setSpriteBlendMode(HOLDABLE_ITEMS_BASE + i, SPRITE_BLEND_ALPHA_MODULATED);
        setBilinearFiltering(HOLDABLE_ITEMS_BASE + i, TRUE);
        startSpriteAnimation(HOLDABLE_ITEMS_BASE + i, getAnimationOffsetFromScript(heldItemsAnimationScripts, getItemAnimationIndex(gPlayer.heldItem)), 0);
    }

    for (i = 0; i < 8; i++) {
        resetAnimationState(KEY_ITEMS_BASE + i);
    }

    for (i = 0; i < 8; i++) {

        if (gPlayer.keyItemSlots[overlayScreenTable.pageNumber * 8 + i]) {
            
            dmaSprite(KEY_ITEMS_BASE + i, (u32)&_holdableItemsTextureSegmentRomStart, (u32)&_holdableItemsTextureSegmentRomEnd, (u32)&_holdableItemsAssetsIndexSegmentRomStart, (u32)&_holdableItemsAssetsIndexSegmentRomEnd, (u32) &_holdableItemsSpritesheetIndexSegmentRomStart, (u32)&_holdableItemsSpritesheetIndexSegmentRomEnd, (i * (OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_KEY_ITEMS_TEXTURE_1_BASE, (i * (OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_KEY_ITEMS_TEXTURE_2_BASE, (u16*)OVERLAY_SCREEN_ITEMS_GRID_PALETTE, (u16*)OVERLAY_SCREEN_ITEMS_GRID_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ITEMS_GRID_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ITEMS_GRID_SPRITESHEET_INDEX, 1, 0);
            setSpriteViewSpacePosition(KEY_ITEMS_BASE + i, pauseScreenKeyItemsXPosition[i % 2], pauseScreenKeyItemsYPosition[i / 2], 256.0f);
            setSpriteColor(KEY_ITEMS_BASE + i, 255, 255, 255, 0);
            setSpriteBlendMode(KEY_ITEMS_BASE + i, SPRITE_BLEND_ALPHA_MODULATED);
            setBilinearFiltering(KEY_ITEMS_BASE + i, TRUE);

            startSpriteAnimation(KEY_ITEMS_BASE + i, getAnimationOffsetFromScript(heldItemsAnimationScripts, keyItemAnimationIndices[gPlayer.keyItemSlots[overlayScreenTable.pageNumber * 8 + i]]), 0);
        
        }
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", updatePauseScreenSelectionHighlight);

void updatePauseScreenSelectionHighlight(void) {

    if (overlayScreenTable.selectedScreenState == KEY_ITEMS) {

        if (overlayScreenTable.selectedCellIndex != NO_CELL_SELECTED) {
            
            if (overlayScreenTable.selectedPageNumber == overlayScreenTable.pageNumber) {
                // show item/tool selected
                setSpriteViewSpacePosition(INVENTORY_SELECTION_HIGHLIGHT, getPauseScreenItemXCoordinate(overlayScreenTable.selectedScreenState, overlayScreenTable.selectedCellIndex), getPauseScreenItemYCoordinate(overlayScreenTable.selectedScreenState, overlayScreenTable.selectedCellIndex), 16.0f);
                startSpriteAnimation(INVENTORY_SELECTION_HIGHLIGHT, 6, SPRITE_ANIMATION_MODE_LOOP);
            } else {
                resetAnimationState(INVENTORY_SELECTION_HIGHLIGHT);
            }
            
        } else {
            resetAnimationState(INVENTORY_SELECTION_HIGHLIGHT);
        }
        
    } else {

        if (overlayScreenTable.selectedCellIndex != NO_CELL_SELECTED) {
            setSpriteViewSpacePosition(INVENTORY_SELECTION_HIGHLIGHT, getPauseScreenItemXCoordinate(overlayScreenTable.selectedScreenState, overlayScreenTable.selectedCellIndex), getPauseScreenItemYCoordinate(overlayScreenTable.selectedScreenState, overlayScreenTable.selectedCellIndex), 16.0f);
            startSpriteAnimation(INVENTORY_SELECTION_HIGHLIGHT, 6, SPRITE_ANIMATION_MODE_LOOP);
        } else {
            resetAnimationState(INVENTORY_SELECTION_HIGHLIGHT);
        }
        
    } 
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeInPauseScreenElements);

void fadeInPauseScreenSprites(void) {

    u8 i;
    
    fadeInClock();

    updateSpriteAlpha(INVENTORY_TOP_SLOTS, 255, 24);
    updateSpriteAlpha(INVENTORY_BOTTOM_SLOTS, 255, 24);
    updateSpriteAlpha(INVENTORY_KEY_ITEM_SLOTS, 255, 24);

    updateSpriteAlpha(TOOL_AND_BELONGINGS_LABELS, 255, 24);
    updateSpriteAlpha(INVENTORY_CURRENT_ITEM_BORDER_1, 255, 24);
    updateSpriteAlpha(INVENTORY_CURRENT_ITEM_BORDER_2, 255, 24);

    for (i = 0; i < 9; i++) {
        if (gPlayer.toolSlots[i]) {
            updateSpriteAlpha(TOOL_SPRITES_BASE + i, 255, 24);
        }
    }

    for (i = 0; i < 9; i++) {
        if (gPlayer.belongingsSlots[i]) {
            updateSpriteAlpha(HOLDABLE_ITEMS_BASE + i, 255, 24);
        }
    }

    for (i = 0; i < 9; i++) {
        if (gPlayer.keyItemSlots[i]) {
            updateSpriteAlpha(KEY_ITEMS_BASE + i, 255, 24);
        }
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeOutPauseScreenElements);

void fadeOutPauseScreenSprites(void) {

    u8 i;
    
    fadeOutClock();

    updateSpriteAlpha(INVENTORY_TOP_SLOTS, 0, 24);
    updateSpriteAlpha(INVENTORY_BOTTOM_SLOTS, 0, 24);
    updateSpriteAlpha(INVENTORY_KEY_ITEM_SLOTS, 0, 24);

    updateSpriteAlpha(TOOL_AND_BELONGINGS_LABELS, 0, 24);

    updateSpriteAlpha(INVENTORY_CURRENT_ITEM_BORDER_1, 0, 24);
    updateSpriteAlpha(INVENTORY_CURRENT_ITEM_BORDER_2, 0, 24);
    
    for (i = 0; i < 9; i++) {
        if (gPlayer.toolSlots[i]) {
            updateSpriteAlpha(TOOL_SPRITES_BASE + i, 0, 24);
        }
    }

    for (i = 0; i < 9; i++) {
        if (gPlayer.belongingsSlots[i]) {
            updateSpriteAlpha(HOLDABLE_ITEMS_BASE + i, 0, 24);
        }
    }

    for (i = 0; i < 9; i++) {
        if (gPlayer.keyItemSlots[i]) {
            updateSpriteAlpha(KEY_ITEMS_BASE + i, 0, 24);
        }
    }
    
    deactivateNumberSprites(0);
    deactivateNumberSprites(1);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", pauseScreenCallback);

void pauseScreenCallback(void) {

    bool set = FALSE;
    bool itemType;

    u8 tempItem;
    u32 currentCellIndex;

    switch (overlayScreenTable.screenState) {

        case OVERLAY_STATE_LOAD:
            loadPauseScreenSprites();
            overlayScreenTable.screenState = OVERLAY_STATE_FADE_IN;
            break;

        case OVERLAY_STATE_FADE_IN:
            if (checkSpriteRGBAUpdateFinished(TOOL_AND_BELONGINGS_LABELS)) {
                startSpriteAnimation(CURSOR_HAND, 3, 0);
                overlayScreenTable.screenState = TOOL_SLOTS;
            }
            break;

        case OVERLAY_STATE_FADE_OUT:
            if (checkSpriteRGBAUpdateFinished(TOOL_AND_BELONGINGS_LABELS)) {
                closeOverlayScreen();
                overlayScreenTable.screenState = OVERLAY_STATE_EXIT;
            }
            break;
        
        case OVERLAY_STATE_EXIT:
            deactivateSprite(CHECKERBOARD_BACKGROUND);
            exitOverlayScreen();
            resumeGameplay();
            break;    

        case OVERLAY_STATE_WAIT_FOR_MESSAGE:
            if (checkAnyMessageBoxTextFinished()) {
                overlayScreenTable.screenState = overlayScreenTable.returnScreenState;
            }
            break;

        case TOOL_SLOTS:
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
            
                if (!set) {
                    
                    if (overlayScreenTable.cellIndex == CURRENT_ITEM_CELL) {
                        
                        overlayScreenTable.cellIndex = overlayScreenTable.selectedCellIndex;
                        playSfx(MOVE_CURSOR_SFX);
                        
                    } else {
                        
                        overlayScreenTable.previousCellIndex = overlayScreenTable.cellIndex;
                        
                        if (overlayScreenTable.cellIndex < 4) {
                            overlayScreenTable.cellIndex += 4;
                            playSfx(MOVE_CURSOR_SFX);
                        } else if (overlayScreenTable.selectedCellIndex == NO_CELL_SELECTED) {
                            overlayScreenTable.cellIndex -= 4;
                            overlayScreenTable.screenState = BELONGINGS;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                    
                    }
                    
                    set = TRUE;
                    
                }
                
            }

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                
                if (!set) {
                    
                    if (overlayScreenTable.cellIndex != CURRENT_ITEM_CELL) {
                        
                        overlayScreenTable.previousCellIndex = overlayScreenTable.cellIndex;
                        
                        if (overlayScreenTable.cellIndex >= 4) {
                            overlayScreenTable.cellIndex -= 4;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                    
                        set = TRUE;
                        
                    }
                        
                }
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_EAST)) {
                
                if (!set) {
                    
                    if (overlayScreenTable.cellIndex != CURRENT_ITEM_CELL) {
                        
                        overlayScreenTable.previousCellIndex = overlayScreenTable.cellIndex;
                        
                        if ((overlayScreenTable.cellIndex != 3) && (overlayScreenTable.cellIndex != 7)) {
                            
                            overlayScreenTable.cellIndex++;
                            playSfx(MOVE_CURSOR_SFX);
                            
                        } else if (overlayScreenTable.selectedCellIndex == NO_CELL_SELECTED) {
                            
                            if (overlayScreenTable.cellIndex == 3) {
                                overlayScreenTable.cellIndex = 0;
                            }
                            
                            if (overlayScreenTable.cellIndex == 7) {
                                overlayScreenTable.cellIndex = 2;
                            }
                        
                            overlayScreenTable.screenState = KEY_ITEMS;
                            playSfx(MOVE_CURSOR_SFX);
                        
                        }
                        
                        set = TRUE;
                        
                    }
                }
                
            }
            
            if ((checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_WEST))) {

                if (!set) {
                    
                    if (overlayScreenTable.cellIndex != CURRENT_ITEM_CELL) {
                    
                        overlayScreenTable.previousCellIndex = overlayScreenTable.cellIndex;
                        
                        if (overlayScreenTable.cellIndex && (overlayScreenTable.cellIndex != 4)) {
                            overlayScreenTable.cellIndex = overlayScreenTable.cellIndex - 1;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                        
                        set = TRUE;
                    
                    }
                }
                
            }
            
            if (overlayScreenTable.pageNumber != 2) {
                showDownArrow(96.0f, -104.0f);
            } else {
                hideDownArrow();
            }
            
            if (overlayScreenTable.pageNumber) {
                showUpArrow(96.0f, 56.0f);
            } else {
                hideUpArrow();
            }
            
            break;

        case BELONGINGS:

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                
                if (!set) {
                    
                    if (overlayScreenTable.cellIndex == CURRENT_ITEM_CELL) {
                        overlayScreenTable.cellIndex = overlayScreenTable.selectedCellIndex;
                        playSfx(MOVE_CURSOR_SFX);
                    } else if (overlayScreenTable.cellIndex < 4) {
                        overlayScreenTable.cellIndex += 4;
                        playSfx(MOVE_CURSOR_SFX);
                    }
                    
                    set = TRUE;
                    
                }
                
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                
                if (!set) {
                    
                    if (overlayScreenTable.cellIndex != CURRENT_ITEM_CELL) {
                    
                        if (overlayScreenTable.cellIndex >= 4) {
                            
                            overlayScreenTable.cellIndex -= 4;
                            playSfx(MOVE_CURSOR_SFX);
                        
                        } else if (overlayScreenTable.selectedCellIndex == NO_CELL_SELECTED) {
                            overlayScreenTable.cellIndex += 4;
                            overlayScreenTable.screenState = TOOL_SLOTS;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                        
                        set = TRUE;
                        
                    }
                    
                }
                
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_EAST)) {
                
                if (!set) {
                    
                    if (overlayScreenTable.cellIndex != CURRENT_ITEM_CELL) {
                        
                        if (overlayScreenTable.cellIndex != 3 && overlayScreenTable.cellIndex != 7) {
                            
                            overlayScreenTable.cellIndex++;
                            playSfx(MOVE_CURSOR_SFX);
                            
                        } else if (overlayScreenTable.selectedCellIndex == NO_CELL_SELECTED) {
                            
                            if (overlayScreenTable.cellIndex == 3) {
                                overlayScreenTable.cellIndex = 4;
                            }
                            if (overlayScreenTable.cellIndex == 7) {
                                overlayScreenTable.cellIndex = 6;
                            }
                            
                            overlayScreenTable.screenState = KEY_ITEMS;
                            playSfx(MOVE_CURSOR_SFX);
                            
                        }
                        
                        set = TRUE;
                        
                    }
                    
                }
                
            }
            
            if ((checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_WEST))) {

                if (!set) {
                    
                    if (overlayScreenTable.cellIndex != CURRENT_ITEM_CELL) {
                        
                        if (overlayScreenTable.cellIndex && overlayScreenTable.cellIndex != 4) {
                            overlayScreenTable.cellIndex--;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                        
                        set = TRUE;
                        
                    }
                    
                }
                
            }

            if (overlayScreenTable.pageNumber != 2) {
                showDownArrow(96.0f, -104.0f);
            } else {
                hideDownArrow();
            }
            
            if (overlayScreenTable.pageNumber) {
                showUpArrow(96.0f, 56.0f);
            } else {
                hideUpArrow();
            }
            
            break;

        case KEY_ITEMS:
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                
                if (!set) {
                
                    if (overlayScreenTable.cellIndex < 6) {
                        overlayScreenTable.cellIndex += 2;
                        playSfx(MOVE_CURSOR_SFX);
                    } else if (overlayScreenTable.pageNumber != 2) {
                        overlayScreenTable.pageNumber++;
                        overlayScreenTable.cellIndex -= 6;
                        loadPauseScreenItemSprites();
                        updatePauseScreenSelectionHighlight();
                        playSfx(MOVE_CURSOR_SFX);
                    }
                        
                    set = TRUE;
                
                }
                
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                
                if (!set) {
                    
                    if (overlayScreenTable.cellIndex >= 2) {
                        overlayScreenTable.cellIndex -= 2;
                        playSfx(MOVE_CURSOR_SFX);
                    } else if (overlayScreenTable.pageNumber) {
                        overlayScreenTable.pageNumber--;
                        overlayScreenTable.cellIndex += 6;
                        loadPauseScreenItemSprites();
                        updatePauseScreenSelectionHighlight();
                        playSfx(MOVE_CURSOR_SFX);
                    }
                    
                    set = TRUE;
                    
                }
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_EAST)) {
                
                if (!set) {
                
                    if (!(overlayScreenTable.cellIndex & 1)) {
                        overlayScreenTable.cellIndex++;
                        playSfx(MOVE_CURSOR_SFX);
                    }
                    
                    set = TRUE;
                
                }
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_WEST)) {

                if (!set) {

                    currentCellIndex = overlayScreenTable.cellIndex;

                    if (currentCellIndex & 1) {
                        
                        overlayScreenTable.cellIndex--;
                        playSfx(MOVE_CURSOR_SFX);
                        
                    } else if (overlayScreenTable.selectedCellIndex == NO_CELL_SELECTED) {
                        
                        if (overlayScreenTable.cellIndex < 4) {
                            
                            if (overlayScreenTable.cellIndex == 0) {
                                overlayScreenTable.cellIndex = 3;
                            } else {
                                overlayScreenTable.cellIndex = 7;
                            }
                            
                            overlayScreenTable.screenState = TOOL_SLOTS;
                                
                        } else {
                            if (overlayScreenTable.cellIndex == 4) {
                                overlayScreenTable.cellIndex = 3;
                                overlayScreenTable.screenState = BELONGINGS;
                            }  else {
                                overlayScreenTable.cellIndex = 7;
                                overlayScreenTable.screenState = BELONGINGS;
                            }
                        }
                        
                        playSfx(MOVE_CURSOR_SFX);
                        
                    }
                    
                    set = TRUE;

                }
                
            }
            
            if (overlayScreenTable.pageNumber != 2) {
                showDownArrow(96.0f, -104.0f);
            } else {
                hideDownArrow();
            }
            
            if (overlayScreenTable.pageNumber) {
                showUpArrow(96.0f, 56.0f);
            } else {
                hideUpArrow();
            }
            
            break;
        
        case PAUSE_SCREEN_FADE_OUT_TO_MAP:
            if (checkSpriteRGBAUpdateFinished(TOOL_AND_BELONGINGS_LABELS)) {
                closeOverlayScreen();
                overlayScreenTable.screenState = PAUSE_SCREEN_LOAD_MAP;
            }
            break;
        
        // load village map (cut from NA release)
        case PAUSE_SCREEN_LOAD_MAP:
            deactivateSprite(CHECKERBOARD_BACKGROUND);
            setMainLoopCallbackFunctionIndex(PAUSE_SCREEN_MAP_LOAD);
            break;
        
    }

    if (OVERLAY_STATE_WAIT_FOR_MESSAGE < overlayScreenTable.screenState && overlayScreenTable.screenState < PAUSE_SCREEN_FADE_OUT_TO_MAP) {

        if (checkButtonPressed(CONTROLLER_1, BUTTON_B)) {
            
            if (!set) {
                
                if (overlayScreenTable.selectedCellIndex != NO_CELL_SELECTED) {
                    
                    overlayScreenTable.cellIndex = overlayScreenTable.selectedCellIndex;
                    overlayScreenTable.selectedCellIndex = NO_CELL_SELECTED;
                    overlayScreenTable.screenState = overlayScreenTable.selectedScreenState;
                    overlayScreenTable.pageNumber = overlayScreenTable.selectedPageNumber;
                    updatePauseScreenSelectionHighlight();
                    
                } else {
                    fadeOutPauseScreenSprites();
                    resetAnimationState(CURSOR_HAND);
                    hideDownArrow();
                    hideUpArrow();
                    deactivateSprite(INVENTORY_SELECTION_HIGHLIGHT);
                    overlayScreenTable.screenState = OVERLAY_STATE_FADE_OUT;
                }
                
                playSfx(CLOSE_SFX);
                set = TRUE;

            }
            
        }

#ifdef _JP
        if (checkButtonPressed(CONTROLLER_1, BUTTON_START)) {

            if (!set) {
                set = TRUE;
                fadeOutPauseScreenSprites();
                resetAnimationState(CURSOR_HAND);
                hideDownArrow();
                hideUpArrow();
                deactivateSprite(INVENTORY_SELECTION_HIGHLIGHT);
                overlayScreenTable.screenState = PAUSE_SCREEN_FADE_OUT_TO_MAP;
                playSfx(SELECT_1_SFX);
            }
            
        }
#endif

        if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
            
            if (!set) {
                
                if (overlayScreenTable.selectedCellIndex != NO_CELL_SELECTED) {
                
                    tempItem = 0xFF;
                    
                    if (overlayScreenTable.screenState == BELONGINGS) {
                        if (gPlayer.belongingsSlots[overlayScreenTable.cellIndex]) {
                            tempItem = gPlayer.belongingsSlots[overlayScreenTable.cellIndex];
                        }
                    }
                    
                    if ((tempItem == 0xFF) || (getItemFlags(tempItem) & ITEM_RUCKSACK_STORABLE)) {
                        
                        swapPauseScreenItems();
                        
                        overlayScreenTable.cellIndex = overlayScreenTable.selectedCellIndex;
                        overlayScreenTable.selectedCellIndex = NO_CELL_SELECTED;
                        overlayScreenTable.screenState = overlayScreenTable.selectedScreenState;
                        overlayScreenTable.pageNumber = overlayScreenTable.selectedPageNumber;
    
                        loadPauseScreenItemSprites();
                        updatePauseScreenSelectionHighlight();
                    
                    }
                    
                } else {
                    
                    tempItem = 0xFF;

                    if (overlayScreenTable.screenState == BELONGINGS) {
                        if (gPlayer.belongingsSlots[overlayScreenTable.cellIndex]) {
                            tempItem = gPlayer.belongingsSlots[overlayScreenTable.cellIndex];
                        }
                    }
                    
                    if ((tempItem == 0xFF) || (getItemFlags(tempItem) & ITEM_RUCKSACK_STORABLE)) {

                        overlayScreenTable.selectedCellIndex = overlayScreenTable.cellIndex;
                        overlayScreenTable.selectedPageNumber = overlayScreenTable.pageNumber;
                        overlayScreenTable.selectedScreenState = overlayScreenTable.screenState; 
                        
                        if (OVERLAY_STATE_WAIT_FOR_MESSAGE < overlayScreenTable.screenState && overlayScreenTable.screenState < KEY_ITEMS) {
                            overlayScreenTable.cellIndex = CURRENT_ITEM_CELL;
                        }
                        
                        updatePauseScreenSelectionHighlight();
                        
                    }
                    
                }
                
                playSfx(SELECT_1_SFX);
                set = TRUE;
                
            }

        }
        
        if (checkButtonPressed(CONTROLLER_1, BUTTON_Z)) {
    
            if (!set) {

                tempItem = 0;
                
                switch (overlayScreenTable.screenState) {

                    case TOOL_SLOTS:
                        tempItem = gPlayer.toolSlots[overlayScreenTable.cellIndex];
                        itemType = ITEM_DESCRIPTION_TOOL;
                        break;
                    case BELONGINGS:
                        tempItem = gPlayer.belongingsSlots[overlayScreenTable.cellIndex];
                        itemType = ITEM_DESCRIPTION_HELD_ITEM;
                        break;
                    case KEY_ITEMS:
                        tempItem = gPlayer.keyItemSlots[(overlayScreenTable.pageNumber * 8) + overlayScreenTable.cellIndex];
                        itemType = ITEM_DESCRIPTION_KEY_ITEM;
                        break;
                    
                }

                if (tempItem) {
                    
                    setItemDescriptionVariable(itemType, tempItem);

                    overlayScreenTable.returnScreenState = overlayScreenTable.screenState;
                    overlayScreenTable.screenState = OVERLAY_STATE_WAIT_FOR_MESSAGE;
                    
                }

            }
            
        }
        
        if (OVERLAY_STATE_WAIT_FOR_MESSAGE < overlayScreenTable.screenState && overlayScreenTable.screenState < PAUSE_SCREEN_FADE_OUT_TO_MAP) {
            setSpriteViewSpacePosition(CURSOR_HAND, (getPauseScreenItemXCoordinate(overlayScreenTable.screenState, overlayScreenTable.cellIndex) - 16.0f), getPauseScreenItemYCoordinate(overlayScreenTable.screenState, overlayScreenTable.cellIndex) - 8.0f, 256.0f);
            resetPauseScreenSpriteColors();
        }
        
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", getPauseScreenItemXCoordinate);

f32 getPauseScreenItemXCoordinate(u8 screenState, u8 cellIndex) {

    f32 res;
    
    switch (screenState) {

        case TOOL_SLOTS:

            if (cellIndex < 8) {
                res = pauseScreenToolXPositions[cellIndex % 4];
            } else {
                res = pauseScreenCurrentToolXPosition;
            }
            break;
        
        case BELONGINGS:

            if (cellIndex < 8) {
                res = pauseScreenBelongingsXPosition[cellIndex % 4];
            } else {
                res = pauseScreenHeldItemXPosition;
            }
            
            break;

        case KEY_ITEMS:
            res = pauseScreenKeyItemsXPosition[cellIndex % 2];
            break;
        
    }

    return res;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", getPauseScreenItemYCoordinate);

f32 getPauseScreenItemYCoordinate(u8 screenState, u8 cellIndex) {

    f32 res;
    
    switch (screenState) {

        case TOOL_SLOTS:
            
            if (cellIndex < 8) {
                res = pauseScreenToolYPositions[cellIndex / 4];
            } else {
                res = pauseScreenCurrentToolYPosition;
            }
            break;
        
        case BELONGINGS:

            if (cellIndex < 8) {
                res = pauseScreenBelongingsYPosition[cellIndex / 4];
            } else {
                res = pauseScreenHeldItemYPosition;
            }
            
            break;

        case KEY_ITEMS:
            res = pauseScreenKeyItemsYPosition[(cellIndex / 2) & 0x7F];
            break;
        
    }

    return res;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", resetPauseScreenSpriteColors);

void resetPauseScreenSpriteColors(void) {

    u8 i;
    
    setSpriteColor(INVENTORY_TOP_SLOTS, 128, 128, 128, 255);
    setSpriteColor(INVENTORY_BOTTOM_SLOTS, 128, 128, 128, 255);
    setSpriteColor(INVENTORY_KEY_ITEM_SLOTS, 128, 128, 128, 255);

    switch (overlayScreenTable.screenState) {

        case TOOL_SLOTS:
            setSpriteColor(INVENTORY_TOP_SLOTS, 255, 255, 255, 255);
            break;
        case BELONGINGS:
            setSpriteColor(INVENTORY_BOTTOM_SLOTS, 255, 255, 255, 255);
            break;
        case KEY_ITEMS:
            setSpriteColor(INVENTORY_KEY_ITEM_SLOTS, 255, 255, 255, 255);
            break;
    }

    for (i = 0; i < 9; i++) {
         if (gPlayer.toolSlots[i]) {
             setSpriteColor(TOOL_SPRITES_BASE + i, 255, 255, 255, 255);
         }
    }

    for (i = 0; i < 9; i++) {
         if (gPlayer.belongingsSlots[i]) {
             setSpriteColor(HOLDABLE_ITEMS_BASE + i, 255, 255, 255, 255);
         }
    }

    for (i = 0; i < 9; i++) {
         if (gPlayer.keyItemSlots[(overlayScreenTable.pageNumber * 8) + i]) {
             setSpriteColor(KEY_ITEMS_BASE + i, 255, 255, 255, 255);
         }
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", wapPauseScreenItems);

void swapPauseScreenItems(void) {
    
    u8 swappedItem;

    switch (overlayScreenTable.screenState) {          
        
        case TOOL_SLOTS:
            swappedItem = gPlayer.toolSlots[overlayScreenTable.selectedCellIndex];
            gPlayer.toolSlots[overlayScreenTable.selectedCellIndex] = gPlayer.toolSlots[overlayScreenTable.cellIndex];
            gPlayer.toolSlots[overlayScreenTable.cellIndex] = swappedItem;
            break;
        
        case BELONGINGS:
            swappedItem = gPlayer.belongingsSlots[overlayScreenTable.selectedCellIndex];
            gPlayer.belongingsSlots[overlayScreenTable.selectedCellIndex] = gPlayer.belongingsSlots[overlayScreenTable.cellIndex];
            gPlayer.belongingsSlots[overlayScreenTable.cellIndex] = swappedItem;
            break;
        
        case KEY_ITEMS:
            swappedItem = gPlayer.keyItemSlots[overlayScreenTable.selectedPageNumber* 8 + overlayScreenTable.selectedCellIndex];
            gPlayer.keyItemSlots[overlayScreenTable.selectedPageNumber*8 + overlayScreenTable.selectedCellIndex] = gPlayer.keyItemSlots[overlayScreenTable.pageNumber*8 + overlayScreenTable.cellIndex];
            gPlayer.keyItemSlots[overlayScreenTable.pageNumber*8 + overlayScreenTable.cellIndex] = swappedItem;
            break;

        }
    
}


/* end pause screen functions */


/* toolbox functions */

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadToolboxScreenCallback);

void loadToolboxScreenCallback(void) {
    
    openOverlayScreen();
    
    dmaSprite(CHECKERBOARD_BACKGROUND, (u32)&_checkerboardBackgroundTextureSegmentRomStart, (u32)&_checkerboardBackgroundTextureSegmentRomEnd, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomStart, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_BACKGROUND_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_BACKGROUND_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    
    setSpriteViewSpacePosition(CHECKERBOARD_BACKGROUND, 0.0f, 0.0f, 0.0f);
    setSpriteScale(CHECKERBOARD_BACKGROUND, 2.0f, 2.0f, 1.0f);
    setBilinearFiltering(CHECKERBOARD_BACKGROUND, TRUE);
    setSpriteColor(CHECKERBOARD_BACKGROUND, 255, 255, 255, 255);
    startSpriteAnimation(CHECKERBOARD_BACKGROUND, 0, 0);
    
    overlayScreenTable.cellIndex = 0;
    overlayScreenTable.previousCellIndex = 0;
    overlayScreenTable.pageNumber = 0;
    overlayScreenTable.selectedCellIndex = NO_CELL_SELECTED;
    overlayScreenTable.selectedPageNumber = 0;
    overlayScreenTable.screenState = OVERLAY_STATE_LOAD;
        
    setMainLoopCallbackFunctionIndex(TOOLBOX);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadToolboxScreenSprites);

void loadToolboxScreenSprites(void) {

    
    loadClockSprites();
    
    setMoneySprites();
    
    // tool and item slots

    dmaSprite(INVENTORY_TOP_SLOTS, (u32)&_inventoryScreenTextureSegmentRomStart, (u32)&_inventoryScreenTextureSegmentRomEnd, (u32)&_inventoryScreenAssetsIndexSegmentRomStart, (u32)&_inventoryScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(INVENTORY_TOP_SLOTS, 42.0f, 0.0f, 8.0f);
    setSpriteColor(INVENTORY_TOP_SLOTS, 255, 255, 255, 0);
    setSpriteBlendMode(INVENTORY_TOP_SLOTS, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(INVENTORY_TOP_SLOTS, TRUE);
    startSpriteAnimation(INVENTORY_TOP_SLOTS, 0, 0);

    dmaSprite(INVENTORY_BOTTOM_SLOTS, (u32)&_inventoryScreenTextureSegmentRomStart, (u32)&_inventoryScreenTextureSegmentRomEnd, (u32)&_inventoryScreenAssetsIndexSegmentRomStart, (u32)&_inventoryScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(INVENTORY_BOTTOM_SLOTS, 42.0f, -80.0f, 8.0f);
    setSpriteColor(INVENTORY_BOTTOM_SLOTS, 255, 255, 255, 0);
    setSpriteBlendMode(INVENTORY_BOTTOM_SLOTS, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(INVENTORY_BOTTOM_SLOTS, TRUE);
    startSpriteAnimation(INVENTORY_BOTTOM_SLOTS, 0, 0);
    
    // toolbox and rucksack labels
    dmaSprite(TOOL_AND_RUCKSACK_LABELS, (u32)&_inventoryScreenTextureSegmentRomStart, (u32)&_inventoryScreenTextureSegmentRomEnd, (u32)&_inventoryScreenAssetsIndexSegmentRomStart, (u32)&_inventoryScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(TOOL_AND_RUCKSACK_LABELS, 0.0f, 0.0f, 16.0f);
    setSpriteColor(TOOL_AND_RUCKSACK_LABELS, 255, 255, 255, 0);
    setSpriteBlendMode(TOOL_AND_RUCKSACK_LABELS, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(TOOL_AND_RUCKSACK_LABELS, TRUE);
    startSpriteAnimation(TOOL_AND_RUCKSACK_LABELS, 5, 1);

    // selected square
    dmaSprite(INVENTORY_CURRENT_ITEM_BORDER_1, (u32)&_inventoryScreenTextureSegmentRomStart, (u32)&_inventoryScreenTextureSegmentRomEnd, (u32)&_inventoryScreenAssetsIndexSegmentRomStart, (u32)&_inventoryScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(INVENTORY_CURRENT_ITEM_BORDER_1, 0.0f, 80.0f, 8.0f);
    setSpriteColor(INVENTORY_CURRENT_ITEM_BORDER_1, 255, 255, 255, 0);
    setSpriteBlendMode(INVENTORY_CURRENT_ITEM_BORDER_1, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(INVENTORY_CURRENT_ITEM_BORDER_1, TRUE);
    startSpriteAnimation(INVENTORY_CURRENT_ITEM_BORDER_1, 2, 0);
    setSpritePaletteIndex(INVENTORY_CURRENT_ITEM_BORDER_1, 3);
    
    dmaSprite(CURSOR_HAND, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(CURSOR_HAND, getToolboxItemXCoordinate(overlayScreenTable.screenState, overlayScreenTable.cellIndex) - 16.0f, getToolboxItemYCoordinate(overlayScreenTable.screenState, overlayScreenTable.cellIndex) - 8.0f, 32.0f);
    setBilinearFiltering(CURSOR_HAND, TRUE);
    setSpriteColor(CURSOR_HAND, 255, 255, 255, 255);
    
    dmaSprite(INVENTORY_SELECTION_HIGHLIGHT, (u32)&_inventoryScreenTextureSegmentRomStart, (u32)&_inventoryScreenTextureSegmentRomEnd, (u32)&_inventoryScreenAssetsIndexSegmentRomStart, (u32)&_inventoryScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(INVENTORY_SELECTION_HIGHLIGHT, 0.0f, 0.0f, 24.0f);
    setBilinearFiltering(INVENTORY_SELECTION_HIGHLIGHT, TRUE);
    setSpriteColor(INVENTORY_SELECTION_HIGHLIGHT, 255, 255, 255, 255);
    
    // up and down arrows
    loadNavigationArrows();

    // load tools
    loadToolboxToolSprites();
    // fade in tools
    fadeInToolboxSprites();
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadToolboxToolSprites);

void loadToolboxToolSprites(void) {

    u8 i;
    
    for (i = 0; i < 9; i++) {
        resetAnimationState(TOOL_SPRITES_BASE + i);
    }

    for (i = 0; i < 8; i++) {

        if (gToolboxSlots[(overlayScreenTable.pageNumber * 8) + i]) {
             
            dmaSprite(TOOL_SPRITES_BASE + i, (u32)&_toolsTextureSegmentRomStart, (u32)&_toolsTextureSegmentRomEnd, (u32)&_toolsAssetsIndexSegmentRomStart, (u32)&_toolsAssetsIndexSegmentRomEnd, (u32) &_toolsSpritesheetIndexSegmentRomStart, (u32)&_toolsSpritesheetIndexSegmentRomEnd, (u8*)((i * (OVERLAY_SCREEN_TOOL_SPRITES_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_TOOL_SPRITES_TEXTURE_1_BASE), (u8*)((i * (OVERLAY_SCREEN_TOOL_SPRITES_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_TOOL_SPRITES_TEXTURE_2_BASE), (u16*)OVERLAY_SCREEN_TOOL_SPRITES_PALETTE, (u16*)OVERLAY_SCREEN_TOOL_SPRITES_ANIM_METADATA, (u8*)OVERLAY_SCREEN_TOOL_SPRITES_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_TOOL_SPRITES_SPRITESHEET_INDEX, 1, 0);
            
            setSpriteViewSpacePosition(TOOL_SPRITES_BASE + i, toolboxToolSlotsXPosition[i % 4], toolboxToolSlotsYPosition[i / 4], 256.0f);

            setSpriteColor(TOOL_SPRITES_BASE + i, 255, 255, 255, 0);
            setSpriteBlendMode(TOOL_SPRITES_BASE + i, SPRITE_BLEND_ALPHA_MODULATED);
            setBilinearFiltering(TOOL_SPRITES_BASE + i, TRUE);
            
            startSpriteAnimation(TOOL_SPRITES_BASE + i, getAnimationOffsetFromScript(toolsAnimationScripts,  toolAnimationIndices[gToolboxSlots[(overlayScreenTable.pageNumber * 8) + i]] + getToolLevelForAnimation(gToolboxSlots[(overlayScreenTable.pageNumber * 8) + i])), 0);
            
        }
        
    }

    for (i = 0; i < 9; i++) {
        resetAnimationState(TOOLBOX_PLAYER_TOOLS_BASE + i);
    }

    for (i = 0; i < 8; i++) {

        if (gPlayer.toolSlots[i]) {
             
            dmaSprite(TOOLBOX_PLAYER_TOOLS_BASE + i, (u32)&_toolsTextureSegmentRomStart, (u32)&_toolsTextureSegmentRomEnd, (u32)&_toolsAssetsIndexSegmentRomStart, (u32)&_toolsAssetsIndexSegmentRomEnd, (u32) &_toolsSpritesheetIndexSegmentRomStart, (u32)&_toolsSpritesheetIndexSegmentRomEnd, (i * (OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_1_BASE, (i * (OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_2_BASE, (u16*)OVERLAY_SCREEN_ITEMS_GRID_PALETTE, (u16*)OVERLAY_SCREEN_ITEMS_GRID_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ITEMS_GRID_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ITEMS_GRID_SPRITESHEET_INDEX, 1, 0);
            
            setSpriteViewSpacePosition(TOOLBOX_PLAYER_TOOLS_BASE + i, toolboxPlayerToolSlotsXPosition[i % 4], toolboxPlayerToolSlotsYPosition[i / 4], 256.0f);

            setSpriteColor(TOOLBOX_PLAYER_TOOLS_BASE + i, 255, 255, 255, 0);
            setSpriteBlendMode(TOOLBOX_PLAYER_TOOLS_BASE + i, SPRITE_BLEND_ALPHA_MODULATED);
            setBilinearFiltering(TOOLBOX_PLAYER_TOOLS_BASE + i, TRUE);
            startSpriteAnimation(TOOLBOX_PLAYER_TOOLS_BASE + i, getAnimationOffsetFromScript(toolsAnimationScripts, toolAnimationIndices[gPlayer.toolSlots[i]] + getToolLevelForAnimation(gPlayer.toolSlots[i])), 0);
        
        }
        
    }

    if (gPlayer.currentTool) {

        dmaSprite(TOOLBOX_PLAYER_TOOLS_BASE + i, (u32)&_toolsTextureSegmentRomStart, (u32)&_toolsTextureSegmentRomEnd, (u32)&_toolsAssetsIndexSegmentRomStart, (u32)&_toolsAssetsIndexSegmentRomEnd, (u32) &_toolsSpritesheetIndexSegmentRomStart, (u32)&_toolsSpritesheetIndexSegmentRomEnd, (i * (OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_1_BASE, (i * (OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_2_BASE, (u16*)OVERLAY_SCREEN_ITEMS_GRID_PALETTE, (u16*)OVERLAY_SCREEN_ITEMS_GRID_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ITEMS_GRID_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ITEMS_GRID_SPRITESHEET_INDEX, 1, 0);
        setSpriteViewSpacePosition(TOOLBOX_PLAYER_TOOLS_BASE + i, toolboxCurrentToolXPosition, toolboxCurrentToolYPosition, 256.0f);
        setSpriteColor(TOOLBOX_PLAYER_TOOLS_BASE + i, 255, 255, 255, 0);
        setSpriteBlendMode(TOOLBOX_PLAYER_TOOLS_BASE + i, SPRITE_BLEND_ALPHA_MODULATED);
        setBilinearFiltering(TOOLBOX_PLAYER_TOOLS_BASE + i, TRUE);

        startSpriteAnimation(TOOLBOX_PLAYER_TOOLS_BASE + i, getAnimationOffsetFromScript(toolsAnimationScripts, toolAnimationIndices[gPlayer.currentTool] + getToolLevelForAnimation(gPlayer.currentTool)), 0);

    }

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", updateToolboxSelectionHighlight);

void updateToolboxSelectionHighlight(void) {

    f32 x;
    
    if (overlayScreenTable.selectedScreenState == TOOLBOX_TOOL_SLOTS) {

        if (overlayScreenTable.selectedCellIndex != NO_CELL_SELECTED) {
            
            if (overlayScreenTable.selectedPageNumber == overlayScreenTable.pageNumber) {
                
                x = getToolboxItemXCoordinate(overlayScreenTable.selectedScreenState, overlayScreenTable.selectedCellIndex);
                setSpriteViewSpacePosition(INVENTORY_SELECTION_HIGHLIGHT, x, getToolboxItemYCoordinate(overlayScreenTable.selectedScreenState, overlayScreenTable.selectedCellIndex), 16.0f);
                startSpriteAnimation(INVENTORY_SELECTION_HIGHLIGHT, 6, SPRITE_ANIMATION_MODE_LOOP);
            
            } else {
                resetAnimationState(INVENTORY_SELECTION_HIGHLIGHT);
            }
            
        } else {
            resetAnimationState(INVENTORY_SELECTION_HIGHLIGHT);
        }
        
    } else {

        if (overlayScreenTable.selectedCellIndex != NO_CELL_SELECTED) {
            
            x = getToolboxItemXCoordinate(overlayScreenTable.selectedScreenState, overlayScreenTable.selectedCellIndex);
            setSpriteViewSpacePosition(INVENTORY_SELECTION_HIGHLIGHT, x, getToolboxItemYCoordinate(overlayScreenTable.selectedScreenState, overlayScreenTable.selectedCellIndex), 16.0f);
            startSpriteAnimation(INVENTORY_SELECTION_HIGHLIGHT, 6, SPRITE_ANIMATION_MODE_LOOP);
            
        } else {
            resetAnimationState(INVENTORY_SELECTION_HIGHLIGHT);
        }
        
    } 
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeInToolboxElements);

void fadeInToolboxSprites(void) {
    
    u8 i;

    fadeInClock();

    updateSpriteAlpha(INVENTORY_TOP_SLOTS, 255, 24);
    updateSpriteAlpha(INVENTORY_BOTTOM_SLOTS, 255, 24);

    updateSpriteAlpha(TOOL_AND_RUCKSACK_LABELS, 255, 24);

    updateSpriteAlpha(INVENTORY_CURRENT_ITEM_BORDER_1, 255, 24);
    updateSpriteAlpha(INVENTORY_CURRENT_ITEM_BORDER_2, 255, 24);

    for (i = 0; i < 9; i++) {
        if (gToolboxSlots[(overlayScreenTable.pageNumber * 8) + i]) {
            updateSpriteAlpha(TOOL_SPRITES_BASE + i, 255, 24);
        }
    }

    for (i = 0; i < 9; i++) {
        if (gPlayer.toolSlots[i]) {
            updateSpriteAlpha(TOOLBOX_PLAYER_TOOLS_BASE + i, 255, 24);
        }
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeOutToolboxElements);

void fadeOutToolboxSprites(void) {

    u8 i;

    fadeOutClock();

    updateSpriteAlpha(INVENTORY_TOP_SLOTS, 0, 24);
    updateSpriteAlpha(INVENTORY_BOTTOM_SLOTS, 0, 24);
    updateSpriteAlpha(INVENTORY_KEY_ITEM_SLOTS, 0, 24);

    updateSpriteAlpha(TOOL_AND_RUCKSACK_LABELS, 0, 24);

    updateSpriteAlpha(INVENTORY_CURRENT_ITEM_BORDER_1, 0, 24);
    updateSpriteAlpha(INVENTORY_CURRENT_ITEM_BORDER_2, 0, 24);

    for (i = 0; i < 9; i++) {
        if (gToolboxSlots[(overlayScreenTable.pageNumber * 8) + i]) {
            updateSpriteAlpha(TOOL_SPRITES_BASE + i, 0, 24);
        }
    }

    for (i = 0; i < 9; i++) {
        if (gPlayer.toolSlots[i]) {
            updateSpriteAlpha(TOOLBOX_PLAYER_TOOLS_BASE + i, 0, 24);
        }
    }

    deactivateNumberSprites(0);
    deactivateNumberSprites(1);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", toolboxScreenCallback);

void toolboxScreenCallback(void) {

    bool set = FALSE;

    u8 tempTool;
    
    switch (overlayScreenTable.screenState) {
        
        case OVERLAY_STATE_LOAD:
            loadToolboxScreenSprites();
            overlayScreenTable.screenState = OVERLAY_STATE_FADE_IN;
            break;
        
        case OVERLAY_STATE_FADE_IN:
            if (checkSpriteRGBAUpdateFinished(TOOL_AND_RUCKSACK_LABELS)) {
                startSpriteAnimation(CURSOR_HAND, 3, 0);
                overlayScreenTable.screenState = TOOLBOX_PLAYER_TOOL_SLOTS;
            }
            break;
        
        case OVERLAY_STATE_FADE_OUT:
            if (checkSpriteRGBAUpdateFinished(TOOL_AND_RUCKSACK_LABELS)) {
                closeOverlayScreen();
                overlayScreenTable.screenState = OVERLAY_STATE_EXIT;
            }
            break;
        
        case OVERLAY_STATE_EXIT:
            deactivateSprite(CHECKERBOARD_BACKGROUND);
            resumeGameplay();
            exitOverlayScreen();
            break;
        
        case OVERLAY_STATE_WAIT_FOR_MESSAGE:
            if (checkAnyMessageBoxTextFinished()) {
                overlayScreenTable.screenState = overlayScreenTable.returnScreenState;
            }
            break;

        case TOOLBOX_TOOL_SLOTS:
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                
                if (!set) {
                    
                    overlayScreenTable.previousCellIndex = overlayScreenTable.cellIndex;
                    
                    if (overlayScreenTable.cellIndex < 4) {
                        overlayScreenTable.cellIndex += 4;
                        playSfx(MOVE_CURSOR_SFX);
                    }

                    set = TRUE;
                    
                }
                
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                
                if (!set) {
                    
                    overlayScreenTable.previousCellIndex = overlayScreenTable.cellIndex;
                    
                    if (overlayScreenTable.cellIndex >= 4) {
                        overlayScreenTable.cellIndex -= 4;
                    } else {
                        overlayScreenTable.cellIndex += 4;
                        overlayScreenTable.screenState = TOOLBOX_PLAYER_TOOL_SLOTS;
                    }
                
                    playSfx(MOVE_CURSOR_SFX);
                    set = TRUE;
                
                }
                
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_EAST)) {
                
                if (!set) {
                    
                    overlayScreenTable.previousCellIndex = overlayScreenTable.cellIndex;
                    
                    if ((overlayScreenTable.cellIndex != 3) && (overlayScreenTable.cellIndex != 7)) {
                        
                        overlayScreenTable.cellIndex++;
                        playSfx(MOVE_CURSOR_SFX);
                        
                    } else if (overlayScreenTable.pageNumber != 3) {
                        
                        if (overlayScreenTable.cellIndex == 3) {
                            overlayScreenTable.cellIndex = 0;
                        } else {
                            overlayScreenTable.cellIndex = 4;
                        }
                        
                        overlayScreenTable.pageNumber++;
                        
                        loadToolboxToolSprites();
                        updateToolboxSelectionHighlight();
                        
                        playSfx(MOVE_CURSOR_SFX);
                        
                    }
                    
                    set = TRUE;
                    
                }
                
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_WEST)) {

                if (!set) {

                    if (overlayScreenTable.cellIndex != CURRENT_ITEM_CELL) {

                       overlayScreenTable.previousCellIndex = overlayScreenTable.cellIndex;
                        
                        if (overlayScreenTable.cellIndex && overlayScreenTable.cellIndex != 4) {
                            
                            overlayScreenTable.cellIndex--;
                            playSfx(MOVE_CURSOR_SFX);
                            
                        } else if (overlayScreenTable.pageNumber) {

                            if (overlayScreenTable.cellIndex == 0) {
                                overlayScreenTable.cellIndex = 3;
                            } else {
                                overlayScreenTable.cellIndex = 7;
                            }

                            overlayScreenTable.pageNumber--;
                            loadToolboxToolSprites();
                            updateToolboxSelectionHighlight();

                            playSfx(MOVE_CURSOR_SFX);
                            
                        }

                        set = TRUE;
                        
                    }
                
                }
                    
            }

            if (overlayScreenTable.pageNumber) {
                showLeftArrow(-96.0f, -64.0f);
            } else {
                hideLeftArrow();
            }
            if (overlayScreenTable.pageNumber != 3) {
                showRightArrow(96.0f, -64.0f);
            } else {
                hideRightArrow();
            }
    
            break;

        case TOOLBOX_PLAYER_TOOL_SLOTS:

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                
                if (!set) {
                    
                    if (overlayScreenTable.cellIndex == CURRENT_ITEM_CELL) {
                        overlayScreenTable.cellIndex = 1;
                    } else if (overlayScreenTable.cellIndex < 4) {
                        overlayScreenTable.cellIndex += 4;
                    } else {
                        overlayScreenTable.cellIndex -= 4;
                        overlayScreenTable.screenState = TOOLBOX_TOOL_SLOTS;
                    }
                    
                    playSfx(MOVE_CURSOR_SFX);
                    set = TRUE;
                
                }
                
            }

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                
                if (!set) {
                    
                    if (overlayScreenTable.cellIndex != CURRENT_ITEM_CELL) {
                        
                        if (overlayScreenTable.cellIndex >= 4) {
                            overlayScreenTable.cellIndex -= 4;
                        } else {
                            overlayScreenTable.cellIndex = CURRENT_ITEM_CELL;
                        }
                        
                        playSfx(MOVE_CURSOR_SFX);
                        set = TRUE;
                    
                    }

                }
                
            }
    
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_EAST)) {
                    
                if (!set) {
                    
                    if (overlayScreenTable.cellIndex != CURRENT_ITEM_CELL) {
                        
                        if ((overlayScreenTable.cellIndex != 3) && (overlayScreenTable.cellIndex != 7)) {
                            overlayScreenTable.cellIndex++;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                    
                        set = TRUE;
                    
                    }
                    
                }
            }
    
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_WEST)) {
    
                if (!set) {
                    
                    if (overlayScreenTable.cellIndex != CURRENT_ITEM_CELL) {
                        
                        if (overlayScreenTable.cellIndex && overlayScreenTable.cellIndex != 4) {
                            overlayScreenTable.cellIndex--;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                        
                        set = TRUE;
                        
                    }
                    
                }
                        
            }
 
            if (overlayScreenTable.pageNumber) {
                showLeftArrow(-96.0f, -64.0f);
            } else {
                hideLeftArrow();
            }
            if (overlayScreenTable.pageNumber != 3) {
                showRightArrow(96.0f, -64.0f);
            } else {
                hideRightArrow();
            }
            
        break;
    
    }

    if (4 < overlayScreenTable.screenState && overlayScreenTable.screenState < 7) {
                
        if (checkButtonPressed(CONTROLLER_1, BUTTON_B)) {
        
            if (!set) {
                
                if (overlayScreenTable.selectedCellIndex != NO_CELL_SELECTED) {
                    
                    overlayScreenTable.cellIndex = overlayScreenTable.selectedCellIndex;
                    overlayScreenTable.selectedCellIndex = NO_CELL_SELECTED;
                    overlayScreenTable.screenState = overlayScreenTable.selectedScreenState;
                    overlayScreenTable.pageNumber = overlayScreenTable.selectedPageNumber;

                    loadToolboxToolSprites();
                    updateToolboxSelectionHighlight();
                    
                } else {
                    fadeOutToolboxSprites();
                    resetAnimationState(CURSOR_HAND);
                    hideLeftArrow();
                    hideRightArrow();
                    deactivateSprite(INVENTORY_SELECTION_HIGHLIGHT);
                    overlayScreenTable.screenState = OVERLAY_STATE_FADE_OUT;
                }
    
                playSfx(CLOSE_SFX);
                set = TRUE;
            }
            
        }
    
        if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
            
            if (!set) {
                
                if (overlayScreenTable.selectedCellIndex != NO_CELL_SELECTED) {
                    
                    swapToolboxTools();
                    
                    overlayScreenTable.cellIndex = overlayScreenTable.selectedCellIndex;
                    overlayScreenTable.selectedCellIndex = NO_CELL_SELECTED;
                    overlayScreenTable.screenState =overlayScreenTable.selectedScreenState;
                    overlayScreenTable.pageNumber = overlayScreenTable.selectedPageNumber;

                    loadToolboxToolSprites();
                    
                } else {
                    overlayScreenTable.selectedCellIndex = overlayScreenTable.cellIndex;
                    overlayScreenTable.selectedScreenState = overlayScreenTable.screenState;
                    overlayScreenTable.selectedPageNumber = overlayScreenTable.pageNumber;
                }
                
                updateToolboxSelectionHighlight();
                
                playSfx(SELECT_1_SFX);
                set = TRUE;
            
            }
            
        }
        
        if (checkButtonPressed(CONTROLLER_1, BUTTON_Z)) {

            if (!set) {

                tempTool = 0;
                
                if (overlayScreenTable.screenState != TOOLBOX_TOOL_SLOTS) {
                    if (overlayScreenTable.screenState == TOOLBOX_PLAYER_TOOL_SLOTS) {
                        tempTool = gPlayer.toolSlots[overlayScreenTable.cellIndex];
                    }
                } else {
                    tempTool = gToolboxSlots[(overlayScreenTable.pageNumber * 8) + overlayScreenTable.cellIndex];
                }
                
                if (tempTool) {
                    
                    setItemDescriptionVariable(ITEM_DESCRIPTION_TOOL, tempTool);
                    
                    overlayScreenTable.returnScreenState = overlayScreenTable.screenState;
                    overlayScreenTable.screenState = OVERLAY_STATE_WAIT_FOR_MESSAGE;
                    
                }
                
            }
            
        }
    
        if (4 < overlayScreenTable.screenState && overlayScreenTable.screenState < 7) {
            setSpriteViewSpacePosition(CURSOR_HAND, getToolboxItemXCoordinate(overlayScreenTable.screenState, overlayScreenTable.cellIndex) - 16.0f, getToolboxItemYCoordinate(overlayScreenTable.screenState, overlayScreenTable.cellIndex) - 8.0f, 256.0f);
            resetToolboxSpriteColors();
        }
    
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", getToolboxItemXCoordinate);

f32 getToolboxItemXCoordinate(u8 screenState, u8 cellIndex) {

    f32 res;
    
    switch (screenState) {

        case TOOLBOX_TOOL_SLOTS:
            res = toolboxToolSlotsXPosition[cellIndex % 4];
            break;
        
        case TOOLBOX_PLAYER_TOOL_SLOTS:

            if (cellIndex < 8) {
                res = toolboxPlayerToolSlotsXPosition[cellIndex % 4];
            } else {
                res = toolboxCurrentToolXPosition;
            }
            
            break;
        
    }

    return res;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", getToolboxItemYCoordinate);

f32 getToolboxItemYCoordinate(u8 screenState, u8 cellIndex) {

    f32 res;
    
    switch (screenState) {

        case TOOLBOX_TOOL_SLOTS:
            res = toolboxToolSlotsYPosition[cellIndex / 4];
            break;
        
        case TOOLBOX_PLAYER_TOOL_SLOTS:

            if (cellIndex < 8) {
                res = toolboxPlayerToolSlotsYPosition[cellIndex / 4];
            } else {
                res = toolboxCurrentToolYPosition;
            }
            
            break;
        
    }

    return res;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", resetToolboxSpriteColors);

void resetToolboxSpriteColors(void) {

    u8 i;

    setSpriteColor(INVENTORY_TOP_SLOTS, 128, 128, 128, 255);
    setSpriteColor(INVENTORY_BOTTOM_SLOTS, 128, 128, 128, 255);
    setSpriteColor(INVENTORY_TOP_SLOTS, 255, 255, 255, 255);
    setSpriteColor(INVENTORY_BOTTOM_SLOTS, 255, 255, 255, 255);
    
    for (i = 0; i < 9; i++) {

        if (gToolboxSlots[(overlayScreenTable.pageNumber * 8) + i]) {
            setSpriteColor(TOOL_SPRITES_BASE + i, 255, 255, 255, 255);
        }
        
    }

    for (i = 0; i < 9; i++) {

        if (gPlayer.toolSlots[i]) {
            setSpriteColor(TOOLBOX_PLAYER_TOOLS_BASE + i, 255, 255, 255, 255);
        }
        
    }
    
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", swapToolboxTools);

// swap tools
void swapToolboxTools(void) {

    u8 swappedTool;
    
    switch (overlayScreenTable.screenState) {

        case TOOLBOX_TOOL_SLOTS:
            
            swappedTool = gToolboxSlots[(overlayScreenTable.pageNumber * 8) + overlayScreenTable.cellIndex];
            
            if (overlayScreenTable.selectedScreenState == overlayScreenTable.screenState) {
                
                gToolboxSlots[(overlayScreenTable.pageNumber * 8) + overlayScreenTable.cellIndex] = 
                    gToolboxSlots[(overlayScreenTable.selectedPageNumber * 8) + overlayScreenTable.selectedCellIndex];
                
                gToolboxSlots[(overlayScreenTable.selectedPageNumber * 8) + overlayScreenTable.selectedCellIndex] = swappedTool;
                
            } else {
                gToolboxSlots[(overlayScreenTable.pageNumber * 8) + overlayScreenTable.cellIndex] = gPlayer.toolSlots[overlayScreenTable.selectedCellIndex];
                gPlayer.toolSlots[overlayScreenTable.selectedCellIndex] = swappedTool;
            }

            break;

        case TOOLBOX_PLAYER_TOOL_SLOTS:

            swappedTool = gPlayer.toolSlots[overlayScreenTable.cellIndex];
            
            if (overlayScreenTable.selectedScreenState == overlayScreenTable.screenState) {
                
                gPlayer.toolSlots[overlayScreenTable.cellIndex] = gPlayer.toolSlots[overlayScreenTable.selectedCellIndex];
                gPlayer.toolSlots[overlayScreenTable.selectedCellIndex] = swappedTool;
                
            } else {
                gPlayer.toolSlots[overlayScreenTable.cellIndex] = gToolboxSlots[(overlayScreenTable.selectedPageNumber * 8) + overlayScreenTable.selectedCellIndex];
                gToolboxSlots[(overlayScreenTable.selectedPageNumber * 8) + overlayScreenTable.selectedCellIndex] = swappedTool;
            }
            
            break;
        
    }
    
}

/* end toolbox funcs */


/* freezer */

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadFreezerScreenCallback);

// freezer load callback
void loadFreezerScreenCallback(void) {
    
    openOverlayScreen();
    
    dmaSprite(CHECKERBOARD_BACKGROUND, (u32)&_checkerboardBackgroundTextureSegmentRomStart, (u32)&_checkerboardBackgroundTextureSegmentRomEnd, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomStart, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_BACKGROUND_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_BACKGROUND_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(CHECKERBOARD_BACKGROUND, 0.0f, 0.0f, 0.0f);
    setSpriteScale(CHECKERBOARD_BACKGROUND, 2.0f, 2.0f, 1.0f);
    setBilinearFiltering(CHECKERBOARD_BACKGROUND, TRUE);
    setSpriteColor(CHECKERBOARD_BACKGROUND, 255, 255, 255, 255);
    startSpriteAnimation(CHECKERBOARD_BACKGROUND, 0, 0);
    
    overlayScreenTable.cellIndex = 0;
    overlayScreenTable.previousCellIndex = 0;
    overlayScreenTable.pageNumber = 0;
    overlayScreenTable.selectedCellIndex = NO_CELL_SELECTED;
    overlayScreenTable.selectedPageNumber = 0;
    overlayScreenTable.screenState = OVERLAY_STATE_LOAD;
    
    setMainLoopCallbackFunctionIndex(FREEZER);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadFreezerScreenSprites);

void loadFreezerScreenSprites(void) {
    
    loadClockSprites();
    
    setMoneySprites();

    dmaSprite(INVENTORY_TOP_SLOTS, (u32)&_inventoryScreenTextureSegmentRomStart, (u32)&_inventoryScreenTextureSegmentRomEnd, (u32)&_inventoryScreenAssetsIndexSegmentRomStart, (u32)&_inventoryScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);

    setSpriteViewSpacePosition(INVENTORY_TOP_SLOTS, 42.0f, 0.0f, 8.0f);
    setSpriteColor(INVENTORY_TOP_SLOTS, 255, 255, 255, 0);
    setSpriteBlendMode(INVENTORY_TOP_SLOTS, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(INVENTORY_TOP_SLOTS, TRUE);
    startSpriteAnimation(INVENTORY_TOP_SLOTS, 0, 0);

    dmaSprite(INVENTORY_BOTTOM_SLOTS, (u32)&_inventoryScreenTextureSegmentRomStart, (u32)&_inventoryScreenTextureSegmentRomEnd, (u32)&_inventoryScreenAssetsIndexSegmentRomStart, (u32)&_inventoryScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, 0);
    setSpriteViewSpacePosition(INVENTORY_BOTTOM_SLOTS, 42.0f, -80.0f, 8.0f);
    setSpriteColor(INVENTORY_BOTTOM_SLOTS, 255, 255, 255, 0);
    setSpriteBlendMode(INVENTORY_BOTTOM_SLOTS, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(INVENTORY_BOTTOM_SLOTS, TRUE);
    startSpriteAnimation(INVENTORY_BOTTOM_SLOTS, 0, 0);
    
    dmaSprite(FREEZER_AND_RUCKSACK_LABELS, (u32)&_inventoryScreenTextureSegmentRomStart, (u32)&_inventoryScreenTextureSegmentRomEnd, (u32)&_inventoryScreenAssetsIndexSegmentRomStart, (u32)&_inventoryScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, 0);
    setSpriteViewSpacePosition(FREEZER_AND_RUCKSACK_LABELS, 0.0f, 0.0f, 16.0f);
    setSpriteColor(FREEZER_AND_RUCKSACK_LABELS, 255, 255, 255, 0);
    setSpriteBlendMode(FREEZER_AND_RUCKSACK_LABELS, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(FREEZER_AND_RUCKSACK_LABELS, TRUE);
    startSpriteAnimation(FREEZER_AND_RUCKSACK_LABELS, 5, 2);
    
    dmaSprite(INVENTORY_CURRENT_ITEM_BORDER_1, (u32)&_inventoryScreenTextureSegmentRomStart, (u32)&_inventoryScreenTextureSegmentRomEnd, (u32)&_inventoryScreenAssetsIndexSegmentRomStart, (u32)&_inventoryScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, 0);
    setSpriteViewSpacePosition(INVENTORY_CURRENT_ITEM_BORDER_1, 0.0f, 80.0f, 8.0f);
    setSpriteColor(INVENTORY_CURRENT_ITEM_BORDER_1, 255, 255, 255, 0);
    setSpriteBlendMode(INVENTORY_CURRENT_ITEM_BORDER_1, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(INVENTORY_CURRENT_ITEM_BORDER_1, TRUE);
    startSpriteAnimation(INVENTORY_CURRENT_ITEM_BORDER_1, 2, 0);
    setSpritePaletteIndex(INVENTORY_CURRENT_ITEM_BORDER_1, 2);
    
    dmaSprite(CURSOR_HAND, &_dialogueButtonIconsTextureSegmentRomStart, &_dialogueButtonIconsTextureSegmentRomEnd, &_dialogueButtonIconsAssetsIndexSegmentRomStart, &_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8* )DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16* )(u16*)DIALOGUE_ICON_PALETTE_BUFFER, (u16* )(AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u8* )DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, 0);
    setSpriteViewSpacePosition(CURSOR_HAND, getFreezerItemXCoordinate(overlayScreenTable.screenState, overlayScreenTable.cellIndex) - 16.0f, getFreezerItemYCoordinate(overlayScreenTable.screenState, overlayScreenTable.cellIndex) - 8.0f, 32.0f);
    setBilinearFiltering(CURSOR_HAND, TRUE);
    setSpriteColor(CURSOR_HAND, 255, 255, 255, 255);
    
    dmaSprite(INVENTORY_SELECTION_HIGHLIGHT, (u32)&_inventoryScreenTextureSegmentRomStart, (u32)&_inventoryScreenTextureSegmentRomEnd,  (u32)&_inventoryScreenAssetsIndexSegmentRomStart, (u32)&_inventoryScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, 0);
    setSpriteViewSpacePosition(INVENTORY_SELECTION_HIGHLIGHT, 0.0f, 0.0f, 24.0f);
    setBilinearFiltering(INVENTORY_SELECTION_HIGHLIGHT, TRUE);
    setSpriteColor(INVENTORY_SELECTION_HIGHLIGHT, 255, 255, 255, 255);
    
    loadNavigationArrows();
    loadFreezerItemSprites();
    fadeInFreezerSprites();
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadFreezerItemSprites);

void loadFreezerItemSprites(void) {

    u8 i;
    
    for (i = 0; i < 9; i++) {
        resetAnimationState(STORED_ITEMS_BASE + i);
    }

    for (i = 0; i < 8; i++) {

        if (freezerItemSlots[(overlayScreenTable.pageNumber * 8) + i]) {

            dmaSprite(STORED_ITEMS_BASE + i, (u32)&_holdableItemsTextureSegmentRomStart, (u32)&_holdableItemsTextureSegmentRomEnd, (u32)&_holdableItemsAssetsIndexSegmentRomStart, (u32)&_holdableItemsAssetsIndexSegmentRomEnd, (u32) &_holdableItemsSpritesheetIndexSegmentRomStart, (u32)&_holdableItemsSpritesheetIndexSegmentRomEnd, (((i * 2) + i) << 9) + OVERLAY_SCREEN_TOOL_SPRITES_TEXTURE_1_BASE, (((i * 2) + i) << 9) + OVERLAY_SCREEN_TOOL_SPRITES_TEXTURE_2_BASE, (u16*)OVERLAY_SCREEN_TOOL_SPRITES_PALETTE, (u16*)OVERLAY_SCREEN_TOOL_SPRITES_ANIM_METADATA, (u8*)OVERLAY_SCREEN_TOOL_SPRITES_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_TOOL_SPRITES_SPRITESHEET_INDEX, 1, 0);
            
            setSpriteViewSpacePosition(STORED_ITEMS_BASE + i, freezerSlotsXCoordinates[i % 4], freezerSlotsYCoordinates[i / 4], 256.0f);

            setSpriteColor(STORED_ITEMS_BASE + i, 255, 255, 255, 0);
            setSpriteBlendMode(STORED_ITEMS_BASE + i, SPRITE_BLEND_ALPHA_MODULATED);
            setBilinearFiltering(STORED_ITEMS_BASE + i, TRUE);
            startSpriteAnimation(STORED_ITEMS_BASE + i, getAnimationOffsetFromScript(heldItemsAnimationScripts, getItemAnimationIndex(freezerItemSlots[(overlayScreenTable.pageNumber * 8) + i])), 0);
        
        }
        
    }

    for (i = 0; i < 9; i++) {
        resetAnimationState(HOLDABLE_ITEMS_BASE + i);
    }

    for (i = 0; i < 8; i++) {

        if (gPlayer.belongingsSlots[i]) {
            
            dmaSprite(HOLDABLE_ITEMS_BASE + i, (u32)&_holdableItemsTextureSegmentRomStart, (u32)&_holdableItemsTextureSegmentRomEnd, (u32)&_holdableItemsAssetsIndexSegmentRomStart, (u32)&_holdableItemsAssetsIndexSegmentRomEnd, (u32) &_holdableItemsSpritesheetIndexSegmentRomStart, (u32)&_holdableItemsSpritesheetIndexSegmentRomEnd, (i * (OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_1_BASE, (i * (OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_2_BASE, (u16*)OVERLAY_SCREEN_ITEMS_GRID_PALETTE, (u16*)OVERLAY_SCREEN_ITEMS_GRID_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ITEMS_GRID_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ITEMS_GRID_SPRITESHEET_INDEX, 1, 0);
            setSpriteViewSpacePosition(HOLDABLE_ITEMS_BASE + i, freezerBelongingsSlotsXCoordinates[i % 4], freezerBelongingsSlotsYCoordinates[i / 4], 256.0f);
            setSpriteColor(HOLDABLE_ITEMS_BASE + i, 255, 255, 255, 0);
            setSpriteBlendMode(HOLDABLE_ITEMS_BASE + i, SPRITE_BLEND_ALPHA_MODULATED);
            setBilinearFiltering(HOLDABLE_ITEMS_BASE + i, TRUE);
            startSpriteAnimation(HOLDABLE_ITEMS_BASE + i, getAnimationOffsetFromScript(heldItemsAnimationScripts, getItemAnimationIndex(gPlayer.belongingsSlots[i])), 0);
        
        }
        
    }

    if (gPlayer.heldItem) {
        dmaSprite(HOLDABLE_ITEMS_BASE + i, (u32)&_holdableItemsTextureSegmentRomStart, (u32)&_holdableItemsTextureSegmentRomEnd, (u32)&_holdableItemsAssetsIndexSegmentRomStart, (u32)&_holdableItemsAssetsIndexSegmentRomEnd, (u32) &_holdableItemsSpritesheetIndexSegmentRomStart, (u32)&_holdableItemsSpritesheetIndexSegmentRomEnd, (i * (OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_1_BASE, (i * (OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_2_BASE, (u16*)OVERLAY_SCREEN_ITEMS_GRID_PALETTE, (u16*)OVERLAY_SCREEN_ITEMS_GRID_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ITEMS_GRID_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ITEMS_GRID_SPRITESHEET_INDEX, 1, 0);
        setSpriteViewSpacePosition(HOLDABLE_ITEMS_BASE + i, freezerHeldItemXCoordinate, freezerHeldItemYCoordinate, 256.0f);
        setSpriteColor(HOLDABLE_ITEMS_BASE + i, 255, 255, 255, 0);
        setSpriteBlendMode(HOLDABLE_ITEMS_BASE + i, SPRITE_BLEND_ALPHA_MODULATED);
        setBilinearFiltering(HOLDABLE_ITEMS_BASE + i, TRUE);
        startSpriteAnimation(HOLDABLE_ITEMS_BASE + i, getAnimationOffsetFromScript(heldItemsAnimationScripts, getItemAnimationIndex(gPlayer.heldItem)), 0);
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", updateFreezerSelectionHighlight);

void updateFreezerSelectionHighlight(void) {

    if (overlayScreenTable.selectedScreenState == FREEZER_SLOTS) {

        if (overlayScreenTable.selectedCellIndex != NO_CELL_SELECTED) {
            
            if (overlayScreenTable.selectedPageNumber == overlayScreenTable.pageNumber) {
                setSpriteViewSpacePosition(INVENTORY_SELECTION_HIGHLIGHT, getFreezerItemXCoordinate(overlayScreenTable.selectedScreenState, overlayScreenTable.selectedCellIndex), getFreezerItemYCoordinate(overlayScreenTable.selectedScreenState, overlayScreenTable.selectedCellIndex), 16.0f);
                startSpriteAnimation(INVENTORY_SELECTION_HIGHLIGHT, 6, SPRITE_ANIMATION_MODE_LOOP);
            } else {
                resetAnimationState(INVENTORY_SELECTION_HIGHLIGHT);
            }
            
        } else {
            resetAnimationState(INVENTORY_SELECTION_HIGHLIGHT);
        }
        
    } else {

        if (overlayScreenTable.selectedCellIndex != NO_CELL_SELECTED) {
            setSpriteViewSpacePosition(INVENTORY_SELECTION_HIGHLIGHT, getFreezerItemXCoordinate(overlayScreenTable.selectedScreenState, overlayScreenTable.selectedCellIndex), getFreezerItemYCoordinate(overlayScreenTable.selectedScreenState, overlayScreenTable.selectedCellIndex), 16.0f);
            startSpriteAnimation(INVENTORY_SELECTION_HIGHLIGHT, 6, SPRITE_ANIMATION_MODE_LOOP);
        } else {
            resetAnimationState(INVENTORY_SELECTION_HIGHLIGHT);
        }
        
    } 
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeInFreezerElements);

void fadeInFreezerSprites(void) {
    
    u8 i;
    
    fadeInClock();
    
    updateSpriteAlpha(INVENTORY_TOP_SLOTS, 255, 24);
    updateSpriteAlpha(INVENTORY_BOTTOM_SLOTS, 255, 24);
    
    updateSpriteAlpha(FREEZER_AND_RUCKSACK_LABELS, 255, 24);
    
    updateSpriteAlpha(INVENTORY_CURRENT_ITEM_BORDER_1, 255, 24);
    updateSpriteAlpha(INVENTORY_CURRENT_ITEM_BORDER_2, 255, 24);
    
    for (i = 0; i < 9; i++) {
        if (freezerItemSlots[(overlayScreenTable.pageNumber * 8) + i]) {
            updateSpriteAlpha(STORED_ITEMS_BASE + i, 255, 24);
        }
    }

    for (i = 0; i < 9; i++) {
        if (gPlayer.belongingsSlots[i]) {
            updateSpriteAlpha(HOLDABLE_ITEMS_BASE + i, 255, 24);
        }
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeOutFreezerElements);

void fadeOutFreezerSprites(void) {

    u8 i;

    fadeOutClock();
    updateSpriteAlpha(INVENTORY_TOP_SLOTS, 0, 24);
    updateSpriteAlpha(INVENTORY_BOTTOM_SLOTS, 0, 24);
    updateSpriteAlpha(INVENTORY_KEY_ITEM_SLOTS, 0, 24);
    updateSpriteAlpha(FREEZER_AND_RUCKSACK_LABELS, 0, 24);
    updateSpriteAlpha(INVENTORY_CURRENT_ITEM_BORDER_1, 0, 24);
    updateSpriteAlpha(INVENTORY_CURRENT_ITEM_BORDER_2, 0, 24);

    for (i = 0; i < 9; i++) {
        if (freezerItemSlots[(overlayScreenTable.pageNumber * 8) + i]) {
            updateSpriteAlpha(STORED_ITEMS_BASE + i, 0, 24);
        }
    }

    for (i = 0; i < 9; i++) {
        if (gPlayer.belongingsSlots[i]) {
            updateSpriteAlpha(HOLDABLE_ITEMS_BASE + i, 0, 24);
        }
    }

    deactivateNumberSprites(0);
    deactivateNumberSprites(1);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", freezerScreenCallback);

// freezer callback function
void freezerScreenCallback(void) {

    bool set = FALSE;

    u8 itemIndex;
    u8 type;
    
    switch (overlayScreenTable.screenState) {
        
        case OVERLAY_STATE_LOAD:
            loadFreezerScreenSprites();
            overlayScreenTable.screenState = OVERLAY_STATE_FADE_IN;
            break;
        
        case OVERLAY_STATE_FADE_IN:
            if (checkSpriteRGBAUpdateFinished(FREEZER_AND_RUCKSACK_LABELS)) {
                startSpriteAnimation(CURSOR_HAND, 3, 0);
                overlayScreenTable.screenState = FREEZER_SLOTS;
            }
            break;
        
        case OVERLAY_STATE_FADE_OUT:
            if (checkSpriteRGBAUpdateFinished(FREEZER_AND_RUCKSACK_LABELS)) {
                closeOverlayScreen();
                overlayScreenTable.screenState = OVERLAY_STATE_EXIT;
            }
            break;
        
        case OVERLAY_STATE_EXIT:
            deactivateSprite(CHECKERBOARD_BACKGROUND);
            resumeGameplay();
            exitOverlayScreen();
            break;
        
        case OVERLAY_STATE_WAIT_FOR_MESSAGE:
            if (checkAnyMessageBoxTextFinished()) {
                overlayScreenTable.screenState = overlayScreenTable.returnScreenState;
            }
            break;

        case FREEZER_SLOTS:
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                
                if (!set) {
                    
                    overlayScreenTable.previousCellIndex = overlayScreenTable.cellIndex;
                    
                    if (overlayScreenTable.cellIndex < 4) {
                        overlayScreenTable.cellIndex += 4;
                    } else {
                        overlayScreenTable.cellIndex -= 4;
                        overlayScreenTable.screenState = FREEZER_BELONGINGS;
                    }

                    playSfx(MOVE_CURSOR_SFX);
                    set = TRUE;
                    
                }
                
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                
                if (!set) {
                    
                    overlayScreenTable.previousCellIndex = overlayScreenTable.cellIndex;
                    
                    if (overlayScreenTable.cellIndex >= 4) {
                        overlayScreenTable.cellIndex -= 4;
                    } else {
                        overlayScreenTable.cellIndex = CURRENT_ITEM_CELL;
                        overlayScreenTable.screenState = FREEZER_BELONGINGS;
                    }
                
                    playSfx(MOVE_CURSOR_SFX);
                    set = TRUE;
                
                }
                
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_EAST)) {
                
                if (!set) {
                    
                    overlayScreenTable.previousCellIndex = overlayScreenTable.cellIndex;
                    
                    if ((overlayScreenTable.cellIndex != 3) && (overlayScreenTable.cellIndex != 7)) {
                        
                        overlayScreenTable.cellIndex++;
                        playSfx(MOVE_CURSOR_SFX);
                        
                    } else if (overlayScreenTable.pageNumber != 3) {
                        
                        if (overlayScreenTable.cellIndex == 3) {
                            overlayScreenTable.cellIndex = 0;
                        } else {
                            overlayScreenTable.cellIndex = 4;
                        }
                        
                        overlayScreenTable.pageNumber++;
                        
                        loadFreezerItemSprites();
                        updateFreezerSelectionHighlight();
                        
                        playSfx(MOVE_CURSOR_SFX);
                        
                    }
                    
                    set = TRUE;
                    
                }
                
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_WEST)) {

                if (!set) {

                    if (overlayScreenTable.cellIndex != CURRENT_ITEM_CELL) {

                       overlayScreenTable.previousCellIndex = overlayScreenTable.cellIndex;
                        
                        if (overlayScreenTable.cellIndex && overlayScreenTable.cellIndex != 4) {
                            
                            overlayScreenTable.cellIndex--;
                            playSfx(MOVE_CURSOR_SFX);
                            
                        } else if (overlayScreenTable.pageNumber) {

                            if (overlayScreenTable.cellIndex == 0) {
                                overlayScreenTable.cellIndex = 3;
                            } else {
                                overlayScreenTable.cellIndex = 7;
                            }

                            overlayScreenTable.pageNumber--;
                            
                            loadFreezerItemSprites();
                            updateFreezerSelectionHighlight();

                            playSfx(MOVE_CURSOR_SFX);
                            
                        }

                        set = TRUE;
                        
                    }
                
                }
                    
            }

            if (overlayScreenTable.pageNumber) {
                showLeftArrow(-96.0f, 16.0f);
            } else {
                hideLeftArrow();
            }
            if (overlayScreenTable.pageNumber != 3) {
                showRightArrow(96.0f, 16.0f);
            } else {
                hideRightArrow();
            }
    
            break;

        case FREEZER_BELONGINGS:

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                
                if (!set) {
                    
                    if (overlayScreenTable.cellIndex == CURRENT_ITEM_CELL) {
                        overlayScreenTable.cellIndex = 1;
                        overlayScreenTable.screenState = FREEZER_SLOTS;
                    } else if (overlayScreenTable.cellIndex < 4) {
                        overlayScreenTable.cellIndex += 4;
                    }
                    
                    playSfx(MOVE_CURSOR_SFX);
                    set = TRUE;
                
                }
                
            }

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                
                if (!set) {
                    
                    if (overlayScreenTable.cellIndex != CURRENT_ITEM_CELL) {
                        
                        if (overlayScreenTable.cellIndex >= 4) {
                            overlayScreenTable.cellIndex -= 4;
                        } else {
                            overlayScreenTable.cellIndex += 4;
                            overlayScreenTable.screenState = FREEZER_SLOTS;
                        }
                        
                        playSfx(MOVE_CURSOR_SFX);
                        set = TRUE;
                    
                    }
                }
                
            }
    
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_EAST)) {
                    
                if (!set) {
                    
                    if (overlayScreenTable.cellIndex != CURRENT_ITEM_CELL) {
                        
                        if ((overlayScreenTable.cellIndex != 3) && (overlayScreenTable.cellIndex != 7)) {
                            overlayScreenTable.cellIndex++;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                    
                        set = TRUE;
                    
                    }
                    
                }
            }
    
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_WEST)) {
    
                if (!set) {
                    
                    if (overlayScreenTable.cellIndex != CURRENT_ITEM_CELL) {
                        
                        if (overlayScreenTable.cellIndex && overlayScreenTable.cellIndex != 4) {
                            overlayScreenTable.cellIndex--;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                        
                        set = TRUE;
                        
                    }
                    
                }
                        
            }
 
            if (overlayScreenTable.pageNumber) {
                showLeftArrow(-96.0f, 16.0f);
            } else {
                hideLeftArrow();
            }
            if (overlayScreenTable.pageNumber != 3) {
                showRightArrow(96.0f, 16.0f);
            } else {
                hideRightArrow();
            }
        
        break;
    
    }

    if (4 < overlayScreenTable.screenState && overlayScreenTable.screenState < 7) {
                
        if (checkButtonPressed(CONTROLLER_1, BUTTON_B)) {
        
            if (!set) {
                
                if (overlayScreenTable.selectedCellIndex != NO_CELL_SELECTED) {
                    overlayScreenTable.cellIndex = overlayScreenTable.selectedCellIndex;
                    overlayScreenTable.selectedCellIndex = NO_CELL_SELECTED;
                    overlayScreenTable.screenState = overlayScreenTable.selectedScreenState;
                    overlayScreenTable.pageNumber = overlayScreenTable.selectedPageNumber;
                    loadFreezerItemSprites();
                    updateFreezerSelectionHighlight();
                } else {
                    fadeOutFreezerSprites();
                    resetAnimationState(CURSOR_HAND);
                    hideLeftArrow();
                    hideRightArrow();
                    deactivateSprite(INVENTORY_SELECTION_HIGHLIGHT);
                    overlayScreenTable.screenState = OVERLAY_STATE_FADE_OUT;
                }
    
                playSfx(CLOSE_SFX);
                set = TRUE;
                
            }
            
        }
    
        if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
            
            if (!set) {

                if (overlayScreenTable.selectedCellIndex != NO_CELL_SELECTED) {
                    
                    if (isFreezerItemSwappable()) {
                        swapFreezerItems();
                        overlayScreenTable.cellIndex = overlayScreenTable.selectedCellIndex;
                        overlayScreenTable.selectedCellIndex = NO_CELL_SELECTED;
                        overlayScreenTable.screenState = overlayScreenTable.selectedScreenState;
                        overlayScreenTable.pageNumber = overlayScreenTable.selectedPageNumber;
                        loadFreezerItemSprites();
                        updateFreezerSelectionHighlight();
                        playSfx(SELECT_1_SFX);
                    } else {
                        playSfx(INVALID_BUZZ_SFX);
                    }
                    
                } else {

                    if (isFreezerItemSwappable()) {
                        overlayScreenTable.selectedCellIndex = overlayScreenTable.cellIndex;
                        overlayScreenTable.selectedScreenState = overlayScreenTable.screenState;
                        overlayScreenTable.selectedPageNumber = overlayScreenTable.pageNumber;
                        updateFreezerSelectionHighlight();
                        playSfx(SELECT_1_SFX);
                    } else {
                        playSfx(INVALID_BUZZ_SFX);
                    }
                    
                }
    
                set = TRUE;
            
            }
            
        }
        
        if (checkButtonPressed(CONTROLLER_1, BUTTON_Z)) {
            
            if (!set) {

                itemIndex = 0;
                type = ITEM_DESCRIPTION_HELD_ITEM;
                
                switch (overlayScreenTable.screenState) {

                    case FREEZER_BELONGINGS:
                        itemIndex = gPlayer.belongingsSlots[overlayScreenTable.cellIndex];
                        break;
                    
                    case FREEZER_SLOTS:
                        itemIndex = freezerItemSlots[(overlayScreenTable.pageNumber * 8) + overlayScreenTable.cellIndex];
                        break;
                    
                }

                if (itemIndex) {
                    setItemDescriptionVariable(type, itemIndex);
                    overlayScreenTable.returnScreenState = overlayScreenTable.screenState;
                    overlayScreenTable.screenState = OVERLAY_STATE_WAIT_FOR_MESSAGE;
                }
                 
            }
            
        }
    
        if (4 < overlayScreenTable.screenState && overlayScreenTable.screenState < 7) {
            setSpriteViewSpacePosition(CURSOR_HAND, getFreezerItemXCoordinate(overlayScreenTable.screenState, overlayScreenTable.cellIndex) - 16.0f, getFreezerItemYCoordinate(overlayScreenTable.screenState, overlayScreenTable.cellIndex) - 8.0f, 256.0f);
            resetFreezerSpriteColors();
        }
    
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", getFreezerItemXCoordinate);

inline f32 getFreezerItemXCoordinate(u8 screenState, u8 cellIndex) {

    f32 res;
    
    switch (screenState) {
        
        case FREEZER_SLOTS:
            res = freezerSlotsXCoordinates[cellIndex % 4];
            break;
        
        case FREEZER_BELONGINGS:
            
            if (cellIndex < 8) {
                res = freezerBelongingsSlotsXCoordinates[cellIndex % 4];
            } else {
                res = freezerHeldItemXCoordinate;
            }
            
            break;
        
    }

    return res;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", getFreezerItemYCoordinate);

inline f32 getFreezerItemYCoordinate(u8 screenState, u8 cellIndex) {

    f32 res;
    
    switch (screenState) {

        case FREEZER_SLOTS:
            res = freezerSlotsYCoordinates[cellIndex / 4];
            break;
        
        case FREEZER_BELONGINGS:

            if (cellIndex < 8) {
                res = freezerBelongingsSlotsYCoordinates[cellIndex / 4];
            } else {
                res = freezerHeldItemYCoordinate;
            }
            
            break;
        
    }

    return res;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", resetFreezerSpriteColors);

void resetFreezerSpriteColors(void) {

    u8 i;

    setSpriteColor(INVENTORY_TOP_SLOTS, 128, 128, 128, 255);
    setSpriteColor(INVENTORY_BOTTOM_SLOTS, 128, 128, 128, 255);
    setSpriteColor(INVENTORY_TOP_SLOTS, 255, 255, 255, 255);
    setSpriteColor(INVENTORY_BOTTOM_SLOTS, 255, 255, 255, 255);

    for (i = 0; i < 9; i++) {

        if (freezerItemSlots[(overlayScreenTable.pageNumber * 8) + i]) {
            setSpriteColor(STORED_ITEMS_BASE + i, 255, 255, 255, 255);
        }
        
    }

    for (i = 0; i < 9; i++) {
        
        if (gPlayer.belongingsSlots[i] != 0) {
            setSpriteColor(HOLDABLE_ITEMS_BASE + i, 255, 255, 255, 255);
        }
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", isFreezerItemSwappable);

bool isFreezerItemSwappable(void) {
    
    bool result = FALSE;
    u8 itemIndex;
    
    switch (overlayScreenTable.screenState) {

        case FREEZER_SLOTS:
            itemIndex = freezerItemSlots[(overlayScreenTable.pageNumber * 8) + overlayScreenTable.cellIndex];
            break;
        case FREEZER_BELONGINGS:
            itemIndex = gPlayer.belongingsSlots[overlayScreenTable.cellIndex];
            break;
        
    }

    if (getItemFlags(itemIndex) & ITEM_FREEZER_STORABLE) {
        result = TRUE;
    }

    if (itemIndex == 0) {
        result = TRUE;
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", swapFreezerItems);

void swapFreezerItems(void) {

    u8 swappedItem;

    switch (overlayScreenTable.screenState) {

        case FREEZER_SLOTS:

            swappedItem = freezerItemSlots[(overlayScreenTable.pageNumber * 8) + overlayScreenTable.cellIndex];
            
            if (overlayScreenTable.selectedScreenState == overlayScreenTable.screenState) {
                freezerItemSlots[(overlayScreenTable.pageNumber * 8) + overlayScreenTable.cellIndex] = freezerItemSlots[(overlayScreenTable.selectedPageNumber * 8) + overlayScreenTable.selectedCellIndex];
                freezerItemSlots[(overlayScreenTable.selectedPageNumber * 8) + overlayScreenTable.selectedCellIndex] = swappedItem;
            } else {
                freezerItemSlots[(overlayScreenTable.pageNumber * 8) + overlayScreenTable.cellIndex] = gPlayer.belongingsSlots[overlayScreenTable.selectedCellIndex];
                gPlayer.belongingsSlots[overlayScreenTable.selectedCellIndex] = swappedItem;
            }

            break;

        case FREEZER_BELONGINGS:

            swappedItem = gPlayer.belongingsSlots[overlayScreenTable.cellIndex];
            
            if (overlayScreenTable.selectedScreenState == overlayScreenTable.screenState) {
                gPlayer.belongingsSlots[overlayScreenTable.cellIndex] = gPlayer.belongingsSlots[overlayScreenTable.selectedCellIndex];
                gPlayer.belongingsSlots[overlayScreenTable.selectedCellIndex] = swappedItem;
            } else {
                gPlayer.belongingsSlots[overlayScreenTable.cellIndex] = freezerItemSlots[(overlayScreenTable.selectedPageNumber * 8) + overlayScreenTable.selectedCellIndex];
                freezerItemSlots[(overlayScreenTable.selectedPageNumber * 8) + overlayScreenTable.selectedCellIndex] = swappedItem;
            }

        break;
        
    }
    
}

/* end of freezer functions */


/* cabinet functions */

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadCabinetScreenCallback);

// cabinet load callback
void loadCabinetScreenCallback(void) {
    
    openOverlayScreen();
    
    dmaSprite(CHECKERBOARD_BACKGROUND, (u32)&_checkerboardBackgroundTextureSegmentRomStart, (u32)&_checkerboardBackgroundTextureSegmentRomEnd, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomStart, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_BACKGROUND_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_BACKGROUND_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(CHECKERBOARD_BACKGROUND, 0.0f, 0.0f, 0.0f);
    setSpriteScale(CHECKERBOARD_BACKGROUND, 2.0f, 2.0f, 1.0f);
    setBilinearFiltering(CHECKERBOARD_BACKGROUND, TRUE);
    setSpriteColor(CHECKERBOARD_BACKGROUND, 255, 255, 255, 255);
    startSpriteAnimation(CHECKERBOARD_BACKGROUND, 0, 0);
    
    overlayScreenTable.cellIndex = 0;
    overlayScreenTable.previousCellIndex = 0;
    overlayScreenTable.pageNumber = 0;
    overlayScreenTable.selectedCellIndex = NO_CELL_SELECTED;
    overlayScreenTable.selectedPageNumber = 0;
    overlayScreenTable.screenState = OVERLAY_STATE_LOAD;
    
    setMainLoopCallbackFunctionIndex(CABINET);
    
}

// INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadCabinetScreenSprites);

void loadCabinetScreenSprites(void) {

    loadClockSprites();

    setMoneySprites();
    
    dmaSprite(INVENTORY_TOP_SLOTS, (u32)&_inventoryScreenTextureSegmentRomStart, (u32)&_inventoryScreenTextureSegmentRomEnd, (u32)&_inventoryScreenAssetsIndexSegmentRomStart, (u32)&_inventoryScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(INVENTORY_TOP_SLOTS, 42.0f, 0.0f, 8.0f);
    setSpriteColor(INVENTORY_TOP_SLOTS, 255, 255, 255, 0);
    setSpriteBlendMode(INVENTORY_TOP_SLOTS, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(INVENTORY_TOP_SLOTS, TRUE);
    startSpriteAnimation(INVENTORY_TOP_SLOTS, 0, 0);
    
    dmaSprite(INVENTORY_BOTTOM_SLOTS, (u32)&_inventoryScreenTextureSegmentRomStart, (u32)&_inventoryScreenTextureSegmentRomEnd, (u32)&_inventoryScreenAssetsIndexSegmentRomStart, (u32)&_inventoryScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(INVENTORY_BOTTOM_SLOTS, 42.0f, -80.0f, 8.0f);
    setSpriteColor(INVENTORY_BOTTOM_SLOTS, 255, 255, 255, 0);
    setSpriteBlendMode(INVENTORY_BOTTOM_SLOTS, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(INVENTORY_BOTTOM_SLOTS, TRUE);
    startSpriteAnimation(INVENTORY_BOTTOM_SLOTS, 0, 0);

    dmaSprite(CABINET_AND_RUCKSACK_LABELS, (u32)&_inventoryScreenTextureSegmentRomStart, (u32)&_inventoryScreenTextureSegmentRomEnd, (u32)&_inventoryScreenAssetsIndexSegmentRomStart, (u32)&_inventoryScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(CABINET_AND_RUCKSACK_LABELS, 0.0f, 0.0f, 16.0f);
    setSpriteColor(CABINET_AND_RUCKSACK_LABELS, 255, 255, 255, 0);
    setSpriteBlendMode(CABINET_AND_RUCKSACK_LABELS, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(CABINET_AND_RUCKSACK_LABELS, TRUE);
    startSpriteAnimation(CABINET_AND_RUCKSACK_LABELS, 5, 3);
    
    dmaSprite(INVENTORY_CURRENT_ITEM_BORDER_1, (u32)&_inventoryScreenTextureSegmentRomStart, (u32)&_inventoryScreenTextureSegmentRomEnd, (u32)&_inventoryScreenAssetsIndexSegmentRomStart, (u32)&_inventoryScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(INVENTORY_CURRENT_ITEM_BORDER_1, 0.0f, 80.0f, 8.0f);
    setSpriteColor(INVENTORY_CURRENT_ITEM_BORDER_1, 255, 255, 255, 0);
    setSpriteBlendMode(INVENTORY_CURRENT_ITEM_BORDER_1, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(INVENTORY_CURRENT_ITEM_BORDER_1, TRUE);
    startSpriteAnimation(INVENTORY_CURRENT_ITEM_BORDER_1, 2, 0);
    setSpritePaletteIndex(INVENTORY_CURRENT_ITEM_BORDER_1, 2);
    
    dmaSprite(CURSOR_HAND, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(CURSOR_HAND, getFreezerItemXCoordinate(overlayScreenTable.screenState, overlayScreenTable.cellIndex) - 16.0f, getFreezerItemYCoordinate(overlayScreenTable.screenState, overlayScreenTable.cellIndex) - 8.0f, 32.0f);
    setBilinearFiltering(CURSOR_HAND, TRUE);
    setSpriteColor(CURSOR_HAND, 255, 255, 255, 255);
    
    dmaSprite(INVENTORY_SELECTION_HIGHLIGHT, (u32)&_inventoryScreenTextureSegmentRomStart, (u32)&_inventoryScreenTextureSegmentRomEnd, 
              (u32)&_inventoryScreenAssetsIndexSegmentRomStart, (u32)&_inventoryScreenAssetsIndexSegmentRomEnd, 
              NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(INVENTORY_SELECTION_HIGHLIGHT, 0.0f, 0.0f, 24.0f);
    setBilinearFiltering(INVENTORY_SELECTION_HIGHLIGHT, TRUE);
    setSpriteColor(INVENTORY_SELECTION_HIGHLIGHT, 255, 255, 255, 255);
    
    loadNavigationArrows();
    loadCabinetItemSprites();
    fadeInCabinetSprites();
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadCabinetItemSprites);

// cabinet
void loadCabinetItemSprites(void) {

    u8 i;
    
    for (i = 0; i < 9; i++) {
        resetAnimationState(STORED_ITEMS_BASE + i);
    }

    for (i = 0; i < 8; i++) {

        if (cabinetItemSlots[(overlayScreenTable.pageNumber * 8) + i]) {

            dmaSprite(STORED_ITEMS_BASE + i, (u32)&_holdableItemsTextureSegmentRomStart, (u32)&_holdableItemsTextureSegmentRomEnd, (u32)&_holdableItemsAssetsIndexSegmentRomStart, (u32)&_holdableItemsAssetsIndexSegmentRomEnd, (u32) &_holdableItemsSpritesheetIndexSegmentRomStart, (u32)&_holdableItemsSpritesheetIndexSegmentRomEnd, (((i * 2) + i) << 9) + OVERLAY_SCREEN_TOOL_SPRITES_TEXTURE_1_BASE, (((i * 2) + i) << 9) + OVERLAY_SCREEN_TOOL_SPRITES_TEXTURE_2_BASE, (u16*)OVERLAY_SCREEN_TOOL_SPRITES_PALETTE, (u16*)OVERLAY_SCREEN_TOOL_SPRITES_ANIM_METADATA, (u8*)OVERLAY_SCREEN_TOOL_SPRITES_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_TOOL_SPRITES_SPRITESHEET_INDEX, 1, 0);
            
            setSpriteViewSpacePosition(STORED_ITEMS_BASE + i, cabinetSlotsXCoordinates[i % 4], cabinetSlotsYCoordinates[i / 4], 256.0f);

            setSpriteColor(STORED_ITEMS_BASE + i, 255, 255, 255, 0);
            setSpriteBlendMode(STORED_ITEMS_BASE + i, SPRITE_BLEND_ALPHA_MODULATED);
            setBilinearFiltering(STORED_ITEMS_BASE + i, TRUE);
            startSpriteAnimation(STORED_ITEMS_BASE + i, getAnimationOffsetFromScript(heldItemsAnimationScripts, getItemAnimationIndex(cabinetItemSlots[(overlayScreenTable.pageNumber * 8) + i])), 0);
        
        }
        
    }

    for (i = 0; i < 9; i++) {
        resetAnimationState(HOLDABLE_ITEMS_BASE + i);
    }

    for (i = 0; i < 8; i++) {

        if (gPlayer.belongingsSlots[i]) {
            
            dmaSprite(HOLDABLE_ITEMS_BASE + i, (u32)&_holdableItemsTextureSegmentRomStart, (u32)&_holdableItemsTextureSegmentRomEnd, (u32)&_holdableItemsAssetsIndexSegmentRomStart, (u32)&_holdableItemsAssetsIndexSegmentRomEnd, (u32) &_holdableItemsSpritesheetIndexSegmentRomStart, (u32)&_holdableItemsSpritesheetIndexSegmentRomEnd, (i * (OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_1_BASE, (i * (OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_2_BASE, (u16*)OVERLAY_SCREEN_ITEMS_GRID_PALETTE, (u16*)OVERLAY_SCREEN_ITEMS_GRID_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ITEMS_GRID_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ITEMS_GRID_SPRITESHEET_INDEX, 1, 0);
            
            setSpriteViewSpacePosition(HOLDABLE_ITEMS_BASE + i, cabinetBelongingsSlotsXCoordinates[i % 4], cabinetBelongingsSlotsYCoordinates[i / 4], 256.0f);

            setSpriteColor(HOLDABLE_ITEMS_BASE + i, 255, 255, 255, 0);
            setSpriteBlendMode(HOLDABLE_ITEMS_BASE + i, SPRITE_BLEND_ALPHA_MODULATED);
            setBilinearFiltering(HOLDABLE_ITEMS_BASE + i, TRUE);
            startSpriteAnimation(HOLDABLE_ITEMS_BASE + i, getAnimationOffsetFromScript(heldItemsAnimationScripts, getItemAnimationIndex(gPlayer.belongingsSlots[i])), 0);
        
        }
        
    }

    if (gPlayer.heldItem) {
        dmaSprite(HOLDABLE_ITEMS_BASE + i, (u32)&_holdableItemsTextureSegmentRomStart, (u32)&_holdableItemsTextureSegmentRomEnd, (u32)&_holdableItemsAssetsIndexSegmentRomStart, (u32)&_holdableItemsAssetsIndexSegmentRomEnd, (u32) &_holdableItemsSpritesheetIndexSegmentRomStart, (u32)&_holdableItemsSpritesheetIndexSegmentRomEnd, (i * (OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_1_BASE, (i * (OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_SIZE * 2)) + OVERLAY_SCREEN_HOLDABLE_ITEMS_TEXTURE_2_BASE, (u16*)OVERLAY_SCREEN_ITEMS_GRID_PALETTE, (u16*)OVERLAY_SCREEN_ITEMS_GRID_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ITEMS_GRID_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ITEMS_GRID_SPRITESHEET_INDEX, 1, 0);
        setSpriteViewSpacePosition(HOLDABLE_ITEMS_BASE + i, cabinetHeldItemXCoordinate, cabinetHeldItemYCoordinate, 256.0f);
        setSpriteColor(HOLDABLE_ITEMS_BASE + i, 255, 255, 255, 0);
        setSpriteBlendMode(HOLDABLE_ITEMS_BASE + i, SPRITE_BLEND_ALPHA_MODULATED);
        setBilinearFiltering(HOLDABLE_ITEMS_BASE + i, TRUE);
        startSpriteAnimation(HOLDABLE_ITEMS_BASE + i, getAnimationOffsetFromScript(heldItemsAnimationScripts, getItemAnimationIndex(gPlayer.heldItem)), 0);
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", updateCabinetSelectionHighlight);

void updateCabinetSelectionHighlight(void) {

    if (overlayScreenTable.selectedScreenState == CABINET_SLOTS) {

        if (overlayScreenTable.selectedCellIndex != NO_CELL_SELECTED) {
            
            if (overlayScreenTable.selectedPageNumber == overlayScreenTable.pageNumber) {
                setSpriteViewSpacePosition(INVENTORY_SELECTION_HIGHLIGHT, getCabinetItemXCoordinate(overlayScreenTable.selectedScreenState, overlayScreenTable.selectedCellIndex), getCabinetItemYCoordinate(overlayScreenTable.selectedScreenState, overlayScreenTable.selectedCellIndex), 16.0f);
                startSpriteAnimation(INVENTORY_SELECTION_HIGHLIGHT, 6, SPRITE_ANIMATION_MODE_LOOP);
            } else {
                resetAnimationState(INVENTORY_SELECTION_HIGHLIGHT);
            }
            
        } else {
            resetAnimationState(INVENTORY_SELECTION_HIGHLIGHT);
        }
        
    } else {

        if (overlayScreenTable.selectedCellIndex != NO_CELL_SELECTED) {
            setSpriteViewSpacePosition(INVENTORY_SELECTION_HIGHLIGHT, getCabinetItemXCoordinate(overlayScreenTable.selectedScreenState, overlayScreenTable.selectedCellIndex), getCabinetItemYCoordinate(overlayScreenTable.selectedScreenState, overlayScreenTable.selectedCellIndex), 16.0f);
            startSpriteAnimation(INVENTORY_SELECTION_HIGHLIGHT, 6, SPRITE_ANIMATION_MODE_LOOP);
        } else {
            resetAnimationState(INVENTORY_SELECTION_HIGHLIGHT);
        }
        
    } 
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeInCabinetElements);

void fadeInCabinetSprites(void) {
    
    u8 i;

    fadeInClock();

    updateSpriteAlpha(INVENTORY_TOP_SLOTS, 255, 24);
    updateSpriteAlpha(INVENTORY_BOTTOM_SLOTS, 255, 24);

    updateSpriteAlpha(CABINET_AND_RUCKSACK_LABELS, 255, 24);
    
    updateSpriteAlpha(INVENTORY_CURRENT_ITEM_BORDER_1, 255, 24);
    updateSpriteAlpha(INVENTORY_CURRENT_ITEM_BORDER_2, 255, 24);

    for (i = 0; i < 9; i++) {
        if (cabinetItemSlots[(overlayScreenTable.pageNumber * 8) + i]) {
            updateSpriteAlpha(STORED_ITEMS_BASE + i, 255, 24);
        }
    }

    for (i = 0; i < 9; i++) {
        if (gPlayer.belongingsSlots[i]) {
            updateSpriteAlpha(HOLDABLE_ITEMS_BASE + i, 255, 24);
        }
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeOutCabinetElements);

void fadeOutCabinetSprites(void) {

    u8 i;

    fadeOutClock();

    updateSpriteAlpha(INVENTORY_TOP_SLOTS, 0, 24);
    updateSpriteAlpha(INVENTORY_BOTTOM_SLOTS, 0, 24);
    updateSpriteAlpha(INVENTORY_KEY_ITEM_SLOTS, 0, 24);
    updateSpriteAlpha(CABINET_AND_RUCKSACK_LABELS, 0, 24);
    updateSpriteAlpha(INVENTORY_CURRENT_ITEM_BORDER_1, 0, 24);
    updateSpriteAlpha(INVENTORY_CURRENT_ITEM_BORDER_2, 0, 24);

    for (i = 0; i < 9; i++) {

        if (cabinetItemSlots[(overlayScreenTable.pageNumber * 8) + i]) {
            updateSpriteAlpha(STORED_ITEMS_BASE + i, 0, 24);
        }
        
    }
    
    for (i = 0; i < 9; i++) {
        
        if (gPlayer.belongingsSlots[i] != 0) {
            updateSpriteAlpha(HOLDABLE_ITEMS_BASE + i, 0, 24);
        }
        
    }

    deactivateNumberSprites(0);
    deactivateNumberSprites(1);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", cabinetScreenCallback);

// cabinet screen main loop callback
void cabinetScreenCallback(void) {

    bool set = FALSE;
    
    u8 itemIndex;
    u8 type;

    switch (overlayScreenTable.screenState) {

        case OVERLAY_STATE_LOAD:
            loadCabinetScreenSprites();
            overlayScreenTable.screenState = OVERLAY_STATE_FADE_IN;
            break;
            
        case OVERLAY_STATE_FADE_IN:
            if (checkSpriteRGBAUpdateFinished(CABINET_AND_RUCKSACK_LABELS)) {
                startSpriteAnimation(CURSOR_HAND, 3, 0);
                overlayScreenTable.screenState = CABINET_SLOTS;
            }
            break;
            
        case OVERLAY_STATE_FADE_OUT:
            if (checkSpriteRGBAUpdateFinished(CABINET_AND_RUCKSACK_LABELS)) {
                closeOverlayScreen();
                overlayScreenTable.screenState = OVERLAY_STATE_EXIT;
            }
            break;
            
        case OVERLAY_STATE_EXIT:
            deactivateSprite(CHECKERBOARD_BACKGROUND);
            resumeGameplay();
            exitOverlayScreen();
            break;
            
        case OVERLAY_STATE_WAIT_FOR_MESSAGE:
            if (checkAnyMessageBoxTextFinished()) {
                overlayScreenTable.screenState = overlayScreenTable.returnScreenState;
            }
            break;
    
        case CABINET_SLOTS:
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                    
                if (!set) {
                    
                    overlayScreenTable.previousCellIndex = overlayScreenTable.cellIndex;
                    
                    if (overlayScreenTable.cellIndex < 4) {
                        overlayScreenTable.cellIndex += 4;
                    } else {
                        overlayScreenTable.cellIndex -= 4;
                        overlayScreenTable.screenState = CABINET_BELONGINGS;
                    }

                    playSfx(MOVE_CURSOR_SFX);
                    set = TRUE;
                    
                }
                
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                
                if (!set) {
                    
                    overlayScreenTable.previousCellIndex = overlayScreenTable.cellIndex;
                    
                    if (overlayScreenTable.cellIndex >= 4) {
                        overlayScreenTable.cellIndex -= 4;
                    } else {
                        overlayScreenTable.cellIndex = CURRENT_ITEM_CELL;
                        overlayScreenTable.screenState = CABINET_BELONGINGS;
                    }
                
                    playSfx(MOVE_CURSOR_SFX);
                    set = TRUE;
                
                }
                
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_EAST)) {
                
                if (!set) {
                    
                    overlayScreenTable.previousCellIndex = overlayScreenTable.cellIndex;
                    
                    if ((overlayScreenTable.cellIndex != 3) && (overlayScreenTable.cellIndex != 7)) {
                        
                        overlayScreenTable.cellIndex++;
                        playSfx(MOVE_CURSOR_SFX);
                        
                    } else if (overlayScreenTable.pageNumber != 3) {
                        
                        if (overlayScreenTable.cellIndex == 3) {
                            overlayScreenTable.cellIndex = 0;
                        } else {
                            overlayScreenTable.cellIndex = 4;
                        }
                        
                        overlayScreenTable.pageNumber++;
                        
                        loadCabinetItemSprites();
                        updateCabinetSelectionHighlight();
                        
                        playSfx(MOVE_CURSOR_SFX);
                        
                    }
                    
                    set = TRUE;
                    
                }
                
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_WEST)) {

                if (!set) {

                    if (overlayScreenTable.cellIndex != CURRENT_ITEM_CELL) {

                       overlayScreenTable.previousCellIndex = overlayScreenTable.cellIndex;
                        
                        if (overlayScreenTable.cellIndex && overlayScreenTable.cellIndex != 4) {
                            
                            overlayScreenTable.cellIndex--;
                            playSfx(MOVE_CURSOR_SFX);
                            
                        } else if (overlayScreenTable.pageNumber) {

                            if (overlayScreenTable.cellIndex == 0) {
                                overlayScreenTable.cellIndex = 3;
                            } else {
                                overlayScreenTable.cellIndex = 7;
                            }

                            overlayScreenTable.pageNumber--;
                            loadCabinetItemSprites();
                            updateCabinetSelectionHighlight();

                            playSfx(MOVE_CURSOR_SFX);
                            
                        }

                        set = TRUE;
                        
                    }
                
                }
                    
            }

            if (overlayScreenTable.pageNumber) {
                showLeftArrow(-96.0f, 16.0f);
            } else {
                hideLeftArrow();
            }
            if (overlayScreenTable.pageNumber != 3) {
                showRightArrow(96.0f, 16.0f);
            } else {
                hideRightArrow();
            }
    
            break;

        case CABINET_BELONGINGS:

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                    
                if (!set) {
                    
                    if (overlayScreenTable.cellIndex == CURRENT_ITEM_CELL) {
                        overlayScreenTable.cellIndex = 1;
                        overlayScreenTable.screenState = CABINET_SLOTS;
                        playSfx(MOVE_CURSOR_SFX);
                    } else if (overlayScreenTable.cellIndex < 4) {
                        overlayScreenTable.cellIndex += 4;
                        playSfx(MOVE_CURSOR_SFX);
                    }

                    set = TRUE;
                    
                }
                
            }

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
            
                if (!set) {
                    
                    
                    if (overlayScreenTable.cellIndex != CURRENT_ITEM_CELL) {

                        if (overlayScreenTable.cellIndex >= 4) {
                            overlayScreenTable.cellIndex -= 4;
                        } else {
                            overlayScreenTable.cellIndex += 4;
                            overlayScreenTable.screenState = CABINET_SLOTS;
                        }
                        
                        playSfx(MOVE_CURSOR_SFX);
                        set = TRUE;
                        
                    }
                
                }
                
            }

              if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_EAST)) {
                
                if (!set) {
                    
                    if (overlayScreenTable.cellIndex != CURRENT_ITEM_CELL) {

                        if (overlayScreenTable.cellIndex != 3 && overlayScreenTable.cellIndex != 7) {
                            overlayScreenTable.cellIndex++;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                        
                        set = TRUE;
    
                    }
                    
                }
                
            }

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_WEST)) {

                if (!set) {

                    if (overlayScreenTable.cellIndex != CURRENT_ITEM_CELL) {

                        if (overlayScreenTable.cellIndex != 0 && overlayScreenTable.cellIndex != 4) {
                            overlayScreenTable.cellIndex--;
                            playSfx(MOVE_CURSOR_SFX);
                        }

                        set = TRUE;
                        
                    }
                    
                }
            
            }

            if (overlayScreenTable.pageNumber) {
                showLeftArrow(-96.0f, 16.0f);
            } else {
                hideLeftArrow();
            }
            if (overlayScreenTable.pageNumber != 3) {
                showRightArrow(96.0f, 16.0f);
            } else {
                hideRightArrow();
            }
            
            break;
    
    }

    if (4 < overlayScreenTable.screenState && overlayScreenTable.screenState < 102) {

        if (checkButtonPressed(CONTROLLER_1, BUTTON_B)) {
            
            if (!set) {

                if (overlayScreenTable.selectedCellIndex != NO_CELL_SELECTED) {

                    overlayScreenTable.cellIndex = overlayScreenTable.selectedCellIndex;
                    overlayScreenTable.selectedCellIndex = NO_CELL_SELECTED;
                    overlayScreenTable.screenState = overlayScreenTable.selectedScreenState;
                    overlayScreenTable.pageNumber = overlayScreenTable.selectedPageNumber;
                    loadCabinetItemSprites();
                    updateCabinetSelectionHighlight();
                    
                } else {
                    fadeOutCabinetSprites();
                    resetAnimationState(CURSOR_HAND);
                    hideLeftArrow();
                    hideRightArrow();
                    deactivateSprite(INVENTORY_SELECTION_HIGHLIGHT);
                    overlayScreenTable.screenState = OVERLAY_STATE_FADE_OUT;
                }

                playSfx(CLOSE_SFX);
                set = TRUE;
                
            }
            
        }

        if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
            
            if (!set) {

                if (overlayScreenTable.selectedCellIndex != NO_CELL_SELECTED) {

                    if (isCabinetItemSwappable()) {
                        
                        swapCabinetItems();
                        
                        overlayScreenTable.cellIndex = overlayScreenTable.selectedCellIndex;
                        overlayScreenTable.selectedCellIndex = NO_CELL_SELECTED;
                        overlayScreenTable.screenState = overlayScreenTable.selectedScreenState;
                        overlayScreenTable.pageNumber = overlayScreenTable.selectedPageNumber;
                        
                        loadCabinetItemSprites();
                        updateCabinetSelectionHighlight();

                        playSfx(SELECT_1_SFX);
                        
                    } else {
                        playSfx(INVALID_BUZZ_SFX);
                    }
                    
                } else if (isCabinetItemSwappable()) {
                    overlayScreenTable.selectedCellIndex = overlayScreenTable.cellIndex;
                    overlayScreenTable.selectedScreenState = overlayScreenTable.screenState;
                    overlayScreenTable.selectedPageNumber = overlayScreenTable.pageNumber;
                    updateCabinetSelectionHighlight();
                    playSfx(SELECT_1_SFX);
                } else {
                    playSfx(INVALID_BUZZ_SFX);
                }

                set = TRUE;
                
            }
            
        }

        if (checkButtonPressed(CONTROLLER_1, BUTTON_Z)) {

            if (!set) {

                itemIndex = 0;
                type = ITEM_DESCRIPTION_HELD_ITEM;

                if (overlayScreenTable.screenState != CABINET_SLOTS) {

                    if (overlayScreenTable.screenState == CABINET_BELONGINGS) {
                        itemIndex = gPlayer.belongingsSlots[overlayScreenTable.cellIndex];
                    }
                    
                } else {
                    itemIndex = cabinetItemSlots[(overlayScreenTable.pageNumber * 8) + overlayScreenTable.cellIndex];
                }

                if (itemIndex) {
                    setItemDescriptionVariable(type, itemIndex);
                    overlayScreenTable.returnScreenState = overlayScreenTable.screenState;
                    overlayScreenTable.screenState = OVERLAY_STATE_WAIT_FOR_MESSAGE;
                }
                
            }
            
        }

    }
    
    if (4 < overlayScreenTable.screenState && overlayScreenTable.screenState < 102) {
        setSpriteViewSpacePosition(CURSOR_HAND, getCabinetItemXCoordinate(overlayScreenTable.screenState, overlayScreenTable.cellIndex) - 16.0f, getCabinetItemYCoordinate(overlayScreenTable.screenState, overlayScreenTable.cellIndex) - 8.0f, 256.0f);
        resetCabinetSpriteColors();
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", getCabinetItemXCoordinate);

f32 getCabinetItemXCoordinate(u8 screenState, u8 cellIndex) {

   f32 res;
    
    switch (screenState) {

        case CABINET_SLOTS:

            res = cabinetSlotsXCoordinates[cellIndex % 4];
            
            break;
        
        case CABINET_BELONGINGS:

            if (cellIndex < 8) {
                res = cabinetBelongingsSlotsXCoordinates[cellIndex % 4];
            } else {
                res = cabinetHeldItemXCoordinate;
            }
            
            break;

    }

    return res;

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", getCabinetItemYCoordinate);

f32 getCabinetItemYCoordinate(u8 screenState, u8 cellIndex) {

   f32 res;
    
    switch (screenState) {

        case CABINET_SLOTS:
            res = cabinetSlotsYCoordinates[cellIndex / 4];
            break;
        
        case CABINET_BELONGINGS:

            if (cellIndex < 8) {
                res = cabinetBelongingsSlotsYCoordinates[cellIndex / 4];
            } else {
                res = cabinetHeldItemYCoordinate;
            }
            
            break;

    }

    return res;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", resetCabinetSpriteColors);

void resetCabinetSpriteColors(void) {

    u8 i;

    setSpriteColor(INVENTORY_TOP_SLOTS, 128, 128, 128, 255);
    setSpriteColor(INVENTORY_BOTTOM_SLOTS, 128, 128, 128, 255);
    setSpriteColor(INVENTORY_TOP_SLOTS, 255, 255, 255, 255);
    setSpriteColor(INVENTORY_BOTTOM_SLOTS, 255, 255, 255, 255);

    for (i = 0; i < 9; i++) {

        if (cabinetItemSlots[(overlayScreenTable.pageNumber * 8) + i]) {
            setSpriteColor(STORED_ITEMS_BASE + i, 255, 255, 255, 255);
        }
        
    }

    for (i = 0; i < 9; i++) {
        
        if (gPlayer.belongingsSlots[i] != 0) {
            setSpriteColor(HOLDABLE_ITEMS_BASE + i, 255, 255, 255, 255);
        }
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", isCabinetItemSwappable);

bool isCabinetItemSwappable(void) {

    bool result = FALSE;
    u8 itemIndex;
    
    switch (overlayScreenTable.screenState) {

        case CABINET_SLOTS:
            itemIndex = cabinetItemSlots[(overlayScreenTable.pageNumber * 8) + overlayScreenTable.cellIndex];
            break;
        case CABINET_BELONGINGS:
            itemIndex = gPlayer.belongingsSlots[overlayScreenTable.cellIndex];
            break;
        
    }

    if (getItemFlags(itemIndex) & ITEM_CABINET_STORABLE) {
        result = TRUE;
    }

    if (itemIndex == 0) {
        result = TRUE;
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", swapCabinetItems);

void swapCabinetItems(void) {

    u8 swappedItem;
    
    switch (overlayScreenTable.screenState) {

        case CABINET_SLOTS:
            
            swappedItem = cabinetItemSlots[(overlayScreenTable.pageNumber * 8) + overlayScreenTable.cellIndex];
            
            if (overlayScreenTable.selectedScreenState == overlayScreenTable.screenState) {
                
                cabinetItemSlots[(overlayScreenTable.pageNumber * 8) + overlayScreenTable.cellIndex] = 
                    cabinetItemSlots[(overlayScreenTable.selectedPageNumber * 8) + overlayScreenTable.selectedCellIndex];
                
                cabinetItemSlots[(overlayScreenTable.selectedPageNumber * 8) + overlayScreenTable.selectedCellIndex] = swappedItem;
                
            } else {
                cabinetItemSlots[(overlayScreenTable.pageNumber * 8) + overlayScreenTable.cellIndex] = gPlayer.belongingsSlots[overlayScreenTable.selectedCellIndex];
                gPlayer.belongingsSlots[overlayScreenTable.selectedCellIndex] = swappedItem;
            }

            break;

        case CABINET_BELONGINGS:

            swappedItem = gPlayer.belongingsSlots[overlayScreenTable.cellIndex];
            
            if (overlayScreenTable.selectedScreenState == overlayScreenTable.screenState) {
                
                gPlayer.belongingsSlots[overlayScreenTable.cellIndex] = gPlayer.belongingsSlots[overlayScreenTable.selectedCellIndex];
                gPlayer.belongingsSlots[overlayScreenTable.selectedCellIndex] = swappedItem;
                
            } else {
                gPlayer.belongingsSlots[overlayScreenTable.cellIndex] = cabinetItemSlots[(overlayScreenTable.selectedPageNumber * 8) + overlayScreenTable.selectedCellIndex];
                cabinetItemSlots[(overlayScreenTable.selectedPageNumber * 8) + overlayScreenTable.selectedCellIndex] = swappedItem;
            }
            
            break;
        
    }
    
}

/* end of cabinet functions */


// misc. helper

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", getToolLevelForAnimation);

u8 getToolLevelForAnimation(u8 tool) {
    
    u8 level;

    level = 0;
    
    switch (tool) {
        case EMPTY_BOTTLE:
            level = gPlayer.bottleContents;
            break;
        case SICKLE:
            level = gPlayer.toolLevels[0];
            break;
        case HOE:
            level = gPlayer.toolLevels[1];
            break;
        case AX:
            level = gPlayer.toolLevels[2];
            break;
        case HAMMER:
            level = gPlayer.toolLevels[3];
            break;
        case WATERING_CAN:
            level = gPlayer.toolLevels[4];
            break;
        }
    
    return level;
    
}


/* house extension selection functions */

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadHouseExtensionsScreenSprites);

void loadHouseExtensionsScreenSprites(void) {
    
    loadClockSprites();

    setMoneySprites();

    // extensions list
    dmaSprite(HOUSE_EXTENSIONS_LIST, (u32)&_houseExtensionSelectionTextureSegmentRomStart, (u32)&_houseExtensionSelectionTextureSegmentRomEnd, (u32)&_houseExtensionSelectionAssetsIndexSegmentRomStart, (u32)&_houseExtensionSelectionAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(HOUSE_EXTENSIONS_LIST, 0.0f, 0.0f, 8.0f);
    setSpriteColor(HOUSE_EXTENSIONS_LIST, 255, 255, 255, 0);
    setSpriteBlendMode(HOUSE_EXTENSIONS_LIST, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(HOUSE_EXTENSIONS_LIST, TRUE);
    startSpriteAnimation(HOUSE_EXTENSIONS_LIST, 0, 0);

    // price labels
    dmaSprite(HOUSE_EXTENSION_1_PRICE_LABEL, (u32)&_houseExtensionSelectionTextureSegmentRomStart, (u32)&_houseExtensionSelectionTextureSegmentRomEnd, (u32)&_houseExtensionSelectionAssetsIndexSegmentRomStart, (u32)&_houseExtensionSelectionAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(HOUSE_EXTENSION_1_PRICE_LABEL, 0.0f, 0.0f, 8.0f);
    setSpriteColor(HOUSE_EXTENSION_1_PRICE_LABEL, 255, 255, 255, 0);
    setSpriteBlendMode(HOUSE_EXTENSION_1_PRICE_LABEL, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(HOUSE_EXTENSION_1_PRICE_LABEL, TRUE);
    startSpriteAnimation(HOUSE_EXTENSION_1_PRICE_LABEL, 1, 0);
    
    dmaSprite(HOUSE_EXTENSION_2_PRICE_LABEL, (u32)&_houseExtensionSelectionTextureSegmentRomStart, (u32)&_houseExtensionSelectionTextureSegmentRomEnd, (u32)&_houseExtensionSelectionAssetsIndexSegmentRomStart, (u32)&_houseExtensionSelectionAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(HOUSE_EXTENSION_2_PRICE_LABEL, 0.0f, -16.0f, 8.0f);
    setSpriteColor(HOUSE_EXTENSION_2_PRICE_LABEL, 255, 255, 255, 0);
    setSpriteBlendMode(HOUSE_EXTENSION_2_PRICE_LABEL, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(HOUSE_EXTENSION_2_PRICE_LABEL, TRUE);
    startSpriteAnimation(HOUSE_EXTENSION_2_PRICE_LABEL, 1, 0);
    
    dmaSprite(HOUSE_EXTENSION_3_PRICE_LABEL, (u32)&_houseExtensionSelectionTextureSegmentRomStart, (u32)&_houseExtensionSelectionTextureSegmentRomEnd, (u32)&_houseExtensionSelectionAssetsIndexSegmentRomStart, (u32)&_houseExtensionSelectionAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(HOUSE_EXTENSION_3_PRICE_LABEL, 0.0f, -32.0f, 8.0f);
    setSpriteColor(HOUSE_EXTENSION_3_PRICE_LABEL, 255, 255, 255, 0);
    setSpriteBlendMode(HOUSE_EXTENSION_3_PRICE_LABEL, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(HOUSE_EXTENSION_3_PRICE_LABEL, TRUE);
    startSpriteAnimation(HOUSE_EXTENSION_3_PRICE_LABEL, 1, 0);
    
    dmaSprite(HOUSE_EXTENSION_4_PRICE_LABEL, (u32)&_houseExtensionSelectionTextureSegmentRomStart, (u32)&_houseExtensionSelectionTextureSegmentRomEnd, (u32)&_houseExtensionSelectionAssetsIndexSegmentRomStart, (u32)&_houseExtensionSelectionAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(HOUSE_EXTENSION_4_PRICE_LABEL, 0.0f, -48.0f, 8.0f);
    setSpriteColor(HOUSE_EXTENSION_4_PRICE_LABEL, 255, 255, 255, 0);
    setSpriteBlendMode(HOUSE_EXTENSION_4_PRICE_LABEL, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(HOUSE_EXTENSION_4_PRICE_LABEL, TRUE);
    startSpriteAnimation(HOUSE_EXTENSION_4_PRICE_LABEL, 1, 0);
    
    dmaSprite(HOUSE_EXTENSION_5_PRICE_LABEL, (u32)&_houseExtensionSelectionTextureSegmentRomStart, (u32)&_houseExtensionSelectionTextureSegmentRomEnd, (u32)&_houseExtensionSelectionAssetsIndexSegmentRomStart, (u32)&_houseExtensionSelectionAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(HOUSE_EXTENSION_5_PRICE_LABEL, 0.0f, -64.0f, 8.0f);
    setSpriteColor(HOUSE_EXTENSION_5_PRICE_LABEL, 255, 255, 255, 0);
    setSpriteBlendMode(HOUSE_EXTENSION_5_PRICE_LABEL, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(HOUSE_EXTENSION_5_PRICE_LABEL, TRUE);
    startSpriteAnimation(HOUSE_EXTENSION_5_PRICE_LABEL, 1, 0);
    
    dmaSprite(HOUSE_EXTENSION_6_PRICE_LABEL, (u32)&_houseExtensionSelectionTextureSegmentRomStart, (u32)&_houseExtensionSelectionTextureSegmentRomEnd, (u32)&_houseExtensionSelectionAssetsIndexSegmentRomStart, (u32)&_houseExtensionSelectionAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(HOUSE_EXTENSION_6_PRICE_LABEL, 0.0f, -80.0f, 8.0f);
    setSpriteColor(HOUSE_EXTENSION_6_PRICE_LABEL, 255, 255, 255, 0);
    setSpriteBlendMode(HOUSE_EXTENSION_6_PRICE_LABEL, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(HOUSE_EXTENSION_6_PRICE_LABEL, TRUE);
    startSpriteAnimation(HOUSE_EXTENSION_6_PRICE_LABEL, 1, 0);
        
    dmaSprite(HOUSE_EXTENSIONS_BACKGROUND, (u32)&_photoSmallTextureSegmentRomStart, (u32)&_photoSmallTextureSegmentRomEnd, (u32)&_photoSmallAssetsIndexSegmentRomStart, (u32)&_photoSmallAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_SNAPSHOT_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_SNAPSHOT_PALETTE, (u16*)OVERLAY_SCREEN_SNAPSHOT_ANIM_METADATA, (u32*)OVERLAY_SCREEN_SNAPSHOT_TEXTURE_TO_PALETTE_LOOKUP, NULL, 0, FALSE);
    setSpriteViewSpacePosition(HOUSE_EXTENSIONS_BACKGROUND, 0.0f, 0.0f, 8.0f);
    setSpriteColor(HOUSE_EXTENSIONS_BACKGROUND, 255, 255, 255, 0);
    setSpriteBlendMode(HOUSE_EXTENSIONS_BACKGROUND, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(HOUSE_EXTENSIONS_BACKGROUND, TRUE);
    startSpriteAnimation(HOUSE_EXTENSIONS_BACKGROUND, 0, 0);

    dmaSprite(CURSOR_HAND, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setBilinearFiltering(CURSOR_HAND, TRUE);
    setSpriteColor(CURSOR_HAND, 255, 255, 255, 255);

    fadeInHouseExtensionsSelectionSprites();
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeInHouseExtensionsSelectionSprites);

void fadeInHouseExtensionsSelectionSprites(void) {
    
    fadeInClock();

    updateSpriteAlpha(HOUSE_EXTENSIONS_BACKGROUND, 255, 24);
    updateSpriteAlpha(HOUSE_EXTENSIONS_LIST, 255, 24);

    // price labels
    updateSpriteAlpha(HOUSE_EXTENSION_1_PRICE_LABEL, 255, 24);
    updateSpriteAlpha(HOUSE_EXTENSION_2_PRICE_LABEL, 255, 24);
    updateSpriteAlpha(HOUSE_EXTENSION_3_PRICE_LABEL, 255, 24);
    updateSpriteAlpha(HOUSE_EXTENSION_4_PRICE_LABEL, 255, 24);
    updateSpriteAlpha(HOUSE_EXTENSION_5_PRICE_LABEL, 255, 24);
    updateSpriteAlpha(HOUSE_EXTENSION_6_PRICE_LABEL, 255, 24);

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeOutHouseExtensionsSprites);

void fadeOutHouseExtensionsSprites(void) {

    fadeOutClock();
    
    updateSpriteAlpha(HOUSE_EXTENSIONS_BACKGROUND, 0, 24);
    updateSpriteAlpha(HOUSE_EXTENSIONS_LIST, 0, 24);
    
    // price labels
    updateSpriteAlpha(HOUSE_EXTENSION_1_PRICE_LABEL, 0, 24);
    updateSpriteAlpha(HOUSE_EXTENSION_2_PRICE_LABEL, 0, 24);
    updateSpriteAlpha(HOUSE_EXTENSION_3_PRICE_LABEL, 0, 24);
    updateSpriteAlpha(HOUSE_EXTENSION_4_PRICE_LABEL, 0, 24);
    updateSpriteAlpha(HOUSE_EXTENSION_5_PRICE_LABEL, 0, 24);
    updateSpriteAlpha(HOUSE_EXTENSION_6_PRICE_LABEL, 0, 24);

    deactivateNumberSprites(0);
    deactivateNumberSprites(1);

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", houseExtensionsSelectionScreenCallback);

void houseExtensionsSelectionScreenCallback(void) {

    u16 extensionLifeEventBits[6] = { HAVE_KITCHEN, HAVE_BATHROOM, HAVE_STAIRS, HAVE_GREENHOUSE, HAVE_LOG_TERRACE, HAVE_BABY_BED };

    bool set;
    u8 selectedMenuRow;

    set = FALSE;
    
    switch (overlayScreenTable.screenState) {

        case OVERLAY_STATE_LOAD:
            loadHouseExtensionsScreenSprites();
            overlayScreenTable.screenState = OVERLAY_STATE_FADE_IN;
            break;
        case OVERLAY_STATE_FADE_IN:
            if (checkSpriteRGBAUpdateFinished(CLOCK)) {
                setSpriteViewSpacePosition(CURSOR_HAND, houseExtensionCursorHandXPositions[overlayScreenTable.cellIndex], houseExtensionCursorHandYPositions[overlayScreenTable.cellIndex], 32.0f);
                startSpriteAnimation(CURSOR_HAND, 3, 0);
                overlayScreenTable.screenState = HOUSE_EXTENSIONS_SELECT;
            }
            break;
        
        case OVERLAY_STATE_FADE_OUT:
            if (checkSpriteRGBAUpdateFinished(CLOCK)) {
                closeOverlayScreen();
                overlayScreenTable.screenState = OVERLAY_STATE_EXIT;
            }
            break;
        
        case OVERLAY_STATE_EXIT:
            deactivateSprite(CHECKERBOARD_BACKGROUND);
            exitOverlayScreen();
            resumeGameplay();
            break;

        case HOUSE_EXTENSIONS_CONFIRM_DIALOGUE:
            
            if (checkAllDialoguesCompleted()) {
                
                selectedMenuRow = getSelectedMenuRow(0);
                overlayScreenTable.pageNumber = selectedMenuRow;
                
                switch (overlayScreenTable.pageNumber) {                      
                    case 0:                                 
                        initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, LEVEL_INTERACTIONS_TEXT_INDEX, 131, 0);
                        break;
                    case 1:                                 
                        initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, LEVEL_INTERACTIONS_TEXT_INDEX, 132, 0);
                    }
                
                overlayScreenTable.screenState = HOUSE_EXTENSIONS_CONFIRM_RESULT;
            
            }
            
            break;

        case HOUSE_EXTENSIONS_CONFIRM_RESULT:

            if (checkAnyMessageBoxTextFinished()) {
                
                switch (overlayScreenTable.pageNumber) {                    
                
                    case 0:                                 
                        fadeOutClock();
                        updateSpriteAlpha(HOUSE_EXTENSIONS_BACKGROUND, 0, 24);
                        updateSpriteAlpha(HOUSE_EXTENSIONS_LIST, 0, 24);
                        updateSpriteAlpha(HOUSE_EXTENSION_1_PRICE_LABEL, 0, 24);
                        updateSpriteAlpha(HOUSE_EXTENSION_2_PRICE_LABEL, 0, 24);
                        updateSpriteAlpha(HOUSE_EXTENSION_3_PRICE_LABEL, 0, 24);
                        updateSpriteAlpha(HOUSE_EXTENSION_4_PRICE_LABEL, 0, 24);
                        updateSpriteAlpha(HOUSE_EXTENSION_5_PRICE_LABEL, 0, 24);
                        updateSpriteAlpha(HOUSE_EXTENSION_6_PRICE_LABEL, 0, 24);
                        deactivateNumberSprites(0);
                        deactivateNumberSprites(1);
                        resetAnimationState(CURSOR_HAND);
                        overlayScreenTable.screenState = OVERLAY_STATE_FADE_OUT;
                        gHouseExtensionSelection = overlayScreenTable.cellIndex;
                        setDailyEventBit(HOUSE_EXTENSION_SELECTED);
                        break;

                    case 1:
                        setSpriteViewSpacePosition(CURSOR_HAND, houseExtensionCursorHandXPositions[overlayScreenTable.cellIndex], houseExtensionCursorHandYPositions[overlayScreenTable.cellIndex], 32.0f);
                        startSpriteAnimation(CURSOR_HAND, 3, 0);
                        overlayScreenTable.screenState = HOUSE_EXTENSIONS_SELECT;
                        break;
                    
                }
                
            }

            break;

        case HOUSE_EXTENSIONS_ALREADY_BUILT:
            if (checkAnyMessageBoxTextFinished()) {
                setSpriteViewSpacePosition(CURSOR_HAND, houseExtensionCursorHandXPositions[overlayScreenTable.cellIndex], houseExtensionCursorHandYPositions[overlayScreenTable.cellIndex], 32.0f);
                startSpriteAnimation(CURSOR_HAND, 3, 0);
                overlayScreenTable.screenState = HOUSE_EXTENSIONS_SELECT;
            }
            break;

        case HOUSE_EXTENSIONS_SELECT:
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                
                if (!set) {
                    
                    if (overlayScreenTable.cellIndex != 5) {
                        overlayScreenTable.cellIndex++;
                        playSfx(MOVE_CURSOR_SFX);
                    }
            
                    set = TRUE;
                    
                }
                
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                
                if (!set) {
                    if (overlayScreenTable.cellIndex != 0) {
                        overlayScreenTable.cellIndex--;
                        playSfx(MOVE_CURSOR_SFX);
                    }
                    
                    set = TRUE;
                    
                }
                
            }
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A) && !set) {
                
                resetAnimationState(CURSOR_HAND);
                setMessageBoxViewSpacePosition(MAIN_MESSAGE_BOX_INDEX, 24.0f, -64.0f, 352.0f);
                setMessageBoxSpriteIndices(MAIN_MESSAGE_BOX_INDEX, 0, 0, 0);
                setMessageBoxInterpolationWithFlags(MAIN_MESSAGE_BOX_INDEX, -4, TEXT_RENDER_MODE_CHARACTER);
                
                if (checkLifeEventBit(extensionLifeEventBits[overlayScreenTable.cellIndex])) {
                    initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, LEVEL_INTERACTIONS_TEXT_INDEX, 109, 0);
                    overlayScreenTable.screenState = HOUSE_EXTENSIONS_ALREADY_BUILT;
                } else {
                    initializeDialogueSession(0, DIALOGUE_SHOP, 33, DIALOGUE_KEEP_MESSAGE_BOX_OPEN);
                    overlayScreenTable.screenState = HOUSE_EXTENSIONS_CONFIRM_DIALOGUE;
                }
                
                playSfx(SELECT_1_SFX);
                set = TRUE;
                
            }
            
            setSpriteViewSpacePosition(CURSOR_HAND, houseExtensionCursorHandXPositions[overlayScreenTable.cellIndex], houseExtensionCursorHandYPositions[overlayScreenTable.cellIndex], 32.0f);
            
            break;
        
    }

    if (overlayScreenTable.screenState >= HOUSE_EXTENSIONS_SELECT && checkButtonPressed(CONTROLLER_1, BUTTON_B) && !set) {
        fadeOutClock();
        updateSpriteAlpha(HOUSE_EXTENSIONS_BACKGROUND, 0, 24);
        updateSpriteAlpha(HOUSE_EXTENSIONS_LIST, 0, 24);
        updateSpriteAlpha(HOUSE_EXTENSION_1_PRICE_LABEL, 0, 24);
        updateSpriteAlpha(HOUSE_EXTENSION_2_PRICE_LABEL, 0, 24);
        updateSpriteAlpha(HOUSE_EXTENSION_3_PRICE_LABEL, 0, 24);
        updateSpriteAlpha(HOUSE_EXTENSION_4_PRICE_LABEL, 0, 24);
        updateSpriteAlpha(HOUSE_EXTENSION_5_PRICE_LABEL, 0, 24);
        updateSpriteAlpha(HOUSE_EXTENSION_6_PRICE_LABEL, 0, 24);
        deactivateNumberSprites(0);
        deactivateNumberSprites(1);
        resetAnimationState(CURSOR_HAND);
        overlayScreenTable.screenState = OVERLAY_STATE_FADE_OUT;
        playSfx(CLOSE_SFX);
    }
    
}


/* estimate functions */

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens",  loadEstimateScreenSprites);

void loadEstimateScreenSprites(void) {

    u8 temp;
    
    loadClockSprites();

    setMoneySprites();

    // labels
    dmaSprite(ESTIMATE_LABELS, (u32)&_estimateScreenTextureSegmentRomStart, (u32)&_estimateScreenTextureSegmentRomEnd, (u32)&_estimateScreenAssetsIndexSegmentRomStart, (u32)&_estimateScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(ESTIMATE_LABELS, 0.0f, 0.0f, 8.0f);
    setSpriteColor(ESTIMATE_LABELS, 255, 255, 255, 0);
    setSpriteBlendMode(ESTIMATE_LABELS, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(ESTIMATE_LABELS, TRUE);
    startSpriteAnimation(ESTIMATE_LABELS, 0, 0);

    dmaSprite(ESTIMATE_BACKGROUND, (u32)&_photoLargeTextureSegmentRomStart, (u32)&_photoLargeTextureSegmentRomEnd, (u32)&_photoLargeAssetsIndexSegmentRomStart, (u32)&_photoLargeAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_SNAPSHOT_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_SNAPSHOT_PALETTE, (u16*)OVERLAY_SCREEN_SNAPSHOT_ANIM_METADATA, (u32*)OVERLAY_SCREEN_SNAPSHOT_TEXTURE_TO_PALETTE_LOOKUP, NULL, 0, FALSE);
    setSpriteViewSpacePosition(ESTIMATE_BACKGROUND, 0.0f, 0.0f, 8.0f);
    setSpriteColor(ESTIMATE_BACKGROUND, 255, 255, 255, 0);
    setSpriteBlendMode(ESTIMATE_BACKGROUND, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(ESTIMATE_BACKGROUND, TRUE);
    startSpriteAnimation(ESTIMATE_BACKGROUND, 0, 0);

    temp = getDogBestRacePlacement();
    
    if (temp != 0xFF) {
        dmaSprite(ESTIMATE_DOG_RACE_PLACEMENT, (u32)&_estimateScreenTextureSegmentRomStart, (u32)&_estimateScreenTextureSegmentRomEnd, (u32)&_estimateScreenAssetsIndexSegmentRomStart, (u32)&_estimateScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(ESTIMATE_DOG_RACE_PLACEMENT, 32.0f, 36.0f, 16.0f);
        setSpriteColor(ESTIMATE_DOG_RACE_PLACEMENT, 255, 255, 255, 0);
        setSpriteBlendMode(ESTIMATE_DOG_RACE_PLACEMENT, SPRITE_BLEND_ALPHA_MODULATED);
        setBilinearFiltering(ESTIMATE_DOG_RACE_PLACEMENT, TRUE);
        startSpriteAnimation(ESTIMATE_DOG_RACE_PLACEMENT, temp + 1, 0);
    }

    temp = getHorseBestRacePlacement();
    
    if (temp != 0xFF) {
        dmaSprite(ESTIMATE_HORSE_RACE_PLACEMENT, (u32)&_estimateScreenTextureSegmentRomStart, (u32)&_estimateScreenTextureSegmentRomEnd, (u32)&_estimateScreenAssetsIndexSegmentRomStart, (u32)&_estimateScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(ESTIMATE_HORSE_RACE_PLACEMENT, 32.0f, 20.0f, 8.0f);
        setSpriteColor(ESTIMATE_HORSE_RACE_PLACEMENT, 255, 255, 255, 0);
        setSpriteBlendMode(ESTIMATE_HORSE_RACE_PLACEMENT, SPRITE_BLEND_ALPHA_MODULATED);
        setBilinearFiltering(ESTIMATE_HORSE_RACE_PLACEMENT, TRUE);
        startSpriteAnimation(ESTIMATE_HORSE_RACE_PLACEMENT, temp + 1, 0);
    }

    temp = getBestCowFestivalPlacement();
    
    if (temp != 0xFF) {
        dmaSprite(ESTIMATE_COW_MILK_TYPE, (u32)&_estimateScreenTextureSegmentRomStart, (u32)&_estimateScreenTextureSegmentRomEnd, (u32)&_estimateScreenAssetsIndexSegmentRomStart, (u32)&_estimateScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
        setSpriteViewSpacePosition(ESTIMATE_COW_MILK_TYPE, -24.0f, 4.0f, 8.0f);
        setSpriteColor(ESTIMATE_COW_MILK_TYPE, 255, 255, 255, 0);
        setSpriteBlendMode(ESTIMATE_COW_MILK_TYPE, SPRITE_BLEND_ALPHA_MODULATED);
        setBilinearFiltering(ESTIMATE_COW_MILK_TYPE, TRUE);
        startSpriteAnimation(ESTIMATE_COW_MILK_TYPE, temp + 1, 0);
    }
    
    setNumberSprites(2, 154, (u32)&_bulletNumeralTextureSegmentRomStart, (u32)&_bulletNumeralTextureSegmentRomEnd, (u32)&_bulletNumeralAssetsIndexSegmentRomStart, (u32)&_bulletNumeralAssetsIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_ESIMATE_SCREEN_NUMBERS_TEXTURE_BUFFER, (u16*)OVERLAY_SCREEN_ESIMATE_SCREEN_NUMBERS_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ESIMATE_SCREEN_NUMBERS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_ESIMATE_SCREEN_NUMBERS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 1, 0, -60.0f, 4.0f, 256.0f, 8);
    dmaNumberSprites(2, getTotalCowsCount(), 1, 3);
    setNumberSpritesRGBA(2, 255, 255, 255, 255);
    
    setNumberSprites(3, 155, (u32)&_bulletNumeralTextureSegmentRomStart, (u32)&_bulletNumeralTextureSegmentRomEnd, (u32)&_bulletNumeralAssetsIndexSegmentRomStart, (u32)&_bulletNumeralAssetsIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_ESIMATE_SCREEN_NUMBERS_TEXTURE_BUFFER, (u16*)OVERLAY_SCREEN_ESIMATE_SCREEN_NUMBERS_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ESIMATE_SCREEN_NUMBERS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_ESIMATE_SCREEN_NUMBERS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 1, 0, -60.0f, -12.0f, 256.0f, 8);
    dmaNumberSprites(3, getTotalSheepCount(), 1, 3);
    setNumberSpritesRGBA(3, 255, 255, 255, 255);
    
    setNumberSprites(4, 156, (u32)&_bulletNumeralTextureSegmentRomStart, (u32)&_bulletNumeralTextureSegmentRomEnd, (u32)&_bulletNumeralAssetsIndexSegmentRomStart, (u32)&_bulletNumeralAssetsIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_ESIMATE_SCREEN_NUMBERS_TEXTURE_BUFFER, (u16*)OVERLAY_SCREEN_ESIMATE_SCREEN_NUMBERS_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ESIMATE_SCREEN_NUMBERS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_ESIMATE_SCREEN_NUMBERS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 1, 0, -60.0f, -28.0f, 256.0f, 8);
    dmaNumberSprites(4, getTotalChickenCount(), 1, 3);
    setNumberSpritesRGBA(4, 255, 255, 255, 255);
    
    setNumberSprites(5, 157, (u32)&_bulletNumeralTextureSegmentRomStart, (u32)&_bulletNumeralTextureSegmentRomEnd, (u32)&_bulletNumeralAssetsIndexSegmentRomStart, (u32)&_bulletNumeralAssetsIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_ESIMATE_SCREEN_NUMBERS_TEXTURE_BUFFER, (u16*)OVERLAY_SCREEN_ESIMATE_SCREEN_NUMBERS_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ESIMATE_SCREEN_NUMBERS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_ESIMATE_SCREEN_NUMBERS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 1, 0, -16.0f, -44.0f, 256.0f, 8);
    dmaNumberSprites(5, gLumber, 3, 3);
    setNumberSpritesRGBA(5, 255, 255, 255, 255);
    
    setNumberSprites(6, 160, (u32)&_bulletNumeralTextureSegmentRomStart, (u32)&_bulletNumeralTextureSegmentRomEnd, (u32)&_bulletNumeralAssetsIndexSegmentRomStart, (u32)&_bulletNumeralAssetsIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_ESIMATE_SCREEN_NUMBERS_TEXTURE_BUFFER, (u16*)OVERLAY_SCREEN_ESIMATE_SCREEN_NUMBERS_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ESIMATE_SCREEN_NUMBERS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_ESIMATE_SCREEN_NUMBERS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 1, 0, -16.0f, -60.0f, 256.0f, 8);
    dmaNumberSprites(6, fodderQuantity, 3, 3);
    setNumberSpritesRGBA(6, 255, 255, 255, 255);
    
    setMessageBoxViewSpacePosition(MAIN_MESSAGE_BOX_INDEX, 44.0f, 20.0f, 352.0f);
    setMessageBoxSpriteIndices(MAIN_MESSAGE_BOX_INDEX, MESSAGE_BOX_NO_SPRITE, MESSAGE_BOX_NO_SPRITE, MESSAGE_BOX_NO_SPRITE);
    setMessageBoxInterpolationWithFlags(MAIN_MESSAGE_BOX_INDEX, -4, TEXT_RENDER_MODE_INSTANT);
    initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, TEXT_1_TEXT_INDEX, 5, MESSAGE_BOX_MODE_NO_AUTO_RESET);
    
    fadeInEstimateSprites();
    
}


//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeInEstimateSprites);

void fadeInEstimateSprites(void) {

    fadeInClock();

    updateSpriteAlpha(ESTIMATE_BACKGROUND, 255, 24);
    updateSpriteAlpha(ESTIMATE_LABELS, 255, 24);
    updateSpriteAlpha(ESTIMATE_DOG_RACE_PLACEMENT, 255, 24);
    updateSpriteAlpha(ESTIMATE_HORSE_RACE_PLACEMENT, 255, 24);
    updateSpriteAlpha(ESTIMATE_COW_MILK_TYPE, 255, 24);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeOutEstimateSprites);

void fadeOutEstimateSprites(void) {

    fadeOutClock();

    updateSpriteAlpha(ESTIMATE_BACKGROUND, 0, 24);
    updateSpriteAlpha(ESTIMATE_LABELS, 0, 24);
    updateSpriteAlpha(ESTIMATE_DOG_RACE_PLACEMENT, 0, 24);
    updateSpriteAlpha(ESTIMATE_HORSE_RACE_PLACEMENT, 0, 24);
    
    updateSpriteAlpha(ESTIMATE_COW_MILK_TYPE, 0, 24);
    
    messageBoxes[MAIN_MESSAGE_BOX_INDEX].flags &= ~MESSAGE_BOX_MODE_NO_AUTO_RESET;
    
    resetMessageBoxAnimation(MAIN_MESSAGE_BOX_INDEX);
    deactivateNumberSprites(0);
    deactivateNumberSprites(1);
    deactivateNumberSprites(2);
    deactivateNumberSprites(3);
    deactivateNumberSprites(4);
    deactivateNumberSprites(5);
    deactivateNumberSprites(6);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", estimateScreenCallback);

void estimateScreenCallback(void) {

    u8 set = 0;

    switch (overlayScreenTable.screenState) {
        case OVERLAY_STATE_DISPLAYED:
            break;
        case OVERLAY_STATE_LOAD:
             loadEstimateScreenSprites();
            overlayScreenTable.screenState = OVERLAY_STATE_FADE_IN;
            break;
        case OVERLAY_STATE_FADE_IN:
            if (checkSpriteRGBAUpdateFinished(CLOCK)) {
                overlayScreenTable.screenState = OVERLAY_STATE_DISPLAYED;
            }
            break;
        case OVERLAY_STATE_FADE_OUT:
            if (checkSpriteRGBAUpdateFinished(CLOCK)) {
                closeOverlayScreen();
                overlayScreenTable.screenState = OVERLAY_STATE_EXIT;
            }
            break;
        case OVERLAY_STATE_EXIT:
            deactivateSprite(CHECKERBOARD_BACKGROUND);
            exitOverlayScreen();
            resumeGameplay();
            break;
    }
    
    if ((overlayScreenTable.screenState >= OVERLAY_STATE_DISPLAYED) && (checkButtonPressed(CONTROLLER_1, BUTTON_B)) && (set == 0)) {
        fadeOutEstimateSprites();
        overlayScreenTable.screenState = OVERLAY_STATE_FADE_OUT;
        playSfx(CLOSE_SFX);
    }
    
}


/* kitchen picture functions */

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadKitchenPictureScreenSprites);

void loadKitchenPictureScreenSprites(void) {
    
    loadClockSprites();
    
    dmaSprite(POWER_NUT_TREE, (u32)&_powerNutTreeDrawingTextureSegmentRomStart, (u32)&_powerNutTreeDrawingTextureSegmentRomEnd, (u32)&_powerNutTreeDrawingAssetsIndexSegmentRomStart, (u32)&_powerNutTreeDrawingAssetsIndexSegmentRomEnd,  0, 0, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(POWER_NUT_TREE, 0.0f, 0.0f, 8.0f);
    setSpriteColor(POWER_NUT_TREE, 255, 255, 255, 0);
    setSpriteBlendMode(POWER_NUT_TREE, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(POWER_NUT_TREE, TRUE);
    startSpriteAnimation(POWER_NUT_TREE, 0, 0);
    
    dmaSprite(CURSOR_HAND, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setBilinearFiltering(CURSOR_HAND, TRUE);
    setSpriteColor(CURSOR_HAND, 255, 255, 255, 255);
    
    loadPowerNutTreeSprites();
    fadeInKitchenPictureSprites();

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadPowerNutTreeSprites);

void loadPowerNutTreeSprites(void) {

    u8 i;

    for (i = 0; i < 10; i++) {

        if (acquiredPowerNutBits & powerNutBits[i]) {

            dmaSprite(POWER_NUT_SPRITES_BASE + i, (u32)&_powerNutTreeDrawingTextureSegmentRomStart, (u32)&_powerNutTreeDrawingTextureSegmentRomEnd, (u32)&_powerNutTreeDrawingAssetsIndexSegmentRomStart, (u32)&_powerNutTreeDrawingAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
            
            setSpriteViewSpacePosition(POWER_NUT_SPRITES_BASE + i, kitchenPicturePowerNutsXCoordinates[i], kitchenPicturePowerNutsYCoordinates[i], 8.0f);
            setSpriteColor(POWER_NUT_SPRITES_BASE + i, 255, 255, 255, 0);
            setSpriteBlendMode(POWER_NUT_SPRITES_BASE + i, SPRITE_BLEND_ALPHA_MODULATED);
            setBilinearFiltering(POWER_NUT_SPRITES_BASE + i, TRUE);
            startSpriteAnimation(POWER_NUT_SPRITES_BASE + i, 1, 0);
            
        }
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", updatePowerNutCellAnimations);

void updatePowerNutCellAnimations(void) {
    
    resetAnimationState(POWER_NUT_SPRITES_BASE);
    resetAnimationState(POWER_NUT_SPRITES_BASE + 1);
    resetAnimationState(POWER_NUT_SPRITES_BASE + 2);
    resetAnimationState(POWER_NUT_SPRITES_BASE + 3);
    resetAnimationState(POWER_NUT_SPRITES_BASE + 4);
    resetAnimationState(POWER_NUT_SPRITES_BASE + 5);
    resetAnimationState(POWER_NUT_SPRITES_BASE + 6);
    resetAnimationState(POWER_NUT_SPRITES_BASE + 7);
    resetAnimationState(POWER_NUT_SPRITES_BASE + 8);
    resetAnimationState(POWER_NUT_SPRITES_BASE + 9);
    
    startSpriteAnimation(overlayScreenTable.cellIndex + POWER_NUT_SPRITES_BASE, 2, SPRITE_ANIMATION_MODE_LOOP);
    startSpriteAnimation(POWER_NUT_SPRITES_BASE, 1, 0);
    startSpriteAnimation(POWER_NUT_SPRITES_BASE + 1, 1, 0);
    startSpriteAnimation(POWER_NUT_SPRITES_BASE + 2, 1, 0);
    startSpriteAnimation(POWER_NUT_SPRITES_BASE + 3, 1, 0);
    startSpriteAnimation(POWER_NUT_SPRITES_BASE + 4, 1, 0);
    startSpriteAnimation(POWER_NUT_SPRITES_BASE + 5, 1, 0);
    startSpriteAnimation(POWER_NUT_SPRITES_BASE + 6, 1, 0);
    startSpriteAnimation(POWER_NUT_SPRITES_BASE + 7, 1, 0);
    startSpriteAnimation(POWER_NUT_SPRITES_BASE + 8, 1, 0);
    startSpriteAnimation(POWER_NUT_SPRITES_BASE + 9, 1, 0);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", findPowerNutCellIndex);

u8 findPowerNutCellIndex(u8 cellIndex, u8 searchMode) {

    u8 result = 0xFF;
    
    s8 index;
    
    switch (searchMode) {

        case POWER_NUT_FROM_CELL:

            index = cellIndex;

            while (index < 10 && result == 0xFF) {

                if (acquiredPowerNutBits & powerNutBits[index]) {
                    result = index;
                }

                index++;
                
            }
            
            break;
        
        case POWER_NUT_AFTER_CELL:

            index = cellIndex;

            index++;

            while (index < 10 && result == 0xFF) {

                if (acquiredPowerNutBits & powerNutBits[index]) {
                    result = index;
                }

                index++;
                
            }
            
            break;

        case POWER_NUT_BEFORE_CELL:

            index = cellIndex;
            index--;

            while (index >= 0 && result == 0xFF) {

                if (acquiredPowerNutBits & powerNutBits[index]) {
                    result = index;
                }
                
                index--;
            
            }
                
            
            break;
        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeInKitchenPictureSprites);

inline void fadeInKitchenPictureSprites(void) {
    
    fadeInClock();

    updateSpriteAlpha(POWER_NUT_TREE, 255, 24);

    updateSpriteAlpha(POWER_NUT_SPRITES_BASE, 255, 24);
    updateSpriteAlpha(POWER_NUT_SPRITES_BASE + 1, 255, 24);
    updateSpriteAlpha(POWER_NUT_SPRITES_BASE + 2, 255, 24);
    updateSpriteAlpha(POWER_NUT_SPRITES_BASE + 3, 255, 24);
    updateSpriteAlpha(POWER_NUT_SPRITES_BASE + 4, 255, 24);
    updateSpriteAlpha(POWER_NUT_SPRITES_BASE + 5, 255, 24);
    updateSpriteAlpha(POWER_NUT_SPRITES_BASE + 6, 255, 24);
    updateSpriteAlpha(POWER_NUT_SPRITES_BASE + 7, 255, 24);
    updateSpriteAlpha(POWER_NUT_SPRITES_BASE + 8, 255, 24);
    updateSpriteAlpha(POWER_NUT_SPRITES_BASE + 9, 255, 24);

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeOutKitchenPictureSprites);

void fadeOutKitchenPictureSprites(void) {

    fadeOutClock();

    updateSpriteAlpha(POWER_NUT_TREE, 0, 24);
    updateSpriteAlpha(POWER_NUT_SPRITES_BASE, 0, 24);
    updateSpriteAlpha(POWER_NUT_SPRITES_BASE + 1, 0, 24);
    updateSpriteAlpha(POWER_NUT_SPRITES_BASE + 2, 0, 24);
    updateSpriteAlpha(POWER_NUT_SPRITES_BASE + 3, 0, 24);
    updateSpriteAlpha(POWER_NUT_SPRITES_BASE + 4, 0, 24);
    updateSpriteAlpha(POWER_NUT_SPRITES_BASE + 5, 0, 24);
    updateSpriteAlpha(POWER_NUT_SPRITES_BASE + 6, 0, 24);
    updateSpriteAlpha(POWER_NUT_SPRITES_BASE + 7, 0, 24);
    updateSpriteAlpha(POWER_NUT_SPRITES_BASE + 8, 0, 24);
    updateSpriteAlpha(POWER_NUT_SPRITES_BASE + 9, 0, 24);

    deactivateNumberSprites(0);
    deactivateNumberSprites(1);

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", kitchenPictureScreenCallback);

void kitchenPictureScreenCallback(void) {

    bool set = FALSE;
    u8 newCellIndex;

    switch (overlayScreenTable.screenState) {

        case OVERLAY_STATE_LOAD:
            loadKitchenPictureScreenSprites();
            overlayScreenTable.screenState = OVERLAY_STATE_FADE_IN;
            break;

        case OVERLAY_STATE_FADE_IN:
            if (checkSpriteRGBAUpdateFinished(CLOCK)) {
                
                if (overlayScreenTable.cellIndex != 0xFF) {
                    setSpriteViewSpacePosition(CURSOR_HAND, kitchenPicturePowerNutsXCoordinates[overlayScreenTable.cellIndex] - 8.0f, kitchenPicturePowerNutsYCoordinates[overlayScreenTable.cellIndex] - 8.0f, 32.0f);
                    startSpriteAnimation(CURSOR_HAND, 3, 0);
                    updatePowerNutCellAnimations();
                } 
                
                overlayScreenTable.screenState = OVERLAY_STATE_SELECT;
                
            }
            
            break;
        
        case OVERLAY_STATE_FADE_OUT:
            if (checkSpriteRGBAUpdateFinished(CLOCK)) {
                closeOverlayScreen();
                overlayScreenTable.screenState = OVERLAY_STATE_EXIT;
            }
            break;

        case OVERLAY_STATE_EXIT:
            deactivateSprite(CHECKERBOARD_BACKGROUND);
            exitOverlayScreen();
            resumeGameplay();
            break;

        case OVERLAY_STATE_WAIT_FOR_MESSAGE:
            if (checkAnyMessageBoxTextFinished()) {
                overlayScreenTable.screenState = OVERLAY_STATE_SELECT;
            }
            break;


        case OVERLAY_STATE_SELECT:

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_WEST)) {
                
                if (!set) {
                    
                    if (overlayScreenTable.cellIndex != 0xFF) {
                        
                        newCellIndex = findPowerNutCellIndex(overlayScreenTable.cellIndex, POWER_NUT_BEFORE_CELL);
                        
                        if (newCellIndex != 0xFF) {
                            overlayScreenTable.cellIndex = newCellIndex;
                            setSpriteViewSpacePosition(CURSOR_HAND, kitchenPicturePowerNutsXCoordinates[newCellIndex] - 8.0f, kitchenPicturePowerNutsYCoordinates[newCellIndex] - 8.0f, 32.0f);
                            updatePowerNutCellAnimations();
                            playSfx(MOVE_CURSOR_SFX);
                        }
    
                    }

                    set = TRUE;

                }
                
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_EAST)) {
                
                if (!set) {
                    
                    if (overlayScreenTable.cellIndex != 0xFF) {

                        newCellIndex = findPowerNutCellIndex(overlayScreenTable.cellIndex, POWER_NUT_AFTER_CELL);

                        if (newCellIndex != 0xFF) {
                            
                            overlayScreenTable.cellIndex = newCellIndex;
                            setSpriteViewSpacePosition(CURSOR_HAND, kitchenPicturePowerNutsXCoordinates[newCellIndex] - 8.0f, kitchenPicturePowerNutsYCoordinates[newCellIndex] - 8.0f, 32.0f);
                            updatePowerNutCellAnimations();
                            playSfx(MOVE_CURSOR_SFX);
                            
                        }
                        
                
                    }
                
                    set = TRUE;
                    
                }
                
            }
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

                if (!set) {
                    
                    if (findPowerNutCellIndex(overlayScreenTable.cellIndex, POWER_NUT_FROM_CELL) != 0xFF) {
                        
                        setMessageBoxViewSpacePosition(MAIN_MESSAGE_BOX_INDEX, 0.0f, -64.0f, 352.0f);
                        setMessageBoxSpriteIndices(MAIN_MESSAGE_BOX_INDEX, 1, 0, 0);
                        setMessageBoxInterpolationWithFlags(MAIN_MESSAGE_BOX_INDEX, -4, TEXT_RENDER_MODE_INSTANT);
                        initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, DIARY_TEXT_INDEX, overlayScreenTable.cellIndex + 35, 0);
                        
                        controllers[CONTROLLER_1].buttonPressed = 0;
                        overlayScreenTable.screenState = OVERLAY_STATE_WAIT_FOR_MESSAGE;
                        
                        playSfx(SELECT_1_SFX);
                        
                    }
                    
                    set = TRUE;
                
                }
                
            }
            
            break;
            
    }

    if (overlayScreenTable.screenState >= OVERLAY_STATE_SELECT && checkButtonPressed(CONTROLLER_1, BUTTON_B) && !set) {
        resetAnimationState(CURSOR_HAND);
        fadeOutKitchenPictureSprites();
        overlayScreenTable.screenState = OVERLAY_STATE_FADE_OUT;
        playSfx(CLOSE_SFX);
    }
    
}

/* end kitchen picture functions */


/* calendar functions */

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadCalendarScreenSprites);

void loadCalendarScreenSprites(void) {
    
    // main calendar components
    dmaSprite(CALENDAR_BACKGROUND, (u32)&_calendarTextureSegmentRomStart, (u32)&_calendarTextureSegmentRomEnd, (u32)&_calendarAssetsIndexSegmentRomStart, (u32)&_calendarAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(CALENDAR_BACKGROUND, 0.0f, 0.0f, 8.0f);
    setSpriteColor(CALENDAR_BACKGROUND, 255, 255, 255, 0);
    setSpriteBlendMode(CALENDAR_BACKGROUND, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(CALENDAR_BACKGROUND, TRUE);
    startSpriteAnimation(CALENDAR_BACKGROUND, 0, 0);
    
    dmaSprite(CURSOR_HAND, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setBilinearFiltering(CURSOR_HAND, TRUE);
    setSpriteColor(CURSOR_HAND, 255, 255, 255, 255);
    
    loadCalendarStickers();
    loadCalendarDateNumbers(gYear, gSeason, gDayOfMonth);
    fadeInCalendarSprites();

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadCalendarStickers);

void loadCalendarStickers(void) {

    u8 i, j, k;
    u8 stickerIndex;
    
    calendarStickers[0] = 0;
    calendarStickers[1] = 1;
    calendarStickers[2] = 2;
    calendarStickers[3] = 3;
    calendarStickers[4] = 4;

    if (checkLifeEventBit(WON_CALENDAR_STICKERS_FROM_RAFFLE)) {
        calendarStickers[5] = 5;
        calendarStickers[6] = 6;
        calendarStickers[7] = 7;
        calendarStickers[8] = 8;
        calendarStickers[9] = 9;
    } else {
        calendarStickers[5] = CALENDAR_NO_STICKER;
        calendarStickers[6] = CALENDAR_NO_STICKER;
        calendarStickers[7] = CALENDAR_NO_STICKER;
        calendarStickers[8] = CALENDAR_NO_STICKER;
        calendarStickers[9] = CALENDAR_NO_STICKER;
    }

    for (i = 0; i < 5; i++) {
        
        for (j = 0; j < 7; j++) {

            stickerIndex = calendarStickerGrid[i][j];

            if (stickerIndex != CALENDAR_NO_STICKER) {

                calendarStickers[stickerIndex] = CALENDAR_NO_STICKER;
                
                dmaSprite(CALENDAR_STICKERS_BASE + stickerIndex, (u32)&_calendarTextureSegmentRomStart, (u32)&_calendarTextureSegmentRomEnd, (u32)&_calendarAssetsIndexSegmentRomStart, (u32)&_calendarAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
                setSpriteViewSpacePosition(CALENDAR_STICKERS_BASE + stickerIndex, calendarStickersXCoordinates[0], calendarStickersYCoordinates[0], 8.0f);
                setSpriteViewSpacePosition(CALENDAR_STICKERS_BASE + stickerIndex, (j << 5) - 122, -(i * 24) + 26, 4.0f);
                setSpriteColor(CALENDAR_STICKERS_BASE + stickerIndex, 255, 255, 255, 0);
                setSpriteBlendMode(CALENDAR_STICKERS_BASE + stickerIndex, SPRITE_BLEND_ALPHA_MODULATED);
                setBilinearFiltering(CALENDAR_STICKERS_BASE + stickerIndex, TRUE);
                startSpriteAnimation(CALENDAR_STICKERS_BASE + stickerIndex, 1, stickerIndex);
                
            }
            
        } 
    
    }

    
    for (k = 0; k < 10; k++) {

        if (calendarStickers[k] != CALENDAR_NO_STICKER) {

            dmaSprite(CALENDAR_STICKERS_BASE + k, (u32)&_calendarTextureSegmentRomStart, (u32)&_calendarTextureSegmentRomEnd, (u32)&_calendarAssetsIndexSegmentRomStart, (u32)&_calendarAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
            setSpriteViewSpacePosition(CALENDAR_STICKERS_BASE + k, calendarStickersXCoordinates[k], calendarStickersYCoordinates[k], 8.0f);
            setSpriteColor(CALENDAR_STICKERS_BASE + k, 255, 255, 255, 0);
            setSpriteBlendMode(CALENDAR_STICKERS_BASE + k, SPRITE_BLEND_ALPHA_MODULATED);
            setBilinearFiltering(CALENDAR_STICKERS_BASE + k, TRUE);
            startSpriteAnimation(CALENDAR_STICKERS_BASE + k, 1, k);
            
        }
        
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadCalendarDateNumbers);

void loadCalendarDateNumbers(u8 year, u8 season, u8 dayOfMonth) {
    
    u8 row, col;
    
    u8 dayIndex;
    u8 startingWeekday;
    u8 skipCount;
    bool isSaturdayStart;
    
    dmaSprite(CALENDAR_SEASON_NAME, (u32)&_calendarTextureSegmentRomStart, (u32)&_calendarTextureSegmentRomEnd, (u32)&_calendarAssetsIndexSegmentRomStart, (u32)&_calendarAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    
    setSpriteViewSpacePosition(CALENDAR_SEASON_NAME, 0.0f, 0.0f, 8.0f);
    setSpriteColor(CALENDAR_SEASON_NAME, 255, 255, 255, 0);
    setSpriteBlendMode(CALENDAR_SEASON_NAME, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(CALENDAR_SEASON_NAME, TRUE);
    startSpriteAnimation(CALENDAR_SEASON_NAME, 4, season - 1);

    skipCount = 0;
    dayIndex = 0;

    startingWeekday = (year % 7 + ((season - 1) * 30) % 7) % 7;
    isSaturdayStart = (startingWeekday == 6); 

    for (row = 0; row < 5; row++) {

        for (col = 0; col < 7; col++) {

            if (skipCount == startingWeekday && dayIndex < 30) {
                
                dmaSprite(CALENDAR_DATE_NUMBERS_BASE + dayIndex, (u32)&_calendarTextureSegmentRomStart, (u32)&_calendarTextureSegmentRomEnd, (u32)&_calendarAssetsIndexSegmentRomStart, (u32)&_calendarAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);

                setSpriteViewSpacePosition(CALENDAR_DATE_NUMBERS_BASE + dayIndex, (f32)(col * 32), (f32)(-row * 24), 16.0f);
                setSpriteColor(CALENDAR_DATE_NUMBERS_BASE + dayIndex, 255, 255, 255, 0);
                setSpriteBlendMode(CALENDAR_DATE_NUMBERS_BASE + dayIndex, SPRITE_BLEND_ALPHA_MODULATED);
                setBilinearFiltering(CALENDAR_DATE_NUMBERS_BASE + dayIndex, TRUE);

                if (isSaturdayStart) {
                    if (dayIndex == 22) {
                        startSpriteAnimation(CALENDAR_DATE_NUMBERS_BASE + dayIndex, 2, 30);
                    } else {
                        startSpriteAnimation(CALENDAR_DATE_NUMBERS_BASE + dayIndex, 2, dayIndex);
                    }
                } else {
                    startSpriteAnimation(CALENDAR_DATE_NUMBERS_BASE + dayIndex, 2, dayIndex);
                }

                if (dayIndex == dayOfMonth - 1 || (isSaturdayStart && dayIndex == 22 && dayOfMonth == 30)) {

                    dmaSprite(CALENDAR_CURRENT_DAY_MARKER, (u32)&_calendarTextureSegmentRomStart, (u32)&_calendarTextureSegmentRomEnd, (u32)&_calendarAssetsIndexSegmentRomStart, (u32)&_calendarAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
                    
                    setSpriteViewSpacePosition(CALENDAR_CURRENT_DAY_MARKER, (f32)(col * 32), (f32)(-row * 24), 32.0f);
                    setSpriteColor(CALENDAR_CURRENT_DAY_MARKER, 255, 255, 255, 0);
                    setSpriteBlendMode(CALENDAR_CURRENT_DAY_MARKER, SPRITE_BLEND_ALPHA_MODULATED);
                    setBilinearFiltering(CALENDAR_CURRENT_DAY_MARKER, TRUE);
                    startSpriteAnimation(CALENDAR_CURRENT_DAY_MARKER, 3, 0);
                }

                dayIndex++;
                
            } else {
                skipCount++;
            }
            
        }
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeInCalendarElements);

void fadeInCalendarSprites(void) {
    
    u8 i;

    fadeInClock();

    updateSpriteAlpha(CALENDAR_BACKGROUND, 255, 24);
    updateSpriteAlpha(CALENDAR_SEASON_NAME, 255, 24);
    
    updateSpriteAlpha(CALENDAR_CURRENT_DAY_MARKER, 255, 24);
    
    updateSpriteAlpha(CALENDAR_STICKERS_BASE, 255, 24);
    updateSpriteAlpha(CALENDAR_STICKERS_BASE + 1, 255, 24);
    updateSpriteAlpha(CALENDAR_STICKERS_BASE + 2, 255, 24);
    updateSpriteAlpha(CALENDAR_STICKERS_BASE + 3, 255, 24);
    updateSpriteAlpha(CALENDAR_STICKERS_BASE + 4, 255, 24);
    updateSpriteAlpha(CALENDAR_STICKERS_BASE + 5, 255, 24);
    updateSpriteAlpha(CALENDAR_STICKERS_BASE + 6, 255, 24);
    updateSpriteAlpha(CALENDAR_STICKERS_BASE + 7, 255, 24);
    updateSpriteAlpha(CALENDAR_STICKERS_BASE + 8, 255, 24);
    updateSpriteAlpha(CALENDAR_STICKERS_BASE + 9, 255, 24);
    
    for (i = 0; i < 30; i++) {
        updateSpriteAlpha(CALENDAR_DATE_NUMBERS_BASE + i, 255, 24);
    }
    
}


//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeOutCalendarElements);

void fadeOutCalendarSprites(void) {

    u8 i;
    
    fadeOutClock();

    updateSpriteAlpha(CALENDAR_BACKGROUND, 0, 24);
    updateSpriteAlpha(CALENDAR_SEASON_NAME, 0, 24);

    updateSpriteAlpha(CALENDAR_CURRENT_DAY_MARKER, 0, 24);

    setSpriteBlendMode(CALENDAR_STICKERS_BASE, SPRITE_BLEND_ALPHA_MODULATED);
    setSpriteBlendMode(CALENDAR_STICKERS_BASE + 1, SPRITE_BLEND_ALPHA_MODULATED);
    setSpriteBlendMode(CALENDAR_STICKERS_BASE + 2, SPRITE_BLEND_ALPHA_MODULATED);
    setSpriteBlendMode(CALENDAR_STICKERS_BASE + 3, SPRITE_BLEND_ALPHA_MODULATED);
    setSpriteBlendMode(CALENDAR_STICKERS_BASE + 4, SPRITE_BLEND_ALPHA_MODULATED);
    setSpriteBlendMode(CALENDAR_STICKERS_BASE + 5, SPRITE_BLEND_ALPHA_MODULATED);
    setSpriteBlendMode(CALENDAR_STICKERS_BASE + 6, SPRITE_BLEND_ALPHA_MODULATED);
    setSpriteBlendMode(CALENDAR_STICKERS_BASE + 7, SPRITE_BLEND_ALPHA_MODULATED);
    setSpriteBlendMode(CALENDAR_STICKERS_BASE + 8, SPRITE_BLEND_ALPHA_MODULATED);
    setSpriteBlendMode(CALENDAR_STICKERS_BASE + 9, SPRITE_BLEND_ALPHA_MODULATED);

    updateSpriteAlpha(CALENDAR_STICKERS_BASE, 0, 24);
    updateSpriteAlpha(CALENDAR_STICKERS_BASE + 1, 0, 24);
    updateSpriteAlpha(CALENDAR_STICKERS_BASE + 2, 0, 24);
    updateSpriteAlpha(CALENDAR_STICKERS_BASE + 3, 0, 24);
    updateSpriteAlpha(CALENDAR_STICKERS_BASE + 4, 0, 24);
    updateSpriteAlpha(CALENDAR_STICKERS_BASE + 5, 0, 24);
    updateSpriteAlpha(CALENDAR_STICKERS_BASE + 6, 0, 24);
    updateSpriteAlpha(CALENDAR_STICKERS_BASE + 7, 0, 24);
    updateSpriteAlpha(CALENDAR_STICKERS_BASE + 8, 0, 24);
    updateSpriteAlpha(CALENDAR_STICKERS_BASE + 9, 0, 24);
    
    for (i = 0; i < 30; i++) {
        updateSpriteAlpha(CALENDAR_DATE_NUMBERS_BASE + i, 0, 24);
    }
    
    deactivateNumberSprites(0);
    deactivateNumberSprites(1);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", calendarScreenCallback);

void calendarScreenCallback(void) {

    bool set = FALSE;
    u8 stickerIndex;

    switch (overlayScreenTable.screenState) {

        case OVERLAY_STATE_LOAD:
            loadCalendarScreenSprites();
            overlayScreenTable.screenState = OVERLAY_STATE_FADE_IN;
            break;
        
        case OVERLAY_STATE_FADE_IN:
            
            if (checkSpriteRGBAUpdateFinished(CALENDAR_BACKGROUND)) {

                setSpriteBlendMode(CALENDAR_STICKERS_BASE, SPRITE_BLEND_ALPHA_DECAL);
                setSpriteBlendMode(CALENDAR_STICKERS_BASE + 1, SPRITE_BLEND_ALPHA_DECAL);
                setSpriteBlendMode(CALENDAR_STICKERS_BASE + 2, SPRITE_BLEND_ALPHA_DECAL);
                setSpriteBlendMode(CALENDAR_STICKERS_BASE + 3, SPRITE_BLEND_ALPHA_DECAL);
                setSpriteBlendMode(CALENDAR_STICKERS_BASE + 4, SPRITE_BLEND_ALPHA_DECAL);
                setSpriteBlendMode(CALENDAR_STICKERS_BASE + 5, SPRITE_BLEND_ALPHA_DECAL);
                setSpriteBlendMode(CALENDAR_STICKERS_BASE + 6, SPRITE_BLEND_ALPHA_DECAL);
                setSpriteBlendMode(CALENDAR_STICKERS_BASE + 7, SPRITE_BLEND_ALPHA_DECAL);
                setSpriteBlendMode(CALENDAR_STICKERS_BASE + 8, SPRITE_BLEND_ALPHA_DECAL);
                setSpriteBlendMode(CALENDAR_STICKERS_BASE + 9, SPRITE_BLEND_ALPHA_DECAL);

                overlayScreenTable.screenState = CALENDAR_PICK_STICKER;
                
                setSpriteViewSpacePosition(CURSOR_HAND, 
                    (f32)((overlayScreenTable.cursorColumn * 18) + 100), 
                    (f32)(-(overlayScreenTable.cursorRow * 24) + 22), 
                    32.0f);
                
                startSpriteAnimation(CURSOR_HAND, 3, 0);
                
            }
            
            break;
        
        case OVERLAY_STATE_FADE_OUT:
            if (checkSpriteRGBAUpdateFinished(CALENDAR_BACKGROUND)) {
                closeOverlayScreen();
                overlayScreenTable.screenState = OVERLAY_STATE_EXIT;
            }
            break;
        
        case OVERLAY_STATE_EXIT:
            deactivateSprite(CHECKERBOARD_BACKGROUND);
            exitOverlayScreen();
            resumeGameplay();
            break;

        case OVERLAY_STATE_WAIT_FOR_MESSAGE:
            if (checkAnyMessageBoxTextFinished()) {
                overlayScreenTable.screenState = CALENDAR_PICK_STICKER;
            }
            break;

        case CALENDAR_PICK_STICKER:

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_WEST)) {
                
                if (!set) {

                    if (overlayScreenTable.cursorColumn) {
                        
                        overlayScreenTable.cursorColumn--;
                        
                        setSpriteViewSpacePosition(CURSOR_HAND, 
                            (f32) ((overlayScreenTable.cursorColumn * 18) + 100), 
                            (f32) (-(overlayScreenTable.cursorRow * 24) + 22), 
                            32.0f);
                        
                        playSfx(MOVE_CURSOR_SFX);
                        
                    }
                
                    set = TRUE;
                
                }
                
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_EAST)) {
                
                if (!set) {
                    
                    if (overlayScreenTable.cursorColumn != 1) {
                        
                        overlayScreenTable.cursorColumn++;
                        
                        setSpriteViewSpacePosition(CURSOR_HAND,
                           (f32)((overlayScreenTable.cursorColumn * 18) + 100), 
                           (f32) (-(overlayScreenTable.cursorRow * 24) + 22), 
                           32.0f);
                    
                        playSfx(MOVE_CURSOR_SFX);
                    
                    }
            
                    set = TRUE;
                    
                }
                
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                
                if (!set) {
                    
                    if (overlayScreenTable.cursorRow) {
                        
                        overlayScreenTable.cursorRow--;
                        
                        setSpriteViewSpacePosition(CURSOR_HAND,
                           (f32)((overlayScreenTable.cursorColumn * 18) + 100), 
                           (f32) (-(overlayScreenTable.cursorRow * 24) + 22), 
                           32.0f);
                    
                        playSfx(MOVE_CURSOR_SFX);
                    
                    }
            
                    set = TRUE;
                    
                }
                
            }

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                
                if (!set) {
                    
                    if (overlayScreenTable.cursorRow != 4) {
                        
                        overlayScreenTable.cursorRow++;
                        
                        setSpriteViewSpacePosition(CURSOR_HAND,
                           (f32)((overlayScreenTable.cursorColumn * 18) + 100), 
                           (f32) (-(overlayScreenTable.cursorRow * 24) + 22), 
                           32.0f);
                    
                        playSfx(MOVE_CURSOR_SFX);
                    
                    }
            
                    set = TRUE;
                    
                }
                
            }

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                
                if (!set) {

                    overlayScreenTable.cellIndex = overlayScreenTable.cursorColumn + (overlayScreenTable.cursorRow * 2);
                    
                    if (calendarStickers[overlayScreenTable.cellIndex] != CALENDAR_NO_STICKER) {
                        
                        overlayScreenTable.screenState = CALENDAR_PLACE_STICKER;
                        
                        setSpriteViewSpacePosition(CURSOR_HAND, 
                            (f32)((overlayScreenTable.calendarColumn * 32) - 136), 
                            (f32)(-(overlayScreenTable.calendarRow * 24) + 16), 32.0f);
                        
                        setSpriteViewSpacePosition(CALENDAR_STICKERS_BASE + overlayScreenTable.cellIndex, 
                            (f32)((overlayScreenTable.calendarColumn * 32) - 122), 
                            (f32)(-(overlayScreenTable.calendarRow * 24) + 26), 
                            32.0f);
                        
                        setSpriteColor(CALENDAR_STICKERS_BASE + overlayScreenTable.cellIndex, 255, 255, 255, 128);
                        setSpriteBlendMode(CALENDAR_STICKERS_BASE + overlayScreenTable.cellIndex, SPRITE_BLEND_ALPHA_DECAL);
                        playSfx(SELECT_1_SFX);
                    
                    }
            
                    set = TRUE;
                    
                }
                
            }
            
            break;

        case CALENDAR_PLACE_STICKER:

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_WEST)) {
                
                if (!set) {

                    if (overlayScreenTable.calendarColumn) {
                        
                        overlayScreenTable.calendarColumn--;
                        
                        setSpriteViewSpacePosition(CURSOR_HAND, 
                            (f32) ((overlayScreenTable.calendarColumn * 32) - 136), 
                            (f32) (-(overlayScreenTable.calendarRow * 24) + 16), 
                            32.0f);

                        setSpriteViewSpacePosition(CALENDAR_STICKERS_BASE + overlayScreenTable.cellIndex, 
                            (f32)((overlayScreenTable.calendarColumn * 32) - 122), 
                            (f32)(-(overlayScreenTable.calendarRow * 24) + 26), 
                            32.0f);
                    
                        
                        playSfx(MOVE_CURSOR_SFX);
                        
                    }
                
                    set = TRUE;
                
                }
                
            }

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_EAST)) {
                
                if (!set) {

                    if (overlayScreenTable.calendarColumn != 6) {
                        
                        overlayScreenTable.calendarColumn++;
                        
                        setSpriteViewSpacePosition(CURSOR_HAND, 
                            (f32) ((overlayScreenTable.calendarColumn * 32) - 136), 
                            (f32) (-(overlayScreenTable.calendarRow * 24) + 16), 
                            32.0f);

                        setSpriteViewSpacePosition(CALENDAR_STICKERS_BASE + overlayScreenTable.cellIndex, 
                            (f32)((overlayScreenTable.calendarColumn * 32) - 122), 
                            (f32)(-(overlayScreenTable.calendarRow * 24) + 26), 
                            32.0f);
                    
                        
                        playSfx(MOVE_CURSOR_SFX);
                        
                    }
                
                    set = TRUE;
                
                }
                
            }

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                
                if (!set) {

                    if (overlayScreenTable.calendarRow) {
                        
                        overlayScreenTable.calendarRow--;
                        
                        setSpriteViewSpacePosition(CURSOR_HAND, 
                            (f32) ((overlayScreenTable.calendarColumn * 32) - 136), 
                            (f32) (-(overlayScreenTable.calendarRow * 24) + 16), 
                            32.0f);

                        setSpriteViewSpacePosition(CALENDAR_STICKERS_BASE + overlayScreenTable.cellIndex, 
                            (f32)((overlayScreenTable.calendarColumn * 32) - 122), 
                            (f32)(-(overlayScreenTable.calendarRow * 24) + 26), 
                            32.0f);
                    
                        
                        playSfx(MOVE_CURSOR_SFX);
                        
                    }
                
                    set = TRUE;
                
                }
                
            }

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                
                if (!set) {

                    if (overlayScreenTable.calendarRow != 4) {
                        
                        overlayScreenTable.calendarRow++;
                        
                        setSpriteViewSpacePosition(CURSOR_HAND, 
                            (f32) ((overlayScreenTable.calendarColumn * 32) - 136), 
                            (f32) (-(overlayScreenTable.calendarRow * 24) + 16), 
                            32.0f);

                        setSpriteViewSpacePosition(CALENDAR_STICKERS_BASE + overlayScreenTable.cellIndex, 
                            (f32)((overlayScreenTable.calendarColumn * 32) - 122), 
                            (f32)(-(overlayScreenTable.calendarRow * 24) + 26), 
                            32.0f);
                    
                        
                        playSfx(MOVE_CURSOR_SFX);
                        
                    }
                
                    set = TRUE;
                
                }
                
            }

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
            
                if (!set) {

                    stickerIndex = calendarStickerGrid[overlayScreenTable.calendarRow][overlayScreenTable.calendarColumn];
                    
                    if (stickerIndex == CALENDAR_NO_STICKER) {
                        
                        setSpriteViewSpacePosition(CURSOR_HAND, 
                            (f32)((overlayScreenTable.cursorColumn * 18) + 100), 
                            (f32)(-(overlayScreenTable.cursorRow * 24) + 22), 
                            32.0f);
                        
                        setSpriteViewSpacePosition(CALENDAR_STICKERS_BASE + overlayScreenTable.cellIndex, 
                           (f32)((overlayScreenTable.calendarColumn * 32) - 122), 
                           (f32)(-(overlayScreenTable.calendarRow * 24) + 26), 
                           4.0f);
                        
                        setSpriteColor(CALENDAR_STICKERS_BASE + overlayScreenTable.cellIndex, 255, 255, 255, stickerIndex);
                        
                        calendarStickerGrid[overlayScreenTable.calendarRow][overlayScreenTable.calendarColumn] = overlayScreenTable.cellIndex;
                        calendarStickers[overlayScreenTable.cellIndex] = CALENDAR_NO_STICKER;
                        
                        overlayScreenTable.screenState = CALENDAR_PICK_STICKER;
                        playSfx(SELECT_1_SFX);
                        
                    }
                    
                    set = TRUE;
                    
                }
                
            }

            if (checkButtonPressed(CONTROLLER_1, BUTTON_B)) {

                if (!set) {

                    setSpriteViewSpacePosition(CURSOR_HAND, 
                        (f32)((overlayScreenTable.cursorColumn * 18) + 100), 
                        (f32)(-(overlayScreenTable.cursorRow * 24) + 22), 
                        32.0f);
                    
                    setSpriteViewSpacePosition(CALENDAR_STICKERS_BASE + overlayScreenTable.cellIndex, calendarStickersXCoordinates[overlayScreenTable.cellIndex], calendarStickersYCoordinates[overlayScreenTable.cellIndex], 8.0f);
                    setSpriteColor(CALENDAR_STICKERS_BASE + overlayScreenTable.cellIndex, 255, 255, 255, 255);
                    setSpriteBlendMode(CALENDAR_STICKERS_BASE + overlayScreenTable.cellIndex, SPRITE_BLEND_ALPHA_DECAL);
                    overlayScreenTable.screenState = CALENDAR_PICK_STICKER;
        
                    playSfx(CLOSE_SFX);
            
                    set = TRUE;
                
                }
                
            }

            break;
        
    }

    if (overlayScreenTable.screenState >= CALENDAR_PICK_STICKER && checkButtonPressed(CONTROLLER_1, BUTTON_B) && !set) {
        resetAnimationState(CURSOR_HAND);
        fadeOutCalendarSprites();
        overlayScreenTable.screenState = OVERLAY_STATE_FADE_OUT;
        playSfx(CLOSE_SFX);
    }
    
}


/* recipe book functions */

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadRecipeBookScreenSprites);

void loadRecipeBookScreenSprites(void) {
    
    dmaSprite(RECIPES_BACKGROUNDS, (u32)&_bookTextureSegmentRomStart, (u32)&_bookTextureSegmentRomEnd, (u32)&_bookAssetsIndexSegmentRomStart, (u32)&_bookAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_SNAPSHOT_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_SNAPSHOT_PALETTE, (u16*)OVERLAY_SCREEN_SNAPSHOT_ANIM_METADATA, (u32*)OVERLAY_SCREEN_SNAPSHOT_TEXTURE_TO_PALETTE_LOOKUP, NULL, 0, FALSE);
    setSpriteViewSpacePosition(RECIPES_BACKGROUNDS, 0.0f, 0.0f, 8.0f);
    setSpriteColor(RECIPES_BACKGROUNDS, 255, 255, 255, 0);
    setSpriteBlendMode(RECIPES_BACKGROUNDS, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(RECIPES_BACKGROUNDS, TRUE);
    startSpriteAnimation(RECIPES_BACKGROUNDS, 0, 0);
    
    // "Recipe" label
    dmaSprite(RECIPE_BOOK_LABEL, (u32)&_bookScreenLabelsTextureSegmentRomStart, (u32)&_bookScreenLabelsTextureSegmentRomEnd, (u32)&_bookScreenLabelsAssetsIndexSegmentRomStart, (u32)&_bookScreenLabelsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(RECIPE_BOOK_LABEL, 0.0f, 0.0f, 8.0f);
    setSpriteColor(RECIPE_BOOK_LABEL, 255, 255, 255, 0);
    setSpriteBlendMode(RECIPE_BOOK_LABEL, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(RECIPE_BOOK_LABEL, TRUE);
    startSpriteAnimation(RECIPE_BOOK_LABEL, 1, 0);
    
    dmaSprite(CURSOR_HAND, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setBilinearFiltering(CURSOR_HAND, TRUE);
    setSpriteColor(CURSOR_HAND, 255, 255, 255, 255);
    
    // up and down arrows
    loadNavigationArrows();
    // up and down arrows
    loadDialogueArrowSprites();
    loadRecipeBookLabels();
    
    setSpriteColor(RECIPE_LABELS_BASE, 255, 255, 255, 0);
    setSpriteColor(RECIPE_LABELS_BASE + 1, 255, 255, 255, 0);
    setSpriteColor(RECIPE_LABELS_BASE + 2, 255, 255, 255, 0);
    setSpriteColor(RECIPE_LABELS_BASE + 3, 255, 255, 255, 0);
    setSpriteColor(RECIPE_LABELS_BASE + 4, 255, 255, 255, 0);
    setSpriteColor(RECIPE_LABELS_BASE + 5, 255, 255, 255, 0);
    setSpriteColor(RECIPE_LABELS_BASE + 6, 255, 255, 255, 0);
    setSpriteColor(RECIPE_LABELS_BASE + 7, 255, 255, 255, 0);
    setSpriteColor(RECIPE_LABELS_BASE + 8, 255, 255, 255, 0);
    setSpriteColor(RECIPE_LABELS_BASE + 9, 255, 255, 255, 0);
    setSpriteColor(RECIPE_LABELS_BASE + 10, 255, 255, 255, 0);
    setSpriteColor(RECIPE_LABELS_BASE + 11, 255, 255, 255, 0);
    setSpriteColor(RECIPE_LABELS_BASE + 12, 255, 255, 255, 0);
    setSpriteColor(RECIPE_LABELS_BASE + 13, 255, 255, 255, 0);
    setSpriteColor(RECIPE_LABELS_BASE + 14, 255, 255, 255, 0);
    setSpriteColor(RECIPE_LABELS_BASE + 15, 255, 255, 255, 0);
    
    fadeInRecipeBookSprites();

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadRecipeBookLabels);

// load recipe label sprites for obtained recipes
void loadRecipeBookLabels(void) {

    u8 i, j, k;

    for (i = 0; i < 16; i++) {
        resetAnimationState(RECIPE_LABELS_BASE + i);
    }

    i = 0;

    for (k = 0; k < 2; k++) {
        
        for (j = 0; j < 8; j++) {

            if (checkRecipe(overlayScreenTable.pageNumber * 16 + i)) {

                dmaSprite(RECIPE_LABELS_BASE + i, (u32)&_overlayScreenNamesTextureSegmentRomStart, (u32)&_overlayScreenNamesTextureSegmentRomEnd, (u32)&_overlayScreenNamesAssetsIndexSegmentRomStart, (u32)&_overlayScreenNamesAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_RECIPE_LABELS_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_RECIPE_LABELS_PALETTE_BUFFER, (u16*)OVERLAY_SCREEN_RECIPE_LABELS_ANIMATION_FRAME_METADATA_BUFFER, (u8*)OVERLAY_SCREEN_RECIPE_LABELS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
                setSpriteViewSpacePosition(RECIPE_LABELS_BASE + i, (k * 128) + -120.0f, 64.0f - (j * 16), 8.0f);
                setSpriteColor(RECIPE_LABELS_BASE + i, 255, 255, 255, 255);
                setSpriteBlendMode(RECIPE_LABELS_BASE + i, SPRITE_BLEND_ALPHA_MODULATED);
                setBilinearFiltering(RECIPE_LABELS_BASE + i, TRUE);
                startSpriteAnimation(RECIPE_LABELS_BASE + i, 1, (i + (overlayScreenTable.pageNumber * 16)));
                
            }

            i++;
            
        }
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeInRecipeBookElements);

void fadeInRecipeBookSprites(void) {

    fadeInClock();

    updateSpriteAlpha(RECIPES_BACKGROUNDS, 255, 24);
    updateSpriteAlpha(RECIPE_BOOK_LABEL, 255, 24);

    updateSpriteAlpha(RECIPE_LABELS_BASE, 255, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 1, 255, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 2, 255, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 3, 255, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 4, 255, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 5, 255, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 6, 255, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 7, 255, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 8, 255, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 9, 255, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 10, 255, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 11, 255, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 12, 255, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 13, 255, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 14, 255, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 15, 255, 24);

}


//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeOutRecipeBookElements);

void fadeOutRecipeBookSprites(void) {

    fadeOutClock();

    updateSpriteAlpha(RECIPES_BACKGROUNDS, 0, 24);
    updateSpriteAlpha(RECIPE_BOOK_LABEL, 0, 24);

    updateSpriteAlpha(RECIPE_LABELS_BASE, 0, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 1, 0, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 2, 0, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 3, 0, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 4, 0, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 5, 0, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 6, 0, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 7, 0, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 8, 0, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 9, 0, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 10, 0, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 11, 0, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 12, 0, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 13, 0, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 14, 0, 24);
    updateSpriteAlpha(RECIPE_LABELS_BASE + 15, 0, 24);

    deactivateNumberSprites(0);
    deactivateNumberSprites(1);

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", recipeBookScreenCallback);

void recipeBookScreenCallback(void) {

    bool set = FALSE;
    
    switch (overlayScreenTable.screenState) {
        
        case OVERLAY_STATE_LOAD:
            loadRecipeBookScreenSprites();
            overlayScreenTable.screenState = OVERLAY_STATE_FADE_IN;
            break;
        
        case OVERLAY_STATE_FADE_IN:
            if (checkSpriteRGBAUpdateFinished(RECIPE_BOOK_LABEL)) {
                setSpriteViewSpacePosition(CURSOR_HAND, (f32)((overlayScreenTable.cursorColumn * 128) - 128), (f32)(56 - (overlayScreenTable.cursorRow * 16)), 32.0f);
                startSpriteAnimation(CURSOR_HAND, 3, 0);
                overlayScreenTable.screenState = OVERLAY_STATE_SELECT;
            }
            break;
        
        case OVERLAY_STATE_FADE_OUT:
            if (checkSpriteRGBAUpdateFinished(RECIPE_BOOK_LABEL)) {
                closeOverlayScreen();
                overlayScreenTable.screenState = OVERLAY_STATE_EXIT;
            }
            break;
        
        case OVERLAY_STATE_EXIT:
            deactivateSprite(CHECKERBOARD_BACKGROUND);
            exitOverlayScreen();
            resumeGameplay();
            break;
        
        case OVERLAY_STATE_WAIT_FOR_MESSAGE:
            
            if (!(messageBoxes[MAIN_MESSAGE_BOX_INDEX].flags & (MESSAGE_BOX_SCROLLING_DOWN | MESSAGE_BOX_SCROLLING_UP))) {
                
                if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                    
                    if (!set) {
                        if (scrollMessageBoxDown(MAIN_MESSAGE_BOX_INDEX)) {
                            playSfx(MOVE_CURSOR_SFX);
                        }
                        set = TRUE;
                    }
                
                }
                
                if ((checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH))) {
                    
                    if (!set) {
                        
                        if (scrollMessageBoxUp(MAIN_MESSAGE_BOX_INDEX)) {
                            playSfx(MOVE_CURSOR_SFX);
                        }
                        
                        set = TRUE;
                        
                    }
                }
                
                if (checkMoreLinesToPrint(MAIN_MESSAGE_BOX_INDEX)) {
                    showDialogueDownArrow(0, -40.0f);
                } else {
                    hideDialogueDownArrow();
                }
                if (checkMessageBoxScrolled(MAIN_MESSAGE_BOX_INDEX)) {
                    showDialogueUpArrow(0, 40.0f);
                } else {
                    hideDialogueUpArrow();
                }
                
                if (checkButtonPressed(CONTROLLER_1, (BUTTON_B | BUTTON_A))) {

                    if (!set) {

                        messageBoxes[MAIN_MESSAGE_BOX_INDEX].flags &= ~MESSAGE_BOX_MODE_NO_AUTO_RESET;
                        
                        resetMessageBoxAnimation(MAIN_MESSAGE_BOX_INDEX);
                        
                        set = TRUE;
                        
                        hideDialogueDownArrow();
                        hideDialogueUpArrow();
                        setMessageBoxScrollSpeed(MAIN_MESSAGE_BOX_INDEX, 1);
                        overlayScreenTable.screenState = OVERLAY_STATE_SELECT;
                        
                        playSfx(SELECT_1_SFX);
                        
                        setSpriteViewSpacePosition(CURSOR_HAND, (f32)((overlayScreenTable.cursorColumn * 128) - 128), (f32)(56 - (overlayScreenTable.cursorRow * 16)), 32.0f);
                        startSpriteAnimation(CURSOR_HAND, 3, 0);
                        
                    }
                    
                }
            
            }
            
            break;

        case OVERLAY_STATE_SELECT:
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_WEST)) {
                
                if (!set) {
                    if (overlayScreenTable.cursorColumn) {
                        overlayScreenTable.cursorColumn--;
                        playSfx(MOVE_CURSOR_SFX);
                    } else if (overlayScreenTable.pageNumber) {
                        overlayScreenTable.pageNumber--;
                        loadRecipeBookLabels();
                        overlayScreenTable.cursorColumn = 1;
                        playSfx(MOVE_CURSOR_SFX);
                    }
                    
                    setSpriteViewSpacePosition(CURSOR_HAND, (f32)((overlayScreenTable.cursorColumn* 128) - 128), (f32)(56 - (overlayScreenTable.cursorRow * 16)), 32.0f);
                    set = TRUE;
                
                }
            
            }

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_EAST)) {
                
                if (!set) {
                    
                    if (overlayScreenTable.cursorColumn != 1) {
                        overlayScreenTable.cursorColumn++;
                        playSfx(MOVE_CURSOR_SFX);
                    } else if (overlayScreenTable.pageNumber != 2) {
                        overlayScreenTable.pageNumber++;
                        loadRecipeBookLabels();
                        overlayScreenTable.cursorColumn = 0;
                        playSfx(MOVE_CURSOR_SFX);
                    }
                
                    setSpriteViewSpacePosition(CURSOR_HAND, (f32)((overlayScreenTable.cursorColumn* 128) - 128), (f32)(56 - (overlayScreenTable.cursorRow * 16)), 32.0f);
                    set = TRUE;
                
                }
            }
            

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                
                if (!set) {
                    
                    if (overlayScreenTable.cursorRow) {
                        overlayScreenTable.cursorRow--;
                        playSfx(MOVE_CURSOR_SFX);
                    }
                
                    setSpriteViewSpacePosition(CURSOR_HAND, (f32)((overlayScreenTable.cursorColumn* 128) - 128), (f32)(56 - (overlayScreenTable.cursorRow * 16)), 32.0f);
                    set = TRUE;
               
                }
                
                
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {

                if (!set) {
                    
                    if (overlayScreenTable.cursorRow != 7) {
                        overlayScreenTable.cursorRow++;
                        playSfx(MOVE_CURSOR_SFX);
                    }
                    
                    setSpriteViewSpacePosition(CURSOR_HAND, (f32)((overlayScreenTable.cursorColumn* 128) - 128), (f32)(56 - (overlayScreenTable.cursorRow * 16)), 32.0f);
                    set = TRUE;
                    
                }
                
            }
            
            if (overlayScreenTable.pageNumber) {
                showLeftArrow(-128.0f, 0);
            } else {
                hideLeftArrow();
            }
            if (overlayScreenTable.pageNumber != 2) {
                showRightArrow(128.0f, 0);
            } else {
                hideRightArrow();
            }

#ifdef _JP
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

                if (!set) {
                    
                    if (checkRecipe((overlayScreenTable.cursorColumn * 8) + overlayScreenTable.cursorRow + (overlayScreenTable.pageNumber * 16))) {
                        
                        hideRightArrow();
                        hideLeftArrow();
                        
                        resetAnimationState(CURSOR_HAND);
                        
                        setMessageBoxViewSpacePosition(MAIN_MESSAGE_BOX_INDEX, 0.0f, 0.0f, 352.0f);
                        setMessageBoxSpriteIndices(MAIN_MESSAGE_BOX_INDEX, 1, 0, 0);
                        setMessageBoxLineAndRowSizes(MAIN_MESSAGE_BOX_INDEX, 16, 3);
                        setMessageBoxInterpolationWithFlags(MAIN_MESSAGE_BOX_INDEX, 1, TEXT_RENDER_MODE_MANUAL_SCROLL);
                        initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, RECIPES_JAPANESE_TEXT_INDEX, overlayScreenTable.cursorRow + (overlayScreenTable.cursorColumn * 8) + (overlayScreenTable.pageNumber * 16), MESSAGE_BOX_MODE_NO_AUTO_RESET);
                        setMessageBoxScrollSpeed(MAIN_MESSAGE_BOX_INDEX, 4);
                        
                        controllers[CONTROLLER_1].buttonPressed = 0;
                        
                        overlayScreenTable.screenState = OVERLAY_STATE_WAIT_FOR_MESSAGE;
                        playSfx(SELECT_1_SFX);
                        
                    } else {
                        playSfx(INVALID_BUZZ_SFX);
                    }
                    
                    set = TRUE;
                
                }
        
            }
#endif

            break;
    
    
    }

    if (overlayScreenTable.screenState >= OVERLAY_STATE_SELECT && checkButtonPressed(CONTROLLER_1, BUTTON_B) && !set) {
        hideRightArrow();
        hideLeftArrow();
        resetAnimationState(CURSOR_HAND);
        fadeOutRecipeBookSprites();
        overlayScreenTable.screenState = OVERLAY_STATE_FADE_OUT;
        playSfx(CLOSE_SFX);
    }
    
}


/* album functions */

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadAlbumScreenSprites);

void loadAlbumScreenSprites(void) {
    
    dmaSprite(ALBUM_BACKGROUND, (u32)&_bookTextureSegmentRomStart, (u32)&_bookTextureSegmentRomEnd, (u32)&_bookAssetsIndexSegmentRomStart, (u32)&_bookAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_SNAPSHOT_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_SNAPSHOT_PALETTE, (u16*)OVERLAY_SCREEN_SNAPSHOT_ANIM_METADATA, (u32*)OVERLAY_SCREEN_SNAPSHOT_TEXTURE_TO_PALETTE_LOOKUP, NULL, 0, FALSE);
    setSpriteViewSpacePosition(ALBUM_BACKGROUND, 0.0f, 0.0f, 8.0f);
    setSpriteColor(ALBUM_BACKGROUND, 255, 255, 255, 0);
    setSpriteBlendMode(ALBUM_BACKGROUND, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(ALBUM_BACKGROUND, TRUE);
    setSpritePaletteIndex(ALBUM_BACKGROUND, 1);
    startSpriteAnimation(ALBUM_BACKGROUND, 0, 0);
    
    // "Album" label
    dmaSprite(ALBUM_LABEL, (u32)&_bookScreenLabelsTextureSegmentRomStart, (u32)&_bookScreenLabelsTextureSegmentRomEnd, (u32)&_bookScreenLabelsAssetsIndexSegmentRomStart, (u32)&_bookScreenLabelsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(ALBUM_LABEL, 0.0f, 0.0f, 8.0f);
    setSpriteColor(ALBUM_LABEL, 255, 255, 255, 0);
    setSpriteBlendMode(ALBUM_LABEL, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(ALBUM_LABEL, TRUE);
    startSpriteAnimation(ALBUM_LABEL, 3, 0);
    
    dmaSprite(CURSOR_HAND, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setBilinearFiltering(CURSOR_HAND, TRUE);
    setSpriteColor(CURSOR_HAND, 255, 255, 255, 255);
    
    // arrows
    loadNavigationArrows();
    loadAlbumPhotos();
    
    setSpriteColor(ALBUM_PHOTO_1, 255, 255, 255, 0);
    setSpriteColor(ALBUM_PHOTO_2, 255, 255, 255, 0);
    setSpriteColor(ALBUM_PHOTO_3, 255, 255, 255, 0);
    setSpriteColor(ALBUM_PHOTO_4, 255, 255, 255, 0);
    
    fadeInAlbumSprites();
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadAlbumPhotos);

void loadAlbumPhotos(void) {

    resetAnimationState(ALBUM_PHOTO_1);
    resetAnimationState(ALBUM_PHOTO_2);
    resetAnimationState(ALBUM_PHOTO_3);
    resetAnimationState(ALBUM_PHOTO_4);

    switch (overlayScreenTable.pageNumber) {

        case 0:

            if (albumBits & PHOTO_GRANDPA) {
                dmaSprite(ALBUM_PHOTO_1, (u32)&_albumPhotosTextureSegmentRomStart, (u32)&_albumPhotosTextureSegmentRomEnd, (u32)&_albumPhotosAssetsIndexSegmentRomStart, (u32)&_albumPhotosAssetsIndexSegmentRomEnd, (u32)&_albumPhotosSpritesheetIndexSegmentRomStart, (u32)&_albumPhotosSpritesheetIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_1_TEXTURE_1, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_1_TEXTURE_2, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_PALETTE, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ALBUM_PHOTOS_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ALBUM_PHOTOS_SPRITESHEET_INDEX, 1, 0);
                setSpriteViewSpacePosition(ALBUM_PHOTO_1, -64.0f, 40.0f, 8.0f);
                setSpriteColor(ALBUM_PHOTO_1, 255, 255, 255, 255);
                setSpriteBlendMode(ALBUM_PHOTO_1, SPRITE_BLEND_ALPHA_MODULATED);
                setBilinearFiltering(ALBUM_PHOTO_1, TRUE);
                startSpriteAnimation(ALBUM_PHOTO_1, 0, 0);
            }
            
            if (albumBits & PHOTO_SOWING_FESTIVAL) {
                dmaSprite(ALBUM_PHOTO_2, (u32)&_albumPhotosTextureSegmentRomStart, (u32)&_albumPhotosTextureSegmentRomEnd, (u32)&_albumPhotosAssetsIndexSegmentRomStart, (u32)&_albumPhotosAssetsIndexSegmentRomEnd, (u32)&_albumPhotosSpritesheetIndexSegmentRomStart, (u32)&_albumPhotosSpritesheetIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_2_TEXTURE_1, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_2_TEXTURE_2, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_PALETTE, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ALBUM_PHOTOS_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ALBUM_PHOTOS_SPRITESHEET_INDEX, 1, 0);
                setSpriteViewSpacePosition(ALBUM_PHOTO_2, -64.0f, -30.0f, 8.0f);
                setSpriteColor(ALBUM_PHOTO_2, 255, 255, 255, 255);
                setSpriteBlendMode(ALBUM_PHOTO_2, SPRITE_BLEND_ALPHA_MODULATED);
                setBilinearFiltering(ALBUM_PHOTO_2, TRUE);
                startSpriteAnimation(ALBUM_PHOTO_2, 1, 0);
            }
            
            if (albumBits & PHOTO_HORSE_RACE) {
                dmaSprite(ALBUM_PHOTO_3, (u32)&_albumPhotosTextureSegmentRomStart, (u32)&_albumPhotosTextureSegmentRomEnd, (u32)&_albumPhotosAssetsIndexSegmentRomStart, (u32)&_albumPhotosAssetsIndexSegmentRomEnd, (u32)&_albumPhotosSpritesheetIndexSegmentRomStart, (u32)&_albumPhotosSpritesheetIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_3_TEXTURE_1, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_3_TEXTURE_2, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_PALETTE, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ALBUM_PHOTOS_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ALBUM_PHOTOS_SPRITESHEET_INDEX, 1, 0);
                setSpriteViewSpacePosition(ALBUM_PHOTO_3, 64.0f, 40.0f, 8.0f);
                setSpriteColor(ALBUM_PHOTO_3, 255, 255, 255, 255);
                setSpriteBlendMode(ALBUM_PHOTO_3, SPRITE_BLEND_ALPHA_MODULATED);
                setBilinearFiltering(ALBUM_PHOTO_3, TRUE);
                startSpriteAnimation(ALBUM_PHOTO_3, 2, 0);
            }
            
            if (albumBits & PHOTO_COW_FESTIVAL) {
                dmaSprite(ALBUM_PHOTO_4, (u32)&_albumPhotosTextureSegmentRomStart, (u32)&_albumPhotosTextureSegmentRomEnd, (u32)&_albumPhotosAssetsIndexSegmentRomStart, (u32)&_albumPhotosAssetsIndexSegmentRomEnd, (u32)&_albumPhotosSpritesheetIndexSegmentRomStart, (u32)&_albumPhotosSpritesheetIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_4_TEXTURE_1, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_4_TEXTURE_2, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_PALETTE, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ALBUM_PHOTOS_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ALBUM_PHOTOS_SPRITESHEET_INDEX, 1, 0);
                setSpriteViewSpacePosition(ALBUM_PHOTO_4, 64.0f, -30.0f, 8.0f);
                setSpriteColor(ALBUM_PHOTO_4, 255, 255, 255, 255);
                setSpriteBlendMode(ALBUM_PHOTO_4, SPRITE_BLEND_ALPHA_MODULATED);
                setBilinearFiltering(ALBUM_PHOTO_4, TRUE);
                startSpriteAnimation(ALBUM_PHOTO_4, 3, 0);
            }
            
            break;

        case 1:

            if (albumBits & PHOTO_SEA_FESTIVAL) {
                dmaSprite(ALBUM_PHOTO_1, (u32)&_albumPhotosTextureSegmentRomStart, (u32)&_albumPhotosTextureSegmentRomEnd, (u32)&_albumPhotosAssetsIndexSegmentRomStart, (u32)&_albumPhotosAssetsIndexSegmentRomEnd, (u32)&_albumPhotosSpritesheetIndexSegmentRomStart, (u32)&_albumPhotosSpritesheetIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_1_TEXTURE_1, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_1_TEXTURE_2, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_PALETTE, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ALBUM_PHOTOS_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ALBUM_PHOTOS_SPRITESHEET_INDEX, 1, 0);
                setSpriteViewSpacePosition(ALBUM_PHOTO_1, -64.0f, 40.0f, 8.0f);
                setSpriteColor(ALBUM_PHOTO_1, 255, 255, 255, 255);
                setSpriteBlendMode(ALBUM_PHOTO_1, SPRITE_BLEND_ALPHA_MODULATED);
                setBilinearFiltering(ALBUM_PHOTO_1, TRUE);
                startSpriteAnimation(ALBUM_PHOTO_1, 4, 0);
            }
            
            if (albumBits & PHOTO_HOT_SPRINGS) {
                dmaSprite(ALBUM_PHOTO_2, (u32)&_albumPhotosTextureSegmentRomStart, (u32)&_albumPhotosTextureSegmentRomEnd, (u32)&_albumPhotosAssetsIndexSegmentRomStart, (u32)&_albumPhotosAssetsIndexSegmentRomEnd, (u32)&_albumPhotosSpritesheetIndexSegmentRomStart, (u32)&_albumPhotosSpritesheetIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_2_TEXTURE_1, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_2_TEXTURE_2, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_PALETTE, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ALBUM_PHOTOS_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ALBUM_PHOTOS_SPRITESHEET_INDEX, 1, 0);
                setSpriteViewSpacePosition(ALBUM_PHOTO_2, -64.0f, -30.0f, 8.0f);
                setSpriteColor(ALBUM_PHOTO_2, 255, 255, 255, 255);
                setSpriteBlendMode(ALBUM_PHOTO_2, SPRITE_BLEND_ALPHA_MODULATED);
                setBilinearFiltering(ALBUM_PHOTO_2, TRUE);
                startSpriteAnimation(ALBUM_PHOTO_2, 5, 0);
            }
            
            if (albumBits & PHOTO_DOG_RACE) {
                dmaSprite(ALBUM_PHOTO_3, (u32)&_albumPhotosTextureSegmentRomStart, (u32)&_albumPhotosTextureSegmentRomEnd, (u32)&_albumPhotosAssetsIndexSegmentRomStart, (u32)&_albumPhotosAssetsIndexSegmentRomEnd, (u32)&_albumPhotosSpritesheetIndexSegmentRomStart, (u32)&_albumPhotosSpritesheetIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_3_TEXTURE_1, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_3_TEXTURE_2, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_PALETTE, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ALBUM_PHOTOS_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ALBUM_PHOTOS_SPRITESHEET_INDEX, 1, 0);
                setSpriteViewSpacePosition(ALBUM_PHOTO_3, 64.0f, 40.0f, 8.0f);
                setSpriteColor(ALBUM_PHOTO_3, 255, 255, 255, 255);
                setSpriteBlendMode(ALBUM_PHOTO_3, SPRITE_BLEND_ALPHA_MODULATED);
                setBilinearFiltering(ALBUM_PHOTO_3, TRUE);
                startSpriteAnimation(ALBUM_PHOTO_3, 6, 0);
            }
            
            if (albumBits & PHOTO_WEDDING) {
                
                dmaSprite(ALBUM_PHOTO_4, (u32)&_albumPhotosTextureSegmentRomStart, (u32)&_albumPhotosTextureSegmentRomEnd, (u32)&_albumPhotosAssetsIndexSegmentRomStart, (u32)&_albumPhotosAssetsIndexSegmentRomEnd, (u32)&_albumPhotosSpritesheetIndexSegmentRomStart, (u32)&_albumPhotosSpritesheetIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_4_TEXTURE_1, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_4_TEXTURE_2, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_PALETTE, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ALBUM_PHOTOS_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ALBUM_PHOTOS_SPRITESHEET_INDEX, 1, 0);
                setSpriteViewSpacePosition(ALBUM_PHOTO_4, 64.0f, -30.0f, 8.0f);
                setSpriteColor(ALBUM_PHOTO_4, 255, 255, 255, 255);
                setSpriteBlendMode(ALBUM_PHOTO_4, SPRITE_BLEND_ALPHA_MODULATED);
                setBilinearFiltering(ALBUM_PHOTO_4, TRUE);
                
                switch (gWife) {                        
                    case MARIA:                                 
                        startSpriteAnimation(ALBUM_PHOTO_4, 8, 0);
                        break;
                    case POPURI:                                 
                        startSpriteAnimation(ALBUM_PHOTO_4, 9, 0);
                        break;
                    case ELLI:                                 
                        startSpriteAnimation(ALBUM_PHOTO_4, 7, 0);
                        break;
                    case ANN:                                 
                        startSpriteAnimation(ALBUM_PHOTO_4, 11, 0);
                        break;
                    case KAREN:                                 
                        startSpriteAnimation(ALBUM_PHOTO_4, 10, 0);
                        break;
                    }
                
            }
            
            break;

        case 2:

            if (albumBits & PHOTO_BIRTH) {
                
                dmaSprite(ALBUM_PHOTO_1, (u32)&_albumPhotosTextureSegmentRomStart, (u32)&_albumPhotosTextureSegmentRomEnd, (u32)&_albumPhotosAssetsIndexSegmentRomStart, (u32)&_albumPhotosAssetsIndexSegmentRomEnd, (u32)&_albumPhotosSpritesheetIndexSegmentRomStart, (u32)&_albumPhotosSpritesheetIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_1_TEXTURE_1, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_1_TEXTURE_2, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_PALETTE, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ALBUM_PHOTOS_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ALBUM_PHOTOS_SPRITESHEET_INDEX, 1, 0);
                setSpriteViewSpacePosition(ALBUM_PHOTO_1, -64.0f, 40.0f, 8.0f);
                setSpriteColor(ALBUM_PHOTO_1, 255, 255, 255, 255);
                setSpriteBlendMode(ALBUM_PHOTO_1, SPRITE_BLEND_ALPHA_MODULATED);
                setBilinearFiltering(ALBUM_PHOTO_1, TRUE);

                switch (gWife) {           
                    
                    case MARIA:                                 
                        startSpriteAnimation(ALBUM_PHOTO_1, 13, 0);
                        break;
                    case POPURI:                                 
                        startSpriteAnimation(ALBUM_PHOTO_1, 14, 0);
                        break;
                    case ELLI:                                 
                        startSpriteAnimation(ALBUM_PHOTO_1, 12, 0);
                        break;
                    case ANN:                                 
                        startSpriteAnimation(ALBUM_PHOTO_1, 16, 0);
                        break;
                    case KAREN:                                 
                        startSpriteAnimation(ALBUM_PHOTO_1, 15, 0);
                        break;
                    }
                
            }
            
            if (albumBits & PHOTO_MARIA_FIREFLIES) {
                dmaSprite(ALBUM_PHOTO_2, (u32)&_albumPhotosTextureSegmentRomStart, (u32)&_albumPhotosTextureSegmentRomEnd, (u32)&_albumPhotosAssetsIndexSegmentRomStart, (u32)&_albumPhotosAssetsIndexSegmentRomEnd, (u32)&_albumPhotosSpritesheetIndexSegmentRomStart, (u32)&_albumPhotosSpritesheetIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_2_TEXTURE_1, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_2_TEXTURE_2, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_PALETTE, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ALBUM_PHOTOS_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ALBUM_PHOTOS_SPRITESHEET_INDEX, 1, 0);
                setSpriteViewSpacePosition(ALBUM_PHOTO_2, -64.0f, -30.0f, 8.0f);
                setSpriteColor(ALBUM_PHOTO_2, 255, 255, 255, 255);
                setSpriteBlendMode(ALBUM_PHOTO_2, SPRITE_BLEND_ALPHA_MODULATED);
                setBilinearFiltering(ALBUM_PHOTO_2, TRUE);
                startSpriteAnimation(ALBUM_PHOTO_2, 17, 0);
            }
            
            if (albumBits & PHOTO_POPURI_BLUE_MIST) {
                dmaSprite(ALBUM_PHOTO_3, (u32)&_albumPhotosTextureSegmentRomStart, (u32)&_albumPhotosTextureSegmentRomEnd, (u32)&_albumPhotosAssetsIndexSegmentRomStart, (u32)&_albumPhotosAssetsIndexSegmentRomEnd, (u32)&_albumPhotosSpritesheetIndexSegmentRomStart, (u32)&_albumPhotosSpritesheetIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_3_TEXTURE_1, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_3_TEXTURE_2, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_PALETTE, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ALBUM_PHOTOS_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ALBUM_PHOTOS_SPRITESHEET_INDEX, 1, 0);
                setSpriteViewSpacePosition(ALBUM_PHOTO_3, 64.0f, 40.0f, 8.0f);
                setSpriteColor(ALBUM_PHOTO_3, 255, 255, 255, 255);
                setSpriteBlendMode(ALBUM_PHOTO_3, SPRITE_BLEND_ALPHA_MODULATED);
                setBilinearFiltering(ALBUM_PHOTO_3, TRUE);
                startSpriteAnimation(ALBUM_PHOTO_3, 18, 0);
            }
            
            if (albumBits & PHOTO_ELLI_ESSENCE_OF_MOONDROP) {
                dmaSprite(ALBUM_PHOTO_4, (u32)&_albumPhotosTextureSegmentRomStart, (u32)&_albumPhotosTextureSegmentRomEnd, (u32)&_albumPhotosAssetsIndexSegmentRomStart, (u32)&_albumPhotosAssetsIndexSegmentRomEnd, (u32)&_albumPhotosSpritesheetIndexSegmentRomStart, (u32)&_albumPhotosSpritesheetIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_4_TEXTURE_1, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_4_TEXTURE_2, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_PALETTE, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ALBUM_PHOTOS_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ALBUM_PHOTOS_SPRITESHEET_INDEX, 1, 0);
                setSpriteViewSpacePosition(ALBUM_PHOTO_4, 64.0f, -30.0f, 8.0f);
                setSpriteColor(ALBUM_PHOTO_4, 255, 255, 255, 255);
                setSpriteBlendMode(ALBUM_PHOTO_4, SPRITE_BLEND_ALPHA_MODULATED);
                setBilinearFiltering(ALBUM_PHOTO_4, TRUE);
                startSpriteAnimation(ALBUM_PHOTO_4, 19, 0);
            }
            
            break;

        case 3:

            if (albumBits & PHOTO_ANN_RABBIT) {
                dmaSprite(ALBUM_PHOTO_1, (u32)&_albumPhotosTextureSegmentRomStart, (u32)&_albumPhotosTextureSegmentRomEnd, (u32)&_albumPhotosAssetsIndexSegmentRomStart, (u32)&_albumPhotosAssetsIndexSegmentRomEnd, (u32)&_albumPhotosSpritesheetIndexSegmentRomStart, (u32)&_albumPhotosSpritesheetIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_1_TEXTURE_1, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_1_TEXTURE_2, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_PALETTE, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ALBUM_PHOTOS_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ALBUM_PHOTOS_SPRITESHEET_INDEX, 1, 0);
                setSpriteViewSpacePosition(ALBUM_PHOTO_1, -64.0f, 40.0f, 8.0f);
                setSpriteColor(ALBUM_PHOTO_1, 255, 255, 255, 255);
                setSpriteBlendMode(ALBUM_PHOTO_1, SPRITE_BLEND_ALPHA_MODULATED);
                setBilinearFiltering(ALBUM_PHOTO_1, TRUE);
                startSpriteAnimation(ALBUM_PHOTO_1, 20, 0);
            }
            
            if (albumBits & PHOTO_KAREN_KEIFU_FAIRIES) {
                dmaSprite(ALBUM_PHOTO_2, (u32)&_albumPhotosTextureSegmentRomStart, (u32)&_albumPhotosTextureSegmentRomEnd, (u32)&_albumPhotosAssetsIndexSegmentRomStart, (u32)&_albumPhotosAssetsIndexSegmentRomEnd, (u32)&_albumPhotosSpritesheetIndexSegmentRomStart, (u32)&_albumPhotosSpritesheetIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_2_TEXTURE_1, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_2_TEXTURE_2, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_PALETTE, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ALBUM_PHOTOS_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ALBUM_PHOTOS_SPRITESHEET_INDEX, 1, 0);
                setSpriteViewSpacePosition(ALBUM_PHOTO_2, -64.0f, -30.0f, 8.0f);
                setSpriteColor(ALBUM_PHOTO_2, 255, 255, 255, 255);
                setSpriteBlendMode(ALBUM_PHOTO_2, SPRITE_BLEND_ALPHA_MODULATED);
                setBilinearFiltering(ALBUM_PHOTO_2, TRUE);
                startSpriteAnimation(ALBUM_PHOTO_2, 21, 0);
            }
            
            if (albumBits & PHOTO_HOME_EXTENSIONS) {
                dmaSprite(ALBUM_PHOTO_3, (u32)&_albumPhotosTextureSegmentRomStart, (u32)&_albumPhotosTextureSegmentRomEnd, (u32)&_albumPhotosAssetsIndexSegmentRomStart, (u32)&_albumPhotosAssetsIndexSegmentRomEnd, (u32)&_albumPhotosSpritesheetIndexSegmentRomStart, (u32)&_albumPhotosSpritesheetIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_3_TEXTURE_1, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_3_TEXTURE_2, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_PALETTE, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ALBUM_PHOTOS_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ALBUM_PHOTOS_SPRITESHEET_INDEX, 1, 0);
                setSpriteViewSpacePosition(ALBUM_PHOTO_3, 64.0f, 40.0f, 8.0f);
                setSpriteColor(ALBUM_PHOTO_3, 255, 255, 255, 255);
                setSpriteBlendMode(ALBUM_PHOTO_3, SPRITE_BLEND_ALPHA_MODULATED);
                setBilinearFiltering(ALBUM_PHOTO_3, TRUE);
                startSpriteAnimation(ALBUM_PHOTO_3, 22, 0);
            }
            
            if (albumBits & PHOTO_PARTY) {
                dmaSprite(ALBUM_PHOTO_4, (u32)&_albumPhotosTextureSegmentRomStart, (u32)&_albumPhotosTextureSegmentRomEnd, (u32)&_albumPhotosAssetsIndexSegmentRomStart, (u32)&_albumPhotosAssetsIndexSegmentRomEnd, (u32)&_albumPhotosSpritesheetIndexSegmentRomStart, (u32)&_albumPhotosSpritesheetIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_4_TEXTURE_1, (u8*)OVERLAY_SCREEN_ALBUM_PHOTO_SLOT_4_TEXTURE_2, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_PALETTE, (u16*)OVERLAY_SCREEN_ALBUM_PHOTOS_ANIM_METADATA, (u8*)OVERLAY_SCREEN_ALBUM_PHOTOS_TEXTURE_TO_PALETTE_LOOKUP, (u32*)OVERLAY_SCREEN_ALBUM_PHOTOS_SPRITESHEET_INDEX, 1, 0);
                setSpriteViewSpacePosition(ALBUM_PHOTO_4, 64.0f, -30.0f, 8.0f);
                setSpriteColor(ALBUM_PHOTO_4, 255, 255, 255, 255);
                setSpriteBlendMode(ALBUM_PHOTO_4, SPRITE_BLEND_ALPHA_MODULATED);
                setBilinearFiltering(ALBUM_PHOTO_4, TRUE);
                startSpriteAnimation(ALBUM_PHOTO_4, 23, 0);
            }
            
            break;
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeInAlbumSprites);

void fadeInAlbumSprites(void) {

    fadeInClock();

    updateSpriteAlpha(ALBUM_BACKGROUND, 255, 24);
    
    updateSpriteAlpha(ALBUM_LABEL, 255, 24);
    updateSpriteAlpha(ALBUM_PHOTO_1, 255, 24);
    updateSpriteAlpha(ALBUM_PHOTO_2, 255, 24);
    updateSpriteAlpha(ALBUM_PHOTO_3, 255, 24);
    updateSpriteAlpha(ALBUM_PHOTO_4, 255, 24);

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeOutAlbumSprites);

void fadeOutAlbumSprites(void) {

    fadeOutClock();

    updateSpriteAlpha(ALBUM_BACKGROUND, 0, 24);
    updateSpriteAlpha(ALBUM_LABEL, 0, 24);
    updateSpriteAlpha(ALBUM_PHOTO_1, 0, 24);
    updateSpriteAlpha(ALBUM_PHOTO_2, 0, 24);
    updateSpriteAlpha(ALBUM_PHOTO_3, 0, 24);
    updateSpriteAlpha(ALBUM_PHOTO_4, 0, 24);

    deactivateNumberSprites(0);
    deactivateNumberSprites(1);

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", albumScreenCallback);

void albumScreenCallback(void) {

    bool set;
    u8 albumPhotoTextIndices[16] = { 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 45, 46 };
    
    set = FALSE;
    
    switch (overlayScreenTable.screenState) {

        case OVERLAY_STATE_LOAD:
            loadAlbumScreenSprites();
            overlayScreenTable.screenState = OVERLAY_STATE_FADE_IN;
            break;
        
        case OVERLAY_STATE_FADE_IN:
            if (checkSpriteRGBAUpdateFinished(ALBUM_LABEL)) {
                setSpriteViewSpacePosition(CURSOR_HAND, (f32)((overlayScreenTable.cursorColumn * 128) - 120), (f32)(40 - (overlayScreenTable.cursorRow * 80)), 32.0f);
                startSpriteAnimation(CURSOR_HAND, 3, 0);
                overlayScreenTable.screenState = OVERLAY_STATE_SELECT;
            }
            break;
        
        case OVERLAY_STATE_FADE_OUT:
            if (checkSpriteRGBAUpdateFinished(ALBUM_LABEL)) {
                closeOverlayScreen();
                overlayScreenTable.screenState = OVERLAY_STATE_EXIT;
            }
            break;
        
        case OVERLAY_STATE_EXIT:
            deactivateSprite(CHECKERBOARD_BACKGROUND);
            exitOverlayScreen();
            resumeGameplay();
            break;
        
        case OVERLAY_STATE_WAIT_FOR_MESSAGE:
            if (checkAnyMessageBoxTextFinished()) {
                overlayScreenTable.screenState = OVERLAY_STATE_SELECT;
            }
            break;

        case OVERLAY_STATE_SELECT:

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_WEST)) {
                
                if (!set) {
                    
                    if (overlayScreenTable.cursorColumn) {
                        overlayScreenTable.cursorColumn--;
                        playSfx(MOVE_CURSOR_SFX);
                    } else if (overlayScreenTable.pageNumber) {
                        overlayScreenTable.pageNumber--;
                        loadAlbumPhotos();
                        overlayScreenTable.cursorColumn = 1;
                        playSfx(MOVE_CURSOR_SFX);
                    
                    }
                    
                    setSpriteViewSpacePosition(CURSOR_HAND, (f32)((overlayScreenTable.cursorColumn * 128) - 120), (f32)(40 - (overlayScreenTable.cursorRow * 80)), 32.0f);

                    set = TRUE;
                    
                }
                
            }

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_EAST)) {
                
                if (!set) {
                
                    if (overlayScreenTable.cursorColumn != 1) {
                        overlayScreenTable.cursorColumn++;
                        playSfx(MOVE_CURSOR_SFX);
                    } else if (overlayScreenTable.pageNumber != 3) {
                        overlayScreenTable.pageNumber++;
                        loadAlbumPhotos();
                        overlayScreenTable.cursorColumn = 0;
                        playSfx(MOVE_CURSOR_SFX);
                    }
                    
                    setSpriteViewSpacePosition(CURSOR_HAND, (f32)((overlayScreenTable.cursorColumn * 128) - 120), (f32)(40 - (overlayScreenTable.cursorRow * 80)), 32.0f);

                    set = TRUE;
                    
                }
            
            }

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                
                if (!set) {
                    
                    if (overlayScreenTable.cursorRow) {
                        overlayScreenTable.cursorRow--;
                        playSfx(MOVE_CURSOR_SFX);
                    }
                    
                    setSpriteViewSpacePosition(CURSOR_HAND, (f32)((overlayScreenTable.cursorColumn * 128) - 120), (f32)(40 - (overlayScreenTable.cursorRow * 80)), 32.0f);

                    set = TRUE;
                
                }
                
            }

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                
                if (!set) {
                
                    if (overlayScreenTable.cursorRow != 1) {
                        overlayScreenTable.cursorRow++;
                        playSfx(MOVE_CURSOR_SFX);
                    }
                    
                    setSpriteViewSpacePosition(CURSOR_HAND, (f32)((overlayScreenTable.cursorColumn * 128) - 120), (f32)(40 - (overlayScreenTable.cursorRow * 80)), 32.0f);

                    set = TRUE;
                
                }
            
            }

            if ((checkButtonPressed(CONTROLLER_1, BUTTON_A))) {

                if (!set) {

                    // TODO: probably can refactor this
                    if (albumBits & (1 << ((overlayScreenTable.cursorColumn * 2) + overlayScreenTable.cursorRow + (overlayScreenTable.pageNumber * 4)))) {
                        
                        setMessageBoxViewSpacePosition(MAIN_MESSAGE_BOX_INDEX, 0.0f, -64.0f, 352.0f);
                        setMessageBoxSpriteIndices(MAIN_MESSAGE_BOX_INDEX, 1, 0, 0);
                        setMessageBoxLineAndRowSizes(MAIN_MESSAGE_BOX_INDEX, 16, 3);
                        setMessageBoxInterpolationWithFlags(MAIN_MESSAGE_BOX_INDEX, -4, TEXT_RENDER_MODE_INSTANT);
    
                        // TODO: probably can refactor this
                        initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, DIARY_TEXT_INDEX, albumPhotoTextIndices[overlayScreenTable.pageNumber * 4 + ((overlayScreenTable.cursorColumn * 2) + overlayScreenTable.cursorRow)], 0);
                        
                        controllers[CONTROLLER_1].buttonPressed = 0;
                        overlayScreenTable.screenState = OVERLAY_STATE_WAIT_FOR_MESSAGE;
                        
                        playSfx(SELECT_1_SFX);
                        
                    }
                    
                    set = TRUE;

                }
            
            }

            if (overlayScreenTable.pageNumber) {
                showLeftArrow(-128.0f, 8.0f);
            } else {
                hideLeftArrow();
            }
                
            if (overlayScreenTable.pageNumber != 3) {
                showRightArrow(128.0f, 8.0f);
            } else {
                hideRightArrow();
            }
            
            break;
    
    }
    
    if (overlayScreenTable.screenState >= OVERLAY_STATE_SELECT && checkButtonPressed(CONTROLLER_1, BUTTON_B) && !set) {
        hideRightArrow();
        hideLeftArrow();
        resetAnimationState(CURSOR_HAND);
        fadeOutClock();
        updateSpriteAlpha(ALBUM_BACKGROUND, 0, 24);
        updateSpriteAlpha(ALBUM_LABEL, 0, 24);
        updateSpriteAlpha(ALBUM_PHOTO_1, 0, 24);
        updateSpriteAlpha(ALBUM_PHOTO_2, 0, 24);
        updateSpriteAlpha(ALBUM_PHOTO_3, 0, 24);
        updateSpriteAlpha(ALBUM_PHOTO_4, 0, 24);
        deactivateNumberSprites(0);
        deactivateNumberSprites(1);
        overlayScreenTable.screenState = OVERLAY_STATE_FADE_OUT;
        playSfx(CLOSE_SFX);
    }
    
}

/* end of album functions */


// misc. recipe helpers

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", addRecipe);

void addRecipe(u16 bitIndex) {
    u32 temp = bitIndex;
    recipesBits[temp >> 5] |= 1 << (temp & 0x1F);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", removeRecipe);

void removeRecipe(u16 bitIndex) {
    u32 temp = bitIndex;
    recipesBits[temp >> 5] &= ~(1 << (temp & 0x1F));
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", checkRecipe);

u32 checkRecipe(u16 bitIndex) {
    u32 temp = bitIndex;
    return recipesBits[temp >> 5] & (1 << (temp & 0x1F));
}


/* shared gold arrow functions */

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadNavigationArrows);

void loadNavigationArrows(void) {

    dmaSprite(DOWN_ARROW, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(DOWN_ARROW, 0.0f, 0.0f, 0.0f);
    setSpriteScale(DOWN_ARROW, 1.0f, 1.0f, 1.0f);
    setSpriteRotation(DOWN_ARROW, 0.0f, 0.0f, 0.0f);
    setBilinearFiltering(DOWN_ARROW, TRUE);
    setSpriteColor(DOWN_ARROW, 255, 255, 255, 255);
    setSpriteAnchorAlignment(DOWN_ARROW, SPRITE_ANCHOR_CENTER, SPRITE_ANCHOR_CENTER);;
    setSpriteBlendMode(DOWN_ARROW, SPRITE_BLEND_ALPHA_DECAL);
    
    dmaSprite(UP_ARROW, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(UP_ARROW, 0.0f, 0.0f, 0.0f);
    setSpriteScale(UP_ARROW, 1.0f, 1.0f, 1.0f);
    setSpriteRotation(UP_ARROW, 0.0f, 0.0f, 0.0f);
    setBilinearFiltering(UP_ARROW, TRUE);
    setSpriteColor(UP_ARROW, 255, 255, 255, 255);
    setSpriteAnchorAlignment(UP_ARROW, SPRITE_ANCHOR_CENTER, SPRITE_ANCHOR_CENTER);;
    setSpriteBlendMode(UP_ARROW, SPRITE_BLEND_ALPHA_DECAL);
    
    dmaSprite(RIGHT_ARROW, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(RIGHT_ARROW, 0.0f, 0.0f, 0.0f);
    setSpriteScale(RIGHT_ARROW, 1.0f, 1.0f, 1.0f);
    setSpriteRotation(RIGHT_ARROW, 0.0f, 0.0f, 0.0f);
    setBilinearFiltering(RIGHT_ARROW, TRUE);
    setSpriteColor(RIGHT_ARROW, 255, 255, 255, 255);
    setSpriteAnchorAlignment(RIGHT_ARROW, SPRITE_ANCHOR_CENTER, SPRITE_ANCHOR_CENTER);;
    setSpriteBlendMode(RIGHT_ARROW, SPRITE_BLEND_ALPHA_DECAL);
    
    dmaSprite(LEFT_ARROW, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(LEFT_ARROW, 0.0f, 0.0f, 0.0f);
    setSpriteScale(LEFT_ARROW, 1.0f, 1.0f, 1.0f);
    setSpriteRotation(LEFT_ARROW, 0.0f, 0.0f, 0.0f);
    setBilinearFiltering(LEFT_ARROW, TRUE);
    setSpriteColor(LEFT_ARROW, 255, 255, 255, 255);
    setSpriteAnchorAlignment(LEFT_ARROW, SPRITE_ANCHOR_CENTER, SPRITE_ANCHOR_CENTER);;
    setSpriteBlendMode(LEFT_ARROW, SPRITE_BLEND_ALPHA_DECAL);

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", showDownArrow);

void showDownArrow(f32 x, f32 y) {
    startSpriteAnimation(DOWN_ARROW, 11, SPRITE_ANIMATION_MODE_LOOP);
    setSpriteViewSpacePosition(DOWN_ARROW, x, y, 32.0f);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", showUpArrow);

void showUpArrow(f32 x, f32 y) {
    startSpriteAnimation(UP_ARROW, 10, SPRITE_ANIMATION_MODE_LOOP);
    setSpriteViewSpacePosition(UP_ARROW, x, y, 32.0f);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", showLeftArrow);

void showLeftArrow(f32 x, f32 y) {
    startSpriteAnimation(LEFT_ARROW, 1, SPRITE_ANIMATION_MODE_LOOP);
    setSpriteViewSpacePosition(LEFT_ARROW, x, y, 32.0f);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", showRightArrow);

void showRightArrow(f32 x, f32 y) {
    startSpriteAnimation(RIGHT_ARROW, 12, SPRITE_ANIMATION_MODE_LOOP);
    setSpriteViewSpacePosition(RIGHT_ARROW, x, y, 32.0f);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", hideDownArrow);

void hideDownArrow(void) {
    resetAnimationState(DOWN_ARROW);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", hideUpArrow);

void hideUpArrow(void) {
    resetAnimationState(UP_ARROW);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", hideLeftArrow);

void hideLeftArrow(void) {
    resetAnimationState(LEFT_ARROW);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", hideRightArrow);

void hideRightArrow(void) {
    resetAnimationState(RIGHT_ARROW);
}


// up and down arrows

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadDialogueArrowSprites);

void loadDialogueArrowSprites(void) {
    
    dmaSprite(UP_ARROW_1, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(UP_ARROW_1, 0.0f, 0.0f, 0.0f);
    setSpriteScale(UP_ARROW_1, 1.0f, 1.0f, 1.0f);
    setSpriteRotation(UP_ARROW_1, 0.0f, 0.0f, 0.0f);
    setBilinearFiltering(UP_ARROW_1, TRUE);
    setSpriteColor(UP_ARROW_1, 255, 255, 255, 255);
    setSpriteAnchorAlignment(UP_ARROW_1, SPRITE_ANCHOR_CENTER, SPRITE_ANCHOR_CENTER);;
    setSpriteBlendMode(UP_ARROW_1, SPRITE_BLEND_ALPHA_DECAL);

    dmaSprite(DOWN_ARROW_1, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(DOWN_ARROW_1, 0.0f, 0.0f, 0.0f);
    setSpriteScale(DOWN_ARROW_1, 1.0f, 1.0f, 1.0f);
    setSpriteRotation(DOWN_ARROW_1, 0.0f, 0.0f, 0.0f);
    setBilinearFiltering(DOWN_ARROW_1, TRUE);
    setSpriteColor(DOWN_ARROW_1, 255, 255, 255, 255);
    setSpriteAnchorAlignment(DOWN_ARROW_1, SPRITE_ANCHOR_CENTER, SPRITE_ANCHOR_CENTER);;
    setSpriteBlendMode(DOWN_ARROW_1, SPRITE_BLEND_ALPHA_DECAL);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", showDialogueDownArrow);

void showDialogueDownArrow(f32 x, f32 y) {
    startSpriteAnimation(DOWN_ARROW_1, 11, SPRITE_ANIMATION_MODE_LOOP);
    setSpriteViewSpacePosition(DOWN_ARROW_1, x, y, 32.0f);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", showDialogueUpArrow);

void showDialogueUpArrow(f32 x, f32 y) {
    startSpriteAnimation(UP_ARROW_1, 10, SPRITE_ANIMATION_MODE_LOOP);
    setSpriteViewSpacePosition(UP_ARROW_1, x, y, 32.0f);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", hideDialogueDownArrow);

void hideDialogueDownArrow(void) {
    resetAnimationState(DOWN_ARROW_1);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", hideDialogueUpArrow);

void hideDialogueUpArrow(void) {
    resetAnimationState(UP_ARROW_1);
}

/* end of shared arrow functions */


/* shared helper */

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", setItemDescriptionVariable);

void setItemDescriptionVariable(u8 type, u8 itemOrToolIndex) {

    u16 textIndex;
    u32 index;
    u16* textIndices;
    
    switch (type) {
        case ITEM_DESCRIPTION_TOOL:
            index = itemOrToolIndex;
            textIndices = toolDescriptionTextIndices;
            break;
        case ITEM_DESCRIPTION_HELD_ITEM:
            index = itemOrToolIndex;
            textIndices = heldItemDescriptionTextIndices;
            break;
        case ITEM_DESCRIPTION_KEY_ITEM:
            index = itemOrToolIndex;
            textIndices = keyItemDescriptionTextIndices;
            break;
        // FIXME: seems fake
        default:
            goto skip;
    }

    textIndex = textIndices[index];

skip:
    switch (textIndex) {

        case 18:
            convertNumberToGameVariableString(17, strawberrySeedsQuantity, INLINE_TEXT);
            break;

        case 51:
            convertNumberToGameVariableString(17, wateringCanUses, INLINE_TEXT);
            break;        

        case 52:
            convertNumberToGameVariableString(17, turnipSeedsQuantity, INLINE_TEXT);
            break;
 
        case 53:
            convertNumberToGameVariableString(17, cabbageSeedsQuantity, INLINE_TEXT);
            break;
        
        case 54:
            convertNumberToGameVariableString(17, potatoSeedsQuantity, INLINE_TEXT);
            break;
        
        case 55:
            convertNumberToGameVariableString(17, tomatoSeedsQuantity, INLINE_TEXT);
            break;
        
        case 56:
            convertNumberToGameVariableString(17, cornSeedsQuantity, INLINE_TEXT);
            break;
        
        case 57:
            convertNumberToGameVariableString(17, eggplantSeedsQuantity, INLINE_TEXT);
            break;
        
        case 58:
            convertNumberToGameVariableString(17, moondropSeedsQuantity, INLINE_TEXT);
            break;
        
        case 59:
            convertNumberToGameVariableString(17, pinkCatMintSeedsQuantity, INLINE_TEXT);
            break;

        case 60:
            convertNumberToGameVariableString(17, blueMistSeedsQuantity, INLINE_TEXT);
            break;
        
        case 61:
            convertNumberToGameVariableString(17, grassSeedsQuantity, INLINE_TEXT);
            break;

        case 62:
            convertNumberToGameVariableString(17, chickenFeedQuantity, INLINE_TEXT);
            break;

        case 66:
            textIndex += gPlayer.bottleContents;
            break;

    }

    convertNumberToGameVariableString(31, medalBalance, INLINE_TEXT);
    convertNumberToGameVariableString(48, flowerShopPoints, INLINE_TEXT);
    convertNumberToGameVariableString(49, bakeryCardPoints, INLINE_TEXT);
    
    setMessageBoxViewSpacePosition(MAIN_MESSAGE_BOX_INDEX, 0, -64.0f, 352);
    setMessageBoxSpriteIndices(MAIN_MESSAGE_BOX_INDEX, 1, 0, 0);
    setMessageBoxLineAndRowSizes(MAIN_MESSAGE_BOX_INDEX, 16, 3);
    setMessageBoxInterpolationWithFlags(MAIN_MESSAGE_BOX_INDEX, -4, TEXT_RENDER_MODE_INSTANT);
    initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, DIARY_TEXT_INDEX, textIndex, 0);
    
    controllers[CONTROLLER_1].buttonPressed = 0;
    
}


/* pause screen map functions */

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadPauseScreenMapScreenCallback);

// main loop callback 30
// seems like load village map (cut from NA release) 
void loadPauseScreenMapScreenCallback(void) {
    
    dmaSprite(VILLAGE_MAP, (u32)&_villageMapScreenTextureSegmentRomStart, (u32)&_villageMapScreenTextureSegmentRomEnd, (u32)&_villageMapScreenAssetsIndexSegmentRomStart, (u32)&_villageMapScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_PAUSE_SCREEN_MAP_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PAUSE_SCREEN_MAP_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_PAUSE_SCREEN_MAP_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_PAUSE_SCREEN_MAP_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(VILLAGE_MAP, 0.0f, 0.0f, 0.0f);
    setSpriteScale(VILLAGE_MAP, 1.0f, 1.0f, 1.0f);
    setBilinearFiltering(VILLAGE_MAP, TRUE);
    setSpriteColor(VILLAGE_MAP, 0, 0, 0, 0);
    startSpriteAnimation(VILLAGE_MAP, 0, 0);
    
    dmaSprite(VILLAGE_MAP_LOCATION_MARKER, (u32)&_villageMapScreenTextureSegmentRomStart, (u32)&_villageMapScreenTextureSegmentRomEnd, (u32)&_villageMapScreenAssetsIndexSegmentRomStart, (u32)&_villageMapScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_PAUSE_SCREEN_MAP_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PAUSE_SCREEN_MAP_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_PAUSE_SCREEN_MAP_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_PAUSE_SCREEN_MAP_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteScale(VILLAGE_MAP_LOCATION_MARKER, 1.0f, 1.0f, 1.0f);
    setBilinearFiltering(VILLAGE_MAP_LOCATION_MARKER, TRUE);
    setSpriteColor(VILLAGE_MAP_LOCATION_MARKER, 0, 0, 0, 0);
    startSpriteAnimation(VILLAGE_MAP_LOCATION_MARKER, 1, SPRITE_ANIMATION_MODE_LOOP);
    
    switch (gBaseMapIndex) {
        
        case RANCH:
        case ANN_ROOM:
        case RANCH_BARN:
        case RANCH_STORE:
        case RANCH_HOUSE:
            setSpriteViewSpacePosition(VILLAGE_MAP_LOCATION_MARKER, 0.0f, -72.0f, 8.0f);
            break;

        case BEACH:
            setSpriteViewSpacePosition(VILLAGE_MAP_LOCATION_MARKER, 56.0f, -96.0f, 8.0f);
            break;

        case MOUNTAIN_1:
            setSpriteViewSpacePosition(VILLAGE_MAP_LOCATION_MARKER, 88.0f, 12.0f, 8.0f);
            break;

        case MOUNTAIN_2:
        case CARPENTER_HUT:
            setSpriteViewSpacePosition(VILLAGE_MAP_LOCATION_MARKER, 32.0f, 20.0f, 8.0f);
            break;
        
        case TOP_OF_MOUNTAIN_1:
            setSpriteViewSpacePosition(VILLAGE_MAP_LOCATION_MARKER, 104.0f, 48.0f, 8.0f);
            break;

        case MOON_MOUNTAIN:
        case DUMPLING_HOUSE:
            setSpriteViewSpacePosition(VILLAGE_MAP_LOCATION_MARKER, 104.0f, 84.0f, 8.0f);
            break;

        case POND:
            setSpriteViewSpacePosition(VILLAGE_MAP_LOCATION_MARKER, -16.0f, 36.0f, 8.0f);
            break;

        case ELLI_ROOM:
        case BAKERY:
        case VILLAGE_1:
        case POPURI_ROOM:
        case FLOWER_SHOP:
        case CHURCH:
        case SOUVENIR_SHOP:
        case RICK_STORE:
        case TAVERN:
        case EMPTY_MAP_2:
            setSpriteViewSpacePosition(VILLAGE_MAP_LOCATION_MARKER, -20.0f, -24.0f, 8.0f);
            break;

        case VILLAGE_2:
        case MIDWIFE_HOUSE:
        case LIBRARY:
        case MARIA_ROOM:
        case MAYOR_HOUSE:
        case POTION_SHOP_BEDROOM:
        case POTION_SHOP:
            setSpriteViewSpacePosition(VILLAGE_MAP_LOCATION_MARKER, -44.0f, -56.0f, 8.0f);
            break;

        case SQUARE:
            setSpriteViewSpacePosition(VILLAGE_MAP_LOCATION_MARKER, -72.0f, -16.0f, 8.0f);
            break;

        case RACE_TRACK:
            setSpriteViewSpacePosition(VILLAGE_MAP_LOCATION_MARKER, -124.0f, -24.0f, 8.0f);
            break;
        
        case HARVEST_SPRITE_CAVE:
        case CAVE:
        case MINE:
        case MINE_2:
            setSpriteViewSpacePosition(VILLAGE_MAP_LOCATION_MARKER, 56.0f, 32.0f, 8.0f);
            break;
                
        case KAREN_ROOM:
        case VINEYARD:
        case VINEYARD_HOUSE:
        case VINEYARD_CELLAR:
        case VINEYARD_CELLAR_BASEMENT:
            setSpriteViewSpacePosition(VILLAGE_MAP_LOCATION_MARKER, 16.0f, -4.0f, 8.0f);
            break;

        case ROAD:
            setSpriteViewSpacePosition(VILLAGE_MAP_LOCATION_MARKER, 24.0f, -44.0f, 8.0f);
            break;
        
        case FARM:
        case GREENHOUSE:
        case HOUSE:
        case BARN:
        case COOP:
        case KITCHEN:
        case BATHROOM:
            setSpriteViewSpacePosition(VILLAGE_MAP_LOCATION_MARKER, 64.0f, -56.0f, 8.0f);
            break;
        
    }
    
    overlayScreenTable.cellIndex = 0;
    overlayScreenTable.previousCellIndex = 0;
    overlayScreenTable.pageNumber = 0;
    overlayScreenTable.selectedCellIndex = NO_CELL_SELECTED;
    overlayScreenTable.screenState = VILLAGE_MAP_START;
    overlayScreenTable.cursorColumn = 0;
    overlayScreenTable.cursorRow = 0;
    overlayScreenTable.calendarColumn = 0;
    overlayScreenTable.calendarRow = 0;
    
    setMainLoopCallbackFunctionIndex(PAUSE_SCREEN_MAP);

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", pauseScreenMapCallback);

void pauseScreenMapCallback(void) {    

    u8 set = 0;

    switch (overlayScreenTable.screenState) {
        
        case VILLAGE_MAP_START:
            updateSpriteRGBA(VILLAGE_MAP, 255, 255, 255, 255, 24);
            updateSpriteRGBA(VILLAGE_MAP_LOCATION_MARKER, 255, 255, 255, 255, 24);
            overlayScreenTable.screenState = VILLAGE_MAP_FADE_IN;
            break;
            
        case VILLAGE_MAP_FADE_IN:
            if (checkSpriteRGBAUpdateFinished(VILLAGE_MAP)) {
                overlayScreenTable.screenState = VILLAGE_MAP_DISPLAYED;
            }
            break;
            
        case VILLAGE_MAP_DISPLAYED:
            if ((checkButtonPressed(CONTROLLER_1, BUTTON_B)) && (set == 0)) {
                updateSpriteRGBA(VILLAGE_MAP, 0, 0, 0, 0, 24);
                updateSpriteRGBA(VILLAGE_MAP_LOCATION_MARKER, 0, 0, 0, 0, 24);
                overlayScreenTable.screenState = VILLAGE_MAP_FADE_OUT;
                playSfx(CLOSE_SFX);
            }
            break;
            
        case VILLAGE_MAP_FADE_OUT:
            if (checkSpriteRGBAUpdateFinished(VILLAGE_MAP)) {
                closeOverlayScreen();
                overlayScreenTable.screenState = VILLAGE_MAP_EXIT;
            }
            break;
            
        case VILLAGE_MAP_EXIT:
            initializePauseScreenBackground();
            break;

        }
    
}

/* end pause screen map functions */


/* horse/dog race functions */

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadRaceBettingScreenCallback);

void loadRaceBettingScreenCallback(void) {

    openOverlayScreen();
    
    if (checkDailyEventBit(HORSE_RACE)) {
        removeKeyItem(HORSE_RACE_TICKET);
    } else {
        removeKeyItem(DOG_RACE_TICKET);
    }

    dmaSprite(CHECKERBOARD_BACKGROUND, (u32)&_checkerboardBackgroundTextureSegmentRomStart, (u32)&_checkerboardBackgroundTextureSegmentRomEnd, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomStart, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_BACKGROUND_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_BACKGROUND_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(CHECKERBOARD_BACKGROUND, 0.0f, 0.0f, 0.0f);
    setSpriteScale(CHECKERBOARD_BACKGROUND, 2.0f, 2.0f, 1.0f);
    setBilinearFiltering(CHECKERBOARD_BACKGROUND, TRUE);
    setSpriteColor(CHECKERBOARD_BACKGROUND, 255, 255, 255, 255);
    startSpriteAnimation(CHECKERBOARD_BACKGROUND, 0, 0);
    
    overlayScreenTable.cellIndex = 0;
    overlayScreenTable.previousCellIndex = 0;
    overlayScreenTable.pageNumber = 0;
    overlayScreenTable.selectedCellIndex = NO_CELL_SELECTED;
    overlayScreenTable.screenState = OVERLAY_STATE_LOAD;
    
    gRacingContext.playerBets[gRacingContext.currentRaceIndex][0] = 0;
    gRacingContext.playerBets[gRacingContext.currentRaceIndex][1] = 0;
    gRacingContext.playerBets[gRacingContext.currentRaceIndex][2] = 0;
    gRacingContext.playerBets[gRacingContext.currentRaceIndex][3] = 0;
    gRacingContext.playerBets[gRacingContext.currentRaceIndex][4] = 0;
    gRacingContext.playerBets[gRacingContext.currentRaceIndex][5] = 0;

    setMainLoopCallbackFunctionIndex(RACE_BETTING);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadRaceBettingScreenSprites);

void loadRaceBettingScreenSprites(void) {
    
    raceBettingGold = gGold;

    setMoneySprites();
    
    dmaSprite(RACE_BETTING_BACKGROUND, (u32)&_photoSmallTextureSegmentRomStart, (u32)&_photoSmallTextureSegmentRomEnd, (u32)&_photoSmallAssetsIndexSegmentRomStart, (u32)&_photoSmallAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_SNAPSHOT_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_SNAPSHOT_PALETTE, (u16*)OVERLAY_SCREEN_SNAPSHOT_ANIM_METADATA, (u32*)OVERLAY_SCREEN_SNAPSHOT_TEXTURE_TO_PALETTE_LOOKUP, NULL, 0, FALSE);
    setSpriteViewSpacePosition(RACE_BETTING_BACKGROUND, 0.0f, 0.0f, 8.0f);
    setSpriteColor(RACE_BETTING_BACKGROUND, 255, 255, 255, 0);
    setSpriteBlendMode(RACE_BETTING_BACKGROUND, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(RACE_BETTING_BACKGROUND, TRUE);
    startSpriteAnimation(RACE_BETTING_BACKGROUND, 0, 0);

    dmaSprite(RACE_BETTING_TITLE, &_raceBettingUITextureSegmentRomStart, &_raceBettingUITextureSegmentRomEnd, &_raceBettingUIAssetsIndexSegmentRomStart, &_raceBettingUIAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(RACE_BETTING_TITLE, 0.0f, 0.0f, 8.0f);
    setSpriteColor(RACE_BETTING_TITLE, 255, 255, 255, 0);
    setSpriteBlendMode(RACE_BETTING_TITLE, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(RACE_BETTING_TITLE, TRUE);

    // check horse or dog race
    if (checkDailyEventBit(HORSE_RACE)) {
        startSpriteAnimation(RACE_BETTING_TITLE, 0, 0);
    } else {
        startSpriteAnimation(RACE_BETTING_TITLE, 0, 1);
    }
    
    dmaSprite(RACE_BETTING_RACER_LIST, &_raceBettingUITextureSegmentRomStart, &_raceBettingUITextureSegmentRomEnd, &_raceBettingUIAssetsIndexSegmentRomStart, &_raceBettingUIAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);

    setSpriteViewSpacePosition(RACE_BETTING_RACER_LIST, 0.0f, 0.0f, 8.0f);
    setSpriteColor(RACE_BETTING_RACER_LIST, 255, 255, 255, 0);
    setSpriteBlendMode(RACE_BETTING_RACER_LIST, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(RACE_BETTING_RACER_LIST, TRUE);
    startSpriteAnimation(RACE_BETTING_RACER_LIST, 1, 0);

    dmaSprite(RACE_BETTING_MEDAL_BALANCE_1, &_raceBettingUITextureSegmentRomStart, &_raceBettingUITextureSegmentRomEnd, &_raceBettingUIAssetsIndexSegmentRomStart, &_raceBettingUIAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(RACE_BETTING_MEDAL_BALANCE_1, 0.0f, 0.0f, 8.0f);
    setSpriteColor(RACE_BETTING_MEDAL_BALANCE_1, 255, 255, 255, 0);
    setSpriteBlendMode(RACE_BETTING_MEDAL_BALANCE_1, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(RACE_BETTING_MEDAL_BALANCE_1, TRUE);
    startSpriteAnimation(RACE_BETTING_MEDAL_BALANCE_1, 2, 0);
    
    dmaSprite(RACE_BETTING_ROW_1, &_raceBettingUITextureSegmentRomStart, &_raceBettingUITextureSegmentRomEnd, &_raceBettingUIAssetsIndexSegmentRomStart, &_raceBettingUIAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(RACE_BETTING_ROW_1, 0.0f, 0.0f, 8.0f);
    setSpriteColor(RACE_BETTING_ROW_1, 255, 255, 255, 0);
    setSpriteBlendMode(RACE_BETTING_ROW_1, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(RACE_BETTING_ROW_1, TRUE);
    startSpriteAnimation(RACE_BETTING_ROW_1, 1, 1);

    dmaSprite(RACE_BETTING_ROW_2, &_raceBettingUITextureSegmentRomStart, &_raceBettingUITextureSegmentRomEnd, &_raceBettingUIAssetsIndexSegmentRomStart, &_raceBettingUIAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(RACE_BETTING_ROW_2, 0.0f, -16.0f, 8.0f);
    setSpriteColor(RACE_BETTING_ROW_2, 255, 255, 255, 0);
    setSpriteBlendMode(RACE_BETTING_ROW_2, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(RACE_BETTING_ROW_2, TRUE);
    startSpriteAnimation(RACE_BETTING_ROW_2, 1, 1);
    
    dmaSprite(RACE_BETTING_ROW_3, &_raceBettingUITextureSegmentRomStart, &_raceBettingUITextureSegmentRomEnd, &_raceBettingUIAssetsIndexSegmentRomStart, &_raceBettingUIAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(RACE_BETTING_ROW_3, 0.0f, -32.0f, 8.0f);
    setSpriteColor(RACE_BETTING_ROW_3, 255, 255, 255, 0);
    setSpriteBlendMode(RACE_BETTING_ROW_3, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(RACE_BETTING_ROW_3, TRUE);
    startSpriteAnimation(RACE_BETTING_ROW_3, 1, 1);
    
    dmaSprite(RACE_BETTING_ROW_4, &_raceBettingUITextureSegmentRomStart, &_raceBettingUITextureSegmentRomEnd, &_raceBettingUIAssetsIndexSegmentRomStart, &_raceBettingUIAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(RACE_BETTING_ROW_4, 0.0f, -48.0f, 8.0f);
    setSpriteColor(RACE_BETTING_ROW_4, 255, 255, 255, 0);
    setSpriteBlendMode(RACE_BETTING_ROW_4, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(RACE_BETTING_ROW_4, TRUE);
    startSpriteAnimation(RACE_BETTING_ROW_4, 1, 1);
    
    dmaSprite(RACE_BETTING_ROW_5, &_raceBettingUITextureSegmentRomStart, &_raceBettingUITextureSegmentRomEnd, &_raceBettingUIAssetsIndexSegmentRomStart, &_raceBettingUIAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(RACE_BETTING_ROW_5, 0.0f, -64.0f, 8.0f);
    setSpriteColor(RACE_BETTING_ROW_5, 255, 255, 255, 0);
    setSpriteBlendMode(RACE_BETTING_ROW_5, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(RACE_BETTING_ROW_5, TRUE);
    startSpriteAnimation(RACE_BETTING_ROW_5, 1, 1);
    
    dmaSprite(RACE_BETTING_ROW_6, &_raceBettingUITextureSegmentRomStart, &_raceBettingUITextureSegmentRomEnd, &_raceBettingUIAssetsIndexSegmentRomStart, &_raceBettingUIAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(RACE_BETTING_ROW_6, 0.0f, -80.0f, 8.0f);
    setSpriteColor(RACE_BETTING_ROW_6, 255, 255, 255, 0);
    setSpriteBlendMode(RACE_BETTING_ROW_6, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(RACE_BETTING_ROW_6, TRUE);
    startSpriteAnimation(RACE_BETTING_ROW_6, 1, 1);
    
    dmaSprite(RACE_BETTING_MEDAL_BALANCE_2, &_raceBettingUITextureSegmentRomStart, &_raceBettingUITextureSegmentRomEnd, &_raceBettingUIAssetsIndexSegmentRomStart, &_raceBettingUIAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(RACE_BETTING_MEDAL_BALANCE_2, 0.0f, 0.0f, 8.0f);
    setSpriteColor(RACE_BETTING_MEDAL_BALANCE_2, 255, 255, 255, 0);
    setSpriteBlendMode(RACE_BETTING_MEDAL_BALANCE_2, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(RACE_BETTING_MEDAL_BALANCE_2, TRUE);
    startSpriteAnimation(RACE_BETTING_MEDAL_BALANCE_2, 2, 1);

    dmaSprite(RACE_BETTING_OK_BUTTON, &_dialogueButtonIconsTextureSegmentRomStart, &_dialogueButtonIconsTextureSegmentRomEnd, &_dialogueButtonIconsAssetsIndexSegmentRomStart, &_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(RACE_BETTING_OK_BUTTON, 0.0f, 0.0f, 32.0f);
    setSpriteColor(RACE_BETTING_OK_BUTTON, 255, 255, 255, 0);
    setSpriteBlendMode(RACE_BETTING_OK_BUTTON, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(RACE_BETTING_OK_BUTTON, TRUE);
    startSpriteAnimation(RACE_BETTING_OK_BUTTON, 2, 0);

    dmaSprite(CURSOR_HAND, &_dialogueButtonIconsTextureSegmentRomStart, &_dialogueButtonIconsTextureSegmentRomEnd, &_dialogueButtonIconsAssetsIndexSegmentRomStart, &_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setBilinearFiltering(CURSOR_HAND, TRUE);
    setSpriteColor(CURSOR_HAND, 255, 255, 255, 255);
    
    setNumberSprites(2, 151, &_moneyTextureSegmentRomStart, &_moneyTextureSegmentRomEnd, &_moneyAssetsIndexSegmentRomStart, &_moneyAssetsIndexSegmentRomEnd, (u8*)GOLD_UI_TEXTURE_BUFFER, (u16*)GOLD_UI_PALETTE_BUFFER, (AnimationFrameMetadata*)GOLD_UI_ANIMATION_FRAME_METADATA_BUFFER, (u32*)GOLD_UI_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 1, 0, -98.0f, -153.0f, 256.0f, 10);
    dmaNumberSprites(2, medalBalance, 3, 3);
    setNumberSpritesRGBA(2, 255, 255, 255, 255);

    setNumberSprites(3, 155, &_moneyTextureSegmentRomStart, &_moneyTextureSegmentRomEnd, &_moneyAssetsIndexSegmentRomStart, &_moneyAssetsIndexSegmentRomEnd, (u8*)GOLD_UI_TEXTURE_BUFFER, (u16*)GOLD_UI_PALETTE_BUFFER, (AnimationFrameMetadata*)GOLD_UI_ANIMATION_FRAME_METADATA_BUFFER, (u32*)GOLD_UI_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 1, 0, -48.0f, -48.0f, 256.0f, 10);
    
    dmaNumberSprites(3, gRacingContext.playerBets[gRacingContext.currentRaceIndex][0], 1, 3);
    setNumberSpritesRGBA(3, 255, 255, 255, 255);

    setNumberSprites(4, 157, &_moneyTextureSegmentRomStart, &_moneyTextureSegmentRomEnd, &_moneyAssetsIndexSegmentRomStart, &_moneyAssetsIndexSegmentRomEnd, (u8*)GOLD_UI_TEXTURE_BUFFER, (u16*)GOLD_UI_PALETTE_BUFFER, (AnimationFrameMetadata*)GOLD_UI_ANIMATION_FRAME_METADATA_BUFFER, (u32*)GOLD_UI_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 1, 0, -48.0f, -64.0f, 256.0f, 10);
    
    dmaNumberSprites(4, gRacingContext.playerBets[gRacingContext.currentRaceIndex][1], 1, 3);
    setNumberSpritesRGBA(4, 255, 255, 255, 255);
    
    setNumberSprites(5, 159, &_moneyTextureSegmentRomStart, &_moneyTextureSegmentRomEnd, &_moneyAssetsIndexSegmentRomStart, &_moneyAssetsIndexSegmentRomEnd, (u8*)GOLD_UI_TEXTURE_BUFFER, (u16*)GOLD_UI_PALETTE_BUFFER, (AnimationFrameMetadata*)GOLD_UI_ANIMATION_FRAME_METADATA_BUFFER, (u32*)GOLD_UI_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 1, 0, -48.0f, -80.0f, 256.0f, 10);
    
    dmaNumberSprites(5, gRacingContext.playerBets[gRacingContext.currentRaceIndex][2], 1, 3);
    setNumberSpritesRGBA(5, 255, 255, 255, 255);
    
    setNumberSprites(6, 161, &_moneyTextureSegmentRomStart, &_moneyTextureSegmentRomEnd, &_moneyAssetsIndexSegmentRomStart, &_moneyAssetsIndexSegmentRomEnd, (u8*)GOLD_UI_TEXTURE_BUFFER, (u16*)GOLD_UI_PALETTE_BUFFER, (AnimationFrameMetadata*)GOLD_UI_ANIMATION_FRAME_METADATA_BUFFER, (u32*)GOLD_UI_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 1, 0, -48.0f, -96.0f, 256.0f, 10);
    
    dmaNumberSprites(6, gRacingContext.playerBets[gRacingContext.currentRaceIndex][3], 1, 3);
    setNumberSpritesRGBA(6, 255, 255, 255, 255);
    
    setNumberSprites(7, 163, &_moneyTextureSegmentRomStart, &_moneyTextureSegmentRomEnd, &_moneyAssetsIndexSegmentRomStart, &_moneyAssetsIndexSegmentRomEnd, (u8*)GOLD_UI_TEXTURE_BUFFER, (u16*)GOLD_UI_PALETTE_BUFFER, (AnimationFrameMetadata*)GOLD_UI_ANIMATION_FRAME_METADATA_BUFFER, (u32*)GOLD_UI_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 1, 0, -48.0f, -112.0f, 256.0f, 10);
    
    dmaNumberSprites(7, gRacingContext.playerBets[gRacingContext.currentRaceIndex][4], 1, 3);
    setNumberSpritesRGBA(7, 255, 255, 255, 255);
    
    setNumberSprites(8, 165, &_moneyTextureSegmentRomStart, &_moneyTextureSegmentRomEnd, &_moneyAssetsIndexSegmentRomStart, &_moneyAssetsIndexSegmentRomEnd, (u8*)GOLD_UI_TEXTURE_BUFFER, (u16*)GOLD_UI_PALETTE_BUFFER, (AnimationFrameMetadata*)GOLD_UI_ANIMATION_FRAME_METADATA_BUFFER, (u32*)GOLD_UI_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 1, 0, -48.0f, -128.0f, 256.0f, 10);
    
    dmaNumberSprites(8, gRacingContext.playerBets[gRacingContext.currentRaceIndex][5], 1, 3);
    setNumberSpritesRGBA(8, 255, 255, 255, 255);

    setNumberSprites(9, 167, &_raceBettingUITextureSegmentRomStart, &_raceBettingUITextureSegmentRomEnd, &_raceBettingUIAssetsIndexSegmentRomStart, &_raceBettingUIAssetsIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 6, 0, 14.0f, 34.0f, 256.0f, 8);
    
    dmaNumberSprites(9, gRacingContext.displayOdds[0], 2, 3);
    setNumberSpritesRGBA(9, 255, 255, 255, 255);
    
    setNumberSprites(10, 170, &_raceBettingUITextureSegmentRomStart, &_raceBettingUITextureSegmentRomEnd, &_raceBettingUIAssetsIndexSegmentRomStart, &_raceBettingUIAssetsIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 6, 0, 14.0f, 18.0f, 256.0f, 8);
    
    dmaNumberSprites(10, gRacingContext.displayOdds[1], 2, 3);
    setNumberSpritesRGBA(10, 255, 255, 255, 255);
    
    setNumberSprites(11, 173, &_raceBettingUITextureSegmentRomStart, &_raceBettingUITextureSegmentRomEnd, &_raceBettingUIAssetsIndexSegmentRomStart, &_raceBettingUIAssetsIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 6, 0, 14.0f, 2.0f, 256.0f, 8);
    
    dmaNumberSprites(11, gRacingContext.displayOdds[2], 2, 3);
    setNumberSpritesRGBA(11, 255, 255, 255, 255);
    
    setNumberSprites(12, 176, &_raceBettingUITextureSegmentRomStart, &_raceBettingUITextureSegmentRomEnd, &_raceBettingUIAssetsIndexSegmentRomStart, &_raceBettingUIAssetsIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 6, 0, 14.0f, -14.0f, 256.0f, 8);
    
    dmaNumberSprites(12, gRacingContext.displayOdds[3], 2, 3);
    setNumberSpritesRGBA(12, 255, 255, 255, 255);
    
    setNumberSprites(13, 179, &_raceBettingUITextureSegmentRomStart, &_raceBettingUITextureSegmentRomEnd, &_raceBettingUIAssetsIndexSegmentRomStart, &_raceBettingUIAssetsIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 6, 0, 14.0f, -30.0f, 256.0f, 8);
    
    dmaNumberSprites(13, gRacingContext.displayOdds[4], 2, 3);
    setNumberSpritesRGBA(13, 255, 255, 255, 255);
    
    setNumberSprites(14, 182, &_raceBettingUITextureSegmentRomStart, &_raceBettingUITextureSegmentRomEnd, &_raceBettingUIAssetsIndexSegmentRomStart, &_raceBettingUIAssetsIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 6, 0, 14.0f, -46.0f, 256.0f, 8);
    
    dmaNumberSprites(14, gRacingContext.displayOdds[5], 2, 3);
    setNumberSpritesRGBA(14, 255, 255, 255, 255);
    
    initializeRaceBettingMessageBoxes();
    fadeInRaceBettingSprites();

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", initializeRaceBettingMessageBoxes);

void initializeRaceBettingMessageBoxes(void) {
    
    setGameVariableString(42, gRacingContext.racerNames[0], 6);
    setGameVariableString(43, gRacingContext.racerNames[1], 6);
    setGameVariableString(44, gRacingContext.racerNames[2], 6);
    setGameVariableString(45, gRacingContext.racerNames[3], 6);
    setGameVariableString(46, gRacingContext.racerNames[4], 6);
    setGameVariableString(47, gRacingContext.racerNames[5], 6);
    
    initializeEmptyMessageBox(0, (u8*)MESSAGE_BOX_1_TEXT_BUFFER);
    setMessageBoxViewSpacePosition(0, -22.0f, 24.0f, 0);
    setMessageBoxLineAndRowSizes(0, 10, 2);
    setMessageBoxSpacing(0, 0, 2);
    setMessageBoxFont(0, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
    setMessageBoxInterpolationWithFlags(0, -4, TEXT_RENDER_MODE_INSTANT);
    setMessageBoxSpriteIndices(0, MESSAGE_BOX_NO_SPRITE, 0, 0);
    setMessageBoxButtonMask(0, BUTTON_A);
    setMessageBoxScrollSpeed(0, 1);
    initializeMessageBox(0, TEXT_1_TEXT_INDEX, 18, MESSAGE_BOX_MODE_NO_INPUT);
    setMessageBoxRGBA(0, 255, 255, 255, 255);
    
    initializeEmptyMessageBox(1, (u8*)MESSAGE_BOX_2_TEXT_BUFFER);
    setMessageBoxViewSpacePosition(1, -22.0f, 8.0f, 0);
    setMessageBoxLineAndRowSizes(1, 10, 2);
    setMessageBoxSpacing(1, 0, 2);
    setMessageBoxFont(1, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
    setMessageBoxInterpolationWithFlags(1, -4, TEXT_RENDER_MODE_INSTANT);
    setMessageBoxSpriteIndices(1, MESSAGE_BOX_NO_SPRITE, 0, 0);
    setMessageBoxButtonMask(1, BUTTON_A);
    setMessageBoxScrollSpeed(1, 1);
    initializeMessageBox(1, TEXT_1_TEXT_INDEX, 19, MESSAGE_BOX_MODE_NO_INPUT);
    setMessageBoxRGBA(1, 255, 255, 255, 255);
    
    initializeEmptyMessageBox(2, (u8*)MESSAGE_BOX_3_TEXT_BUFFER);
    setMessageBoxViewSpacePosition(2, -22.0f, -8.0f, 0);
    setMessageBoxLineAndRowSizes(2, 10, 2);
    setMessageBoxSpacing(2, 0, 2);
    setMessageBoxFont(2, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
    setMessageBoxInterpolationWithFlags(2, -4, TEXT_RENDER_MODE_INSTANT);
    setMessageBoxSpriteIndices(2, MESSAGE_BOX_NO_SPRITE, 0, 0);
    setMessageBoxButtonMask(2, BUTTON_A);
    setMessageBoxScrollSpeed(2, 1);
    initializeMessageBox(2, TEXT_1_TEXT_INDEX, 20, MESSAGE_BOX_MODE_NO_INPUT);
    setMessageBoxRGBA(2, 255, 255, 255, 255);
    
    initializeEmptyMessageBox(3, (u8*)MESSAGE_BOX_4_TEXT_BUFFER);
    setMessageBoxViewSpacePosition(3, -22.0f, -24.0f, 0);
    setMessageBoxLineAndRowSizes(3, 10, 2);
    setMessageBoxSpacing(3, 0, 2);
    setMessageBoxFont(3, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
    setMessageBoxInterpolationWithFlags(3, -4, TEXT_RENDER_MODE_INSTANT);
    setMessageBoxSpriteIndices(3, MESSAGE_BOX_NO_SPRITE, 0, 0);
    setMessageBoxButtonMask(3, BUTTON_A);
    setMessageBoxScrollSpeed(3, 1);
    initializeMessageBox(3, TEXT_1_TEXT_INDEX, 21, MESSAGE_BOX_MODE_NO_INPUT);
    setMessageBoxRGBA(3, 255, 255, 255, 255);
    
    initializeEmptyMessageBox(4, (u8*)MESSAGE_BOX_5_TEXT_BUFFER);
    setMessageBoxViewSpacePosition(4, -22.0f, -40.0f, 0);
    setMessageBoxLineAndRowSizes(4, 10, 2);
    setMessageBoxSpacing(4, 0, 2);
    setMessageBoxFont(4, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
    setMessageBoxInterpolationWithFlags(4, -4, TEXT_RENDER_MODE_INSTANT);
    setMessageBoxSpriteIndices(4, MESSAGE_BOX_NO_SPRITE, 0, 0);
    setMessageBoxButtonMask(4, BUTTON_A);
    setMessageBoxScrollSpeed(4, 1);
    initializeMessageBox(4, TEXT_1_TEXT_INDEX, 22, MESSAGE_BOX_MODE_NO_INPUT);
    setMessageBoxRGBA(4, 255, 255, 255, 255);
    
    initializeEmptyMessageBox(5, (u8*)MESSAGE_BOX_6_TEXT_BUFFER);
    setMessageBoxViewSpacePosition(5, -22.0f, -56.0f, 0);
    setMessageBoxLineAndRowSizes(5, 10, 2);
    setMessageBoxSpacing(5, 0, 2);
    setMessageBoxFont(5, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
    setMessageBoxInterpolationWithFlags(5, -4, TEXT_RENDER_MODE_INSTANT);
    setMessageBoxSpriteIndices(5, MESSAGE_BOX_NO_SPRITE, 0, 0);
    setMessageBoxButtonMask(5, BUTTON_A);
    setMessageBoxScrollSpeed(5, 1);
    initializeMessageBox(5, TEXT_1_TEXT_INDEX, 23, MESSAGE_BOX_MODE_NO_INPUT);
    setMessageBoxRGBA(5, 255, 255, 255, 255);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeInRaceBettingElements);

void fadeInRaceBettingSprites(void) {
    updateSpriteAlpha(MONEY_BACKGROUND, 255, 24);
    updateSpriteAlpha(RACE_BETTING_BACKGROUND, 255, 24);
    updateSpriteAlpha(RACE_BETTING_TITLE, 255, 24);
    updateSpriteAlpha(RACE_BETTING_RACER_LIST, 255, 24);
    updateSpriteAlpha(RACE_BETTING_MEDAL_BALANCE_1, 255, 24);
    updateSpriteAlpha(RACE_BETTING_MEDAL_BALANCE_2, 255, 24);
    updateSpriteAlpha(RACE_BETTING_OK_BUTTON, 255, 24);
    updateSpriteAlpha(RACE_BETTING_ROW_1, 255, 24);
    updateSpriteAlpha(RACE_BETTING_ROW_2, 255, 24);
    updateSpriteAlpha(RACE_BETTING_ROW_3, 255, 24);
    updateSpriteAlpha(RACE_BETTING_ROW_4, 255, 24);
    updateSpriteAlpha(RACE_BETTING_ROW_5, 255, 24);
    updateSpriteAlpha(RACE_BETTING_ROW_6, 255, 24);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeOutRaceBettingElements);

void fadeOutRaceBettingSprites(void) {

    updateSpriteAlpha(MONEY_BACKGROUND, 0, 24);
    updateSpriteAlpha(RACE_BETTING_BACKGROUND, 0, 24);
    updateSpriteAlpha(RACE_BETTING_TITLE, 0, 24);
    updateSpriteAlpha(RACE_BETTING_RACER_LIST, 0, 24);
    updateSpriteAlpha(RACE_BETTING_MEDAL_BALANCE_1, 0, 24);
    updateSpriteAlpha(RACE_BETTING_MEDAL_BALANCE_2, 0, 24);
    updateSpriteAlpha(RACE_BETTING_OK_BUTTON, 0, 24);
    updateSpriteAlpha(RACE_BETTING_ROW_1, 0, 24);
    updateSpriteAlpha(RACE_BETTING_ROW_2, 0, 24);
    updateSpriteAlpha(RACE_BETTING_ROW_3, 0, 24);
    updateSpriteAlpha(RACE_BETTING_ROW_4, 0, 24);
    updateSpriteAlpha(RACE_BETTING_ROW_5, 0, 24);
    updateSpriteAlpha(RACE_BETTING_ROW_6, 0, 24);

    deactivateMessageBox(0);
    deactivateMessageBox(1);
    deactivateMessageBox(2);
    deactivateMessageBox(3);
    deactivateMessageBox(4);
    deactivateMessageBox(5);

    deactivateNumberSprites(1);
    deactivateNumberSprites(2);
    deactivateNumberSprites(3);
    deactivateNumberSprites(4);
    deactivateNumberSprites(5);
    deactivateNumberSprites(6);
    deactivateNumberSprites(7);
    deactivateNumberSprites(8);
    deactivateNumberSprites(9);
    deactivateNumberSprites(10);
    deactivateNumberSprites(11);
    deactivateNumberSprites(12);
    deactivateNumberSprites(13);
    deactivateNumberSprites(14);

    initializeMainMessageBoxes();

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", raceBettingScreenCallback);

void raceBettingScreenCallback(void) {

    u8 temp = 0;
    bool set = FALSE;
    
    switch (overlayScreenTable.screenState) {
        
        case OVERLAY_STATE_LOAD:
            loadRaceBettingScreenSprites();
            overlayScreenTable.screenState = OVERLAY_STATE_FADE_IN;
            break;
        
        case OVERLAY_STATE_FADE_IN:
            if (checkSpriteRGBAUpdateFinished(RACE_BETTING_TITLE)) {
                setSpriteViewSpacePosition(CURSOR_HAND, -112.0f, (-(overlayScreenTable.cellIndex * 16) + 24), 32.0f);
                startSpriteAnimation(CURSOR_HAND, 3, 0);
                overlayScreenTable.screenState = RACE_BETTING_PICK_RACER;
            }
            
            break;
        
        case OVERLAY_STATE_FADE_OUT:
            if (checkSpriteRGBAUpdateFinished(RACE_BETTING_TITLE)) {
                closeOverlayScreen();
                overlayScreenTable.screenState = OVERLAY_STATE_EXIT;
            }
            break;
        
        case OVERLAY_STATE_EXIT:
            deactivateSprite(CHECKERBOARD_BACKGROUND);
            exitOverlayScreen();
            resumeGameplay();
            break;
        
        case RACE_BETTING_PICK_RACER:

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH) && !set) {
                
                if (overlayScreenTable.cellIndex) {
                    overlayScreenTable.cellIndex--;
                    playSfx(MOVE_CURSOR_SFX);
                    setSpriteViewSpacePosition(CURSOR_HAND, -112.0f, (f32)(-(overlayScreenTable.cellIndex * 16) + 24), 32.0f);
                } else {
                    overlayScreenTable.cellIndex = 0xFF;
                    overlayScreenTable.screenState = RACE_BETTING_OK;
                    playSfx(MOVE_CURSOR_SFX);
                    setSpriteViewSpacePosition(CURSOR_HAND, 96.0f, -96.0f, 32.0f);
                }
                
                set = TRUE;
                    
                
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH) && !set) {
                
                    if ((overlayScreenTable.cellIndex) != 5) {
                        overlayScreenTable.cellIndex++;
                        playSfx(MOVE_CURSOR_SFX);
                        setSpriteViewSpacePosition(CURSOR_HAND, -112.0f, (f32)(-(overlayScreenTable.cellIndex * 16) + 24), 32.0f);
                    } else {
                        overlayScreenTable.cellIndex = 0xFF;
                        overlayScreenTable.screenState = RACE_BETTING_OK;
                        playSfx(MOVE_CURSOR_SFX);
                        setSpriteViewSpacePosition(CURSOR_HAND, 96.0f, -96.0f, 32.0f);
                    }
                
                    set = TRUE;
                
            }
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A) && !set) {
                overlayScreenTable.screenState = RACE_BETTING_CHANGE_BET;
                setSpriteViewSpacePosition(CURSOR_HAND, 32.0f, (f32)(-(overlayScreenTable.cellIndex * 16) + 24), 32.0f);
                set = TRUE;
                playSfx(SELECT_1_SFX);
            }
            
            if ((checkButtonPressed(CONTROLLER_1, BUTTON_START)) && !set) {
                overlayScreenTable.cellIndex = 0xFF;
                overlayScreenTable.screenState = RACE_BETTING_OK;
                playSfx(MOVE_CURSOR_SFX);
                setSpriteViewSpacePosition(CURSOR_HAND, 96.0f, -96.0f, 32.0f);
            }
            
            break;

        case RACE_BETTING_CHANGE_BET:

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                
                if (!set) {
                    
                    if (adjustValue(raceBettingGold, RACE_BET_COST, gGold) == RACE_BET_COST) {
                        
                        if (gRacingContext.playerBets[gRacingContext.currentRaceIndex][overlayScreenTable.cellIndex]) {
                            raceBettingGold += adjustValue(raceBettingGold, RACE_BET_COST, gGold);
                            gRacingContext.playerBets[gRacingContext.currentRaceIndex][overlayScreenTable.cellIndex]--;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                        
                    }
                    
                    
                    setSpriteViewSpacePosition(CURSOR_HAND, 32.0f, (f32)(-(overlayScreenTable.cellIndex * 16) + 24), 32.0f);
                    
                    set = TRUE;
                    
                }
                
            }

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {

                if (!set) {

                    if (adjustValue(raceBettingGold, -RACE_BET_COST, gGold) == -RACE_BET_COST) {

                        if (gRacingContext.playerBets[gRacingContext.currentRaceIndex][overlayScreenTable.cellIndex] != MAX_RACE_BET) {
                            raceBettingGold += adjustValue(raceBettingGold, -RACE_BET_COST, gGold);
                            gRacingContext.playerBets[gRacingContext.currentRaceIndex][overlayScreenTable.cellIndex]++;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                    }
                    
                    
                    setSpriteViewSpacePosition(CURSOR_HAND, 32.0f, (f32)(-(overlayScreenTable.cellIndex * 16) + 24), 32.0f);
                    set = TRUE;
                        
                }
                    
            }

            if ((checkButtonPressed(CONTROLLER_1, BUTTON_B | BUTTON_A))) {

                if (!set) {
                    overlayScreenTable.screenState = RACE_BETTING_PICK_RACER;
                    setSpriteViewSpacePosition(CURSOR_HAND, -112.0f, (f32)(-(overlayScreenTable.cellIndex * 16) + 24), 32.0f);
                    set = TRUE;
                    playSfx(CLOSE_SFX);
                }
                
            }

            dmaNumberSprites(1, (u32)raceBettingGold, 5, 3);
            dmaNumberSprites(overlayScreenTable.cellIndex + 3, gRacingContext.playerBets[gRacingContext.currentRaceIndex][overlayScreenTable.cellIndex], 1, 3);
                
            break;

        case RACE_BETTING_OK:

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                
                if (!set) {
                    overlayScreenTable.cellIndex = 5;
                    playSfx(MOVE_CURSOR_SFX);
                    setSpriteViewSpacePosition(CURSOR_HAND, -112.0f, (f32)(-(overlayScreenTable.cellIndex * 16) + 24), 32.0f);
                    set = TRUE;
                    overlayScreenTable.screenState = RACE_BETTING_PICK_RACER;
                }
                
            }

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                
                if (!set) {
                    overlayScreenTable.cellIndex = 0;
                    playSfx(MOVE_CURSOR_SFX);
                    setSpriteViewSpacePosition(CURSOR_HAND, -112.0f, (f32)(-(overlayScreenTable.cellIndex * 16) + 24), 32.0f);
                    set = TRUE;
                    overlayScreenTable.screenState = RACE_BETTING_PICK_RACER;
                }
                
            }

            if ((checkButtonPressed(CONTROLLER_1, BUTTON_A))) {

                if (!set) {
                    
                    if (gRacingContext.playerBets[gRacingContext.currentRaceIndex][0] 
                        || gRacingContext.playerBets[gRacingContext.currentRaceIndex][1] 
                        || gRacingContext.playerBets[gRacingContext.currentRaceIndex][2] 
                        || gRacingContext.playerBets[gRacingContext.currentRaceIndex][3] 
                        || gRacingContext.playerBets[gRacingContext.currentRaceIndex][4] 
                        || gRacingContext.playerBets[gRacingContext.currentRaceIndex][5]) {
                        
                        gRacingContext.betPlacedFlags[gRacingContext.currentRaceIndex] = 0xFF;
                        gGold = raceBettingGold;
                        
                        if (checkDailyEventBit(HORSE_RACE)) {
                            acquireKeyItem(HORSE_RACE_TICKET);
                        } else {
                            acquireKeyItem(DOG_RACE_TICKET);
                        }
                        
                    }
                    
                    resetAnimationState(CURSOR_HAND);
                    set = TRUE;
                    
                    fadeOutRaceBettingSprites();
                    overlayScreenTable.screenState = OVERLAY_STATE_FADE_OUT;
                    
                    playSfx(SELECT_1_SFX);
                    
                }
            }

            break;
        
        }
    
    if (overlayScreenTable.screenState >= RACE_BETTING_PICK_RACER && checkButtonPressed(CONTROLLER_1, BUTTON_B) && !set) {
        resetAnimationState(CURSOR_HAND);
        fadeOutRaceBettingSprites();
        overlayScreenTable.screenState = OVERLAY_STATE_FADE_OUT;
        playSfx(CLOSE_SFX);
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", updateHorseRaceContext);

void updateHorseRaceContext(void) {

    u8 horseRaceRacerNames[19][6] = {
#ifdef _JP
        { 0x57, 0x77, 0x6B, 0x7E, 0xE1, 0x8C },
        { 0x62, 0x51, 0x54, 0xE1, 0xFF, 0xFF },
        { 0x60, 0x7D, 0x81, 0x7D, 0x5A, 0x51 },
        { 0x8F, 0x7A, 0x9B, 0x59, 0x77, 0xE1 },
        { 0x80, 0x77, 0x7D, 0x93, 0xE1, 0x5C },
        { 0x53, 0x68, 0x56, 0x88, 0x58, 0xFF },
        { 0x92, 0x9B, 0x5B, 0x9A, 0x7D, 0xFF },
        { 0x93, 0x57, 0x78, 0x5C, 0xFF, 0xFF },
        { 0x5F, 0x76, 0x8D, 0x7E, 0x65, 0xFF },
        { 0x5F, 0x5F, 0x6F, 0x51, 0x7B, 0x5B },
        { 0x52, 0x71, 0x9B, 0x5B, 0x99, 0xFF },
        { 0x71, 0x7A, 0x8B, 0x9D, 0xFF, 0xFF },
        { 0x5C, 0x5F, 0xE1, 0x59, 0x7D, 0x8F },
        { 0x72, 0x85, 0x57, 0x76, 0x8F, 0xFF },
        { 0x5B, 0x54, 0x55, 0x76, 0x54, 0xE1 },
        { 0x73, 0x5C, 0x6E, 0x7A, 0xE1, 0xFF },
        { 0x5A, 0x57, 0x76, 0x54, 0xE1, 0xFF },
        { 0x96, 0x73, 0x68, 0x57, 0x7A, 0x5C },
        { 0x54, 0x84, 0x98, 0x56, 0x7D, 0x80 },
#else
        { char_G, char_u, char_a, char_r, char_d, char_TERMINATOR },
        { char_T, char_e, char_i, char_o, char_h, char_TERMINATOR },
        { char_T, char_i, char_n, char_g, char_e, char_n },
        { char_B, char_r, char_o, char_c, char_c, char_o },
        { char_G, char_r, char_e, char_e, char_n, char_TERMINATOR },
        { char_E, char_n, char_o, char_k, char_i, char_TERMINATOR },
        { char_P, char_a, char_s, char_s, char_i, char_o },
        { char_P, char_i, char_k, char_l, char_s, char_TERMINATOR },
        { char_T, char_a, char_r, char_a, char_b, char_a },
        { char_T, char_a, char_t, char_a, char_m, char_i },
        { char_U, char_m, char_e, char_s, char_h, char_u },
        { char_M, char_e, char_l, char_o, char_d, char_y },
        { char_S, char_t, char_a, char_r, char_DOT, char_C },
        { char_M, char_o, char_z, char_z, char_TERMINATOR, char_TERMINATOR },
        { char_S, char_h, char_i, char_o, char_k, char_a },
        { char_Y, char_a, char_s, char_u, char_m, char_a },
        { char_S, char_a, char_k, char_u, char_r, char_a },
        { char_P, char_o, char_y, char_a, char_n, char_o },
        { char_O, char_j, char_a, char_k, char_i, char_TERMINATOR },
#endif
    };
    u8 temp;

    if (gHour < 24) {
        gRacingContext.currentRaceIndex = 3;
    }
    if (gHour < 16) {
        gRacingContext.currentRaceIndex = 2;
    }
    if (gHour < 13) {
        gRacingContext.currentRaceIndex = 1;
    }
    if (gHour < 10) {
        gRacingContext.currentRaceIndex = 0;
    }

    gRacingContext.racerNames[0][0] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][0]][0];
    gRacingContext.racerNames[0][1] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][0]][1];
    gRacingContext.racerNames[0][2] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][0]][2];
    gRacingContext.racerNames[0][3] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][0]][3];
    gRacingContext.racerNames[0][4] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][0]][4];
    gRacingContext.racerNames[0][5] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][0]][5];

    gRacingContext.racerNames[1][0] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][1]][0];
    gRacingContext.racerNames[1][1] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][1]][1];
    gRacingContext.racerNames[1][2] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][1]][2];
    gRacingContext.racerNames[1][3] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][1]][3];
    gRacingContext.racerNames[1][4] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][1]][4];
    gRacingContext.racerNames[1][5] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][1]][5];

    gRacingContext.racerNames[2][0] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][2]][0];
    gRacingContext.racerNames[2][1] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][2]][1];
    gRacingContext.racerNames[2][2] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][2]][2];
    gRacingContext.racerNames[2][3] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][2]][3];
    gRacingContext.racerNames[2][4] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][2]][4];
    gRacingContext.racerNames[2][5] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][2]][5];

    gRacingContext.racerNames[3][0] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][3]][0];
    gRacingContext.racerNames[3][1] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][3]][1];
    gRacingContext.racerNames[3][2] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][3]][2];
    gRacingContext.racerNames[3][3] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][3]][3];
    gRacingContext.racerNames[3][4] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][3]][4];
    gRacingContext.racerNames[3][5] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][3]][5];

    gRacingContext.racerNames[4][0] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][4]][0];
    gRacingContext.racerNames[4][1] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][4]][1];
    gRacingContext.racerNames[4][2] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][4]][2];
    gRacingContext.racerNames[4][3] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][4]][3];
    gRacingContext.racerNames[4][4] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][4]][4];
    gRacingContext.racerNames[4][5] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][4]][5];

    gRacingContext.racerNames[5][0] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][5]][0];
    gRacingContext.racerNames[5][1] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][5]][1];
    gRacingContext.racerNames[5][2] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][5]][2];
    gRacingContext.racerNames[5][3] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][5]][3];
    gRacingContext.racerNames[5][4] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][5]][4];
    gRacingContext.racerNames[5][5] = horseRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][5]][5];

    gRacingContext.displayOdds[0] = gRacingContext.racerOdds[gRacingContext.currentRaceIndex][0];
    gRacingContext.displayOdds[1] = gRacingContext.racerOdds[gRacingContext.currentRaceIndex][1];
    gRacingContext.displayOdds[2] = gRacingContext.racerOdds[gRacingContext.currentRaceIndex][2];
    gRacingContext.displayOdds[3] = gRacingContext.racerOdds[gRacingContext.currentRaceIndex][3];
    gRacingContext.displayOdds[4] = gRacingContext.racerOdds[gRacingContext.currentRaceIndex][4];
    gRacingContext.displayOdds[5] = gRacingContext.racerOdds[gRacingContext.currentRaceIndex][5];

    if (gRacingContext.playerRaceNumber == gRacingContext.currentRaceIndex) {
        
        gRacingContext.racerNames[2][0] = horseInfo.name[0];
        gRacingContext.racerNames[2][1] = horseInfo.name[1];
        gRacingContext.racerNames[2][2] = horseInfo.name[2];
        gRacingContext.racerNames[2][3] = horseInfo.name[3];
        gRacingContext.racerNames[2][4] = horseInfo.name[4];
        gRacingContext.racerNames[2][5] = horseInfo.name[5];

        raceStateFlags |= RACE_STATE_PLAYER_IN_RACE;

    } else {
        raceStateFlags &= ~RACE_STATE_PLAYER_IN_RACE;
    }

    if (gRacingContext.rivalEntryRaceIndex == gRacingContext.currentRaceIndex) {
        raceStateFlags |= RACE_STATE_RIVAL_IN_RACE;
    } else {
        raceStateFlags &= ~RACE_STATE_RIVAL_IN_RACE;
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", updateDogRaceContext);

void updateDogRaceContext(void) {

    u8 dogRaceRacerNames[19][6] = {
#ifdef _JP
        { 0x5F, 0x7A, 0xFF, 0xFF, 0xFF, 0xFF },
        { 0x7B, 0x7D, 0x88, 0x6B, 0x78, 0xFF },
        { 0x96, 0x60, 0x18, 0x0C, 0x08, 0xFF },
        { 0x6E, 0x7A, 0x7D, 0x92, 0x7D, 0xFF },
        { 0x84, 0x9A, 0x7D, 0xFF, 0xFF, 0xFF },
        { 0x6F, 0x78, 0x57, 0x59, 0x59, 0x50 },
        { 0x71, 0xE1, 0x94, 0x78, 0xFF, 0xFF },
        { 0x8E, 0x5C, 0x58, 0x9B, 0x63, 0xFF },
        { 0x60, 0x9A, 0x59, 0x59, 0x7A, 0x67 },
        { 0x51, 0x60, 0x82, 0x86, 0x77, 0xE1 },
        { 0x50, 0x9B, 0x94, 0x78, 0x92, 0x51 },
        { 0x50, 0xE1, 0x72, 0x7D, 0x8C, 0xFF },
        { 0x59, 0x59, 0x64, 0x9B, 0x61, 0xFF },
        { 0x93, 0x5C, 0x5F, 0x60, 0x54, 0xFF },
        { 0x07, 0x27, 0x26, 0x07, 0x2E, 0x2D },
        { 0x05, 0x27, 0x2D, 0x13, 0x02, 0xFF },
        { 0x1E, 0x2D, 0x34, 0x48, 0x02, 0xFF },
        { 0x09, 0x0B, 0x00, 0x2D, 0xFF, 0xFF },
        { 0x02, 0x30, 0x01, 0x0C, 0x00, 0x2D },
#else
        { char_T, char_a, char_r, char_o, char_TERMINATOR, char_TERMINATOR },
        { char_W, char_o, char_n, char_d, char_e, char_r },
        { char_P, char_o, char_c, char_h, char_i, char_TERMINATOR },
        { char_M, char_a, char_r, char_o, char_n, char_TERMINATOR },
        { char_J, char_o, char_h, char_i, char_TERMINATOR, char_TERMINATOR },
        { char_M, char_i, char_l, char_k, char_DOT, char_C },
        { char_M, char_a, char_p, char_l, char_e, char_TERMINATOR },
        { char_B, char_i, char_s, char_c, char_h, char_TERMINATOR },
        { char_C, char_h, char_o, char_c, char_o, char_TERMINATOR },
        { char_I, char_c, char_h, char_i, char_g, char_o },
        { char_A, char_p, char_p, char_l, char_e, char_TERMINATOR },
        { char_A, char_l, char_m, char_o, char_n, char_d },
        { char_C, char_o, char_c, char_c, char_o, char_TERMINATOR },
        { char_P, char_i, char_s, char_t, char_a, char_TERMINATOR },
        { char_K, char_u, char_r, char_i, char_TERMINATOR, char_TERMINATOR },
        { char_K, char_a, char_r, char_i, char_n, char_TERMINATOR },
        { char_M, char_a, char_n, char_j, char_u, char_TERMINATOR },
        { char_K, char_o, char_s, char_h, char_i, char_TERMINATOR },
        { char_U, char_g, char_u, char_i, char_s, char_u }
#endif
    };
    u8 temp;

    if (gHour < 24) {
        gRacingContext.currentRaceIndex = 3;
    }
    if (gHour < 16) {
        gRacingContext.currentRaceIndex = 2;
    }
    if (gHour < 13) {
        gRacingContext.currentRaceIndex = 1;
    }
    if (gHour < 10) {
        gRacingContext.currentRaceIndex = 0;
    }

    gRacingContext.racerNames[0][0] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][0]][0];
    gRacingContext.racerNames[0][1] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][0]][1];
    gRacingContext.racerNames[0][2] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][0]][2];
    gRacingContext.racerNames[0][3] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][0]][3];
    gRacingContext.racerNames[0][4] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][0]][4];
    gRacingContext.racerNames[0][5] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][0]][5];

    gRacingContext.racerNames[1][0] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][1]][0];
    gRacingContext.racerNames[1][1] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][1]][1];
    gRacingContext.racerNames[1][2] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][1]][2];
    gRacingContext.racerNames[1][3] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][1]][3];
    gRacingContext.racerNames[1][4] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][1]][4];
    gRacingContext.racerNames[1][5] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][1]][5];

    gRacingContext.racerNames[2][0] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][2]][0];
    gRacingContext.racerNames[2][1] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][2]][1];
    gRacingContext.racerNames[2][2] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][2]][2];
    gRacingContext.racerNames[2][3] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][2]][3];
    gRacingContext.racerNames[2][4] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][2]][4];
    gRacingContext.racerNames[2][5] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][2]][5];

    gRacingContext.racerNames[3][0] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][3]][0];
    gRacingContext.racerNames[3][1] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][3]][1];
    gRacingContext.racerNames[3][2] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][3]][2];
    gRacingContext.racerNames[3][3] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][3]][3];
    gRacingContext.racerNames[3][4] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][3]][4];
    gRacingContext.racerNames[3][5] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][3]][5];

    gRacingContext.racerNames[4][0] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][4]][0];
    gRacingContext.racerNames[4][1] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][4]][1];
    gRacingContext.racerNames[4][2] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][4]][2];
    gRacingContext.racerNames[4][3] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][4]][3];
    gRacingContext.racerNames[4][4] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][4]][4];
    gRacingContext.racerNames[4][5] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][4]][5];

    gRacingContext.racerNames[5][0] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][5]][0];
    gRacingContext.racerNames[5][1] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][5]][1];
    gRacingContext.racerNames[5][2] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][5]][2];
    gRacingContext.racerNames[5][3] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][5]][3];
    gRacingContext.racerNames[5][4] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][5]][4];
    gRacingContext.racerNames[5][5] = dogRaceRacerNames[gRacingContext.racerNameIndices[gRacingContext.currentRaceIndex][5]][5];

    gRacingContext.displayOdds[0] = gRacingContext.racerOdds[gRacingContext.currentRaceIndex][0];
    gRacingContext.displayOdds[1] = gRacingContext.racerOdds[gRacingContext.currentRaceIndex][1];
    gRacingContext.displayOdds[2] = gRacingContext.racerOdds[gRacingContext.currentRaceIndex][2];
    gRacingContext.displayOdds[3] = gRacingContext.racerOdds[gRacingContext.currentRaceIndex][3];
    gRacingContext.displayOdds[4] = gRacingContext.racerOdds[gRacingContext.currentRaceIndex][4];
    gRacingContext.displayOdds[5] = gRacingContext.racerOdds[gRacingContext.currentRaceIndex][5];

    if (gRacingContext.playerRaceNumber == gRacingContext.currentRaceIndex) {
        
        gRacingContext.racerNames[0][0] = dogInfo.name[0];
        gRacingContext.racerNames[0][1] = dogInfo.name[1];
        gRacingContext.racerNames[0][2] = dogInfo.name[2];
        gRacingContext.racerNames[0][3] = dogInfo.name[3];
        gRacingContext.racerNames[0][4] = dogInfo.name[4];
        gRacingContext.racerNames[0][5] = dogInfo.name[5];

        raceStateFlags |= RACE_STATE_PLAYER_IN_RACE;

    } else {
        raceStateFlags &= ~RACE_STATE_PLAYER_IN_RACE;
    }

    if (gRacingContext.rivalEntryRaceIndex == gRacingContext.currentRaceIndex) {
        raceStateFlags |= RACE_STATE_RIVAL_IN_RACE;
    } else {
        raceStateFlags &= ~RACE_STATE_RIVAL_IN_RACE;
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", checkRacerOddsInUse);

// unused or inline
bool checkRacerOddsInUse(u8 raceIndex, u8 racerCount, u8 odds) {

    bool result = FALSE;
    u8 i;
    
    for (i = 0; i < racerCount; i++) {

        if (gRacingContext.racerOdds[raceIndex][i] == odds) {
            result = TRUE;
        }
        
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", initializeRaceContext);

void initializeRaceContext(void) {

    u8 racerPicked[19];
    
    u8 i;
    
    u8 racerNameIndex;
    u8 odds;
    u8 rivalRaceIndex;
    u8 remainingOdds;

    for (i = 0; i < 19; i++) {
        racerPicked[i] = 0;
    }

    gRacingContext.playerRaceNumber = 0xFF;

    if ((checkLifeEventBit(ENTERED_HORSE_RACE)) || (checkLifeEventBit(ENTERED_DOG_RACE))) {
        gRacingContext.playerRaceNumber = getRandomNumberInRange(0, 2);
    }

    i = 0;

    remainingOdds = getRandomNumberInRange(40, 100);
    
    for (i = 0; i < 6; ) {

        racerNameIndex = getRandomNumberInRange(1, 18); 

        if (racerPicked[racerNameIndex] == 0) {

            gRacingContext.racerNameIndices[0][i] = racerNameIndex;

            odds = getRandomNumberInRange(1, remainingOdds / 2);

            remainingOdds -= odds;

            gRacingContext.racerOdds[0][i] = odds;

            if (remainingOdds < 2) {
                remainingOdds = 2;
            }

            racerPicked[racerNameIndex] = 0xFF;

            i++;
            
        }
        
    }

    i = 0;

    remainingOdds = getRandomNumberInRange(40, 100);
    
    for (i = 0; i < 6; ) {

        racerNameIndex = getRandomNumberInRange(1, 18);

        if (racerPicked[racerNameIndex] == 0) {

            gRacingContext.racerNameIndices[1][i] = racerNameIndex;

            odds = getRandomNumberInRange(1, remainingOdds / 2);

            remainingOdds -= odds;

            gRacingContext.racerOdds[1][i] = odds;

            if (remainingOdds < 2) {
                remainingOdds = 2;
            }

            racerPicked[racerNameIndex] = 0xFF;

            i++;
            
        }
        
    }

    i = 0;

    remainingOdds = getRandomNumberInRange(40, 100);
    
    for (i = 0; i < 6; ) {

        racerNameIndex = getRandomNumberInRange(1, 18);
        
        if (racerPicked[racerNameIndex] == 0) {

            gRacingContext.racerNameIndices[2][i] = racerNameIndex;

            odds = getRandomNumberInRange(1, remainingOdds / 2);

            remainingOdds -= odds;

            gRacingContext.racerOdds[2][i] = odds;

            if (remainingOdds < 2) {
                remainingOdds = 2;
            }

            racerPicked[racerNameIndex] = 0xFF;

            i++;
            
        }
        
    }

    if (checkLifeEventBit(ENTERED_HORSE_RACE)) {
        rivalRaceIndex = getRandomNumberInRange(0, 2);
        gRacingContext.racerNameIndices[rivalRaceIndex][3] = 0;
        gRacingContext.rivalEntryRaceIndex = rivalRaceIndex;
    }

    if (checkLifeEventBit(ENTERED_DOG_RACE)) {
        rivalRaceIndex = getRandomNumberInRange(0, 2);
        gRacingContext.racerNameIndices[rivalRaceIndex][1] = 0;
        gRacingContext.rivalEntryRaceIndex = rivalRaceIndex;
    }
    
    gRacingContext.playerBets[0][0] = 0;
    gRacingContext.playerBets[0][1] = 0;
    gRacingContext.playerBets[0][2] = 0;
    gRacingContext.playerBets[0][3] = 0;
    gRacingContext.playerBets[0][4] = 0;
    gRacingContext.playerBets[0][5] = 0;
    
    gRacingContext.playerBets[1][0] = 0;
    gRacingContext.playerBets[1][1] = 0;
    gRacingContext.playerBets[1][2] = 0;
    gRacingContext.playerBets[1][3] = 0;
    gRacingContext.playerBets[1][4] = 0;
    gRacingContext.playerBets[1][5] = 0;
    
    gRacingContext.playerBets[2][0] = 0;
    gRacingContext.playerBets[2][1] = 0;
    gRacingContext.playerBets[2][2] = 0;
    gRacingContext.playerBets[2][3] = 0;
    gRacingContext.playerBets[2][4] = 0;
    gRacingContext.playerBets[2][5] = 0;
    
    gRacingContext.betPlacedFlags[0] = 0;
    gRacingContext.betPlacedFlags[1] = 0;
    gRacingContext.betPlacedFlags[2] = 0;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadRaceResultsScreenCallback);

void loadRaceResultsScreenCallback(void) {

    openOverlayScreen();
    
    if (checkDailyEventBit(HORSE_RACE)) {
        removeKeyItem(HORSE_RACE_TICKET);
    } else {
        removeKeyItem(DOG_RACE_TICKET);
    }
    
    dmaSprite(CHECKERBOARD_BACKGROUND, (u32)&_checkerboardBackgroundTextureSegmentRomStart, (u32)&_checkerboardBackgroundTextureSegmentRomEnd, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomStart, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_BACKGROUND_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_BACKGROUND_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(CHECKERBOARD_BACKGROUND, 0.0f, 0.0f, 0.0f);
    setSpriteScale(CHECKERBOARD_BACKGROUND, 2.0f, 2.0f, 1.0f);
    setBilinearFiltering(CHECKERBOARD_BACKGROUND, TRUE);
    setSpriteColor(CHECKERBOARD_BACKGROUND, 255, 255, 255, 255);
    startSpriteAnimation(CHECKERBOARD_BACKGROUND, 0, 0);
    
    overlayScreenTable.cellIndex = 0;
    overlayScreenTable.previousCellIndex = 0;
    overlayScreenTable.pageNumber = 0;
    overlayScreenTable.selectedCellIndex = NO_CELL_SELECTED;
    overlayScreenTable.screenState = OVERLAY_STATE_LOAD;
    
    setMainLoopCallbackFunctionIndex(RACE_RESULTS);
    
    gRacingContext.finishOrder[0] = gRaceFinishOrder[0] - 1;
    gRacingContext.finishOrder[1] = gRaceFinishOrder[1] - 1;
    gRacingContext.finishOrder[2] = gRaceFinishOrder[2] - 1;
    gRacingContext.finishOrder[3] = gRaceFinishOrder[3] - 1;
    gRacingContext.finishOrder[4] = gRaceFinishOrder[4] - 1;
    gRacingContext.finishOrder[5] = gRaceFinishOrder[5] - 1;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadRaceResultsScreenSprites);

void loadRaceResultsScreenSprites(void) {

    dmaSprite(RACE_RESULTS_BACKGROUND, (u32)&_photoLargeTextureSegmentRomStart, (u32)&_photoLargeTextureSegmentRomEnd, (u32)&_photoLargeAssetsIndexSegmentRomStart, (u32)&_photoLargeAssetsIndexSegmentRomEnd, 0, 0, (u8*)OVERLAY_SCREEN_SNAPSHOT_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_SNAPSHOT_PALETTE, (u16*)OVERLAY_SCREEN_SNAPSHOT_ANIM_METADATA, (u8*)OVERLAY_SCREEN_SNAPSHOT_TEXTURE_TO_PALETTE_LOOKUP, NULL, 0, 0);
    setSpriteViewSpacePosition(RACE_RESULTS_BACKGROUND, 0.0f, -16.0f, 8.0f);
    setSpriteColor(RACE_RESULTS_BACKGROUND, 255, 255, 255, 0);
    setSpriteBlendMode(RACE_RESULTS_BACKGROUND, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(RACE_RESULTS_BACKGROUND, TRUE);
    startSpriteAnimation(RACE_RESULTS_BACKGROUND, 0, 0);
    
    dmaSprite(RACE_RESULTS_TITLE, (u32)&_raceBettingUITextureSegmentRomStart, (u32)&_raceBettingUITextureSegmentRomEnd, (u32)&_raceBettingUIAssetsIndexSegmentRomStart, (u32)&_raceBettingUIAssetsIndexSegmentRomEnd, 0, 0, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, 0);
    setSpriteViewSpacePosition(RACE_RESULTS_TITLE, 0.0f, 0.0f, 8.0f);
    setSpriteColor(RACE_RESULTS_TITLE, 255, 255, 255, 0);
    setSpriteBlendMode(RACE_RESULTS_TITLE, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(RACE_RESULTS_TITLE, TRUE);
    startSpriteAnimation(RACE_RESULTS_TITLE, 3, gRacingContext.currentRaceIndex);
    
    dmaSprite(RACE_RESULTS_LABELS, (u32)&_raceBettingUITextureSegmentRomStart, (u32)&_raceBettingUITextureSegmentRomEnd, (u32)&_raceBettingUIAssetsIndexSegmentRomStart, (u32)&_raceBettingUIAssetsIndexSegmentRomEnd, 0, 0, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, 0);
    setSpriteViewSpacePosition(RACE_RESULTS_LABELS, 0.0f, 0.0f, 8.0f);
    setSpriteColor(RACE_RESULTS_LABELS, 255, 255, 255, 0);
    setSpriteBlendMode(RACE_RESULTS_LABELS, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(RACE_RESULTS_LABELS, TRUE);
    startSpriteAnimation(RACE_RESULTS_LABELS, 4, 0);
    
    dmaSprite(RACE_RESULTS_MEDALS_ROW_1, (u32)&_raceBettingUITextureSegmentRomStart, (u32)&_raceBettingUITextureSegmentRomEnd, (u32)&_raceBettingUIAssetsIndexSegmentRomStart, (u32)&_raceBettingUIAssetsIndexSegmentRomEnd, 0, 0, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, 0);
    setSpriteViewSpacePosition(RACE_RESULTS_MEDALS_ROW_1, 0.0f, 0.0f, 8.0f);
    setSpriteColor(RACE_RESULTS_MEDALS_ROW_1, 255, 255, 255, 0);
    setSpriteBlendMode(RACE_RESULTS_MEDALS_ROW_1, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(RACE_RESULTS_MEDALS_ROW_1, TRUE);
    startSpriteAnimation(RACE_RESULTS_MEDALS_ROW_1, 4, 1);
    
    dmaSprite(RACE_RESULTS_MEDALS_ROW_2, (u32)&_raceBettingUITextureSegmentRomStart, (u32)&_raceBettingUITextureSegmentRomEnd, (u32)&_raceBettingUIAssetsIndexSegmentRomStart, (u32)&_raceBettingUIAssetsIndexSegmentRomEnd, 0, 0, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, 0);
    setSpriteViewSpacePosition(RACE_RESULTS_MEDALS_ROW_2, 0.0f, -16.0f, 8.0f);
    setSpriteColor(RACE_RESULTS_MEDALS_ROW_2, 255, 255, 255, 0);
    setSpriteBlendMode(RACE_RESULTS_MEDALS_ROW_2, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(RACE_RESULTS_MEDALS_ROW_2, TRUE);
    startSpriteAnimation(RACE_RESULTS_MEDALS_ROW_2, 4, 1);
    
    setNumberSprites(2, 151, (u32)&_moneyTextureSegmentRomStart, (u32)&_moneyTextureSegmentRomEnd, (u32)&_moneyAssetsIndexSegmentRomStart, (u32)&_moneyAssetsIndexSegmentRomEnd, (u8*)GOLD_UI_TEXTURE_BUFFER, (u16*)GOLD_UI_PALETTE_BUFFER, (AnimationFrameMetadata*)GOLD_UI_ANIMATION_FRAME_METADATA_BUFFER, (u32*)GOLD_UI_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 1, 0, -48.0f, -153.0f, 256.0f, 10);
    
// this is a US bug fix: update medal balance BEFORE displaying
#ifndef _JP
    medalBalance += adjustValue(medalBalance, 
          gRacingContext.displayOdds[gRacingContext.finishOrder[0]] * gRacingContext.playerBets[gRacingContext.currentRaceIndex][gRacingContext.finishOrder[0]], 
          MAX_MEDALS);
#endif
    
    dmaNumberSprites(2, medalBalance, 3, 3);
    setNumberSpritesRGBA(2, 255, 255, 255, 255);
    
    setNumberSprites(3, 155, (u32)&_moneyTextureSegmentRomStart, (u32)&_moneyTextureSegmentRomEnd, (u32)&_moneyAssetsIndexSegmentRomStart, (u32)&_moneyAssetsIndexSegmentRomEnd, (u8*)GOLD_UI_TEXTURE_BUFFER, (u16*)GOLD_UI_PALETTE_BUFFER, (AnimationFrameMetadata*)GOLD_UI_ANIMATION_FRAME_METADATA_BUFFER, (u32*)GOLD_UI_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 1, 0, -48.0f, -137.0f, 256.0f, 10);
    dmaNumberSprites(3, gRacingContext.displayOdds[gRacingContext.finishOrder[0]] * gRacingContext.playerBets[gRacingContext.currentRaceIndex][gRacingContext.finishOrder[0]], 3, 3);
    setNumberSpritesRGBA(3, 255, 255, 255, 255);
    
    setNumberSprites(8, 165, (u32)&_moneyTextureSegmentRomStart, (u32)&_moneyTextureSegmentRomEnd, (u32)&_moneyAssetsIndexSegmentRomStart, (u32)&_moneyAssetsIndexSegmentRomEnd, (u8*)GOLD_UI_TEXTURE_BUFFER, (u16*)GOLD_UI_PALETTE_BUFFER, (AnimationFrameMetadata*)GOLD_UI_ANIMATION_FRAME_METADATA_BUFFER, (u32*)GOLD_UI_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 1, 0, -24.0f, -112.0f, 256.0f, 10);
    dmaNumberSprites(8, gRacingContext.playerBets[gRacingContext.currentRaceIndex][gRacingContext.finishOrder[0]], 1, 3);
    setNumberSpritesRGBA(8, 255, 255, 255, 255);
    
    setNumberSprites(9, 167, (u32)&_raceBettingUITextureSegmentRomStart, (u32)&_raceBettingUITextureSegmentRomEnd, (u32)&_raceBettingUIAssetsIndexSegmentRomStart, (u32)&_raceBettingUIAssetsIndexSegmentRomEnd, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 6, 0, 40.0f, -28.0f, 256.0f, 8);
    dmaNumberSprites(9, gRacingContext.displayOdds[gRacingContext.finishOrder[0]], 2, 3);
    setNumberSpritesRGBA(9, 255, 255, 255, 255);
    
    initializeRaceResultsMessageBoxes();
    fadeInRaceResultsSprites();
    
    if (gRacingContext.playerBets[gRacingContext.currentRaceIndex][gRacingContext.finishOrder[0]] && !(checkHaveKeyItem(MEDAL_BAG))) {
        acquireKeyItem(MEDAL_BAG);
    }

// original JP bug
#ifdef _JP
    medalBalance += adjustValue(medalBalance, 
          gRacingContext.displayOdds[gRacingContext.finishOrder[0]] * gRacingContext.playerBets[gRacingContext.currentRaceIndex][gRacingContext.finishOrder[0]], 
          MAX_MEDALS);
#endif

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", initializeRaceResultsMessageBoxes);

void initializeRaceResultsMessageBoxes(void) {

    setGameVariableString(42, gRacingContext.racerNames[gRacingContext.finishOrder[0]], 6);
    setGameVariableString(43, gRacingContext.racerNames[gRacingContext.finishOrder[1]], 6);
    setGameVariableString(44, gRacingContext.racerNames[gRacingContext.finishOrder[2]], 6);
    setGameVariableString(45, gRacingContext.racerNames[gRacingContext.finishOrder[3]], 6);
    setGameVariableString(46, gRacingContext.racerNames[gRacingContext.finishOrder[4]], 6);
    setGameVariableString(47, gRacingContext.racerNames[gRacingContext.finishOrder[5]], 6);
    
    initializeEmptyMessageBox(0, (u8*)MESSAGE_BOX_1_TEXT_BUFFER);
    setMessageBoxViewSpacePosition(0, -32.0f, 32.0f, 0.0f);
    setMessageBoxLineAndRowSizes(0, 10, 2);
    setMessageBoxSpacing(0, 0, 2);
    setMessageBoxFont(0, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
    setMessageBoxInterpolationWithFlags(0, -4, TEXT_RENDER_MODE_INSTANT);
    setMessageBoxSpriteIndices(0, MESSAGE_BOX_NO_SPRITE, 0, 0);
    setMessageBoxButtonMask(0, BUTTON_A);
    setMessageBoxScrollSpeed(0, 1);
    initializeMessageBox(0, TEXT_1_TEXT_INDEX, 18, MESSAGE_BOX_MODE_NO_INPUT);
    setMessageBoxRGBA(0, 255, 255, 255, 255);
    
    initializeEmptyMessageBox(1, (u8*)MESSAGE_BOX_2_TEXT_BUFFER);
    setMessageBoxViewSpacePosition(1, -32.0f, 16.0f, 0.0f);
    setMessageBoxLineAndRowSizes(1, 10, 2);
    setMessageBoxSpacing(1, 0, 2);
    setMessageBoxFont(1, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
    setMessageBoxInterpolationWithFlags(1, -4, TEXT_RENDER_MODE_INSTANT);
    setMessageBoxSpriteIndices(1, MESSAGE_BOX_NO_SPRITE, 0, 0);
    setMessageBoxButtonMask(1, BUTTON_A);
    setMessageBoxScrollSpeed(1, 1);
    initializeMessageBox(1, TEXT_1_TEXT_INDEX, 19, MESSAGE_BOX_MODE_NO_INPUT);
    setMessageBoxRGBA(1, 255, 255, 255, 255);
    
    initializeEmptyMessageBox(2, (u8*)MESSAGE_BOX_3_TEXT_BUFFER);
    setMessageBoxViewSpacePosition(2, -32.0f, 0.0f, 0.0f);
    setMessageBoxLineAndRowSizes(2, 10, 2);
    setMessageBoxSpacing(2, 0, 2);
    setMessageBoxFont(2, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
    setMessageBoxInterpolationWithFlags(2, -4, TEXT_RENDER_MODE_INSTANT);
    setMessageBoxSpriteIndices(2, MESSAGE_BOX_NO_SPRITE, 0, 0);
    setMessageBoxButtonMask(2, BUTTON_A);
    setMessageBoxScrollSpeed(2, 1);
    initializeMessageBox(2, TEXT_1_TEXT_INDEX, 20, MESSAGE_BOX_MODE_NO_INPUT);
    setMessageBoxRGBA(2, 255, 255, 255, 255);
    
    initializeEmptyMessageBox(3, (u8*)MESSAGE_BOX_4_TEXT_BUFFER);
    setMessageBoxViewSpacePosition(3, 96.0f, 32.0f, 0.0f);
    setMessageBoxLineAndRowSizes(3, 10, 2);
    setMessageBoxSpacing(3, 0, 2);
    setMessageBoxFont(3, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
    setMessageBoxInterpolationWithFlags(3, -4, TEXT_RENDER_MODE_INSTANT);
    setMessageBoxSpriteIndices(3, MESSAGE_BOX_NO_SPRITE, 0, 0);
    setMessageBoxButtonMask(3, BUTTON_A);
    setMessageBoxScrollSpeed(3, 1);
    initializeMessageBox(3, TEXT_1_TEXT_INDEX, 21, MESSAGE_BOX_MODE_NO_INPUT);
    setMessageBoxRGBA(3, 255, 255, 255, 255);
    
    initializeEmptyMessageBox(4, (u8*)MESSAGE_BOX_5_TEXT_BUFFER);
    setMessageBoxViewSpacePosition(4, 96.0f, 16.0f, 0.0f);
    setMessageBoxLineAndRowSizes(4, 10, 2);
    setMessageBoxSpacing(4, 0, 2);
    setMessageBoxFont(4, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
    setMessageBoxInterpolationWithFlags(4, -4, TEXT_RENDER_MODE_INSTANT);
    setMessageBoxSpriteIndices(4, MESSAGE_BOX_NO_SPRITE, 0, 0);
    setMessageBoxButtonMask(4, BUTTON_A);
    setMessageBoxScrollSpeed(4, 1);
    initializeMessageBox(4, TEXT_1_TEXT_INDEX, 22, MESSAGE_BOX_MODE_NO_INPUT);
    setMessageBoxRGBA(4, 255, 255, 255, 255);
    
    initializeEmptyMessageBox(5, (u8*)MESSAGE_BOX_6_TEXT_BUFFER);
    setMessageBoxViewSpacePosition(5, 96.0f, 0.0f, 0.0f);
    setMessageBoxLineAndRowSizes(5, 10, 2);
    setMessageBoxSpacing(5, 0, 2);
    setMessageBoxFont(5, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
    setMessageBoxInterpolationWithFlags(5, -4, TEXT_RENDER_MODE_INSTANT);
    setMessageBoxSpriteIndices(5, MESSAGE_BOX_NO_SPRITE, 0, 0);
    setMessageBoxButtonMask(5, BUTTON_A);
    setMessageBoxScrollSpeed(5, 1);
    initializeMessageBox(5, TEXT_1_TEXT_INDEX, 23, MESSAGE_BOX_MODE_NO_INPUT);
    setMessageBoxRGBA(5, 255, 255, 255, 255);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeInRaceResultsElements);

void fadeInRaceResultsSprites(void) {
    updateSpriteAlpha(RACE_RESULTS_BACKGROUND, 255, 24);
    updateSpriteAlpha(RACE_RESULTS_TITLE, 255, 24);
    updateSpriteAlpha(RACE_RESULTS_LABELS, 255, 24);
    updateSpriteAlpha(RACE_RESULTS_MEDALS_ROW_1, 255, 24);
    updateSpriteAlpha(RACE_RESULTS_MEDALS_ROW_2, 255, 24);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeOutRaceResultsElements);

void fadeOutRaceResultsSprites(void) {

    updateSpriteAlpha(RACE_RESULTS_BACKGROUND, 0, 24);
    updateSpriteAlpha(RACE_RESULTS_TITLE, 0, 24);
    updateSpriteAlpha(RACE_RESULTS_LABELS, 0, 24);
    updateSpriteAlpha(RACE_RESULTS_MEDALS_ROW_1, 0, 24);
    updateSpriteAlpha(RACE_RESULTS_MEDALS_ROW_2, 0, 24);

    deactivateMessageBox(0);
    deactivateMessageBox(1);
    deactivateMessageBox(2);
    deactivateMessageBox(3);
    deactivateMessageBox(4);
    deactivateMessageBox(5);

    deactivateNumberSprites(2);
    deactivateNumberSprites(3);
    deactivateNumberSprites(8);
    deactivateNumberSprites(9);

    initializeMainMessageBoxes();

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", raceResultsScreenCallback);

void raceResultsScreenCallback(void) {
    
    u16 set = 0;

    switch (overlayScreenTable.screenState) {
        
        case OVERLAY_STATE_DISPLAYED:
            break;
        
        case OVERLAY_STATE_LOAD:
            loadRaceResultsScreenSprites();
            overlayScreenTable.screenState = OVERLAY_STATE_FADE_IN;
            break;
        
        case OVERLAY_STATE_FADE_IN:
            if (checkSpriteRGBAUpdateFinished(RACE_RESULTS_TITLE)) {
                overlayScreenTable.screenState = OVERLAY_STATE_DISPLAYED;
            }
            break;
        
        case OVERLAY_STATE_FADE_OUT:
            if (checkSpriteRGBAUpdateFinished(RACE_RESULTS_TITLE)) {
                closeOverlayScreen();
                overlayScreenTable.screenState = OVERLAY_STATE_EXIT;
            }
            break;
        
        case OVERLAY_STATE_EXIT:
            deactivateSprite(CHECKERBOARD_BACKGROUND);
            exitOverlayScreen();
            resumeGameplay();
            setDailyEventBit(RACE_COMPLETED);
            setSpawnPoint(RACE_TRACK_SPAWN_POINT_1);
            setPlayerAction(CONTROLLER_INPUT, ANIM_DEFAULT);
            setMainLoopCallbackFunctionIndex(MAP_LOAD);
            break;
        }
    
        if (overlayScreenTable.screenState >= OVERLAY_STATE_DISPLAYED && checkButtonPressed(CONTROLLER_1, BUTTON_B) && set == 0) {
            
            updateSpriteAlpha(RACE_RESULTS_BACKGROUND, 0, 24);
            updateSpriteAlpha(RACE_RESULTS_TITLE, 0, 24);
            updateSpriteAlpha(RACE_RESULTS_LABELS, 0, 24);
            updateSpriteAlpha(RACE_RESULTS_MEDALS_ROW_1, 0, 24);
            updateSpriteAlpha(RACE_RESULTS_MEDALS_ROW_2, 0, 24);
            deactivateMessageBox(0);
            deactivateMessageBox(1);
            deactivateMessageBox(2);
            deactivateMessageBox(3);
            deactivateMessageBox(4);
            deactivateMessageBox(5);
            deactivateNumberSprites(2);
            deactivateNumberSprites(3);
            deactivateNumberSprites(8);
            deactivateNumberSprites(9);
            initializeMainMessageBoxes();
            
            overlayScreenTable.screenState = OVERLAY_STATE_FADE_OUT;
            
            playSfx(CLOSE_SFX);
            
        }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadRaceGiftsScreenCallback);

void loadRaceGiftsScreenCallback(void) {
    
    openOverlayScreen();
    
    dmaSprite(CHECKERBOARD_BACKGROUND, (u32)&_checkerboardBackgroundTextureSegmentRomStart, (u32)&_checkerboardBackgroundTextureSegmentRomEnd, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomStart, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_BACKGROUND_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_BACKGROUND_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(CHECKERBOARD_BACKGROUND, 0.0f, 0.0f, 0.0f);
    setSpriteScale(CHECKERBOARD_BACKGROUND, 2.0f, 2.0f, 1.0f);
    setBilinearFiltering(CHECKERBOARD_BACKGROUND, TRUE);
    setSpriteColor(CHECKERBOARD_BACKGROUND, 255, 255, 255, 255);
    startSpriteAnimation(CHECKERBOARD_BACKGROUND, 0, 0);
    
    overlayScreenTable.cellIndex = 0;
    overlayScreenTable.previousCellIndex = 0;
    overlayScreenTable.pageNumber = 0;
    overlayScreenTable.selectedCellIndex = NO_CELL_SELECTED;
    overlayScreenTable.screenState = RACE_GIFTS_LOAD_SPRITES;
    
    setMainLoopCallbackFunctionIndex(RACE_GIFTS);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadRaceGiftsScreenSprites);

void loadRaceGiftsScreenSprites(void) {

    dmaSprite(PRIZE_SCREEN_BACKGROUND, (u32)&_photoLargeTextureSegmentRomStart, (u32)&_photoLargeTextureSegmentRomEnd, (u32)&_photoLargeAssetsIndexSegmentRomStart, (u32)&_photoLargeAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_SNAPSHOT_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_SNAPSHOT_PALETTE, (u16*)OVERLAY_SCREEN_SNAPSHOT_ANIM_METADATA, (u32*)OVERLAY_SCREEN_SNAPSHOT_TEXTURE_TO_PALETTE_LOOKUP, NULL, 0, FALSE);
    setSpriteViewSpacePosition(PRIZE_SCREEN_BACKGROUND, 0.0f, 0.0f, 8.0f);
    setSpriteColor(PRIZE_SCREEN_BACKGROUND, 255, 255, 255, 0);
    setSpriteBlendMode(PRIZE_SCREEN_BACKGROUND, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(PRIZE_SCREEN_BACKGROUND, TRUE);
    startSpriteAnimation(PRIZE_SCREEN_BACKGROUND, 0, 0);
    
    dmaSprite(PRIZE_SCREEN_GIFTS, (u32)&_prizeScreenTextureSegmentRomStart, (u32)&_prizeScreenTextureSegmentRomEnd, (u32)&_prizeScreenAssetsIndexSegmentRomStart, (u32)&_prizeScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(PRIZE_SCREEN_GIFTS, 0.0f, 0.0f, 8.0f);
    setSpriteColor(PRIZE_SCREEN_GIFTS, 255, 255, 255, 0);
    setSpriteBlendMode(PRIZE_SCREEN_GIFTS, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(PRIZE_SCREEN_GIFTS, TRUE);
    
    // horse or dog race
    if (checkDailyEventBit(HORSE_RACE)) {
        startSpriteAnimation(PRIZE_SCREEN_GIFTS, 2, 0);
    } else {
        startSpriteAnimation(PRIZE_SCREEN_GIFTS, 5, 0);
    }
    
    // medal count display
    dmaSprite(PRIZE_SCREEN_MEDAL_BALANCE_1, (u32)&_prizeScreenTextureSegmentRomStart, (u32)&_prizeScreenTextureSegmentRomEnd, (u32)&_prizeScreenAssetsIndexSegmentRomStart, (u32)&_prizeScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(PRIZE_SCREEN_MEDAL_BALANCE_1, 0.0f, 0.0f, 8.0f);
    setSpriteColor(PRIZE_SCREEN_MEDAL_BALANCE_1, 255, 255, 255, 0);
    setSpriteBlendMode(PRIZE_SCREEN_MEDAL_BALANCE_1, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(PRIZE_SCREEN_MEDAL_BALANCE_1, TRUE);
    startSpriteAnimation(PRIZE_SCREEN_MEDAL_BALANCE_1, 4, 0);
    
    // medal count display 2
    dmaSprite(PRIZE_SCREEN_MEDAL_BALANCE_2, (u32)&_prizeScreenTextureSegmentRomStart, (u32)&_prizeScreenTextureSegmentRomEnd, (u32)&_prizeScreenAssetsIndexSegmentRomStart, (u32)&_prizeScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(PRIZE_SCREEN_MEDAL_BALANCE_2, 0.0f, 0.0f, 8.0f);
    setSpriteColor(PRIZE_SCREEN_MEDAL_BALANCE_2, 255, 255, 255, 0);
    setSpriteBlendMode(PRIZE_SCREEN_MEDAL_BALANCE_2, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(PRIZE_SCREEN_MEDAL_BALANCE_2, TRUE);
    startSpriteAnimation(PRIZE_SCREEN_MEDAL_BALANCE_2, 4, 1);
    
    setNumberSprites(2, 151, (u32)&_moneyTextureSegmentRomStart, (u32)&_moneyTextureSegmentRomEnd, (u32)&_moneyAssetsIndexSegmentRomStart, (u32)&_moneyAssetsIndexSegmentRomEnd, (u8*)GOLD_UI_TEXTURE_BUFFER, (u16*)GOLD_UI_PALETTE_BUFFER, (AnimationFrameMetadata*)GOLD_UI_ANIMATION_FRAME_METADATA_BUFFER, (u32*)GOLD_UI_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 1, 0, -24.0f, 6.0f, 256.0f, 10);
    
    dmaNumberSprites(2, medalBalance, 3, 3);
    setNumberSpritesRGBA(2, 255, 255, 255, 255);
    
    dmaSprite(CURSOR_HAND, (u32)&_dialogueButtonIconsTextureSegmentRomStart, (u32)&_dialogueButtonIconsTextureSegmentRomEnd, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomStart, (u32)&_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setBilinearFiltering(CURSOR_HAND, TRUE);
    setSpriteColor(CURSOR_HAND, 255, 255, 255, 255);
    
    // fade in
    fadeInRaceGiftsSprites();

}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeInRaceGiftsElements);

void fadeInRaceGiftsSprites(void) {
    updateSpriteAlpha(PRIZE_SCREEN_BACKGROUND, 255, 24);
    updateSpriteAlpha(PRIZE_SCREEN_GIFTS, 255, 24);
    updateSpriteAlpha(PRIZE_SCREEN_MEDAL_BALANCE_1, 255, 24);
    updateSpriteAlpha(PRIZE_SCREEN_MEDAL_BALANCE_2, 255, 24);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeOutRaceGiftsElements);

void fadeOutRaceGiftsSprites(void) {
    updateSpriteAlpha(PRIZE_SCREEN_BACKGROUND, 0, 24);
    updateSpriteAlpha(PRIZE_SCREEN_GIFTS, 0, 24);
    updateSpriteAlpha(PRIZE_SCREEN_MEDAL_BALANCE_1, 0, 24);
    updateSpriteAlpha(PRIZE_SCREEN_MEDAL_BALANCE_2, 0, 24);
    deactivateNumberSprites(2);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", raceGiftsScreenCallback);

void raceGiftsScreenCallback(void) {

    u16 horseRacePrizeCosts[3] = { 3000, 1000, 500 };
    u16 dogRacePrizeCosts[3] = { 3000, 1000, 500 };

    bool set;

    set = FALSE;
    
    switch (overlayScreenTable.screenState) {

        case RACE_GIFTS_LOAD_SPRITES:
            loadRaceGiftsScreenSprites();
            overlayScreenTable.screenState = RACE_GIFTS_FADE_IN;
            break;

        case RACE_GIFTS_FADE_IN:
            if (checkSpriteRGBAUpdateFinished(PRIZE_SCREEN_GIFTS)) {
                setMessageBoxViewSpacePosition(MAIN_MESSAGE_BOX_INDEX, 24.0f, -64.0f, 352.0f);
                setMessageBoxSpriteIndices(MAIN_MESSAGE_BOX_INDEX, 0, 0, 0);
                setMessageBoxInterpolationWithFlags(MAIN_MESSAGE_BOX_INDEX, -4, TEXT_RENDER_MODE_CHARACTER);
                initializeDialogueSession(0, DIALOGUE_FESTIVAL_OVERLAY_SELECTIONS, 5, DIALOGUE_KEEP_MESSAGE_BOX_OPEN);
                overlayScreenTable.screenState = RACE_GIFTS_OPENING_DIALOGUE;
            }
            break;

        case RACE_GIFTS_OPENING_DIALOGUE:    
            
            if (checkAllDialoguesCompleted()) {
            
                if (!(getSelectedMenuRow(0))) {
                    
                    dialogues[0].sessionManager.flags &= ~DIALOGUE_KEEP_MESSAGE_BOX_OPEN;
                    closeDialogueSession(0);
                    setSpriteViewSpacePosition(CURSOR_HAND, -104.0f, (f32)(-(overlayScreenTable.cellIndex * 16) + 16), 32.0f);
                    startSpriteAnimation(CURSOR_HAND, 3, 0);
                    overlayScreenTable.screenState = RACE_GIFTS_SELECT;
                    
                } else {
                    initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 15, 0);
                    overlayScreenTable.screenState = RACE_GIFTS_CLOSING_MESSAGE;
                }
                
            }

            break;

        case RACE_GIFTS_CLOSING_MESSAGE:
            
            if (checkAnyMessageBoxTextFinished()) {
                resetMessageBoxAnimation(MAIN_MESSAGE_BOX_INDEX);
                resetAnimationState(CURSOR_HAND);
                updateSpriteAlpha(PRIZE_SCREEN_BACKGROUND, 0, 24);
                updateSpriteAlpha(PRIZE_SCREEN_GIFTS, 0, 24);
                updateSpriteAlpha(PRIZE_SCREEN_MEDAL_BALANCE_1, 0, 24);
                updateSpriteAlpha(PRIZE_SCREEN_MEDAL_BALANCE_2, 0, 24);
                deactivateNumberSprites(2);
                overlayScreenTable.screenState = RACE_GIFTS_FADE_OUT;
            }
            
            break;

        case RACE_GIFTS_ALREADY_HAVE_MESSAGE:
            if (checkAnyMessageBoxTextFinished()) {
                overlayScreenTable.screenState = RACE_GIFTS_SELECT;
            }
            break;
        
        case RACE_GIFTS_FADE_OUT:
            if (checkSpriteRGBAUpdateFinished(PRIZE_SCREEN_GIFTS)) {
                closeOverlayScreen();
                overlayScreenTable.screenState = RACE_GIFTS_EXIT;
            }
            break;
        
        case RACE_GIFTS_EXIT:
            deactivateSprite(CHECKERBOARD_BACKGROUND);
            exitOverlayScreen();
            resumeGameplay();
            break;

        case RACE_GIFTS_CONFIRM_DIALOGUE:
            
            if (checkAllDialoguesCompleted()) {
                
                if (!(getSelectedMenuRow(0))) {
                    
                    resetAnimationState(134);
                    overlayScreenTable.screenState = RACE_GIFTS_BUY;
                    goto label3;
                    
                } else {
                    closeDialogueSession(0);
                    setSpriteViewSpacePosition(CURSOR_HAND, -104.0f, (f32)(-(overlayScreenTable.cellIndex * 16) + 16), 32.0f);
                    startSpriteAnimation(CURSOR_HAND, 3, 0);
                    overlayScreenTable.screenState = RACE_GIFTS_SELECT;
                }
                
            }
            
            break;

        case RACE_GIFTS_BUY:
            
            if (checkDailyEventBit(HORSE_RACE)) {
                
                if (adjustValue(medalBalance, -horseRacePrizeCosts[overlayScreenTable.cellIndex], MAX_MEDALS) == -horseRacePrizeCosts[overlayScreenTable.cellIndex]) {
                    medalBalance += adjustValue(medalBalance, -horseRacePrizeCosts[overlayScreenTable.cellIndex], MAX_MEDALS);
                    initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 13, 0);
                    overlayScreenTable.screenState = RACE_GIFTS_CLOSING_MESSAGE;
                    handleGetHorseRacePrize(overlayScreenTable.cellIndex);
                } else {
                    initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 14, 0);
                    overlayScreenTable.screenState = RACE_GIFTS_CLOSING_MESSAGE;
                }
                
            } else {

                if (adjustValue(medalBalance, -dogRacePrizeCosts[overlayScreenTable.cellIndex ], MAX_MEDALS) == -dogRacePrizeCosts[overlayScreenTable.cellIndex]) {
                    medalBalance += adjustValue(medalBalance, -dogRacePrizeCosts[overlayScreenTable.cellIndex], MAX_MEDALS);
                    initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 13, 0);
                    overlayScreenTable.screenState = RACE_GIFTS_CLOSING_MESSAGE;
                    handleGetDogRacePrize(overlayScreenTable.cellIndex);
                } else {
                    initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 14, 0);
                    overlayScreenTable.screenState = RACE_GIFTS_CLOSING_MESSAGE;
                }
            
            }
            
            break;

        case RACE_GIFTS_SELECT:
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                
                if (!set) {
                    
                    if (overlayScreenTable.cellIndex) {
                        overlayScreenTable.cellIndex--;
                        playSfx(MOVE_CURSOR_SFX);
                        setSpriteViewSpacePosition(CURSOR_HAND, -104.0f, (f32)(-(overlayScreenTable.cellIndex * 16) + 16), 32.0f);
                    }
                    
                    set = TRUE;
                    
                }
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                if (!set) {
                    if (overlayScreenTable.cellIndex != 2) {
                        overlayScreenTable.cellIndex++;
                        playSfx(MOVE_CURSOR_SFX);
                        setSpriteViewSpacePosition(CURSOR_HAND, -104.0f, (f32)(-(overlayScreenTable.cellIndex * 16) + 16), 32.0f);
                    }
                    set = TRUE;
                }
            }
        
            if ((checkButtonPressed(CONTROLLER_1, BUTTON_A))) {

                if (!set) {
                    
                    if (checkDailyEventBit(HORSE_RACE)) {
                        
                        if (!checkAlreadyHaveHorseRacePrize(overlayScreenTable.cellIndex)) {
                            goto label1;
                        } else {
                            goto label2;
                        }
                        
                    }
                    
                    if (!(checkAlreadyHaveDogRacePrize(overlayScreenTable.cellIndex))) {
label1:
                        initializeDialogueSession(0, DIALOGUE_FESTIVAL_OVERLAY_SELECTIONS, 11, DIALOGUE_KEEP_MESSAGE_BOX_OPEN);
                        overlayScreenTable.screenState = RACE_GIFTS_CONFIRM_DIALOGUE;
label3:
                        playSfx(SELECT_1_SFX);
                        set = TRUE;
                        
                    } else {
label2:
                        initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 36, 0);
                        overlayScreenTable.screenState = RACE_GIFTS_ALREADY_HAVE_MESSAGE;
                        set = TRUE;
                    }
                    
                }
                
            }
            
            break;
                
    }

    if (overlayScreenTable.screenState >= RACE_GIFTS_SELECT && checkButtonPressed(CONTROLLER_1, BUTTON_B) && !set) {
        resetAnimationState(CURSOR_HAND);
        updateSpriteAlpha(PRIZE_SCREEN_BACKGROUND, 0, 24);
        updateSpriteAlpha(PRIZE_SCREEN_GIFTS, 0, 24);
        updateSpriteAlpha(PRIZE_SCREEN_MEDAL_BALANCE_1, 0, 24);
        updateSpriteAlpha(PRIZE_SCREEN_MEDAL_BALANCE_2, 0, 24);
        deactivateNumberSprites(2);
        overlayScreenTable.screenState = RACE_GIFTS_FADE_OUT;
        playSfx(CLOSE_SFX);
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", checkAlreadyHaveHorseRacePrize);

bool checkAlreadyHaveHorseRacePrize(u8 prize) {

    bool result = FALSE;
    
    switch (prize) {
        
        case HORSE_RACE_PRIZE_STABLE:
            if (checkLifeEventBit(HAVE_STABLE)) {
                result = TRUE;
            }
            break;
        case HORSE_RACE_PRIZE_STUFFED_HORSE:
            if (checkLifeEventBit(HAVE_STUFFED_HORSE)) {
                result = TRUE;
            }
            break;
        case HORSE_RACE_PRIZE_STAMINA_CARROT:
            if (checkHaveKeyItem(STAMINA_CARROT)) {
                result = TRUE;
            }
            break;
        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", handleGetHorseRacePrize);

void handleGetHorseRacePrize(u8 prize) {

    switch (prize) {                              
        case HORSE_RACE_PRIZE_STABLE:
            setLifeEventBit(HAVE_STABLE);
            adjustHorseAffection(10);
            break;
        case HORSE_RACE_PRIZE_STUFFED_HORSE:
            setLifeEventBit(HAVE_STUFFED_HORSE);
            break;
        case HORSE_RACE_PRIZE_STAMINA_CARROT:
            acquireKeyItem(STAMINA_CARROT);
            break;
        }
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", checkAlreadyHaveDogRacePrize);

bool checkAlreadyHaveDogRacePrize(u8 prize) {

    bool result = FALSE;

    switch (prize) {
        case DOG_RACE_PRIZE_DOG_HOUSE:
            if (checkLifeEventBit(HAVE_NEW_DOG_HOUSE)) {
                result = TRUE;
            }
            break;
        case DOG_RACE_PRIZE_CUTE_CLOCK:
            if (checkLifeEventBit(HAVE_CUTE_CLOCK)) {
                result = TRUE;
            }
            break;
        case DOG_RACE_PRIZE_LUMBER:
            break;
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", handleGetDogRacePrize);

void handleGetDogRacePrize(u8 prize) {

    switch (prize) {                              
        case DOG_RACE_PRIZE_DOG_HOUSE:
            setLifeEventBit(HAVE_NEW_DOG_HOUSE);
            adjustDogAffection(10);
            return;
        case DOG_RACE_PRIZE_CUTE_CLOCK:
            setLifeEventBit(HAVE_CUTE_CLOCK);
            return;
        case DOG_RACE_PRIZE_LUMBER:
            gLumber += adjustValue(gLumber, 500, MAX_LUMBER);
            return;
        }
    
}

/* end horse/dog race functions */


/* lottery/raffle */ 

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadLotteryScreenCallback);

void loadLotteryScreenCallback(void) {
    
    openOverlayScreen();
    
    dmaSprite(CHECKERBOARD_BACKGROUND, (u32)&_checkerboardBackgroundTextureSegmentRomStart, (u32)&_checkerboardBackgroundTextureSegmentRomEnd, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomStart, (u32)&_checkerboardBackgroundAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_BACKGROUND_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_BACKGROUND_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_BACKGROUND_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(CHECKERBOARD_BACKGROUND, 0.0f, 0.0f, 0.0f);
    setSpriteScale(CHECKERBOARD_BACKGROUND, 2.0f, 2.0f, 1.0f);
    setBilinearFiltering(CHECKERBOARD_BACKGROUND, TRUE);
    setSpriteColor(CHECKERBOARD_BACKGROUND, 255, 255, 255, 255);
    startSpriteAnimation(CHECKERBOARD_BACKGROUND, 0, 0);
    
    overlayScreenTable.cellIndex = 0;
    overlayScreenTable.previousCellIndex = 0;
    overlayScreenTable.pageNumber = 0;
    overlayScreenTable.selectedCellIndex = NO_CELL_SELECTED;
    overlayScreenTable.screenState = LOTTERY_LOAD_SPRITES;
    
    setMainLoopCallbackFunctionIndex(LOTTERY);
    
}

// winter lottery

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", loadLotteryScreenSprites);

void loadLotteryScreenSprites(void) {
    
    dmaSprite(PRIZE_SCREEN_BACKGROUND, (u32)&_photoLargeTextureSegmentRomStart, (u32)&_photoLargeTextureSegmentRomEnd, (u32)&_photoLargeAssetsIndexSegmentRomStart, (u32)&_photoLargeAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_SNAPSHOT_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_SNAPSHOT_PALETTE, (u16*)OVERLAY_SCREEN_SNAPSHOT_ANIM_METADATA, (u32*)OVERLAY_SCREEN_SNAPSHOT_TEXTURE_TO_PALETTE_LOOKUP, NULL, 0, FALSE);
    setSpriteViewSpacePosition(PRIZE_SCREEN_BACKGROUND, 0.0f, 0.0f, 8.0f);
    setSpriteColor(PRIZE_SCREEN_BACKGROUND, 255, 255, 255, 0);
    setSpriteBlendMode(PRIZE_SCREEN_BACKGROUND, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(PRIZE_SCREEN_BACKGROUND, TRUE);
    startSpriteAnimation(PRIZE_SCREEN_BACKGROUND, 0, 0);
    
    dmaSprite(LOTTERY_PRIZE_RANKS, (u32)&_prizeScreenTextureSegmentRomStart, (u32)&_prizeScreenTextureSegmentRomEnd, (u32)&_prizeScreenAssetsIndexSegmentRomStart, (u32)&_prizeScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(LOTTERY_PRIZE_RANKS, 0.0f, 0.0f, 8.0f);
    setSpriteColor(LOTTERY_PRIZE_RANKS, 255, 255, 255, 0);
    setSpriteBlendMode(LOTTERY_PRIZE_RANKS, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(LOTTERY_PRIZE_RANKS, TRUE);
    startSpriteAnimation(LOTTERY_PRIZE_RANKS, 3, 0);
    
    dmaSprite(LOTTERY_PRIZE_NAMES, (u32)&_prizeScreenTextureSegmentRomStart, (u32)&_prizeScreenTextureSegmentRomEnd, (u32)&_prizeScreenAssetsIndexSegmentRomStart, (u32)&_prizeScreenAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)OVERLAY_SCREEN_TEXTURE_BUFFER, NULL, (u16*)OVERLAY_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)OVERLAY_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)OVERLAY_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    setSpriteViewSpacePosition(LOTTERY_PRIZE_NAMES, 0.0f, 0.0f, 8.0f);
    setSpriteColor(LOTTERY_PRIZE_NAMES, 255, 255, 255, 0);
    setSpriteBlendMode(LOTTERY_PRIZE_NAMES, SPRITE_BLEND_ALPHA_MODULATED);
    setBilinearFiltering(LOTTERY_PRIZE_NAMES, TRUE);
    
    if (gBaseMapIndex == FLOWER_SHOP) {
        startSpriteAnimation(LOTTERY_PRIZE_NAMES, 0, 0);
    } else {
        startSpriteAnimation(LOTTERY_PRIZE_NAMES, 1, 0);
    }
    
    fadeInLotterySprites();
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeInLotteryElements);

void fadeInLotterySprites(void) {
    updateSpriteAlpha(PRIZE_SCREEN_BACKGROUND, 255, 24);
    updateSpriteAlpha(LOTTERY_PRIZE_RANKS, 255, 24);
    updateSpriteAlpha(LOTTERY_PRIZE_NAMES, 255, 24);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", fadeOutLotteryElements);

void fadeOutLotterySprites(void) {
    updateSpriteAlpha(PRIZE_SCREEN_BACKGROUND, 0, 24);
    updateSpriteAlpha(LOTTERY_PRIZE_RANKS, 0, 24);
    updateSpriteAlpha(LOTTERY_PRIZE_NAMES, 0, 24);
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", lotteryScreenCallback);

void lotteryScreenCallback(void) {

    switch (overlayScreenTable.screenState) {

        case LOTTERY_LOAD_SPRITES:
            loadLotteryScreenSprites();
            overlayScreenTable.screenState = LOTTERY_FADE_IN;
            break;
        
        case LOTTERY_FADE_IN:
            
            if (checkSpriteRGBAUpdateFinished(LOTTERY_PRIZE_RANKS)) {
                
                setMessageBoxViewSpacePosition(MAIN_MESSAGE_BOX_INDEX, 24.0f, -64.0f, 352.0f);
                setMessageBoxSpriteIndices(MAIN_MESSAGE_BOX_INDEX, 0, 0, 0);
                setMessageBoxInterpolationWithFlags(MAIN_MESSAGE_BOX_INDEX, -4, TEXT_RENDER_MODE_CHARACTER);
                
                if (gBaseMapIndex == FLOWER_SHOP) {
                    initializeDialogueSession(0, DIALOGUE_FESTIVAL_OVERLAY_SELECTIONS, 4, DIALOGUE_KEEP_MESSAGE_BOX_OPEN);
                } else {
                    initializeDialogueSession(0, DIALOGUE_FESTIVAL_OVERLAY_SELECTIONS, 10, DIALOGUE_KEEP_MESSAGE_BOX_OPEN);
                }
                
                overlayScreenTable.screenState = LOTTERY_OPENING_DIALOGUE;

            }
            
            break;
        
        case LOTTERY_OPENING_DIALOGUE:

            if (checkAllDialoguesCompleted()) {
                
                if (!(getSelectedMenuRow(0))) {
                    
                    dialogues[0].sessionManager.flags &= ~DIALOGUE_KEEP_MESSAGE_BOX_OPEN;
                    
                    closeDialogueSession(0);
                    overlayScreenTable.screenState = LOTTERY_DRAW_PRIZE;
                    
                    playSfx(BELL_SFX);
                    
                    if (gBaseMapIndex == FLOWER_SHOP) {
                        flowerShopPoints += adjustValue(flowerShopPoints, -10, MAX_FLOWER_SHOP_POINTS);
                    } else {
                        bakeryCardPoints += adjustValue(bakeryCardPoints, -10, MAX_BAKERY_CARD_POINTS);
                    }
                    

                } else {
                    
                    if (gBaseMapIndex == FLOWER_SHOP) {
                        initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 61, 0);
                    } else {
                        initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 69, 0);
                    }
                
                    overlayScreenTable.screenState = LOTTERY_CLOSING_MESSAGE;

                }
                
            
            }
            
            break;
        
        case LOTTERY_CLOSING_MESSAGE:

            // check if a message box has flag 4 set
            if (checkAnyMessageBoxTextFinished()) {
                
                resetMessageBoxAnimation(MAIN_MESSAGE_BOX_INDEX);
                
                resetAnimationState(CURSOR_HAND);
                
                updateSpriteAlpha(PRIZE_SCREEN_BACKGROUND, 0, 24);
                updateSpriteAlpha(LOTTERY_PRIZE_RANKS, 0, 24);
                updateSpriteAlpha(LOTTERY_PRIZE_NAMES, 0, 24);
                
                overlayScreenTable.screenState = LOTTERY_FADE_OUT;

            }
            
            break;
        
        case LOTTERY_FADE_OUT:
        
            if (checkSpriteRGBAUpdateFinished(LOTTERY_PRIZE_RANKS)) {
                closeOverlayScreen();
                overlayScreenTable.screenState = LOTTERY_EXIT;
            }

            break;
        
        case LOTTERY_EXIT:
            deactivateSprite(CHECKERBOARD_BACKGROUND);
            exitOverlayScreen();
            resumeGameplay();

            break;
        
        case LOTTERY_DRAW_PRIZE:
            
            if (gAudioSequences[1].flags == 0) {

                if (gBaseMapIndex == FLOWER_SHOP) {

                    switch (getRandomNumberInRange(0, 4)) {

                        case FLOWER_SHOP_PRIZE_CUSHION:     
                            
                            if (!(checkAlreadyHaveFlowerShopPrize(FLOWER_SHOP_PRIZE_CUSHION))) {
                                initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 56, 0);
                                overlayScreenTable.screenState = LOTTERY_CLOSING_MESSAGE;
                                handleGetFlowerShopPrize(FLOWER_SHOP_PRIZE_CUSHION);
                            } else {
                                initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 60, 0);
                                overlayScreenTable.screenState = LOTTERY_CLOSING_MESSAGE;
                                handleGetFlowerShopPrize(FLOWER_SHOP_PRIZE_MOON_DROP_SEEDS);
                            }
                            
                            break;
                        
                    case FLOWER_SHOP_PRIZE_FLOWER_BATH_CRYSTALS:               
                        
                        if (!(checkAlreadyHaveFlowerShopPrize(FLOWER_SHOP_PRIZE_FLOWER_BATH_CRYSTALS))) {
                            initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 57, 0);
                            overlayScreenTable.screenState = LOTTERY_CLOSING_MESSAGE;
                            handleGetFlowerShopPrize(FLOWER_SHOP_PRIZE_FLOWER_BATH_CRYSTALS);
                        } else {
                            initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 60, 0);
                            overlayScreenTable.screenState = LOTTERY_CLOSING_MESSAGE;
                            handleGetFlowerShopPrize(FLOWER_SHOP_PRIZE_MOON_DROP_SEEDS);
                        }
                        
                        break;
                        
                    case FLOWER_SHOP_PRIZE_CALENDAR_STICKERS:                             
                        
                        if (!(checkAlreadyHaveFlowerShopPrize(FLOWER_SHOP_PRIZE_CALENDAR_STICKERS))) {
                            initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 58, 0);
                            overlayScreenTable.screenState = LOTTERY_CLOSING_MESSAGE;
                            handleGetFlowerShopPrize(FLOWER_SHOP_PRIZE_CALENDAR_STICKERS);
                        } else {
                            initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 60, 0);
                            overlayScreenTable.screenState = LOTTERY_CLOSING_MESSAGE;
                            handleGetFlowerShopPrize(FLOWER_SHOP_PRIZE_MOON_DROP_SEEDS);
                        }
                        
                        break;
                        
                    case FLOWER_SHOP_PRIZE_PINK_CAT_MINT_SEEDS: 
                        
                        if (!(checkAlreadyHaveFlowerShopPrize(FLOWER_SHOP_PRIZE_PINK_CAT_MINT_SEEDS))) {
                            initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 59, 0);
                            overlayScreenTable.screenState = LOTTERY_CLOSING_MESSAGE;
                            handleGetFlowerShopPrize(FLOWER_SHOP_PRIZE_PINK_CAT_MINT_SEEDS);
                        } else {
                            initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 60, 0);
                            overlayScreenTable.screenState = LOTTERY_CLOSING_MESSAGE;
                            handleGetFlowerShopPrize(FLOWER_SHOP_PRIZE_MOON_DROP_SEEDS);
                        }
                        
                        break;

                    case FLOWER_SHOP_PRIZE_MOON_DROP_SEEDS:   
                        initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 60, 0);
                        overlayScreenTable.screenState = LOTTERY_CLOSING_MESSAGE;
                        handleGetFlowerShopPrize(FLOWER_SHOP_PRIZE_MOON_DROP_SEEDS);
                        
                        break;                        
                    
                    }
                    
                } else {
                    
                    switch (getRandomNumberInRange(0, 4)) {      
                        
                        case BAKERY_PRIZE_TABLECLOTH:                             
                            
                            if (!(checkAlreadyHaveBakeryPrize(BAKERY_PRIZE_TABLECLOTH))) {
                                initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 64, 0);
                                overlayScreenTable.screenState = LOTTERY_CLOSING_MESSAGE;
                                handleGetBakeryPrize(BAKERY_PRIZE_TABLECLOTH);
                            } else {
                                initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 68, 0);
                                overlayScreenTable.screenState = LOTTERY_CLOSING_MESSAGE;
                                handleGetBakeryPrize(BAKERY_PRIZE_COOKIES);
                            }
                            
                            break;
                        
                        case BAKERY_PRIZE_MUG:                             
                            
                            if (!(checkAlreadyHaveBakeryPrize(BAKERY_PRIZE_MUG))) {
                                initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 65, 0);
                                overlayScreenTable.screenState = LOTTERY_CLOSING_MESSAGE;
                                handleGetBakeryPrize(BAKERY_PRIZE_MUG);
                            } else {
                                initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 68, 0);
                                overlayScreenTable.screenState = LOTTERY_CLOSING_MESSAGE;
                                handleGetBakeryPrize(BAKERY_PRIZE_COOKIES);
                            }
                        
                            break;
                        
                        case BAKERY_PRIZE_LUNCHEON_MAT:                             
                            
                            if (!(checkAlreadyHaveBakeryPrize(BAKERY_PRIZE_LUNCHEON_MAT))) {
                                initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 66, 0);
                                overlayScreenTable.screenState = LOTTERY_CLOSING_MESSAGE;
                                handleGetBakeryPrize(BAKERY_PRIZE_LUNCHEON_MAT);
                            } else {
                                initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 68, 0);
                                overlayScreenTable.screenState = LOTTERY_CLOSING_MESSAGE;
                                handleGetBakeryPrize(BAKERY_PRIZE_COOKIES);
                            }
                            
                            break;
                        
                        case BAKERY_PRIZE_HONEY:            
                            
                            if (!(checkAlreadyHaveBakeryPrize(BAKERY_PRIZE_HONEY))) {
                                initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 67, 0);
                                overlayScreenTable.screenState = LOTTERY_CLOSING_MESSAGE;
                                handleGetBakeryPrize(BAKERY_PRIZE_HONEY);
                            } else {
                                initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 68, 0);
                                overlayScreenTable.screenState = LOTTERY_CLOSING_MESSAGE;
                                handleGetBakeryPrize(BAKERY_PRIZE_COOKIES);
                            }
                        
                            break;
                        
                        case BAKERY_PRIZE_COOKIES:                             
                            initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, FESTIVALS_TEXT_INDEX, 68, 0);
                            overlayScreenTable.screenState = LOTTERY_CLOSING_MESSAGE;
                            handleGetBakeryPrize(BAKERY_PRIZE_COOKIES);

                            break;
                            
                        }
                }
                
            }
            
            break;
        
        default:
            break;
   
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", checkAlreadyHaveFlowerShopPrize);

bool checkAlreadyHaveFlowerShopPrize(u8 prize) {

    bool result = FALSE;
    
    switch (prize) {
        case FLOWER_SHOP_PRIZE_PINK_CAT_MINT_SEEDS:
        case FLOWER_SHOP_PRIZE_MOON_DROP_SEEDS:
            break;
        case FLOWER_SHOP_PRIZE_CUSHION:
            if (checkLifeEventBit(HAVE_CUSHION)) {
                result = TRUE;
            }
            break;
        case FLOWER_SHOP_PRIZE_FLOWER_BATH_CRYSTALS:
            if (checkHaveKeyItem(FLOWER_BATH_CRYSTALS)) {
                result = TRUE;
            }
            break;
        case FLOWER_SHOP_PRIZE_CALENDAR_STICKERS:
            if (checkLifeEventBit(WON_CALENDAR_STICKERS_FROM_RAFFLE)) {
                result = TRUE;
            }
            break;
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", handleGetFlowerShopPrize);

void handleGetFlowerShopPrize(u8 prize) {

    switch (prize) {
        case FLOWER_SHOP_PRIZE_CUSHION:
            setLifeEventBit(HAVE_CUSHION);
            break;
        case FLOWER_SHOP_PRIZE_FLOWER_BATH_CRYSTALS:
            acquireKeyItem(FLOWER_BATH_CRYSTALS);
            break;
        case FLOWER_SHOP_PRIZE_CALENDAR_STICKERS:
            setLifeEventBit(WON_CALENDAR_STICKERS_FROM_RAFFLE);
            break;
        case FLOWER_SHOP_PRIZE_PINK_CAT_MINT_SEEDS:
            storeTool(PINK_CAT_MINT_SEEDS);
            pinkCatMintSeedsQuantity += adjustValue(pinkCatMintSeedsQuantity, 1, MAX_SEEDS);
            break;
        case FLOWER_SHOP_PRIZE_MOON_DROP_SEEDS:
            storeTool(MOON_DROP_SEEDS);
            moondropSeedsQuantity += adjustValue(moondropSeedsQuantity, 1, MAX_SEEDS);
        default:
            break;
    }

} 

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", checkAlreadyHaveBakeryPrize);

bool checkAlreadyHaveBakeryPrize(u8 prize) {

    bool result = FALSE;
    
    switch (prize) {

        case BAKERY_PRIZE_TABLECLOTH:
            if (checkLifeEventBit(HAVE_TABLECLOTH)) {
                result = TRUE;
            }
            break;
 
        case BAKERY_PRIZE_MUG:
             if (checkLifeEventBit(HAVE_MUG)) {
                 result = TRUE;
             }
            break;
        
        case BAKERY_PRIZE_LUNCHEON_MAT:
             if (checkLifeEventBit(HAVE_LUNCHEON_MAT)) {
                 result = TRUE;
             }
            break;
        case BAKERY_PRIZE_HONEY:
             if (!checkHaveTool(EMPTY_BOTTLE)) {
                 result = TRUE;
             }
            break;
        case BAKERY_PRIZE_COOKIES:
            break;
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/overlayScreens", handleGetBakeryPrize);

void handleGetBakeryPrize(u8 prize) {

    switch (prize) {
        
        case BAKERY_PRIZE_TABLECLOTH:
            
            setLifeEventBit(HAVE_TABLECLOTH);
            
            if (checkLifeEventBit(MARRIED) && gWife == MARIA) {
                npcAffection[MARIA] += adjustValue(npcAffection[MARIA], 10, MAX_AFFECTION);
            }
            if (checkLifeEventBit(MARRIED) && gWife == POPURI) {
                npcAffection[POPURI] += adjustValue(npcAffection[POPURI], 10, MAX_AFFECTION);
            }
            if (checkLifeEventBit(MARRIED) && gWife == ELLI) {
                npcAffection[ELLI] += adjustValue(npcAffection[ELLI], 10, MAX_AFFECTION);
            }
            if (checkLifeEventBit(MARRIED) && gWife == ANN) {
                npcAffection[ANN] += adjustValue(npcAffection[ANN], 10, MAX_AFFECTION);
            }
            if (checkLifeEventBit(MARRIED) && gWife == KAREN) {
                npcAffection[KAREN] += adjustValue(npcAffection[KAREN], 10, MAX_AFFECTION);
            }
            
            break;

        case BAKERY_PRIZE_MUG:
            
            setLifeEventBit(HAVE_MUG);
            
            if (checkLifeEventBit(MARRIED) && gWife == MARIA) {
                npcAffection[MARIA] += adjustValue(npcAffection[MARIA], 8, MAX_AFFECTION);
            }
            if (checkLifeEventBit(MARRIED) && gWife == POPURI) {
                npcAffection[POPURI] += adjustValue(npcAffection[POPURI], 8, MAX_AFFECTION);
            }
            if (checkLifeEventBit(MARRIED) && gWife == ELLI) {
                npcAffection[ELLI] += adjustValue(npcAffection[ELLI], 8, MAX_AFFECTION);
            }
            if (checkLifeEventBit(MARRIED) && gWife == ANN) {
                npcAffection[ANN] += adjustValue(npcAffection[ANN], 8, MAX_AFFECTION);
            }
            if (checkLifeEventBit(MARRIED) && gWife == KAREN) {
                npcAffection[KAREN] += adjustValue(npcAffection[KAREN], 8, MAX_AFFECTION);
            }
            
            break;

        case BAKERY_PRIZE_LUNCHEON_MAT:
            setLifeEventBit(HAVE_LUNCHEON_MAT);
            break;
        
        case BAKERY_PRIZE_HONEY:
            
            if (checkHaveTool(EMPTY_BOTTLE)) {
                gPlayer.bottleContents = BOTTLE_CONTENTS_HONEY;
            } else {
                gPlayer.heldItem = COOKIES_HELD_ITEM;
            }
            break;
        
        case BAKERY_PRIZE_COOKIES:
            gPlayer.heldItem = COOKIES_HELD_ITEM;
            break;
    
    }
    
}