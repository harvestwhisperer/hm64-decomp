#ifndef _OVERLAY_SCREEN_H
#define _OVERLAY_SCREEN_H

#include "common.h"

// overlayScreenTable.screenState
// shared by most screens
#define OVERLAY_STATE_LOAD 0
#define OVERLAY_STATE_FADE_IN 1
#define OVERLAY_STATE_FADE_OUT 2
#define OVERLAY_STATE_EXIT 3
#define OVERLAY_STATE_WAIT_FOR_MESSAGE 4 // pause, toolbox, freezer, cabinet, kitchen picture, calendar, recipe book, album
#define OVERLAY_STATE_DISPLAYED 4 // estimate, race results
#define OVERLAY_STATE_SELECT 5 // kitchen picture, recipe book, album

// pause screen
#define TOOL_SLOTS 5
#define BELONGINGS 6
#define KEY_ITEMS 7
#define PAUSE_SCREEN_FADE_OUT_TO_MAP 8
#define PAUSE_SCREEN_LOAD_MAP 9

// toolbox
#define TOOLBOX_TOOL_SLOTS 5
#define TOOLBOX_PLAYER_TOOL_SLOTS 6

// freezer
#define FREEZER_SLOTS 5
#define FREEZER_BELONGINGS 6

// cabinet
#define CABINET_SLOTS 5
#define CABINET_BELONGINGS 101

// house extensions
#define HOUSE_EXTENSIONS_CONFIRM_DIALOGUE 4
#define HOUSE_EXTENSIONS_CONFIRM_RESULT 5
#define HOUSE_EXTENSIONS_ALREADY_BUILT 6
#define HOUSE_EXTENSIONS_SELECT 7

// calendar
#define CALENDAR_PICK_STICKER 5
#define CALENDAR_PLACE_STICKER 6

// village map (pause screen, Japanese version only)
#define VILLAGE_MAP_START 0
#define VILLAGE_MAP_FADE_IN 1
#define VILLAGE_MAP_DISPLAYED 2
#define VILLAGE_MAP_FADE_OUT 3
#define VILLAGE_MAP_EXIT 4

// race betting
#define RACE_BETTING_PICK_RACER 4
#define RACE_BETTING_CHANGE_BET 5
#define RACE_BETTING_OK 6

// race gifts
#define RACE_GIFTS_LOAD_SPRITES 0
#define RACE_GIFTS_FADE_IN 1
#define RACE_GIFTS_FADE_OUT 2
#define RACE_GIFTS_CLOSING_MESSAGE 3
#define RACE_GIFTS_ALREADY_HAVE_MESSAGE 4
#define RACE_GIFTS_OPENING_DIALOGUE 5
#define RACE_GIFTS_EXIT 6
#define RACE_GIFTS_CONFIRM_DIALOGUE 7
#define RACE_GIFTS_BUY 8
#define RACE_GIFTS_SELECT 9

// lottery
#define LOTTERY_LOAD_SPRITES 0
#define LOTTERY_FADE_IN 1
#define LOTTERY_FADE_OUT 2
#define LOTTERY_CLOSING_MESSAGE 3
#define LOTTERY_OPENING_DIALOGUE 4
#define LOTTERY_EXIT 5
#define LOTTERY_DRAW_PRIZE 6

#define HORSE_RACE_PRIZE_STABLE 0
#define HORSE_RACE_PRIZE_STUFFED_HORSE 1
#define HORSE_RACE_PRIZE_STAMINA_CARROT 2

#define DOG_RACE_PRIZE_DOG_HOUSE 0
#define DOG_RACE_PRIZE_CUTE_CLOCK 1
#define DOG_RACE_PRIZE_LUMBER 2

#define FLOWER_SHOP_PRIZE_CUSHION 0
#define FLOWER_SHOP_PRIZE_FLOWER_BATH_CRYSTALS 1
#define FLOWER_SHOP_PRIZE_CALENDAR_STICKERS 2
#define FLOWER_SHOP_PRIZE_PINK_CAT_MINT_SEEDS 3
#define FLOWER_SHOP_PRIZE_MOON_DROP_SEEDS 4

#define BAKERY_PRIZE_TABLECLOTH 0
#define BAKERY_PRIZE_MUG 1
#define BAKERY_PRIZE_LUNCHEON_MAT 2
#define BAKERY_PRIZE_HONEY 3
#define BAKERY_PRIZE_COOKIES 4

