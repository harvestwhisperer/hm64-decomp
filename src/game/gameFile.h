#ifndef _LOAD_GAME_SCREEN_H_
#define _LOAD_GAME_SCREEN_H_

#include "common.h"

#define FARM_RANKING_SLOTS 5
#define FARM_RANKING_SLOTS_WITH_TEMP 7
#define FARM_RANKING_NAME_LENGTH 6
#define RANKING_TEMP_SLOT 5
// Swap slot index for sorting operations
#define RANKING_SWAP_SLOT 6

#define RANKING_FLAG_ACTIVE   1  
#define RANKING_FLAG_MARRIED  2  
#define RANKING_FLAG_HAVE_BABY 4  
#define RANKING_FLAG_HAVE_HORSE 8

#define GAME_SLOT_AVAILABLE 1
#define GAME_SLOT_ACTIVE 2

// controller pak note status
#define CONTROLLER_PAK_NOTE_AVAILABLE 1
#define CONTROLLER_PAK_NOTE_EXISTS    2

// loadDiarySlotData status
#define DIARY_SLOT_LOAD        0
#define DIARY_SLOT_EMPTY       1
#define DIARY_SLOT_UNAVAILABLE 2

#define DIARY_ACTION_DELETE       0
#define DIARY_ACTION_MOVE         1
#define DIARY_ACTION_FARM_RANKING 2
#define DIARY_ACTION_OK           3

#define SRAM_SIGNATURE_LENGTH 16
#define SAVE_DATA_SIZE 0x1000
#define FARM_RANKING_SRAM_OFFSET 0x4000
#define FARM_RANKING_DATA_SIZE 0x100

#define LOAD_GAME_ACTION_FADE_IN_DIARY      0
#define LOAD_GAME_ACTION_SELECT_DIARY       1
#define LOAD_GAME_ACTION_SELECT_COLUMN      2
#define LOAD_GAME_ACTION_PICK_DELETE_TARGET 3
#define LOAD_GAME_ACTION_PICK_MOVE_SOURCE   4
#define LOAD_GAME_ACTION_PICK_MOVE_DEST     5
#define LOAD_GAME_ACTION_LOAD_DIARY         6
#define LOAD_GAME_ACTION_RETURN_TO_TITLE    7
#define LOAD_GAME_ACTION_CONFIRM_DELETE     8
#define LOAD_GAME_ACTION_CONFIRM_MOVE       9
#define LOAD_GAME_ACTION_OPEN_RANKING       10
#define LOAD_GAME_ACTION_FADE_IN_COLUMN     11

#define FARM_RANKING_STATE_FADE_IN        0
#define FARM_RANKING_STATE_LIST           1
#define FARM_RANKING_STATE_OPEN_DETAIL    2
#define FARM_RANKING_STATE_DETAIL         3
#define FARM_RANKING_STATE_RETURN_TO_LIST 4
#define FARM_RANKING_STATE_EXIT           5

// D_801D6238
typedef struct {
    u8 controllerPakNoteNameA[20]; // 16-byte name ("HARVESTMOON") + 4-byte extension ("A")
    u8 controllerPakStatus;
    u8 controllerPakNoteNameB[20]; // same name, extension "B"
    u8 controllerPakStatusB;
    u8 controllerPakCodes[6]; // company code "E9", game code "NYWE"
    struct {
        s32 maxFiles;         
        s32 usedFiles;        
        s32 freeBytes;       
    } controllerPakInfo;
    u8 controllerPakOpened;
    u8 controllerPakEnabled;
    u8 unk_3E;
    u8 unk_3F;
    u8 playerNames[4][6];
    u8 dateNumbers[4][2];
#ifdef _JP
    u8 seasonNames[4][1];
#else
    u8 seasonNames[4][6];
#endif
    u8 dateEndings[4][2];  // "st" or "rd" strings
    u8 flags[4];
    u8 diaryHighlighted;
    u8 actionColumnHighlighted;
    u8 moveSourceDiary;
    u8 showControllerPakScreen; 
    u8 moveSourceIsControllerPak;
    u8 action; // move/delete
} LoadGameScreenContext;

