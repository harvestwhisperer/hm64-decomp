#ifndef _MAIN_LOOP_H_
#define _MAIN_LOOP_H_

#include "common.h"

/* main loop callback function indices */
#define NO_OP 0
#define MAIN_GAME 1
#define MAP_LOAD 2
#define DREAM_CUTSCENES 3
#define SET_AUDIO_AND_LIGHTING 4
#define LEVEL_LOAD 5
#define EXIT_LEVEL 6
#define OVERLAY_SCREEN_LOAD 7
#define ROTATING 8
#define DIALOGUE 9
#define MESSAGE_BOX 10
#define END_CUTSCENE 11
#define DIALOGUE_SELECTION 12
#define END_OF_DAY_1 13
#define END_OF_DAY_2 14
#define WAIT_AUDIO_FINISH 15
#define END_OF_FESTIVAL_DAY_1 16
#define END_OF_FESTIVAL_DAY_2 17
#define TV 18
#define SHOP_DIALOGUE 19
#define PAUSE_SCREEN_LOAD 20
#define TOOLBOX_LOAD 21
#define FREEZER_LOAD 22
#define CABINET_LOAD 23
#define HOME_EXTENSIONS_SELECT_LOAD 24
#define ESTIMATE_LOAD 25
#define KITCHEN_PICTURE_LOAD 26
#define CALENDAR_LOAD 27
#define RECIPE_BOOK_LOAD 28
#define ALBUM_LOAD 29
#define PAUSE_SCREEN_MAP_LOAD 30
#define RACE_BETTING_LOAD 31
#define RACE_RESULTS_LOAD 32
#define RACE_GIFTS_LOAD 33
#define LOTTERY_LOAD 34
#define PAUSE_SCREEN 35
#define TOOLBOX 36
#define FREEZER 37
#define CABINET 38
#define HOME_EXTENSIONS_SELECT 39
#define ESTIMATE 40
#define KITCHEN_PICTURE 41
#define CALENDAR 42
#define RECIPE_BOOK 43
#define ALBUM 44
#define PAUSE_SCREEN_MAP 45
#define HORSE_RACE_BETTING 46
#define HORSE_RACE_RESULTS 47
#define HORSE_RACE_GIFTS 48
#define LOTTERY 49
#define TITLE_SCREEN 50
#define NAMING_SCREEN_LOAD 51
#define NAMING_SCREEN 52
#define SELECT_GAME 53
#define FARM_RANKING_SCREEN 54
// 55 unknown
// 56 unknown

#define MAIN_LOOP_CALLBACK_FUNCTION_TABLE_SIZE 57

extern void mainLoop();

extern bool setMainLoopCallbackFunctionIndex(u16 callbackIndex); 
extern bool registerMainLoopCallback(u16 index, void *(func)());

extern u8 gfxRetraceCallback(int);
extern void gfxBufferSwap(void *gfxTask);
extern void gfxPreNMICallback(void);

extern void noOpCallback(void);

extern volatile u16 mainLoopCallbackCurrentIndex;
extern void (* volatile mainLoopCallbacksTable[MAIN_LOOP_CALLBACK_FUNCTION_TABLE_SIZE])();

#endif