#define MAX_MEDALS 9999
#define MAX_RACE_BET 99
#define RACE_BET_COST 50

#define NO_CELL_SELECTED 0xFF
// cell of the tool or item in the player's hands; cells 0-7 are the slots
#define CURRENT_ITEM_CELL 8

#define CALENDAR_NO_STICKER 0xFF

// setItemDescriptionVariable
#define ITEM_DESCRIPTION_TOOL 0
#define ITEM_DESCRIPTION_HELD_ITEM 1
#define ITEM_DESCRIPTION_KEY_ITEM 2

// =============================================================================
// UI Coordinate System
// =============================================================================
// Screen resolution: 320x240
// Coordinate origin: center of screen (0, 0)
// X range: -160 (left) to +160 (right)
// Y range: -120 (bottom) to +120 (top)
#define SCREEN_CENTER_X     0.0f
#define SCREEN_CENTER_Y     0.0f
#define SCREEN_LEFT        -160.0f
#define SCREEN_RIGHT        160.0f
#define SCREEN_TOP          120.0f
#define SCREEN_BOTTOM      -120.0f

// =============================================================================
// Inventory Grid System (35px spacing)
// =============================================================================
// Used for tools, belongings, and storage screens
#define UI_GRID_SPACING     35.0f
// Pause screen inventory grid (left-aligned)
#define PAUSE_GRID_BASE_X  -74.0f
#define PAUSE_GRID_X(col)  (PAUSE_GRID_BASE_X + (col) * UI_GRID_SPACING)
// Toolbox/Freezer/Cabinet grid (center-aligned)
#define STORAGE_GRID_BASE_X -32.0f
#define STORAGE_GRID_X(col) (STORAGE_GRID_BASE_X + (col) * UI_GRID_SPACING)
// Y positions for inventory rows
#define UI_ROW_TOP          33.0f
#define UI_ROW_UPPER        -2.0f
#define UI_ROW_LOWER       -47.0f
#define UI_ROW_BOTTOM      -82.0f
// Current/held item positions
#define UI_HELD_ITEM_Y      80.0f
#define UI_CURRENT_TOOL_X  -28.0f
#define UI_HELD_ITEM_X      20.0f
#define UI_STORAGE_HELD_X   0.0f

// =============================================================================
// Key Items Grid (38px X spacing, 37px Y spacing)
// =============================================================================
#define KEY_ITEMS_BASE_X    77.0f
#define KEY_ITEMS_SPACING_X 38.0f
#define KEY_ITEMS_X(col)   (KEY_ITEMS_BASE_X + (col) * KEY_ITEMS_SPACING_X)
#define KEY_ITEMS_BASE_Y    31.0f
#define KEY_ITEMS_SPACING_Y 37.0f
#define KEY_ITEMS_Y(row)   (KEY_ITEMS_BASE_Y - (row) * KEY_ITEMS_SPACING_Y)

// =============================================================================
// Menu Cursor Positions
// =============================================================================
// Load game screen
#define LOAD_GAME_CURSOR_X_SELECT   -128.0f
#define LOAD_GAME_CURSOR_X_ACTION    96.0f
#define LOAD_GAME_SPACING_Y          44.0f
#define LOAD_GAME_BASE_Y             42.0f
#define LOAD_GAME_Y(row)            (LOAD_GAME_BASE_Y - (row) * LOAD_GAME_SPACING_Y)
// Farm rankings cursor
#define FARM_RANK_CURSOR_X          -128.0f
#define FARM_RANK_SPACING_Y          32.0f
#define FARM_RANK_BASE_Y             32.0f
#define FARM_RANK_Y(row)            (FARM_RANK_BASE_Y - (row) * FARM_RANK_SPACING_Y)
// House extension cursor
#define HOUSE_EXT_CURSOR_X          -112.0f
#define HOUSE_EXT_SPACING_Y          16.0f
#define HOUSE_EXT_BASE_Y             32.0f
#define HOUSE_EXT_Y(row)            (HOUSE_EXT_BASE_Y - (row) * HOUSE_EXT_SPACING_Y)