// 0x801FB708
typedef struct {
    u8 farmNames[FARM_RANKING_SLOTS][FARM_RANKING_NAME_LENGTH];   
    u8 tempFarmName[FARM_RANKING_NAME_LENGTH];                    
    u8 swapFarmName[FARM_RANKING_NAME_LENGTH];                    
    u8 playerNames[FARM_RANKING_SLOTS][FARM_RANKING_NAME_LENGTH];        
    u8 tempPlayerName[FARM_RANKING_NAME_LENGTH];                         
    u8 swapPlayerName[FARM_RANKING_NAME_LENGTH];                         
    u8 wifeNames[FARM_RANKING_SLOTS][FARM_RANKING_NAME_LENGTH];          
    u8 tempWifeName[FARM_RANKING_NAME_LENGTH];                           
    u8 swapWifeName[FARM_RANKING_NAME_LENGTH];                           
    u8 babyNames[FARM_RANKING_SLOTS][FARM_RANKING_NAME_LENGTH];          
    u8 tempBabyName[FARM_RANKING_NAME_LENGTH];                           
    u8 swapBabyName[FARM_RANKING_NAME_LENGTH];                           
    u8 dogNames[FARM_RANKING_SLOTS][FARM_RANKING_NAME_LENGTH];           
    u8 tempDogName[FARM_RANKING_NAME_LENGTH];                            
    u8 swapDogName[FARM_RANKING_NAME_LENGTH];                            
    u8 horseNames[FARM_RANKING_SLOTS][FARM_RANKING_NAME_LENGTH];         
    u8 tempHorseName[FARM_RANKING_NAME_LENGTH];                          
    u8 swapHorseName[FARM_RANKING_NAME_LENGTH];                          
    u8 years[FARM_RANKING_SLOTS_WITH_TEMP];                              
    u8 seasons[FARM_RANKING_SLOTS_WITH_TEMP];                            
    u8 mariaAffection[FARM_RANKING_SLOTS_WITH_TEMP];                     
    u8 popuriAffection[FARM_RANKING_SLOTS_WITH_TEMP];                    
    u8 elliAffection[FARM_RANKING_SLOTS_WITH_TEMP];                      
    u8 annAffection[FARM_RANKING_SLOTS_WITH_TEMP];                       
    u8 karenAffection[FARM_RANKING_SLOTS_WITH_TEMP];                     
    u8 harrisAffection[FARM_RANKING_SLOTS_WITH_TEMP];                    
    u8 grayAffection[FARM_RANKING_SLOTS_WITH_TEMP];                      
    u8 jeffAffection[FARM_RANKING_SLOTS_WITH_TEMP];                      
    u8 cliffAffection[FARM_RANKING_SLOTS_WITH_TEMP];                     
    u8 kaiAffection[FARM_RANKING_SLOTS_WITH_TEMP];                       
    u8 wifeAffection[FARM_RANKING_SLOTS_WITH_TEMP];               
    u8 babyAffection[FARM_RANKING_SLOTS_WITH_TEMP];                      
    u8 dogAffection[FARM_RANKING_SLOTS_WITH_TEMP];                       
    u8 horseAffection[FARM_RANKING_SLOTS_WITH_TEMP];                     
    u8 farmAnimalAffection[FARM_RANKING_SLOTS][8];                       
    u8 tempFarmAnimalAffection[8];                                       
    u8 swapFarmAnimalAffection1[4];                                      
    u8 swapFarmAnimalAffection2[4];                                      
    u8 chickenCounts[FARM_RANKING_SLOTS_WITH_TEMP];                      
    u32 cropsShipped[FARM_RANKING_SLOTS_WITH_TEMP];                      
    u32 eggsShipped[FARM_RANKING_SLOTS_WITH_TEMP];                       
    u32 milkShipped[FARM_RANKING_SLOTS_WITH_TEMP];                       
    u32 fishCaught[FARM_RANKING_SLOTS_WITH_TEMP];                        
    u32 gold[FARM_RANKING_SLOTS_WITH_TEMP];                              
    u16 grassTiles[FARM_RANKING_SLOTS_WITH_TEMP];                        
    u8 maxStamina[FARM_RANKING_SLOTS_WITH_TEMP];                         
    u8 photoCount[FARM_RANKING_SLOTS_WITH_TEMP];                         
    u8 recipeCount[FARM_RANKING_SLOTS_WITH_TEMP];                        
    u8 houseExtensions[FARM_RANKING_SLOTS_WITH_TEMP];                    
    u8 happiness[FARM_RANKING_SLOTS_WITH_TEMP];                          
    u8 wife[FARM_RANKING_SLOTS_WITH_TEMP];                          
    f32 scores[FARM_RANKING_SLOTS_WITH_TEMP];                            
    u8 flags[FARM_RANKING_SLOTS];                                        
    u8 tempFlags;                                                        
    u8 swapFlags;                                                        
    u8 cursorIndex;                                                      
    u8 pad2[4];                                                          
    u8 screenState;                                                      
} FarmRankingData;

extern FarmRankingData gFarmRankingData;

extern void initializeLoadGameScreen(bool returningFromRanking);
extern bool saveGameToSram(u8 saveSlot);
extern void gameSelectCallback(void);
extern void farmRankingScreenCallback(void);

extern u8 gCurrentGameIndex;

extern LoadGameScreenContext loadGameScreenContext;

#endif