// =============================================================================
// Power Nuts Display (16px spacing)
// =============================================================================
#define POWER_NUT_SPACING           16.0f
#define POWER_NUT_BASE_X           -72.0f
#define POWER_NUT_X(col)           (POWER_NUT_BASE_X + (col) * POWER_NUT_SPACING)

// =============================================================================
// Calendar Stickers
// =============================================================================

#define CALENDAR_STICKER_X_LEFT     108.0f
#define CALENDAR_STICKER_X_RIGHT    126.0f
#define CALENDAR_STICKER_SPACING_Y   24.0f
#define CALENDAR_STICKER_BASE_Y      30.0f
#define CALENDAR_STICKER_Y(row)     (CALENDAR_STICKER_BASE_Y - (row) * CALENDAR_STICKER_SPACING_Y)
      
// 0x801FB6F0
typedef struct {
    u8 cellIndex;
    u8 previousCellIndex;
    u8 pageNumber;
    u8 selectedCellIndex;
    u8 selectedPageNumber;
    u8 selectedScreenState;
    u8 screenState;
    u8 returnScreenState;
    u8 cursorColumn;
    u8 cursorRow;
    u8 calendarColumn;
    u8 calendarRow;
    u8 unk_C;
} OverlayScreenTable;

extern void closeOverlayScreen(void);
extern void loadTVCButtonIcons(void);
extern void updateTVCButtonsByChannel(void);     
extern void loadShopIcons(void);
extern void updateShopBuyAnimation(void);
extern void updateShopQuantityArrows(u8 maxQuantity);
extern void loadDiarySelectScreen(void);    
extern void fadeInLoadGameScreen(void);  
extern void setLoadGameScreenFullAlpha(void);
extern void fadeOutLoadGameScreen(void);
extern void setDiaryCursorPosition(u8 cursorIndex, u8 diaryHighlighted, u8 actionColumnHighlighted);
extern void updateDiaryHighlighted(u8 diaryHighlighted, u8 actionColumnHighlighted, u8 highlighted);
extern void animateDiarySelected(u8 diaryHighlighted, u8 actionColumnHighlighted);
extern void loadFarmRankingsListScreen(void);
extern void loadIndividualRankingScreen(u8 slot);
extern void fadeInFarmRankingScreen(void);
extern void fadeOutFarmRankingScreen(void);
extern void hideUpArrow(void);
extern void hideDownArrow(void);
extern void setFarmRankingScreenFullAlpha(void);
extern void setFarmRankingCursorPosition(u8 slot);
extern void updateHorseRaceContext(void);
extern void updateDogRaceContext(void);
extern void initializeRaceContext(void); 
extern void addRecipe(u16 bitIndex);
extern u32 checkRecipe(u16 bitIndex);
extern bool checkAlreadyHaveHorseRacePrize(bool);
extern bool checkAlreadyHaveDogRacePrize(bool); 

// main loop callback functions
extern void loadEstimateScreenCallback();
extern void loadKitchenPictureCallback();
extern void loadHouseExtensionsSelectionCallback();
extern void loadCalendarScreenCallback();
extern void loadRecipeBookScreenCallback();
extern void loadAlbumScreenCallback();
extern void loadPauseScreenCallback();
extern void pauseScreenCallback();
extern void loadToolboxScreenCallback();
extern void toolboxScreenCallback();
extern void loadFreezerScreenCallback();
extern void freezerScreenCallback();
extern void loadCabinetScreenCallback();
extern void cabinetScreenCallback();
extern void houseExtensionsSelectionScreenCallback();
extern void estimateScreenCallback();
extern void kitchenPictureScreenCallback();
extern void calendarScreenCallback();
extern void recipeBookScreenCallback();
extern void albumScreenCallback();
// extern void loadPauseScreenMapScreenCallback();
// extern void pauseScreenMapCallback();
extern void loadRaceBettingScreenCallback();
extern void raceBettingScreenCallback();
extern void loadRaceResultsScreenCallback();
extern void raceResultsScreenCallback();
extern void loadRaceGiftsScreenCallback();
extern void raceGiftsScreenCallback();
extern void loadLotteryScreenCallback();
extern void lotteryScreenCallback();

extern u8 cabinetItemSlots[32];
extern u8 calendarStickerGrid[5][7];
// FIXME: should be 2D array with [4][8]
extern u8 freezerItemSlots[32];

extern u32 medalBalance;

extern OverlayScreenTable overlayScreenTable;

#endif