#include "common.h"

#include "game/gameFile.h"

#include "system/controller.h"
#include "system/globalSprites.h"
#include "system/memory.h"
#include "system/message.h"
#include "system/numberSprites.h"

#include "game/animals.h"
#include "game/groundObjects.h"
#include "game/game.h"
#include "game/gameAudio.h"
#include "game/gameStart.h"
#include "game/gameStatus.h"
#include "game/initialize.h"
#include "game/items.h"
#include "game/level.h"
#include "game/namingScreen.h"
#include "game/npc.h"
#include "game/overlayScreens.h"
#include "game/player.h"
#include "game/shop.h"
#include "game/tv.h"
#include "game/time.h"
#include "game/title.h"
#include "game/weather.h"

#include "assetIndices/sequences.h"
#include "assetIndices/sfxs.h"
#include "assetIndices/sprites.h"

#include "buffers/buffers.h"

#include "mainLoop.h"

#include "ld_symbols.h"

// foward declarations
u8 loadGameFromSram(u8 saveSlot, u8 controllerPakEnabled);                 
void resetControllerPakState(void);
void handleSramOperation(u8 srcSlot, bool srcControllerPak, u8 destSlot, bool destControllerPak);
void deleteSaveSlot(u8 saveSlot, bool controllerPakEnabled);
void showDiarySelectScreen(u8 fadeIn, u8 diaryIndex);
void loadAllDiarySlots(void);
void setupDiaryMessageBoxes(void);
void loadDiarySlotData(u8 slot, u8 controllerPakEnabled, u8 status);
void clearFarmRankingSlot(u8 slot);
void loadFarmRankingScreen(void);
void setupRankingListMessageBoxes(u8 noFadeIn);                 
void setupRankingDetailMessageBoxes(u8 slot);                
void loadFarmRankingFromSram(u8 slot);                  
void saveFarmRankingToSram(u8 slot);          
void loadTempRankingFromSave(u8 saveSlot, u8 controllerPakEnabled);                              
void calculateFarmRankingScore(u8 slot);
void setRankingGrassTiles(u8 slot);               
void countRankingPhotos(u8 slot);                                 
void setRankingRecipeCount(u8 slot);
void countRankingHouseExtensions(u8 slot);                       
void sortFarmRankings();                                  
u8 findMatchingFarmRanking();      
void copyFarmRankingSlot(u8 destSlot, u8 srcSlot);
void swapFarmRankingSlots(u8 slotA, u8 slotB);
void initializeNewGameState(void);
 
// bss
LoadGameScreenContext loadGameScreenContext;
FarmRankingData gFarmRankingData;
u8 gCurrentGameIndex;
s32 farmRankingRawScore;

// unused
u32 unusedRankingScore3;
u32 unusedRankingScore1;
u32 unusedRankingScore2;

u32 D_801C3F3C;
u32 D_801C3F40;
u32 D_8016FFF0;
u32 D_8016FFF4;

// unused
u32 unusedRankingScore5;
u32 unusedRankingScore4;

// data
// "PACKINSOFT FARM2" in ASCII
u8 sramSignature[SRAM_SIGNATURE_LENGTH] = { 0x50, 0x41, 0x43, 0x4B, 0x49, 0x4E, 0x53, 0x4F, 0x46, 0x54, 0x20, 0x46, 0x41, 0x52, 0x4D, 0x32 };


#ifdef _JP
#define RANKING_LIST_NUMBER_X 34.0f
#define RANKING_DETAIL_NUMBER_X1 34.0f
#define RANKING_DETAIL_NUMBER_X2 -36.0f
#define RANKING_DETAIL_NUMBER_X3 106.0f
#else
#define RANKING_LIST_NUMBER_X 48.0f
#define RANKING_DETAIL_NUMBER_X1 48.0f
#define RANKING_DETAIL_NUMBER_X2 -26.0f
#define RANKING_DETAIL_NUMBER_X3 98.0f
#endif

/* helpers */

//INCLUDE_ASM("asm/nonmatchings/game/gameFile", initializeLoadGameScreen);

void initializeLoadGameScreen(bool returningFromRanking) {

    if (!returningFromRanking) {
        loadGameScreenContext.showControllerPakScreen = FALSE;
        loadGameScreenContext.actionColumnHighlighted = DIARY_ACTION_DELETE;
        loadGameScreenContext.action = LOAD_GAME_ACTION_FADE_IN_DIARY;
        loadGameScreenContext.diaryHighlighted = 0;
    } else {
        loadGameScreenContext.action = LOAD_GAME_ACTION_FADE_IN_COLUMN;
    }

#ifdef _JP
    loadGameScreenContext.controllerPakCodes[0] = 0x39;
    loadGameScreenContext.controllerPakCodes[1] = 0x39;
    loadGameScreenContext.controllerPakCodes[2] = 0x4E;
    loadGameScreenContext.controllerPakCodes[3] = 0x59;
    loadGameScreenContext.controllerPakCodes[4] = 0x57;
    loadGameScreenContext.controllerPakCodes[5] = 0x4A;

    loadGameScreenContext.controllerPakNoteNameA[0] = 0xCE;
    loadGameScreenContext.controllerPakNoteNameA[1] = 0xDE;
    loadGameScreenContext.controllerPakNoteNameA[2] = 0xB8;
    loadGameScreenContext.controllerPakNoteNameA[3] = 0xBC;
    loadGameScreenContext.controllerPakNoteNameA[4] = 0xDE;
    loadGameScreenContext.controllerPakNoteNameA[5] = 0xAE;
    loadGameScreenContext.controllerPakNoteNameA[6] = 0xB3;
    loadGameScreenContext.controllerPakNoteNameA[7] = 0x32;
    loadGameScreenContext.controllerPakNoteNameA[8] = 0;
    loadGameScreenContext.controllerPakNoteNameA[9] = 0;
    loadGameScreenContext.controllerPakNoteNameA[10] = 0;
    loadGameScreenContext.controllerPakNoteNameA[11] = 0;
    loadGameScreenContext.controllerPakNoteNameA[12] = 0;
    loadGameScreenContext.controllerPakNoteNameA[13] = 0;
    loadGameScreenContext.controllerPakNoteNameA[14] = 0;
    loadGameScreenContext.controllerPakNoteNameA[15] = 0;
    loadGameScreenContext.controllerPakNoteNameA[16] = 0x41;
    loadGameScreenContext.controllerPakNoteNameA[17] = 0;
    loadGameScreenContext.controllerPakNoteNameA[18] = 0;
    loadGameScreenContext.controllerPakNoteNameA[19] = 0;

    loadGameScreenContext.controllerPakNoteNameB[0] = 0xCE;
    loadGameScreenContext.controllerPakNoteNameB[1] = 0xDE;
    loadGameScreenContext.controllerPakNoteNameB[2] = 0xB8;
    loadGameScreenContext.controllerPakNoteNameB[3] = 0xBC;
    loadGameScreenContext.controllerPakNoteNameB[4] = 0xDE;
    loadGameScreenContext.controllerPakNoteNameB[5] = 0xAE;
    loadGameScreenContext.controllerPakNoteNameB[6] = 0xB3;
    loadGameScreenContext.controllerPakNoteNameB[7] = 0x32;
    loadGameScreenContext.controllerPakNoteNameB[8] = 0;
    loadGameScreenContext.controllerPakNoteNameB[9] = 0;
    loadGameScreenContext.controllerPakNoteNameB[10] = 0;
    loadGameScreenContext.controllerPakNoteNameB[11] = 0;
    loadGameScreenContext.controllerPakNoteNameB[12] = 0;
    loadGameScreenContext.controllerPakNoteNameB[13] = 0;
    loadGameScreenContext.controllerPakNoteNameB[14] = 0;
    loadGameScreenContext.controllerPakNoteNameB[15] = 0;
    loadGameScreenContext.controllerPakNoteNameB[16] = 0x42;
    loadGameScreenContext.controllerPakNoteNameB[17] = 0;
    loadGameScreenContext.controllerPakNoteNameB[18] = 0;
    loadGameScreenContext.controllerPakNoteNameB[19] = 0;
#else
    loadGameScreenContext.controllerPakCodes[0] = 0x45;
    loadGameScreenContext.controllerPakCodes[1] = 0x39;
    loadGameScreenContext.controllerPakCodes[2] = 0x4E;
    loadGameScreenContext.controllerPakCodes[3] = 0x59;
    loadGameScreenContext.controllerPakCodes[4] = 0x57;
    loadGameScreenContext.controllerPakCodes[5] = 0x45;

    loadGameScreenContext.controllerPakNoteNameA[0] = 0x48;
    loadGameScreenContext.controllerPakNoteNameA[1] = 0x41;
    loadGameScreenContext.controllerPakNoteNameA[2] = 0x52;
    loadGameScreenContext.controllerPakNoteNameA[3] = 0x56;
    loadGameScreenContext.controllerPakNoteNameA[4] = 0x45;
    loadGameScreenContext.controllerPakNoteNameA[5] = 0x53;
    loadGameScreenContext.controllerPakNoteNameA[6] = 0x54;
    loadGameScreenContext.controllerPakNoteNameA[7] = 0x4D;
    loadGameScreenContext.controllerPakNoteNameA[8] = 0x4F;
    loadGameScreenContext.controllerPakNoteNameA[9] = 0x4F;
    loadGameScreenContext.controllerPakNoteNameA[10] = 0x4E;
    loadGameScreenContext.controllerPakNoteNameA[11] = 0;
    loadGameScreenContext.controllerPakNoteNameA[12] = 0;
    loadGameScreenContext.controllerPakNoteNameA[13] = 0;
    loadGameScreenContext.controllerPakNoteNameA[14] = 0;
    loadGameScreenContext.controllerPakNoteNameA[15] = 0;
    loadGameScreenContext.controllerPakNoteNameA[16] = 0x41;
    loadGameScreenContext.controllerPakNoteNameA[17] = 0;
    loadGameScreenContext.controllerPakNoteNameA[18] = 0;
    loadGameScreenContext.controllerPakNoteNameA[19] = 0;

    loadGameScreenContext.controllerPakNoteNameB[0] = 0x48;
    loadGameScreenContext.controllerPakNoteNameB[1] = 0x41;
    loadGameScreenContext.controllerPakNoteNameB[2] = 0x52;
    loadGameScreenContext.controllerPakNoteNameB[3] = 0x56;
    loadGameScreenContext.controllerPakNoteNameB[4] = 0x45;
    loadGameScreenContext.controllerPakNoteNameB[5] = 0x53;
    loadGameScreenContext.controllerPakNoteNameB[6] = 0x54;
    loadGameScreenContext.controllerPakNoteNameB[7] = 0x4D;
    loadGameScreenContext.controllerPakNoteNameB[8] = 0x4F;
    loadGameScreenContext.controllerPakNoteNameB[9] = 0x4F;
    loadGameScreenContext.controllerPakNoteNameB[10] = 0x4E;
    loadGameScreenContext.controllerPakNoteNameB[11] = 0;
    loadGameScreenContext.controllerPakNoteNameB[12] = 0;
    loadGameScreenContext.controllerPakNoteNameB[13] = 0;
    loadGameScreenContext.controllerPakNoteNameB[14] = 0;
    loadGameScreenContext.controllerPakNoteNameB[15] = 0;
    loadGameScreenContext.controllerPakNoteNameB[16] = 0x42;
    loadGameScreenContext.controllerPakNoteNameB[17] = 0;
    loadGameScreenContext.controllerPakNoteNameB[18] = 0;
    loadGameScreenContext.controllerPakNoteNameB[19] = 0;
#endif

    setGameVariableString(0, loadGameScreenContext.playerNames[0], NAME_LENGTH);
    setGameVariableString(1, loadGameScreenContext.dateNumbers[0], 2);
    setGameVariableString(2, loadGameScreenContext.seasonNames[0], sizeof(loadGameScreenContext.seasonNames[0]));
    setGameVariableString(3, loadGameScreenContext.dateEndings[0], 2);

    setGameVariableString(4, loadGameScreenContext.playerNames[1], NAME_LENGTH);
    setGameVariableString(5, loadGameScreenContext.dateNumbers[1], 2);
    setGameVariableString(6, loadGameScreenContext.seasonNames[1], sizeof(loadGameScreenContext.seasonNames[0]));
    setGameVariableString(7, loadGameScreenContext.dateEndings[1], 2);

    setGameVariableString(8, loadGameScreenContext.playerNames[2], NAME_LENGTH);
    setGameVariableString(9, loadGameScreenContext.dateNumbers[2], 2);
    setGameVariableString(10, loadGameScreenContext.seasonNames[2], sizeof(loadGameScreenContext.seasonNames[0]));
    setGameVariableString(11, loadGameScreenContext.dateEndings[2], 2);

    setGameVariableString(12, loadGameScreenContext.playerNames[3], NAME_LENGTH);
    setGameVariableString(13, loadGameScreenContext.dateNumbers[3], 2);
    setGameVariableString(14, loadGameScreenContext.seasonNames[3], sizeof(loadGameScreenContext.seasonNames[0]));
    setGameVariableString(15, loadGameScreenContext.dateEndings[3], 2);

    showDiarySelectScreen(TRUE, loadGameScreenContext.diaryHighlighted);

    setMainLoopCallbackFunctionIndex(SELECT_GAME);

}

//INCLUDE_ASM("asm/nonmatchings/game/gameFile", resetControllerPakState);

#ifdef _JP
void resetControllerPakState(void) {

    u8 slot;
    u8 usableCount;
    s32 offset;
    u8 status;

    loadGameScreenContext.controllerPakEnabled = FALSE;
    loadGameScreenContext.controllerPakStatus = 0;      // note A status
    loadGameScreenContext.controllerPakStatusB = 0;     // note B status

    setControllerPakCodes(CONTROLLER_1, &loadGameScreenContext.controllerPakCodes[0], &loadGameScreenContext.controllerPakCodes[2]);

    loadGameScreenContext.controllerPakOpened = openControllerPak(CONTROLLER_1);

    if (loadGameScreenContext.controllerPakOpened) {

        loadGameScreenContext.controllerPakInfo.freeBytes = getControllerPakFreeBytes(CONTROLLER_1);
        getControllerPakFileCounts(CONTROLLER_1, &loadGameScreenContext.controllerPakInfo.maxFiles, &loadGameScreenContext.controllerPakInfo.usedFiles);

        usableCount = 1;

        if (loadGameScreenContext.controllerPakInfo.usedFiles < loadGameScreenContext.controllerPakInfo.maxFiles) {

            slot = 0;

            do {

                offset = (slot * 4 + slot) * 4 + slot;

                if (openControllerPakFile(CONTROLLER_1,
                        &loadGameScreenContext.controllerPakNoteNameA[offset],
                        &loadGameScreenContext.controllerPakNoteNameB[offset - 5])) {

                    status = loadGameScreenContext.controllerPakNoteNameA[offset + 0x14] | (CONTROLLER_PAK_NOTE_AVAILABLE | CONTROLLER_PAK_NOTE_EXISTS);
                    goto setStatus;

                } else if ((loadGameScreenContext.controllerPakInfo.maxFiles >= (loadGameScreenContext.controllerPakInfo.usedFiles + usableCount)) &&
                           (loadGameScreenContext.controllerPakInfo.freeBytes >= (usableCount * SAVE_DATA_SIZE))) {

                    usableCount++;
                    status = loadGameScreenContext.controllerPakNoteNameA[offset + 0x14] | CONTROLLER_PAK_NOTE_AVAILABLE;
setStatus:
                    loadGameScreenContext.controllerPakNoteNameA[offset + 0x14] = status;

                }

                slot++;

            } while (slot < 2);

            loadGameScreenContext.controllerPakEnabled = TRUE;

        }

    }
    
}
#else
void resetControllerPakState(void) {

    u32 padding[4];
    
    loadGameScreenContext.controllerPakEnabled = FALSE;
    loadGameScreenContext.controllerPakStatus = 0;
    loadGameScreenContext.controllerPakStatusB = 0;
    loadGameScreenContext.controllerPakOpened = FALSE;

}
#endif

/* select game functions */

//INCLUDE_ASM("asm/nonmatchings/game/gameFile", showDiarySelectScreen);

void showDiarySelectScreen(bool fadeIn, u8 diaryIndex) {

    loadGameScreenContext.diaryHighlighted = diaryIndex;

    loadAllDiarySlots();
    loadDiarySelectScreen();

    if (fadeIn) {
        fadeInLoadGameScreen();
    } else {
        setLoadGameScreenFullAlpha();
    }
    
    if (loadGameScreenContext.showControllerPakScreen == FALSE) {

        if (fadeIn) {

            setMessageBoxRGBA(0, 0, 0, 0, 0);
            setMessageBoxRGBA(1, 0, 0, 0, 0);
            setMessageBoxRGBA(2, 0, 0, 0, 0);
            setMessageBoxRGBA(3, 0, 0, 0, 0);
            setMessageBoxRGBAWithTransition(0, 255, 255, 255, 255, 24);
            setMessageBoxRGBAWithTransition(1, 255, 255, 255, 255, 24);
            setMessageBoxRGBAWithTransition(2, 255, 255, 255, 255, 24);
            setMessageBoxRGBAWithTransition(3, 255, 255, 255, 255, 24);

        } else {

            setMessageBoxRGBA(0, 0, 0, 0, 0);
            setMessageBoxRGBA(1, 0, 0, 0, 0);
            setMessageBoxRGBA(2, 0, 0, 0, 0);
            setMessageBoxRGBA(3, 0, 0, 0, 0);
            setMessageBoxRGBA(0, 255, 255, 255, 255);
            setMessageBoxRGBA(1, 255, 255, 255, 255);
            setMessageBoxRGBA(2, 255, 255, 255, 255);
            setMessageBoxRGBA(3, 255, 255, 255, 255);

        }

    } else {

        if (fadeIn) {
    
            setMessageBoxRGBA(0, 0, 0, 0, 0);
            setMessageBoxRGBA(1, 0, 0, 0, 0);
            setMessageBoxRGBAWithTransition(0, 255, 255, 255, 255, 24);
            setMessageBoxRGBAWithTransition(1, 255, 255, 255, 255, 24);
    
        } else {
    
            setMessageBoxRGBA(0, 0, 0, 0, 0);
            setMessageBoxRGBA(1, 0, 0, 0, 0);
            setMessageBoxRGBA(0, 255, 255, 255, 255);
            setMessageBoxRGBA(1, 255, 255, 255, 255);
    
        }

    }

}

//INCLUDE_ASM("asm/nonmatchings/game/gameFile", loadAllDiarySlots);

void loadAllDiarySlots(void) {

    resetControllerPakState();

    if (loadGameScreenContext.showControllerPakScreen == FALSE) {
        loadDiarySlotData(0, FALSE, DIARY_SLOT_LOAD);
        loadDiarySlotData(1, FALSE, DIARY_SLOT_LOAD);
        loadDiarySlotData(2, FALSE, DIARY_SLOT_LOAD);
        loadDiarySlotData(3, FALSE, DIARY_SLOT_LOAD);
    } else {

        if (loadGameScreenContext.controllerPakStatus & CONTROLLER_PAK_NOTE_EXISTS) {
            loadDiarySlotData(0, TRUE, DIARY_SLOT_LOAD);
        } else if (loadGameScreenContext.controllerPakStatus & CONTROLLER_PAK_NOTE_AVAILABLE) {
            loadDiarySlotData(0, TRUE, DIARY_SLOT_EMPTY);
        } else {
            loadDiarySlotData(0, TRUE, DIARY_SLOT_UNAVAILABLE);
        }

        if (loadGameScreenContext.controllerPakStatusB & CONTROLLER_PAK_NOTE_EXISTS) {
            loadDiarySlotData(1, TRUE, DIARY_SLOT_LOAD);
        } else {
            if (loadGameScreenContext.controllerPakStatusB & CONTROLLER_PAK_NOTE_AVAILABLE) {
                loadDiarySlotData(1, TRUE, DIARY_SLOT_EMPTY);
            } else {
                loadDiarySlotData(1, TRUE, DIARY_SLOT_UNAVAILABLE);   
            }
        }
    }
    
    setupDiaryMessageBoxes();

}

// INCLUDE_ASM("asm/nonmatchings/game/gameFile", setupDiaryMessageBoxes);

#ifdef _JP
void setupDiaryMessageBoxes(void) {
    
    if (loadGameScreenContext.showControllerPakScreen == FALSE) {
        
        if (loadGameScreenContext.flags[0] & GAME_SLOT_AVAILABLE) {
            
            deactivateMessageBox(0);
            initializeEmptyMessageBox(0, (u8*)MESSAGE_BOX_1_TEXT_BUFFER);
            
            setMessageBoxViewSpacePosition(0, 0.0f, 52.0f, 0.0f);
            
            setMessageBoxLineAndRowSizes(0, 10, 2);
            setMessageBoxSpacing(0, 0, 2);
            setMessageBoxFont(0, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
            setMessageBoxInterpolationWithFlags(0, -4, TEXT_RENDER_MODE_INSTANT);
            setMessageBoxSpriteIndices(0, MESSAGE_BOX_NO_SPRITE, 0, 0);
            setMessageBoxButtonMask(0, BUTTON_A);
            setMessageBoxScrollSpeed(0, 1);
            initializeMessageBox(0, TEXT_1_TEXT_INDEX, 1, MESSAGE_BOX_MODE_NO_INPUT);
            
        }
        
        if (loadGameScreenContext.flags[1] & GAME_SLOT_AVAILABLE) {
            deactivateMessageBox(1);
            initializeEmptyMessageBox(1, (u8*)MESSAGE_BOX_2_TEXT_BUFFER);
            
            setMessageBoxViewSpacePosition(1, 0.0f, 8.0f, 0.0f);
            setMessageBoxLineAndRowSizes(1, 10, 2);
            
            setMessageBoxSpacing(1, 0, 2);
            setMessageBoxFont(1, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
            setMessageBoxInterpolationWithFlags(1, -4, TEXT_RENDER_MODE_INSTANT);
            setMessageBoxSpriteIndices(1, MESSAGE_BOX_NO_SPRITE, 0, 0);
            setMessageBoxButtonMask(1, BUTTON_A);
            setMessageBoxScrollSpeed(1, 1);
            initializeMessageBox(1, TEXT_1_TEXT_INDEX, 2, MESSAGE_BOX_MODE_NO_INPUT);
            
        }
        
        if (loadGameScreenContext.flags[2] & GAME_SLOT_AVAILABLE) {
            deactivateMessageBox(2);
            initializeEmptyMessageBox(2, (u8*)MESSAGE_BOX_3_TEXT_BUFFER);
            setMessageBoxViewSpacePosition(2, 0.0f, -36.0f, 0.0f);
            setMessageBoxLineAndRowSizes(2, 10, 2);
            setMessageBoxSpacing(2, 0, 2);
            setMessageBoxFont(2, 14, 14, FONT_TEXTURE_BUFFER, FONT_PALETTE_1_BUFFER);
            setMessageBoxInterpolationWithFlags(2, -4, TEXT_RENDER_MODE_INSTANT);
            setMessageBoxSpriteIndices(2, MESSAGE_BOX_NO_SPRITE, 0, 0);
            setMessageBoxButtonMask(2, BUTTON_A);
            setMessageBoxScrollSpeed(2, 1);
            initializeMessageBox(2, TEXT_1_TEXT_INDEX, 3, MESSAGE_BOX_MODE_NO_INPUT);
        }
        if (loadGameScreenContext.flags[3] & GAME_SLOT_AVAILABLE) {
            deactivateMessageBox(3);
            initializeEmptyMessageBox(3, (u8*)MESSAGE_BOX_4_TEXT_BUFFER);
            setMessageBoxViewSpacePosition(3, 0.0f, -80.0f, 0.0f);
            setMessageBoxLineAndRowSizes(3, 10, 2);
            setMessageBoxSpacing(3, 0, 2);
            setMessageBoxFont(3, 14, 14, FONT_TEXTURE_BUFFER, FONT_PALETTE_1_BUFFER);
            setMessageBoxInterpolationWithFlags(3, -4, TEXT_RENDER_MODE_INSTANT);
            setMessageBoxSpriteIndices(3, MESSAGE_BOX_NO_SPRITE, 0, 0);
            setMessageBoxButtonMask(3, BUTTON_A);
            setMessageBoxScrollSpeed(3, 1);
            initializeMessageBox(3, TEXT_1_TEXT_INDEX, 4, MESSAGE_BOX_MODE_NO_INPUT);
        }
    } else {
        if (loadGameScreenContext.flags[0] & GAME_SLOT_AVAILABLE) {
            deactivateMessageBox(0);
            initializeEmptyMessageBox(0, (u8*)MESSAGE_BOX_1_TEXT_BUFFER);
            setMessageBoxViewSpacePosition(0, 0.0f, 52.0f, 0.0f);
            setMessageBoxLineAndRowSizes(0, 10, 2);
            setMessageBoxSpacing(0, 0, 2);
            setMessageBoxFont(0, 14, 14, FONT_TEXTURE_BUFFER, FONT_PALETTE_1_BUFFER);
            setMessageBoxInterpolationWithFlags(0, -4, TEXT_RENDER_MODE_INSTANT);
            setMessageBoxSpriteIndices(0, MESSAGE_BOX_NO_SPRITE, 0, 0);
            setMessageBoxButtonMask(0, BUTTON_A);
            setMessageBoxScrollSpeed(0, 1);
            initializeMessageBox(0, TEXT_1_TEXT_INDEX, 1, MESSAGE_BOX_MODE_NO_INPUT);
        }
        if (loadGameScreenContext.flags[1] & GAME_SLOT_AVAILABLE) {
            deactivateMessageBox(1);
            initializeEmptyMessageBox(1, (u8*)MESSAGE_BOX_2_TEXT_BUFFER);
            setMessageBoxViewSpacePosition(1, 0.0f, 8.0f, 0.0f);
            setMessageBoxLineAndRowSizes(1, 10, 2);
            setMessageBoxSpacing(1, 0, 2);
            setMessageBoxFont(1, 14, 14, FONT_TEXTURE_BUFFER, FONT_PALETTE_1_BUFFER);
            setMessageBoxInterpolationWithFlags(1, -4, TEXT_RENDER_MODE_INSTANT);
            setMessageBoxSpriteIndices(1, MESSAGE_BOX_NO_SPRITE, 0, 0);
            setMessageBoxButtonMask(1, BUTTON_A);
            setMessageBoxScrollSpeed(1, 1);
            initializeMessageBox(1, TEXT_1_TEXT_INDEX, 2, MESSAGE_BOX_MODE_NO_INPUT);
        }
    }
    
}
#else
void setupDiaryMessageBoxes(void) {

    if (loadGameScreenContext.showControllerPakScreen == FALSE) {

        if (loadGameScreenContext.flags[0] & GAME_SLOT_AVAILABLE) { 
            deactivateMessageBox(0);
            initializeEmptyMessageBox(0, (u8*)MESSAGE_BOX_1_TEXT_BUFFER);
            setMessageBoxViewSpacePosition(0, 16.0f, 52.0f, 0);
            setMessageBoxLineAndRowSizes(0, 12, 2);
            setMessageBoxSpacing(0, 0, 2);
            setMessageBoxFont(0, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
            setMessageBoxInterpolationWithFlags(0, -4, TEXT_RENDER_MODE_INSTANT);
            setMessageBoxSpriteIndices(0, MESSAGE_BOX_NO_SPRITE, 0, 0);
            setMessageBoxButtonMask(0, BUTTON_A);
            setMessageBoxScrollSpeed(0, 1);
            initializeMessageBox(0, TEXT_1_TEXT_INDEX, 1, MESSAGE_BOX_MODE_NO_INPUT);
        }

        if (loadGameScreenContext.flags[1] & GAME_SLOT_AVAILABLE) {
            deactivateMessageBox(1);
            initializeEmptyMessageBox(1, (u8*)MESSAGE_BOX_2_TEXT_BUFFER);
            setMessageBoxViewSpacePosition(1, 16.0f, 8.0f, 0);
            setMessageBoxLineAndRowSizes(1, 12, 2);
            setMessageBoxSpacing(1, 0, 2);
            setMessageBoxFont(1, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
            setMessageBoxInterpolationWithFlags(1, -4, TEXT_RENDER_MODE_INSTANT);
            setMessageBoxSpriteIndices(1, MESSAGE_BOX_NO_SPRITE, 0, 0);
            setMessageBoxButtonMask(1, BUTTON_A);
            setMessageBoxScrollSpeed(1, 1);
            initializeMessageBox(1, TEXT_1_TEXT_INDEX, 2, MESSAGE_BOX_MODE_NO_INPUT);
        }

        if (loadGameScreenContext.flags[2] & GAME_SLOT_AVAILABLE) {
            deactivateMessageBox(2);
            initializeEmptyMessageBox(2, (u8*)MESSAGE_BOX_3_TEXT_BUFFER);
            setMessageBoxViewSpacePosition(2, 16.0f, -36.0f, 0);
            setMessageBoxLineAndRowSizes(2, 12, 2);
            setMessageBoxSpacing(2, 0, 2);
            setMessageBoxFont(2, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
            setMessageBoxInterpolationWithFlags(2, -4, TEXT_RENDER_MODE_INSTANT);
            setMessageBoxSpriteIndices(2, MESSAGE_BOX_NO_SPRITE, 0, 0);
            setMessageBoxButtonMask(2, BUTTON_A);
            setMessageBoxScrollSpeed(2, 1);
            initializeMessageBox(2, TEXT_1_TEXT_INDEX, 3, MESSAGE_BOX_MODE_NO_INPUT);
        }

        if (loadGameScreenContext.flags[3] & GAME_SLOT_AVAILABLE) {
            deactivateMessageBox(3);
            initializeEmptyMessageBox(3, (u8*)MESSAGE_BOX_4_TEXT_BUFFER);
            setMessageBoxViewSpacePosition(3, 16.0f, -80.0f, 0);
            setMessageBoxLineAndRowSizes(3, 12, 2);
            setMessageBoxSpacing(3, 0, 2);
            setMessageBoxFont(3, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
            setMessageBoxInterpolationWithFlags(3, -4, TEXT_RENDER_MODE_INSTANT);
            setMessageBoxSpriteIndices(3, MESSAGE_BOX_NO_SPRITE, 0, 0);
            setMessageBoxButtonMask(3, BUTTON_A);
            setMessageBoxScrollSpeed(3, 1);
            initializeMessageBox(3, TEXT_1_TEXT_INDEX, 4, MESSAGE_BOX_MODE_NO_INPUT);
        }

    } else {

        if (loadGameScreenContext.flags[0] & GAME_SLOT_AVAILABLE) {
            deactivateMessageBox(0);
            initializeEmptyMessageBox(0, (u8*)MESSAGE_BOX_1_TEXT_BUFFER);
            setMessageBoxViewSpacePosition(0, 16.0f, 52.0f, 0);
            setMessageBoxLineAndRowSizes(0, 12, 2);
            setMessageBoxSpacing(0, 0, 2);
            setMessageBoxFont(0, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
            setMessageBoxInterpolationWithFlags(0, -4, TEXT_RENDER_MODE_INSTANT);
            setMessageBoxSpriteIndices(0, MESSAGE_BOX_NO_SPRITE, 0, 0);
            setMessageBoxButtonMask(0, BUTTON_A);
            setMessageBoxScrollSpeed(0, 1);
            initializeMessageBox(0, TEXT_1_TEXT_INDEX, 1, MESSAGE_BOX_MODE_NO_INPUT);
        }
        
        if (loadGameScreenContext.flags[1] & GAME_SLOT_AVAILABLE) {
            deactivateMessageBox(1);
            initializeEmptyMessageBox(1, (u8*)MESSAGE_BOX_2_TEXT_BUFFER);
            setMessageBoxViewSpacePosition(1, 16.0f, 8.0f, 0);
            setMessageBoxLineAndRowSizes(1, 12, 2);
            setMessageBoxSpacing(1, 0, 2);
            setMessageBoxFont(1, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
            setMessageBoxInterpolationWithFlags(1, -4, TEXT_RENDER_MODE_INSTANT);
            setMessageBoxSpriteIndices(1, MESSAGE_BOX_NO_SPRITE, 0, 0);
            setMessageBoxButtonMask(1, BUTTON_A);
            setMessageBoxScrollSpeed(1, 1);
            initializeMessageBox(1, TEXT_1_TEXT_INDEX, 2, MESSAGE_BOX_MODE_NO_INPUT);
        }

    }

}
#endif

//INCLUDE_ASM("asm/nonmatchings/game/gameFile", gameSelectCallback);

void gameSelectCallback(void) {

    bool set = FALSE;
    u8 diaryIndex;

    switch (loadGameScreenContext.action) {

        case LOAD_GAME_ACTION_FADE_IN_DIARY:

            if (checkSpriteRGBAUpdateFinished(CHECKERBOARD_BACKGROUND)) {
                setDiaryCursorPosition(0, loadGameScreenContext.diaryHighlighted, 0xFF);
                loadGameScreenContext.action = LOAD_GAME_ACTION_SELECT_DIARY;
            }

            break;

        case LOAD_GAME_ACTION_SELECT_DIARY:

            if (loadGameScreenContext.showControllerPakScreen == FALSE) {
                
                if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                    
                    if (!set) {
                        if (loadGameScreenContext.diaryHighlighted) {
                            loadGameScreenContext.diaryHighlighted--;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                        set = TRUE;
                    }
                    
                }
                 
                if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                    
                    if (!set) {

                        if (loadGameScreenContext.diaryHighlighted == 3) {
                            
                            if (loadGameScreenContext.controllerPakEnabled) {
                                
                                loadGameScreenContext.showControllerPakScreen = TRUE;
                                set = TRUE;
                                
                                closeOverlayScreen();
                                deactivateSprite(CHECKERBOARD_BACKGROUND);
                                deactivateMessageBox(0);
                                deactivateMessageBox(1);
                                deactivateMessageBox(2);
                                deactivateMessageBox(3);
                                showDiarySelectScreen(FALSE, 0);
                                
                            } else {
                                set = TRUE;
                            }
                        } else {
                            loadGameScreenContext.diaryHighlighted++;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                    
                        set = TRUE;
                    
                    }
                }
                
            } else {
                
                if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                    
                    if (!set) {
                        
                        if (loadGameScreenContext.diaryHighlighted) {
                            loadGameScreenContext.diaryHighlighted--;
                            playSfx(MOVE_CURSOR_SFX);
                            set = TRUE;
                        } else {
                            loadGameScreenContext.showControllerPakScreen = FALSE;
                            closeOverlayScreen();
                            deactivateSprite(CHECKERBOARD_BACKGROUND);
                            deactivateMessageBox(0);
                            deactivateMessageBox(1);
                            deactivateMessageBox(2);
                            deactivateMessageBox(3);
                            showDiarySelectScreen(FALSE, 3);
                            set = TRUE;
                        }
                    }
                }
                
                if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                    if (!set) {
                        if (loadGameScreenContext.diaryHighlighted != 1) {
                            loadGameScreenContext.diaryHighlighted++;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                        set = TRUE;
                    }
                }
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_EAST)) {
                
                if (!set) {
                    if (loadGameScreenContext.action != LOAD_GAME_ACTION_SELECT_COLUMN) {
                        loadGameScreenContext.action = LOAD_GAME_ACTION_SELECT_COLUMN;
                        playSfx(MOVE_CURSOR_SFX);
                    }
                    set = TRUE;
                }
            }
            
            updateDiaryHighlighted(0, 0xFF, FALSE);
            updateDiaryHighlighted(1, 0xFF, FALSE);
            updateDiaryHighlighted(2, 0xFF, FALSE);
            updateDiaryHighlighted(3, 0xFF, FALSE);
            updateDiaryHighlighted(0xFF, DIARY_ACTION_DELETE, FALSE);
            updateDiaryHighlighted(0xFF, DIARY_ACTION_MOVE, FALSE);
            updateDiaryHighlighted(0xFF, DIARY_ACTION_FARM_RANKING, FALSE);
            
            updateDiaryHighlighted(loadGameScreenContext.diaryHighlighted, 0xFF, TRUE);
            setDiaryCursorPosition(0, loadGameScreenContext.diaryHighlighted, 0xFF);
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                
                if (!set) {
                    
                    // select diary
                    if (loadGameScreenContext.showControllerPakScreen == FALSE) {
                        animateDiarySelected(loadGameScreenContext.diaryHighlighted, 0xFF);
                        deactivateSprite(CURSOR_HAND);
                        hideDownArrow();
                        hideUpArrow();
                        fadeOutLoadGameScreen();
                        setMessageBoxRGBAWithTransition(0, 0, 0, 0, 0, 24);
                        setMessageBoxRGBAWithTransition(1, 0, 0, 0, 0, 24);
                        setMessageBoxRGBAWithTransition(2, 0, 0, 0, 0, 24);
                        setMessageBoxRGBAWithTransition(3, 0, 0, 0, 0, 24);
                        loadGameScreenContext.action = LOAD_GAME_ACTION_LOAD_DIARY;
                        playSfx(SELECT_1_SFX);
                        stopAudioSequenceWithDefaultFadeOut(TITLE_THEME);
                    } 
                    
                    set = TRUE;
                
                }
            }
            
            if ((checkButtonPressed(CONTROLLER_1, BUTTON_B)) && !set) {
                
                deactivateSprite(CURSOR_HAND);
                hideDownArrow();
                hideUpArrow();
                fadeOutLoadGameScreen();
                setMessageBoxRGBAWithTransition(0, 0, 0, 0, 0, 24);
                setMessageBoxRGBAWithTransition(1, 0, 0, 0, 0, 24);
                setMessageBoxRGBAWithTransition(2, 0, 0, 0, 0, 24);
                setMessageBoxRGBAWithTransition(3, 0, 0, 0, 0, 24);
                loadGameScreenContext.action = LOAD_GAME_ACTION_RETURN_TO_TITLE;
                stopAudioSequenceWithDefaultFadeOut(TITLE_THEME);
                playSfx(CLOSE_SFX);
                
            }
    
            break;

        case LOAD_GAME_ACTION_SELECT_COLUMN:

            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                if (!set) {
                    if (loadGameScreenContext.actionColumnHighlighted) {
                        loadGameScreenContext.actionColumnHighlighted--;
                        playSfx(MOVE_CURSOR_SFX);
                    }
                    set = TRUE;
                }
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                if (!set) {
#ifdef _JP
                    if (loadGameScreenContext.actionColumnHighlighted != DIARY_ACTION_FARM_RANKING)
#else
                    if (loadGameScreenContext.actionColumnHighlighted != DIARY_ACTION_MOVE) 
#endif
                    {
                        loadGameScreenContext.actionColumnHighlighted++;
                        playSfx(MOVE_CURSOR_SFX);
                    }
                    set = TRUE;
                }
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_WEST)) {
                if (!set) {
                    if (loadGameScreenContext.action != LOAD_GAME_ACTION_SELECT_DIARY) {
                        loadGameScreenContext.action = LOAD_GAME_ACTION_SELECT_DIARY;
                        playSfx(MOVE_CURSOR_SFX);
                    }
                    set = TRUE;
                }
            }
            
            updateDiaryHighlighted(0, 0xFF, FALSE);
            updateDiaryHighlighted(1, 0xFF, FALSE);
            updateDiaryHighlighted(2, 0xFF, FALSE);
            updateDiaryHighlighted(3, 0xFF, FALSE);
            updateDiaryHighlighted(0xFF, DIARY_ACTION_DELETE, FALSE);
            updateDiaryHighlighted(0xFF, DIARY_ACTION_MOVE, FALSE);
            updateDiaryHighlighted(0xFF, DIARY_ACTION_FARM_RANKING, FALSE);
            
            updateDiaryHighlighted(0xFF, loadGameScreenContext.actionColumnHighlighted, TRUE);
            setDiaryCursorPosition(0, 0xFF, loadGameScreenContext.actionColumnHighlighted);
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                
                if (!set) {
                    
                    animateDiarySelected(0xFF, loadGameScreenContext.actionColumnHighlighted);
                    
                    switch (loadGameScreenContext.actionColumnHighlighted) {                
                        case DIARY_ACTION_DELETE:
                            loadGameScreenContext.action = LOAD_GAME_ACTION_PICK_DELETE_TARGET;
                            break;
                        case DIARY_ACTION_MOVE:
                            loadGameScreenContext.action = LOAD_GAME_ACTION_PICK_MOVE_SOURCE;
                            break;
                        case DIARY_ACTION_FARM_RANKING:
                            deactivateSprite(CURSOR_HAND);
                            hideDownArrow();
                            hideUpArrow();
                            fadeOutLoadGameScreen();
                            setMessageBoxRGBAWithTransition(0, 0, 0, 0, 0, 24);
                            setMessageBoxRGBAWithTransition(1, 0, 0, 0, 0, 24);
                            setMessageBoxRGBAWithTransition(2, 0, 0, 0, 0, 24);
                            setMessageBoxRGBAWithTransition(3, 0, 0, 0, 0, 24);
                            // load farm ranking screen
                            loadGameScreenContext.action = LOAD_GAME_ACTION_OPEN_RANKING;
                            playSfx(SELECT_1_SFX);
                            break;
                    }
                    
                    playSfx(SELECT_1_SFX);
                    set = TRUE;
                
                }
            }
            
            if ((checkButtonPressed(CONTROLLER_1, BUTTON_B)) && !set) {
                deactivateSprite(CURSOR_HAND);
                hideDownArrow();
                hideUpArrow();
                fadeOutLoadGameScreen();
                setMessageBoxRGBAWithTransition(0, 0, 0, 0, 0, 24);
                setMessageBoxRGBAWithTransition(1, 0, 0, 0, 0, 24);
                setMessageBoxRGBAWithTransition(2, 0, 0, 0, 0, 24);
                setMessageBoxRGBAWithTransition(3, 0, 0, 0, 0, 24);
                loadGameScreenContext.action = LOAD_GAME_ACTION_RETURN_TO_TITLE;
                stopAudioSequenceWithDefaultFadeOut(TITLE_THEME);
                playSfx(CLOSE_SFX);
            }
            
            break;

        case LOAD_GAME_ACTION_PICK_DELETE_TARGET:

            if (loadGameScreenContext.showControllerPakScreen == FALSE) {

                if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                    if (!set) {
                        if (loadGameScreenContext.diaryHighlighted) {
                            loadGameScreenContext.diaryHighlighted--;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                        set = TRUE;
                    }
                }

                if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                    
                    if (!set) {
                        
                        if (loadGameScreenContext.diaryHighlighted == 3) {
                            
                            if (loadGameScreenContext.controllerPakEnabled) {
                                loadGameScreenContext.showControllerPakScreen = TRUE;
                                set = TRUE;
                                closeOverlayScreen();
                                deactivateSprite(CHECKERBOARD_BACKGROUND);
                                deactivateMessageBox(0);
                                deactivateMessageBox(1);
                                deactivateMessageBox(2);
                                deactivateMessageBox(3);
                                showDiarySelectScreen(FALSE, 0);
                            } else {
                                set = TRUE;
                            }
                        } else {
                            loadGameScreenContext.diaryHighlighted++;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                        
                        set = TRUE;
                        
                    }
                }
                
            } else {
        
                if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                    
                    if (!set) {
                        if (loadGameScreenContext.diaryHighlighted) {
                            loadGameScreenContext.diaryHighlighted--;
                            playSfx(MOVE_CURSOR_SFX);
                            set = TRUE;
                        } else {
                            loadGameScreenContext.showControllerPakScreen = FALSE;
                            closeOverlayScreen();
                            deactivateSprite(CHECKERBOARD_BACKGROUND);
                            deactivateMessageBox(0);
                            deactivateMessageBox(1);
                            deactivateMessageBox(2);
                            deactivateMessageBox(3);
                            showDiarySelectScreen(FALSE, 3);
                            set = TRUE;
                        }
                    }
                }
            
                if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                    
                    if (!set) {
    
                        if (loadGameScreenContext.diaryHighlighted != 1) {
                            loadGameScreenContext.diaryHighlighted++;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                        set = TRUE;
                    }
                }
                
            }
    
            updateDiaryHighlighted(0, 0xFF, FALSE);
            updateDiaryHighlighted(1, 0xFF, FALSE);
            updateDiaryHighlighted(2, 0xFF, FALSE);
            updateDiaryHighlighted(3, 0xFF, FALSE);
            updateDiaryHighlighted(loadGameScreenContext.diaryHighlighted, 0xFF, TRUE);
            setDiaryCursorPosition(0, loadGameScreenContext.diaryHighlighted, 0xFF);

            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                if (!set) {
                    if (loadGameScreenContext.flags[loadGameScreenContext.diaryHighlighted] & GAME_SLOT_ACTIVE) {
                        startSpriteAnimation(DIARY_OK_BUTTON, 2, 0);
                        loadGameScreenContext.action = LOAD_GAME_ACTION_CONFIRM_DELETE;
                        playSfx(SELECT_1_SFX);
                    }
                    set = TRUE;
                }
            }
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_B)) {
                if (!set) {
                    loadGameScreenContext.action = LOAD_GAME_ACTION_SELECT_COLUMN;
                    playSfx(CLOSE_SFX);
                }
            }
            
            break;

        case LOAD_GAME_ACTION_PICK_MOVE_SOURCE:

            if (loadGameScreenContext.showControllerPakScreen == FALSE) {

                if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                    if (!set) {
                        if (loadGameScreenContext.diaryHighlighted) {
                            loadGameScreenContext.diaryHighlighted--;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                        set = TRUE;
                    }
                }

                if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                    
                    if (!set) {
                    
                        if ((loadGameScreenContext.diaryHighlighted) == 3) {
                            if (loadGameScreenContext.controllerPakEnabled) {
                                loadGameScreenContext.showControllerPakScreen = TRUE;
                                set = TRUE;
                                // show extra game pak diaries
                                closeOverlayScreen();
                                deactivateSprite(CHECKERBOARD_BACKGROUND);
                                deactivateMessageBox(0);
                                deactivateMessageBox(1);
                                deactivateMessageBox(2);
                                deactivateMessageBox(3);
                                showDiarySelectScreen(FALSE, 0);
                            } else {
                                set = TRUE;
                            }
                        } else {
                            loadGameScreenContext.diaryHighlighted++;
                            playSfx(MOVE_CURSOR_SFX);
                        }

                        set = TRUE;
                        
                    }
                }
                
            } else {

                if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                    
                    if (!set) {
                        
                        if (loadGameScreenContext.diaryHighlighted) {
                            loadGameScreenContext.diaryHighlighted--;
                            playSfx(MOVE_CURSOR_SFX);
                            set = TRUE;
                        } else {
                            loadGameScreenContext.showControllerPakScreen = FALSE;
                            closeOverlayScreen();
                            deactivateSprite(CHECKERBOARD_BACKGROUND);
                            deactivateMessageBox(0);
                            deactivateMessageBox(1);
                            deactivateMessageBox(2);
                            deactivateMessageBox(3);
                            showDiarySelectScreen(FALSE, 3);
                            set = TRUE;
                        }
                    }
                    
                }

                if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                    
                    if (!set) {
                        if (loadGameScreenContext.diaryHighlighted != 1) {
                            loadGameScreenContext.diaryHighlighted++;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                        set = TRUE;
                    }
                    
                }
                
            }

            updateDiaryHighlighted(0, 0xFF, FALSE);
            updateDiaryHighlighted(1, 0xFF, FALSE);
            updateDiaryHighlighted(2, 0xFF, FALSE);
            updateDiaryHighlighted(3, 0xFF, FALSE);
            updateDiaryHighlighted(loadGameScreenContext.diaryHighlighted, 0xFF, TRUE);
            setDiaryCursorPosition(0, loadGameScreenContext.diaryHighlighted, 0xFF);
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                
                if (!set) {
                    
                    if (loadGameScreenContext.flags[loadGameScreenContext.diaryHighlighted] & GAME_SLOT_ACTIVE) {
                        setDiaryCursorPosition(1, loadGameScreenContext.diaryHighlighted, 0xFF);
                        loadGameScreenContext.action = LOAD_GAME_ACTION_PICK_MOVE_DEST;
                        loadGameScreenContext.moveSourceDiary = loadGameScreenContext.diaryHighlighted;
                        loadGameScreenContext.moveSourceIsControllerPak = loadGameScreenContext.showControllerPakScreen;
                        playSfx(SELECT_1_SFX);
                    
                    }
                    
                    set = TRUE;
                    
                }
                
            }
                
            if (checkButtonPressed(CONTROLLER_1, BUTTON_B)) {
                
                if (!set) {
                    loadGameScreenContext.action = LOAD_GAME_ACTION_SELECT_COLUMN;
                    playSfx(CLOSE_SFX);
                }
                
            }
                
            break;

        case LOAD_GAME_ACTION_PICK_MOVE_DEST:

            if (loadGameScreenContext.showControllerPakScreen == FALSE) {
                
                if (loadGameScreenContext.moveSourceIsControllerPak == FALSE) {
                    setDiaryCursorPosition(1, loadGameScreenContext.moveSourceDiary, 0xFF);
                }
                
                if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                    
                    if (!set) {
                        if (loadGameScreenContext.diaryHighlighted) {
                            loadGameScreenContext.diaryHighlighted--;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                        set = TRUE;
                    }

                }
                
                if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                    
                    if (!set) {

                        if (loadGameScreenContext.diaryHighlighted == 3) {
                        
                            if (loadGameScreenContext.controllerPakEnabled) {
                                loadGameScreenContext.showControllerPakScreen = TRUE;
                                set = TRUE;
                                closeOverlayScreen();
                                deactivateSprite(CHECKERBOARD_BACKGROUND);
                                deactivateMessageBox(0);
                                deactivateMessageBox(1);
                                deactivateMessageBox(2);
                                deactivateMessageBox(3);
                                showDiarySelectScreen(FALSE, 0);
                            } else {
                                set = TRUE;
                            }

                        } else {
                            loadGameScreenContext.diaryHighlighted++;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                        
                        set = TRUE;
                        
                    }
                }

            } else {
                
                if (loadGameScreenContext.showControllerPakScreen == loadGameScreenContext.moveSourceIsControllerPak) {
                    setDiaryCursorPosition(1, loadGameScreenContext.moveSourceDiary, 0xFF);
                }
                
                if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                    
                    if (!set) {
                    
                        if (loadGameScreenContext.diaryHighlighted) {
                            loadGameScreenContext.diaryHighlighted--;
                            playSfx(MOVE_CURSOR_SFX);
                            set = TRUE;
                        } else {
                            loadGameScreenContext.showControllerPakScreen = FALSE;
                            closeOverlayScreen();
                            deactivateSprite(CHECKERBOARD_BACKGROUND);
                            deactivateMessageBox(0);
                            deactivateMessageBox(1);
                            deactivateMessageBox(2);
                            deactivateMessageBox(3);
                            showDiarySelectScreen(FALSE, 3);
                            set = TRUE;
                        }
                    
                    }
                }
            
                if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
                    if (!set) {
                        if (loadGameScreenContext.diaryHighlighted != 1) {
                            loadGameScreenContext.diaryHighlighted++;
                            playSfx(MOVE_CURSOR_SFX);
                        }
                        set = TRUE;
                    }
                }
            
            }
            
            updateDiaryHighlighted(0, 0xFF, FALSE);
            updateDiaryHighlighted(1, 0xFF, FALSE);
            updateDiaryHighlighted(2, 0xFF, FALSE);
            updateDiaryHighlighted(3, 0xFF, FALSE);
            updateDiaryHighlighted(loadGameScreenContext.diaryHighlighted, 0xFF, TRUE);
            setDiaryCursorPosition(0, loadGameScreenContext.diaryHighlighted, 0xFF);
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                
                if (!set) {
                    
                    if (loadGameScreenContext.flags[loadGameScreenContext.diaryHighlighted] & GAME_SLOT_AVAILABLE) {
                        startSpriteAnimation(DIARY_OK_BUTTON, 2, 0);
                        loadGameScreenContext.action = LOAD_GAME_ACTION_CONFIRM_MOVE;
                        playSfx(SELECT_1_SFX);
                    }
                    set = TRUE;
                }
            }
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_B) && !set) {
                resetAnimationState(DIARY_MOVE_SOURCE_CURSOR_HAND);
                loadGameScreenContext.action = LOAD_GAME_ACTION_SELECT_COLUMN;
                playSfx(CLOSE_SFX);
            }

            break;

        case LOAD_GAME_ACTION_LOAD_DIARY:
            
            if (checkSpriteRGBAUpdateFinished(CHECKERBOARD_BACKGROUND) && checkDefaultSequenceChannelOpen(TITLE_THEME)) {
                
                closeOverlayScreen();
                deactivateSprite(CHECKERBOARD_BACKGROUND);
                deactivateMessageBox(0);
                deactivateMessageBox(1);
                deactivateMessageBox(2);
                deactivateMessageBox(3);
                
                diaryIndex = loadGameScreenContext.diaryHighlighted;
                gCurrentGameIndex = diaryIndex;
                
                initializeMainMessageBoxes();
                
                if (loadGameScreenContext.flags[gCurrentGameIndex] & GAME_SLOT_ACTIVE) {
                    loadGameFromSram(gCurrentGameIndex, FALSE);
                    startGame();
                } else {
                    initializeNewGameState();
                    initializeGameVariables();
                    initializeNamingScreen(gPlayer.name, NAMING_SCREEN_TYPE_PLAYER);
                }
            }
            
            break;
        
        case LOAD_GAME_ACTION_RETURN_TO_TITLE:
            
            if (checkSpriteRGBAUpdateFinished(CHECKERBOARD_BACKGROUND) && checkDefaultSequenceChannelOpen(TITLE_THEME)) {
                closeOverlayScreen();
                deactivateSprite(CHECKERBOARD_BACKGROUND);
                deactivateMessageBox(0);
                deactivateMessageBox(1);
                deactivateMessageBox(2);
                deactivateMessageBox(3);
                initializeTitleScreen(TRUE);
            }
            
            break;

        case LOAD_GAME_ACTION_CONFIRM_DELETE:
            
            setDiaryCursorPosition(0, 0xFF, DIARY_ACTION_OK);
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A) && !set) {
                resetAnimationState(DIARY_OK_BUTTON);
                set = TRUE;
                deleteSaveSlot(loadGameScreenContext.diaryHighlighted, loadGameScreenContext.showControllerPakScreen);
                loadAllDiarySlots();
                loadGameScreenContext.action = LOAD_GAME_ACTION_SELECT_COLUMN;
                playSfx(SELECT_1_SFX);
            }
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_B) && !set) {
                resetAnimationState(DIARY_OK_BUTTON);
                loadGameScreenContext.action = LOAD_GAME_ACTION_PICK_DELETE_TARGET;
                playSfx(CLOSE_SFX);
            }
            
            break;

            case LOAD_GAME_ACTION_CONFIRM_MOVE:
            
            setDiaryCursorPosition(0, 0xFF, DIARY_ACTION_OK);
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A) && !set) {
                
                resetAnimationState(DIARY_OK_BUTTON);
                resetAnimationState(DIARY_MOVE_SOURCE_CURSOR_HAND);
                
                set = TRUE;
                handleSramOperation(loadGameScreenContext.moveSourceDiary, loadGameScreenContext.moveSourceIsControllerPak, loadGameScreenContext.diaryHighlighted, loadGameScreenContext.showControllerPakScreen);
                loadAllDiarySlots();
                loadGameScreenContext.action = LOAD_GAME_ACTION_SELECT_COLUMN;
                playSfx(SELECT_1_SFX);

            }
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_B) && !set) {
                resetAnimationState(DIARY_OK_BUTTON);
                loadGameScreenContext.action = LOAD_GAME_ACTION_PICK_MOVE_DEST;
                playSfx(CLOSE_SFX);
            }
            
            break;
            
        case LOAD_GAME_ACTION_OPEN_RANKING:
            
            if (checkSpriteRGBAUpdateFinished(CHECKERBOARD_BACKGROUND)) {

                // deactivate overlay screen sprites
                closeOverlayScreen();
                deactivateSprite(CHECKERBOARD_BACKGROUND);

                // message boxes
                deactivateMessageBox(0);
                deactivateMessageBox(1);
                deactivateMessageBox(2);
                deactivateMessageBox(3);

                loadFarmRankingScreen();

            }
            
            break;
            
        case LOAD_GAME_ACTION_FADE_IN_COLUMN:
            
            if (checkSpriteRGBAUpdateFinished(CHECKERBOARD_BACKGROUND)) {
                setDiaryCursorPosition(0, 0xFF, loadGameScreenContext.actionColumnHighlighted);
                loadGameScreenContext.action = LOAD_GAME_ACTION_SELECT_COLUMN; 
            }
            
            break;
            
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/gameFile", verifySramSignature);

inline bool verifySramSignature(u8 buffer[]) {

    u8 i = 0;
    bool result = FALSE;

    if (buffer[0] == sramSignature[0]) {

        do {
            i++;
        } while (buffer[i] == sramSignature[i]);

    }

    if (i == SRAM_SIGNATURE_LENGTH) {
        result = TRUE;
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/game/gameFile", loadDiarySlotData);

#ifdef _JP
void loadDiarySlotData(u8 slot, u8 controllerPakEnabled, u8 status) {

    switch (status) {

        case DIARY_SLOT_LOAD:

            if (loadGameFromSram(slot, controllerPakEnabled)) {

                loadGameScreenContext.seasonNames[slot][0] = setGlobalSeasonName(gSeason);

                switch (slot) {
                    case 0:
                        convertNumberToGameVariableString(1, gYear, STANDALONE);
                        convertNumberToGameVariableString(3, gDayOfMonth, STANDALONE);
                        break;
                    case 1:
                        convertNumberToGameVariableString(5, gYear, STANDALONE);
                        convertNumberToGameVariableString(7, gDayOfMonth, STANDALONE);
                        break;
                    case 2:
                        convertNumberToGameVariableString(9, gYear, STANDALONE);
                        convertNumberToGameVariableString(11, gDayOfMonth, STANDALONE);
                        break;
                    case 3:
                        convertNumberToGameVariableString(13, gYear, STANDALONE);
                        convertNumberToGameVariableString(15, gDayOfMonth, STANDALONE);
                        break;
                    default:
                        break;
                }

                loadGameScreenContext.playerNames[slot][0] = gPlayer.name[0];
                loadGameScreenContext.playerNames[slot][1] = gPlayer.name[1];
                loadGameScreenContext.playerNames[slot][2] = gPlayer.name[2];
                loadGameScreenContext.playerNames[slot][3] = gPlayer.name[3];
                loadGameScreenContext.playerNames[slot][4] = gPlayer.name[4];
                loadGameScreenContext.playerNames[slot][5] = gPlayer.name[5];

                loadGameScreenContext.flags[slot] = GAME_SLOT_AVAILABLE | GAME_SLOT_ACTIVE;

            } else {

                loadGameScreenContext.playerNames[slot][0] = 0xF6;
                loadGameScreenContext.playerNames[slot][1] = 0xF6;
                loadGameScreenContext.playerNames[slot][2] = 0xF6;
                loadGameScreenContext.playerNames[slot][3] = 0xF6;
                loadGameScreenContext.playerNames[slot][4] = 0xF6;
                loadGameScreenContext.playerNames[slot][5] = 0xF6;

                loadGameScreenContext.dateNumbers[slot][0] = 0xF6;
                loadGameScreenContext.dateNumbers[slot][1] = 0xF6;

                loadGameScreenContext.seasonNames[slot][0] = 0xF6;

                loadGameScreenContext.dateEndings[slot][0] = 0xF6;
                loadGameScreenContext.dateEndings[slot][1] = 0xF6;

                loadGameScreenContext.flags[slot] = GAME_SLOT_AVAILABLE;
            }

            break;

        case DIARY_SLOT_EMPTY:

            loadGameScreenContext.playerNames[slot][0] = 0xF6;
            loadGameScreenContext.playerNames[slot][1] = 0xF6;
            loadGameScreenContext.playerNames[slot][2] = 0xF6;
            loadGameScreenContext.playerNames[slot][3] = 0xF6;
            loadGameScreenContext.playerNames[slot][4] = 0xF6;
            loadGameScreenContext.playerNames[slot][5] = 0xF6;

            loadGameScreenContext.dateNumbers[slot][0] = 0xF6;
            loadGameScreenContext.dateNumbers[slot][1] = 0xF6;

            loadGameScreenContext.seasonNames[slot][0] = 0xF6;

            loadGameScreenContext.dateEndings[slot][0] = 0xF6;
            loadGameScreenContext.dateEndings[slot][1] = 0xF6;

            loadGameScreenContext.flags[slot] = GAME_SLOT_AVAILABLE;

            break;

        case DIARY_SLOT_UNAVAILABLE:

            loadGameScreenContext.playerNames[slot][0] = char_SPACE;
            loadGameScreenContext.playerNames[slot][1] = char_SPACE;
            loadGameScreenContext.playerNames[slot][2] = char_SPACE;
            loadGameScreenContext.playerNames[slot][3] = char_SPACE;
            loadGameScreenContext.playerNames[slot][4] = char_SPACE;
            loadGameScreenContext.playerNames[slot][5] = char_SPACE;

            loadGameScreenContext.dateNumbers[slot][0] = char_SPACE;
            loadGameScreenContext.dateNumbers[slot][1] = char_SPACE;

            loadGameScreenContext.seasonNames[slot][0] = char_SPACE;

            loadGameScreenContext.dateEndings[slot][0] = char_SPACE;
            loadGameScreenContext.dateEndings[slot][1] = char_SPACE;

            loadGameScreenContext.flags[slot] = 0;

            break;       

    }

}
#else
void loadDiarySlotData(u8 slot, u8 controllerPakEnabled, u8 status) {

    switch (status) {

        case DIARY_SLOT_LOAD:

            if (loadGameFromSram(slot, controllerPakEnabled)) {

                setGlobalSeasonName(gSeason);

                loadGameScreenContext.seasonNames[slot][0] = gGlobalSeasonName[0];
                loadGameScreenContext.seasonNames[slot][1] = gGlobalSeasonName[1];
                loadGameScreenContext.seasonNames[slot][2] = gGlobalSeasonName[2];
                loadGameScreenContext.seasonNames[slot][3] = gGlobalSeasonName[3];
                loadGameScreenContext.seasonNames[slot][4] = gGlobalSeasonName[4];
                loadGameScreenContext.seasonNames[slot][5] = gGlobalSeasonName[5];

                switch (gYear) {
                    case 1:
                        loadGameScreenContext.dateEndings[slot][0] = char_s;
                        loadGameScreenContext.dateEndings[slot][1] = char_t;
                        break;
                    case 2:
                        loadGameScreenContext.dateEndings[slot][0] = char_n;
                        loadGameScreenContext.dateEndings[slot][1] = char_d;
                        break;
                    case 3:
                        loadGameScreenContext.dateEndings[slot][0] = char_r;
                        loadGameScreenContext.dateEndings[slot][1] = char_d;
                        break;
                    default:
                        loadGameScreenContext.dateEndings[slot][0] = char_t;
                        loadGameScreenContext.dateEndings[slot][1] = char_h;
                        break;
                }

                switch (slot) {
                    case 0:
                        convertNumberToGameVariableString(1, gYear, STANDALONE);
                        break;
                    case 1:
                        convertNumberToGameVariableString(5, gYear, STANDALONE);
                        break;
                    case 2:
                        convertNumberToGameVariableString(9, gYear, STANDALONE);
                        break;
                    case 3:
                        convertNumberToGameVariableString(13, gYear, STANDALONE);
                        break;
                    default:
                        break;
                }

                loadGameScreenContext.playerNames[slot][0] = gPlayer.name[0];
                loadGameScreenContext.playerNames[slot][1] = gPlayer.name[1];
                loadGameScreenContext.playerNames[slot][2] = gPlayer.name[2];
                loadGameScreenContext.playerNames[slot][3] = gPlayer.name[3];
                loadGameScreenContext.playerNames[slot][4] = gPlayer.name[4];
                loadGameScreenContext.playerNames[slot][5] = gPlayer.name[5];

                loadGameScreenContext.flags[slot] = GAME_SLOT_AVAILABLE | GAME_SLOT_ACTIVE;

            } else {

                loadGameScreenContext.playerNames[slot][0] = 0xF6;
                loadGameScreenContext.playerNames[slot][1] = 0xF6;
                loadGameScreenContext.playerNames[slot][2] = 0xF6;
                loadGameScreenContext.playerNames[slot][3] = 0xF6;
                loadGameScreenContext.playerNames[slot][4] = 0xF6;
                loadGameScreenContext.playerNames[slot][5] = 0xF6;

                loadGameScreenContext.dateNumbers[slot][0] = 0xF6;
                loadGameScreenContext.dateNumbers[slot][1] = 0xF6;

                loadGameScreenContext.seasonNames[slot][0] = 0xF6;
                loadGameScreenContext.seasonNames[slot][1] = 0xF6;
                loadGameScreenContext.seasonNames[slot][2] = 0xF6;
                loadGameScreenContext.seasonNames[slot][3] = 0xF6;
                loadGameScreenContext.seasonNames[slot][4] = 0xF6;
                loadGameScreenContext.seasonNames[slot][5] = 0xF6;

                loadGameScreenContext.dateEndings[slot][0] = 0xF6;
                loadGameScreenContext.dateEndings[slot][1] = 0xF6;

                loadGameScreenContext.flags[slot] = GAME_SLOT_AVAILABLE;
            }

            break;

        case DIARY_SLOT_EMPTY:

            loadGameScreenContext.playerNames[slot][0] = 0xF6;
            loadGameScreenContext.playerNames[slot][1] = 0xF6;
            loadGameScreenContext.playerNames[slot][2] = 0xF6;
            loadGameScreenContext.playerNames[slot][3] = 0xF6;
            loadGameScreenContext.playerNames[slot][4] = 0xF6;
            loadGameScreenContext.playerNames[slot][5] = 0xF6;

            loadGameScreenContext.dateNumbers[slot][0] = 0xF6;
            loadGameScreenContext.dateNumbers[slot][1] = 0xF6;

            loadGameScreenContext.seasonNames[slot][0] = 0xF6;
            loadGameScreenContext.seasonNames[slot][1] = 0xF6;
            loadGameScreenContext.seasonNames[slot][2] = 0xF6;
            loadGameScreenContext.seasonNames[slot][3] = 0xF6;
            loadGameScreenContext.seasonNames[slot][4] = 0xF6;
            loadGameScreenContext.seasonNames[slot][5] = 0xF6;

            loadGameScreenContext.dateEndings[slot][0] = 0xF6;
            loadGameScreenContext.dateEndings[slot][1] = 0xF6;

            loadGameScreenContext.flags[slot] = GAME_SLOT_AVAILABLE;

            break;

        case DIARY_SLOT_UNAVAILABLE:

            loadGameScreenContext.playerNames[slot][0] = char_SPACE;
            loadGameScreenContext.playerNames[slot][1] = char_SPACE;
            loadGameScreenContext.playerNames[slot][2] = char_SPACE;
            loadGameScreenContext.playerNames[slot][3] = char_SPACE;
            loadGameScreenContext.playerNames[slot][4] = char_SPACE;
            loadGameScreenContext.playerNames[slot][5] = char_SPACE;

            loadGameScreenContext.dateNumbers[slot][0] = char_SPACE;
            loadGameScreenContext.dateNumbers[slot][1] = char_SPACE;

            loadGameScreenContext.seasonNames[slot][0] = char_SPACE;
            loadGameScreenContext.seasonNames[slot][1] = char_SPACE;
            loadGameScreenContext.seasonNames[slot][2] = char_SPACE;
            loadGameScreenContext.seasonNames[slot][3] = char_SPACE;
            loadGameScreenContext.seasonNames[slot][4] = char_SPACE;
            loadGameScreenContext.seasonNames[slot][5] = char_SPACE;

            loadGameScreenContext.dateEndings[slot][0] = char_SPACE;
            loadGameScreenContext.dateEndings[slot][1] = char_SPACE;

            loadGameScreenContext.flags[slot] = 0;

            break;       

    }

}
#endif

//INCLUDE_ASM("asm/nonmatchings/game/gameFile", calculateSaveChecksum);

inline u16 calculateSaveChecksum(u8 buffer[]) {

    u16 result = 0;
    u16 i = 0;

    do {

        result += buffer[i];
        i++;

    } while (i < 4094);

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/game/gameFile", verifySaveChecksum);

inline u16 verifySaveChecksum(u8* buffer) {

    u16 result = 0;
    u16 i = 0;

    do {

        result += buffer[i];
        i++;

    } while (i < 4094);

    return result == *(u16*)(buffer + 4094);

}

//INCLUDE_ASM("asm/nonmatchings/game/gameFile", calculateRankingChecksum);

inline u16 calculateRankingChecksum(u8 buffer[]) {

    u16 result = 0;
    u16 i = 0;

    do {

        result += buffer[i];
        i++;

    } while (i < 254);

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/game/gameFile", verifyRankingChecksum);

inline u16 verifyRankingChecksum(u8 buffer[]) {

    u16 result = 0;
    u16 i = 0;

    do {

        result += buffer[i];
        i++;

    } while (i < 254);

    return result == *(u16*)(buffer + 254);

}

//INCLUDE_ASM("asm/nonmatchings/game/gameFile", initializeNewGameState);

void initializeNewGameState(void) {

    u8 i, j;
    
    gYear = 0;
    gSeason = 0;
    gDayOfWeek = 0;
    gDayOfMonth = 0;
    
    gPlayer.name[0] = 0;
    gPlayer.name[1] = 0;
    gPlayer.name[2] = 0;
    gPlayer.name[3] = 0;
    gPlayer.name[4] = 0;
    gPlayer.name[5] = 0;
    
    gFarmName[0] = 0;
    gFarmName[1] = 0;
    gFarmName[2] = 0;
    gFarmName[3] = 0;
    gFarmName[4] = 0;
    gFarmName[5] = 0;
    
    gGold = 0;
    gWeather = 0;
    gForecast = 0;
    gPlayerBirthdaySeason = 0;
    wateringCanUses = 0;
    gLumber = 0;
    fodderQuantity = 0;
    gSeasonTomorrow = 0;
    
    turnipSeedsQuantity = 0;
    potatoSeedsQuantity = 0;
    eggplantSeedsQuantity = 0;
    cabbageSeedsQuantity = 0;
    strawberrySeedsQuantity = 0;
    tomatoSeedsQuantity = 0;
    cornSeedsQuantity = 0;
    grassSeedsQuantity = 0;
    moondropSeedsQuantity = 0;
    pinkCatMintSeedsQuantity = 0;
    
    gHarvestKing = 6;

    blueMistSeedsQuantity = 0;
    
    gMaximumStamina = 0;
    gPlayer.currentStamina = 0;
    gPlayer.fatigueCounter = 0;
    gPlayer.staminaExhaustionLevel = 0;
    
    gAlcoholTolerance = 0;
    
    gHouseExtensionSelection = 0;
    houseExtensionConstructionCounter = 0;
    
    chickenFeedQuantity = 0;
    gCameraRotationOffset = 0;
    
    gHarvestCoinFinder = 0;
    gFlowerFestivalGoddess = 0;
    gCowFestivalEnteredCowIndex= 0;
    gVoteForFlowerFestivalGoddess = 0;
    
    gDeadAnimalName[0] = 0;
    gDeadAnimalName[1] = 0;
    gDeadAnimalName[2] = 0;
    gDeadAnimalName[3] = 0;
    gDeadAnimalName[4] = 0;
    gDeadAnimalName[5] = 0;

    gHappiness = 0;
    blueMistFlowerPlot = 0;
    anniversarySeason = 0;
    anniversaryDate = 0;
    babyBirthdaySeason = 0;
    babyBirthdayDate = 0;
    
    acquiredPowerNutBits = 0;
    medalBalance = 0;
    flowerShopPoints = 0;
    bakeryCardPoints = 0;
    
    gElliGrievingCounter = 0;
    
    totalTurnipsShipped = 0;
    totalPotatoesShipped = 0;
    totalEggplantsShipped = 0;
    totalCabbageShipped = 0;
    totalStrawberriesShipped = 0;
    totalTomatoesShipped = 0;
    totalCornShipped = 0;
    
    gTotalMilkShipped = 0;
    gTotalEggsShipped = 0;
    gTotalCropsShipped = 0;
    totalFishCaught = 0;
    
    gBabyName[0] = 0;
    gBabyName[1] = 0;
    gBabyName[2] = 0;
    gBabyName[3] = 0;
    gBabyName[4] = 0;
    gBabyName[5] = 0;
    
    gSickDays = 0;
    deadAnimalCount = 0;
    
    mrsManaCow1Index = 0;
    mrsManaCow2Index = 0;
    mrsManaCow3Index = 0;

    gPlayer.toolUseCounters[0] = 0;
    gPlayer.toolUseCounters[1] = 0;
    gPlayer.toolUseCounters[2] = 0;
    gPlayer.toolUseCounters[3] = 0;
    gPlayer.toolUseCounters[4] = 0;

    gPlayer.toolLevels[0] = TOOL_LEVEL_BASIC;
    gPlayer.toolLevels[1] = TOOL_LEVEL_BASIC;
    gPlayer.toolLevels[2] = TOOL_LEVEL_BASIC;
    gPlayer.toolLevels[3] = TOOL_LEVEL_BASIC;
    gPlayer.toolLevels[4] = TOOL_LEVEL_BASIC;
    
    gPlayer.bottleContents = BOTTLE_CONTENTS_EMPTY;

    tvContext.channelIndex = 0;
    tvContext.varietyShowEpisodeCounters[0] = 0;
    tvContext.varietyShowEpisodeCounters[1] = 0;
    tvContext.varietyShowEpisodeCounters[2] = 0;
    tvContext.varietyShowEpisodeCounters[3] = 0;
    tvContext.varietyShowEpisodeCounters[4] = 0;
    tvContext.varietyShowEpisodeCounters[5] = 0;
    tvContext.varietyShowEpisodeCounters[6] = 0;

    recipesBits[0] = 0;
    D_8016FB00 = 0;
    albumBits = 0;
    
    bornChickenIndex = 0;
    bornAnimalIndex = 0;
    
    gWife = 0xFF;
    gBabyAge = 0;
    
    gWifeConceptionCounter = 0;
    gWifePregnancyCounter = 0;
    mariaHarrisBabyAge = 0;
    mariaHarrisNewlywedCounter = 0;
    mariaHarrisPregnancyCounter = 0;
    popuriGrayBabyAge = 0;
    popuriGrayNewlywedCounter = 0;
    popuriGrayPregnancyCounter = 0;
    elliJeffBabyAge = 0;
    elliJeffNewlywedCounter = 0;
    elliJeffPregnancyCounter = 0;
    annCliffBabyAge = 0;
    annCliffNewlywedCounter = 0;
    annPregnancyCounter = 0;
    karenKaiBabyAge = 0;
    karenKaiNewlywedCounter = 0;
    karenPregnancyCounter = 0;
    
    dailyShippingBinValue = 0;
    
    readMailBits[0] = 0;
    
    D_801C3F3C = 0;
    D_801C3F40 = 0;
    
    mailboxBits[0] = 0;
    
    D_8016FFF0 = 0;
    D_8016FFF4 = 0;

    for (j = 0; j < MAX_TOOLBOX_SLOTS; j++) {
        gToolboxSlots[j] = 0;
    }

    for (j = 0; j < 32; j++) {
        freezerItemSlots[j] = 0;
    }

    for (j = 0; j < 32; j++) {
        cabinetItemSlots[j] = 0;
    }
    
    for (j = 0; j < MAX_RUCKSACK_SLOTS; j++) {
        gPlayer.belongingsSlots[j] = 0;
    }

    for (j = 0; j < MAX_TOOL_SLOTS_RUCKSACK; j++) {
        gPlayer.toolSlots[j] = 0;
    }

    for (j = 0; j < MAX_KEY_ITEMS; j++) {
        gPlayer.keyItemSlots[j] = 0;
    }

    for (j = 0; j < MAX_NPCS; j++) {
        npcAffection[j] = 0;
    }

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 7; j++) {
            calendarStickerGrid[i][j] = 0;
        }
    }

    dogInfo.name[0] = 0;
    dogInfo.name[1] = 0;
    dogInfo.name[2] = 0;
    dogInfo.name[3] = 0;
    dogInfo.name[4] = 0;
    dogInfo.name[5] = 0;
    dogInfo.affection = 0;
    dogInfo.location = 0;
    dogInfo.coordinates.x = 0;
    dogInfo.coordinates.z = 0;
    dogInfo.bestRacePlacement = 0;

    horseInfo.name[0] = 0;
    horseInfo.name[1] = 0;
    horseInfo.name[2] = 0;
    horseInfo.name[3] = 0;
    horseInfo.name[4] = 0;
    horseInfo.name[5] = 0;
    horseInfo.affection = 0;
    horseInfo.location = 0;
    horseInfo.coordinates.x = 0;
    horseInfo.coordinates.z = 0;
    horseInfo.grown = 0;
    horseInfo.age = 0;
    horseInfo.bestRacePlacement = 0;
    horseInfo.flags = 0;

    for (j = 0; j < MAX_CHICKENS; j++) {
        
        gChickens[j].name[0] = 0;
        gChickens[j].name[1] = 0;
        gChickens[j].name[2] = 0;
        gChickens[j].name[3] = 0;
        gChickens[j].name[4] = 0;
        gChickens[j].name[5] = 0;
        
        gChickens[j].location = 0;

        gChickens[j].coordinates.x = 0;
        gChickens[j].coordinates.z = 0;
        
        gChickens[j].type = 0;
        gChickens[j].condition = 0;
        gChickens[j].typeCounter = 0;
        gChickens[j].conditionCounter = 0;
        gChickens[j].flags = 0;

    }

    for (j = 0; j < MAX_FARM_ANIMALS; j++) {

        gFarmAnimals[j].name[0] = 0;
        gFarmAnimals[j].name[1] = 0;
        gFarmAnimals[j].name[2] = 0;
        gFarmAnimals[j].name[3] = 0;
        gFarmAnimals[j].name[4] = 0;
        gFarmAnimals[j].name[5] = 0;

        gFarmAnimals[j].affection = 0;
        gFarmAnimals[j].location = 0;

        gFarmAnimals[j].coordinates.x = 0;
        gFarmAnimals[j].coordinates.z = 0;
                
        gFarmAnimals[j].type = 0;
        gFarmAnimals[j].condition = 0;
        gFarmAnimals[j].typeCounter = 0;
        gFarmAnimals[j].conditionCounter = 0;
        gFarmAnimals[j].flags = 0;

        gFarmAnimals[j].motherName[0] = 0;
        gFarmAnimals[j].motherName[1] = 0;
        gFarmAnimals[j].motherName[2] = 0;
        gFarmAnimals[j].motherName[3] = 0;
        gFarmAnimals[j].motherName[4] = 0;
        gFarmAnimals[j].motherName[5] = 0;
        gFarmAnimals[j].birthdaySeason = 0;
        gFarmAnimals[j].birthdayDayOfMonth = 0;
        gFarmAnimals[j].cowFestivalPlacement = 0;
        
    }
    
    for (i = 0; i < FIELD_HEIGHT; i++) {
        for (j = 0; j < FIELD_WIDTH; j++) {
            farmFieldTiles[i][j] = 0;
        }
    }

    for (i = 0; i < FIELD_HEIGHT; i++) {
        for (j = 0; j < FIELD_WIDTH; j++) {
            greenhouseFieldTiles[i][j] = 0;
        }
    }

    lifeEventBits[0] = 0;
    lifeEventBits[1] = 0;
    lifeEventBits[2] = 0;
    lifeEventBits[3] = 0;
    lifeEventBits[4] = 0;
    lifeEventBits[5] = 0;
    lifeEventBits[6] = 0;
    lifeEventBits[7] = 0;
    lifeEventBits[8] = 0;
    lifeEventBits[9] = 0;
    lifeEventBits[10] = 0;
    lifeEventBits[11] = 0;
    lifeEventBits[12] = 0;
    lifeEventBits[13] = 0;
    lifeEventBits[14] = 0;
    lifeEventBits[15] = 0;

    specialDialogueBits[0] = 0;
    specialDialogueBits[1] = 0;
    specialDialogueBits[2] = 0;
    specialDialogueBits[3] = 0;
    specialDialogueBits[4] = 0;
    specialDialogueBits[5] = 0;
    specialDialogueBits[6] = 0;
    specialDialogueBits[7] = 0;
    specialDialogueBits[8] = 0;
    specialDialogueBits[9] = 0;
    specialDialogueBits[10] = 0;
    specialDialogueBits[11] = 0;
    specialDialogueBits[12] = 0;
    specialDialogueBits[13] = 0;
    specialDialogueBits[14] = 0;
    specialDialogueBits[15] = 0;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/gameFile", loadGameFromSram);

bool loadGameFromSram(u8 saveSlot, bool controllerPakEnabled) {

    u32 devAddr;
    u32 vaddr;
    u8 signatureValid;
    u8 checksumValid;
    u16 checksum;
    SramBuffer* buff;

    u8 i, j;
    u8 row, col;
    u16 idx;

    bool result;

    // Get SRAM address (each save is 0x1000 bytes)
    devAddr = (saveSlot << 12) + SRAM_START_ADDR;
    vaddr = SRAM_BUFFER;
    buff = (SramBuffer*)vaddr;

    if (controllerPakEnabled == FALSE) {
        sramLoad(devAddr, vaddr, SAVE_DATA_SIZE);
    } else {
        resetControllerPakState();
        if (loadGameScreenContext.controllerPakEnabled) {
            readControllerPakFile(CONTROLLER_1,
                &loadGameScreenContext.controllerPakNoteNameA[(saveSlot * 4 + saveSlot) * 4 + saveSlot],
                &loadGameScreenContext.controllerPakNoteNameB[(saveSlot * 4 + saveSlot) * 4 + saveSlot - 5],
                0, SAVE_DATA_SIZE, vaddr);
        }
    }

    gYear = buff->year;
    gSeason = buff->season;
    gDayOfWeek = buff->dayOfWeek;
    gDayOfMonth = buff->dayOfMonth;

    gPlayer.name[0] = buff->playerName[0];
    gPlayer.name[1] = buff->playerName[1];
    gPlayer.name[2] = buff->playerName[2];
    gPlayer.name[3] = buff->playerName[3];
    gPlayer.name[4] = buff->playerName[4];
    gPlayer.name[5] = buff->playerName[5];

    gFarmName[0] = buff->farmName[0];
    gFarmName[1] = buff->farmName[1];
    gFarmName[2] = buff->farmName[2];
    gFarmName[3] = buff->farmName[3];
    gFarmName[4] = buff->farmName[4];
    gFarmName[5] = buff->farmName[5];

    gGold = buff->gold;
    gWeather = buff->weather;
    gForecast = buff->forecast;
    gPlayerBirthdaySeason = buff->playerBirthdaySeason;
    wateringCanUses = buff->wateringCanUses;
    gLumber = buff->lumber;
    fodderQuantity = buff->fodderQuantity;
    gSeasonTomorrow = buff->seasonTomorrow;

    turnipSeedsQuantity = buff->turnipSeedsQuantity;
    potatoSeedsQuantity = buff->potatoSeedsQuantity;
    eggplantSeedsQuantity = buff->eggplantSeedsQuantity;
    cabbageSeedsQuantity = buff->cabbageSeedsQuantity;
    strawberrySeedsQuantity = buff->strawberrySeedsQuantity;
    tomatoSeedsQuantity = buff->tomatoSeedsQuantity;
    cornSeedsQuantity = buff->cornSeedsQuantity;
    grassSeedsQuantity = buff->grassSeedsQuantity;
    moondropSeedsQuantity = buff->moondropSeedsQuantity;
    pinkCatMintSeedsQuantity = buff->pinkCatMintSeedsQuantity;
    blueMistSeedsQuantity = buff->blueMistSeedsQuantity;

    gMaximumStamina = buff->maximumStamina;
    gPlayer.currentStamina = buff->currentStamina;
    gPlayer.fatigueCounter = buff->fatigueCounter;
    gPlayer.staminaExhaustionLevel = buff->staminaExhaustionLevel;

    gAlcoholTolerance = buff->alcoholTolerance;
    gHouseExtensionSelection = buff->houseExtensionSelection;
    houseExtensionConstructionCounter = buff->houseExtensionConstructionCounter;
    chickenFeedQuantity = buff->chickenFeedQuantity;
    gCameraRotationOffset = buff->cameraRotationOffset;

    gHarvestKing = buff->harvestKing;
    gHarvestCoinFinder = buff->harvestCoinFinder;
    gFlowerFestivalGoddess = buff->flowerFestivalGoddess;
    gCowFestivalEnteredCowIndex= buff->cowFestivalEnteredCowIndex;
    gVoteForFlowerFestivalGoddess = buff->voteForFlowerFestivalGoddess;

    gDeadAnimalName[0] = buff->gDeadAnimalName[0];
    gDeadAnimalName[1] = buff->gDeadAnimalName[1];
    gDeadAnimalName[2] = buff->gDeadAnimalName[2];
    gDeadAnimalName[3] = buff->gDeadAnimalName[3];
    gDeadAnimalName[4] = buff->gDeadAnimalName[4];
    gDeadAnimalName[5] = buff->gDeadAnimalName[5];

    gHappiness = buff->happiness;
    blueMistFlowerPlot = buff->blueMistFlowerPlot;
    anniversarySeason = buff->anniversarySeason;
    anniversaryDate = buff->anniversaryDate;
    babyBirthdaySeason = buff->babyBirthdaySeason;
    babyBirthdayDate = buff->babyBirthdayDate;

    acquiredPowerNutBits = buff->acquiredPowerNutBits;
    medalBalance = buff->medalBalance;
    flowerShopPoints = buff->flowerShopPoints;
    bakeryCardPoints = buff->bakeryCardPoints;
    gElliGrievingCounter = buff->elliGrievingCounter;

    totalTurnipsShipped = buff->totalTurnipsShipped;
    totalPotatoesShipped = buff->totalPotatoesShipped;
    totalEggplantsShipped = buff->totalEggplantsShipped;
    totalCabbageShipped = buff->totalCabbageShipped;
    totalStrawberriesShipped = buff->totalStrawberriesShipped;
    totalTomatoesShipped = buff->totalTomatoesShipped;
    totalCornShipped = buff->totalCornShipped;

    gTotalMilkShipped = buff->totalMilkShipped;
    gTotalEggsShipped = buff->totalEggsShipped;
    gTotalCropsShipped = buff->totalCropsShipped;
    totalFishCaught = buff->totalFishCaught;

    gBabyName[0] = buff->babyName[0];
    gBabyName[1] = buff->babyName[1];
    gBabyName[2] = buff->babyName[2];
    gBabyName[3] = buff->babyName[3];
    gBabyName[4] = buff->babyName[4];
    gBabyName[5] = buff->babyName[5];

    gSickDays = buff->sickDays;
    deadAnimalCount = buff->deadAnimalCount;

    mrsManaCow1Index = buff->mrsManaCow1Index;
    mrsManaCow2Index = buff->mrsManaCow2Index;
    mrsManaCow3Index = buff->mrsManaCow3Index;

    gPlayer.toolUseCounters[0] = buff->toolUseCounters[0];
    gPlayer.toolUseCounters[1] = buff->toolUseCounters[1];
    gPlayer.toolUseCounters[2] = buff->toolUseCounters[2];
    gPlayer.toolUseCounters[3] = buff->toolUseCounters[3];
    gPlayer.toolUseCounters[4] = buff->toolUseCounters[4];

    gPlayer.toolLevels[0] = buff->toolLevels[0];
    gPlayer.toolLevels[1] = buff->toolLevels[1];
    gPlayer.toolLevels[2] = buff->toolLevels[2];
    gPlayer.toolLevels[3] = buff->toolLevels[3];
    gPlayer.toolLevels[4] = buff->toolLevels[4];

    gPlayer.bottleContents = buff->bottleContents;

    tvContext.channelIndex = buff->tvChannelIndex;
    tvContext.varietyShowEpisodeCounters[0] = buff->varietyShowEpisodeCounters[0];
    tvContext.varietyShowEpisodeCounters[1] = buff->varietyShowEpisodeCounters[1];
    tvContext.varietyShowEpisodeCounters[2] = buff->varietyShowEpisodeCounters[2];
    tvContext.varietyShowEpisodeCounters[3] = buff->varietyShowEpisodeCounters[3];
    tvContext.varietyShowEpisodeCounters[4] = buff->varietyShowEpisodeCounters[4];
    tvContext.varietyShowEpisodeCounters[5] = buff->varietyShowEpisodeCounters[5];
    tvContext.varietyShowEpisodeCounters[6] = buff->varietyShowEpisodeCounters[6];

    recipesBits[0] = buff->recipesBits;
    D_8016FB00 = buff->unk_DC;
    albumBits = buff->albumBits;

    bornChickenIndex = buff->bornChickenIndex;
    bornAnimalIndex = buff->bornAnimalIndex;

    gWife = buff->wife;
    gBabyAge = buff->babyAge;
    gWifeConceptionCounter = buff->wifeConceptionCounter;
    gWifePregnancyCounter = buff->wifePregnancyCounter;

    mariaHarrisBabyAge = buff->mariaHarrisBabyAge;
    mariaHarrisNewlywedCounter = buff->mariaHarrisNewlywedCounter;
    mariaHarrisPregnancyCounter = buff->mariaHarrisPregnancyCounter;
    popuriGrayBabyAge = buff->popuriGrayBabyAge;
    popuriGrayNewlywedCounter = buff->popuriGrayNewlywedCounter;
    popuriGrayPregnancyCounter = buff->popuriGrayPregnancyCounter;
    elliJeffBabyAge = buff->elliJeffBabyAge;
    elliJeffNewlywedCounter = buff->elliJeffNewlywedCounter;
    elliJeffPregnancyCounter = buff->elliJeffPregnancyCounter;
    annCliffBabyAge = buff->annCliffBabyAge;
    annCliffNewlywedCounter = buff->annCliffNewlywedCounter;
    annPregnancyCounter = buff->annPregnancyCounter;
    karenKaiBabyAge = buff->karenKaiBabyAge;
    karenKaiNewlywedCounter = buff->karenKaiNewlywedCounter;
    karenPregnancyCounter = buff->karenPregnancyCounter;

    dailyShippingBinValue = buff->dailyShippingBinValue;
    readMailBits[0] = buff->readMailBits;
    D_801C3F3C = buff->unk_104;
    D_801C3F40 = buff->unk_108;
    mailboxBits[0] = buff->mailboxBits;
    D_8016FFF0 = buff->unk_110;
    D_8016FFF4 = buff->unk_114;

    for (i = 0; i < MAX_TOOLBOX_SLOTS; i++) {
        gToolboxSlots[i] = *((u8*)buff + 0x380 + i);
    }

    for (i = 0; i < 32; i++) {
        freezerItemSlots[i] = *((u8*)buff + 0x3A0 + i);
    }

    for (i = 0; i < 32; i++) {
        cabinetItemSlots[i] = *((u8*)buff + 0x3C0 + i);
    }
 
    for (i = 0; i < MAX_RUCKSACK_SLOTS; i++) {
        gPlayer.belongingsSlots[i] = *((u8*)buff + 0x400 + i);
    }

    for (i = 0; i < MAX_TOOL_SLOTS_RUCKSACK; i++) {
        gPlayer.toolSlots[i] = *((u8*)buff + 0x410 + i);
    }

    for (i = 0; i < MAX_KEY_ITEMS; i++) {
        gPlayer.keyItemSlots[i] = *((u8*)buff + 0x420 + i);
    } 

    for (i = 0; i < MAX_NPCS; i++) {
        npcAffection[i] =  *((u8*)buff + 0x480 + i);
    } 
    
    row = 0;
    i = 0;

    for (row = 0; row < 5; row++) {
        for (col = 0; col < 7; col++) {
            calendarStickerGrid[row][col] = ((u8*)&buff->calendarStickerGrid)[i];
            i++;
        }
    }

    dogInfo.name[0] = buff->dogName[0];
    dogInfo.name[1] = buff->dogName[1];
    dogInfo.name[2] = buff->dogName[2];
    dogInfo.name[3] = buff->dogName[3];
    dogInfo.name[4] = buff->dogName[4];
    dogInfo.name[5] = buff->dogName[5];
    dogInfo.affection = buff->dogAffection;
    dogInfo.location = buff->dogLocation;
    dogInfo.coordinates.x = buff->dogCoordX;
    dogInfo.coordinates.z = buff->dogCoordZ;
    dogInfo.bestRacePlacement = buff->dogBestRacePlacement;

    horseInfo.name[0] = buff->horseName[0];
    horseInfo.name[1] = buff->horseName[1];
    horseInfo.name[2] = buff->horseName[2];
    horseInfo.name[3] = buff->horseName[3];
    horseInfo.name[4] = buff->horseName[4];
    horseInfo.name[5] = buff->horseName[5];
    horseInfo.affection = buff->horseAffection;
    horseInfo.location = buff->horseLocation;
    horseInfo.coordinates.x = buff->horseCoordX;
    horseInfo.coordinates.z = buff->horseCoordZ;
    horseInfo.grown = buff->horseGrown;
    horseInfo.age = buff->horseAge;
    horseInfo.bestRacePlacement = buff->horseBestRacePlacement;
    horseInfo.flags = buff->horseFlags;

    for (i = 0; i < MAX_CHICKENS; i++) {
        gChickens[i].name[0] = *((u8*)buff + 0x600 + (i << 5));
        gChickens[i].name[1] = *((u8*)buff + 0x601 + (i << 5));
        gChickens[i].name[2] = *((u8*)buff + 0x602 + (i << 5));
        gChickens[i].name[3] = *((u8*)buff + 0x603 + (i << 5));
        gChickens[i].name[4] = *((u8*)buff + 0x604 + (i << 5));
        gChickens[i].name[5] = *((u8*)buff + 0x605 + (i << 5));
        gChickens[i].location = *((u8*)buff + 0x607 + (i << 5));
        gChickens[i].coordinates.x = *(f32*)((u8*)buff + (i << 5) + 0x608);
        gChickens[i].coordinates.z = *(f32*)((u8*)buff + (i << 5) + 0x60C);
        gChickens[i].type = *((u8*)buff + 0x610 + (i << 5));
        gChickens[i].condition = *((u8*)buff + 0x611 + (i << 5));
        gChickens[i].typeCounter = *((u8*)buff + 0x612 + (i << 5));
        gChickens[i].conditionCounter = *((u8*)buff + 0x613 + (i << 5));
        gChickens[i].flags = *(u16*)((u8*)buff + (i << 5) + 0x614);
    } 

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {
        gFarmAnimals[i].name[0] = *((u8*)buff + 0x800 + (i << 5));
        gFarmAnimals[i].name[1] = *((u8*)buff + 0x801 + (i << 5));
        gFarmAnimals[i].name[2] = *((u8*)buff + 0x802 + (i << 5));
        gFarmAnimals[i].name[3] = *((u8*)buff + 0x803 + (i << 5));
        gFarmAnimals[i].name[4] = *((u8*)buff + 0x804 + (i << 5));
        gFarmAnimals[i].name[5] = *((u8*)buff + 0x805 + (i << 5));
        gFarmAnimals[i].affection = *((u8*)buff + 0x806 + (i << 5));
        gFarmAnimals[i].location = *((u8*)buff + 0x807 + (i << 5));
        gFarmAnimals[i].coordinates.x = *(f32*)((u8*)buff + (i << 5) + 0x808);
        gFarmAnimals[i].coordinates.z = *(f32*)((u8*)buff + (i << 5) + 0x80C);
        gFarmAnimals[i].type = *((u8*)buff + 0x810 + (i << 5));
        gFarmAnimals[i].condition = *((u8*)buff + 0x811 + (i << 5));
        gFarmAnimals[i].typeCounter = *((u8*)buff + 0x812 + (i << 5));
        gFarmAnimals[i].conditionCounter = *((u8*)buff + 0x813 + (i << 5));
        gFarmAnimals[i].flags = *(u16*)((u8*)buff + 0x814 + (i << 5));
        gFarmAnimals[i].motherName[0] = *((u8*)buff + 0x816 + (i << 5));
        gFarmAnimals[i].motherName[1] = *((u8*)buff + 0x817 + (i << 5));
        gFarmAnimals[i].motherName[2] = *((u8*)buff + 0x818 + (i << 5));
        gFarmAnimals[i].motherName[3] = *((u8*)buff + 0x819 + (i << 5));
        gFarmAnimals[i].motherName[4] = *((u8*)buff + 0x81A + (i << 5));
        gFarmAnimals[i].motherName[5] = *((u8*)buff + 0x81B + (i << 5));
        gFarmAnimals[i].birthdaySeason = *((u8*)buff + 0x81C + (i << 5));
        gFarmAnimals[i].birthdayDayOfMonth = *((u8*)buff + 0x81D + (i << 5));
        gFarmAnimals[i].cowFestivalPlacement = *((u8*)buff + 0x81E + (i << 5));
    }

    row = 0;
    idx = 0;
    
    for (row = 0; row < FIELD_HEIGHT; row++) {
        for (col = 0; col < FIELD_WIDTH; col++) {
            farmFieldTiles[row][col] = ((u8*)&buff->farmFieldTiles)[idx];
            idx++;
        }
    }

    row = 0;
    idx = 0;
    
    for (row = 0; row < FIELD_HEIGHT; row++) {
        for (col = 0; col < FIELD_WIDTH; col++) {
            greenhouseFieldTiles[row][col] = ((u8*)&buff->greenhouseFieldTiles)[idx];
            idx++;
        }
    }
        
    result = FALSE;
    
    lifeEventBits[0] = buff->lifeEventBits[0];
    lifeEventBits[1] = buff->lifeEventBits[1];
    lifeEventBits[2] = buff->lifeEventBits[2];
    lifeEventBits[3] = buff->lifeEventBits[3];
    lifeEventBits[4] = buff->lifeEventBits[4];
    lifeEventBits[5] = buff->lifeEventBits[5];
    lifeEventBits[6] = buff->lifeEventBits[6];
    lifeEventBits[7] = buff->lifeEventBits[7];
    lifeEventBits[8] = buff->lifeEventBits[8];
    lifeEventBits[9] = buff->lifeEventBits[9];
    lifeEventBits[10] = buff->lifeEventBits[10];
    lifeEventBits[11] = buff->lifeEventBits[11];
    lifeEventBits[12] = buff->lifeEventBits[12];
    lifeEventBits[13] = buff->lifeEventBits[13];
    lifeEventBits[14] = buff->lifeEventBits[14];
    lifeEventBits[15] = buff->lifeEventBits[15];

    specialDialogueBits[0] = buff->specialDialogueBits[0];
    specialDialogueBits[1] = buff->specialDialogueBits[1];
    specialDialogueBits[2] = buff->specialDialogueBits[2];
    specialDialogueBits[3] = buff->specialDialogueBits[3];
    specialDialogueBits[4] = buff->specialDialogueBits[4];
    specialDialogueBits[5] = buff->specialDialogueBits[5];
    specialDialogueBits[6] = buff->specialDialogueBits[6];
    specialDialogueBits[7] = buff->specialDialogueBits[7];
    specialDialogueBits[8] = buff->specialDialogueBits[8];
    specialDialogueBits[9] = buff->specialDialogueBits[9];
    specialDialogueBits[10] = buff->specialDialogueBits[10];
    specialDialogueBits[11] = buff->specialDialogueBits[11];
    specialDialogueBits[12] = buff->specialDialogueBits[12];
    specialDialogueBits[13] = buff->specialDialogueBits[13];
    specialDialogueBits[14] = buff->specialDialogueBits[14];
    specialDialogueBits[15] = buff->specialDialogueBits[15];

    if (verifySramSignature(buff->signature) ) {
        if (verifySaveChecksum(buff)) {
            result = TRUE;
        }
    } 

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/game/gameFile", saveGameToSram);

// save game state to sram
bool saveGameToSram(u8 saveSlot) {

    SramBuffer* buff = (SramBuffer*)SRAM_BUFFER;
    u32 sramOffset = saveSlot << 12;
    u32 devAddr = sramOffset + SRAM_START_ADDR;
    
    bool result = FALSE;

    u8 i, j;
    u8 row, col;
    u16 idx;
    u8 idx2;
    
    // ?
    buff->signature[0] = sramSignature[0];
    sramBuffer.signature[1] = sramSignature[1];
    sramBuffer.signature[2] = sramSignature[2];
    sramBuffer.signature[3] = sramSignature[3];
    sramBuffer.signature[4] = sramSignature[4];
    sramBuffer.signature[5] = sramSignature[5];
    sramBuffer.signature[6] = sramSignature[6];
    sramBuffer.signature[7] = sramSignature[7];
    sramBuffer.signature[8] = sramSignature[8];
    sramBuffer.signature[9] = sramSignature[9];
    sramBuffer.signature[10] = sramSignature[10];
    sramBuffer.signature[11] = sramSignature[11];
    sramBuffer.signature[12] = sramSignature[12];
    sramBuffer.signature[13] = sramSignature[13];
    sramBuffer.signature[14] = sramSignature[14];
    sramBuffer.signature[15] = sramSignature[15];

    sramBuffer.year = gYear;
    sramBuffer.season = gSeason;
    sramBuffer.dayOfWeek = gDayOfWeek;
    sramBuffer.dayOfMonth = gDayOfMonth;

    sramBuffer.playerName[0] = gPlayer.name[0];
    sramBuffer.playerName[1] = gPlayer.name[1];
    sramBuffer.playerName[2] = gPlayer.name[2];
    sramBuffer.playerName[3] = gPlayer.name[3];
    sramBuffer.playerName[4] = gPlayer.name[4];
    sramBuffer.playerName[5] = gPlayer.name[5];

    sramBuffer.farmName[0] = gFarmName[0];
    sramBuffer.farmName[1] = gFarmName[1];
    sramBuffer.farmName[2] = gFarmName[2];
    sramBuffer.farmName[3] = gFarmName[3];
    sramBuffer.farmName[4] = gFarmName[4];
    sramBuffer.farmName[5] = gFarmName[5];

    sramBuffer.gold = gGold;
    sramBuffer.weather = gWeather;
    sramBuffer.forecast = gForecast;
    sramBuffer.playerBirthdaySeason = gPlayerBirthdaySeason;
    sramBuffer.wateringCanUses = wateringCanUses;
    sramBuffer.lumber = gLumber;
    sramBuffer.fodderQuantity = fodderQuantity;
    sramBuffer.seasonTomorrow = gSeasonTomorrow;

    sramBuffer.turnipSeedsQuantity = turnipSeedsQuantity;
    sramBuffer.potatoSeedsQuantity = potatoSeedsQuantity;
    sramBuffer.eggplantSeedsQuantity = eggplantSeedsQuantity;
    sramBuffer.cabbageSeedsQuantity = cabbageSeedsQuantity;
    sramBuffer.strawberrySeedsQuantity = strawberrySeedsQuantity;
    sramBuffer.tomatoSeedsQuantity = tomatoSeedsQuantity;
    sramBuffer.cornSeedsQuantity = cornSeedsQuantity;
    sramBuffer.grassSeedsQuantity = grassSeedsQuantity;
    sramBuffer.moondropSeedsQuantity = moondropSeedsQuantity;
    sramBuffer.pinkCatMintSeedsQuantity = pinkCatMintSeedsQuantity;
    sramBuffer.blueMistSeedsQuantity = blueMistSeedsQuantity;

    sramBuffer.maximumStamina = gMaximumStamina;
    sramBuffer.currentStamina = gPlayer.currentStamina;
    sramBuffer.fatigueCounter = gPlayer.fatigueCounter;
    sramBuffer.staminaExhaustionLevel = gPlayer.staminaExhaustionLevel;

    sramBuffer.alcoholTolerance = gAlcoholTolerance;
    sramBuffer.houseExtensionSelection = gHouseExtensionSelection;
    sramBuffer.houseExtensionConstructionCounter = houseExtensionConstructionCounter;
    sramBuffer.chickenFeedQuantity = chickenFeedQuantity;
    sramBuffer.cameraRotationOffset = gCameraRotationOffset;

    sramBuffer.harvestKing = gHarvestKing;
    sramBuffer.harvestCoinFinder = gHarvestCoinFinder;
    sramBuffer.flowerFestivalGoddess = gFlowerFestivalGoddess;
    sramBuffer.cowFestivalEnteredCowIndex = gCowFestivalEnteredCowIndex;
    sramBuffer.voteForFlowerFestivalGoddess = gVoteForFlowerFestivalGoddess;

    sramBuffer.gDeadAnimalName[0] = gDeadAnimalName[0];
    sramBuffer.gDeadAnimalName[1] = gDeadAnimalName[1];
    sramBuffer.gDeadAnimalName[2] = gDeadAnimalName[2];
    sramBuffer.gDeadAnimalName[3] = gDeadAnimalName[3];
    sramBuffer.gDeadAnimalName[4] = gDeadAnimalName[4];
    sramBuffer.gDeadAnimalName[5] = gDeadAnimalName[5];

    sramBuffer.happiness = gHappiness;
    sramBuffer.blueMistFlowerPlot = blueMistFlowerPlot;
    sramBuffer.anniversarySeason = anniversarySeason;
    sramBuffer.anniversaryDate = anniversaryDate;
    sramBuffer.babyBirthdaySeason = babyBirthdaySeason;
    sramBuffer.babyBirthdayDate = babyBirthdayDate;

    sramBuffer.acquiredPowerNutBits = acquiredPowerNutBits;
    sramBuffer.medalBalance = medalBalance;
    sramBuffer.flowerShopPoints = flowerShopPoints;
    sramBuffer.bakeryCardPoints = bakeryCardPoints;
    sramBuffer.elliGrievingCounter = gElliGrievingCounter;

    sramBuffer.totalTurnipsShipped = totalTurnipsShipped;
    sramBuffer.totalPotatoesShipped = totalPotatoesShipped;
    sramBuffer.totalEggplantsShipped = totalEggplantsShipped;
    sramBuffer.totalCabbageShipped = totalCabbageShipped;
    sramBuffer.totalStrawberriesShipped = totalStrawberriesShipped;
    sramBuffer.totalTomatoesShipped = totalTomatoesShipped;
    sramBuffer.totalCornShipped = totalCornShipped;

    sramBuffer.totalMilkShipped = gTotalMilkShipped;
    sramBuffer.totalEggsShipped = gTotalEggsShipped;
    sramBuffer.totalCropsShipped = gTotalCropsShipped;
    sramBuffer.totalFishCaught = totalFishCaught;

    sramBuffer.babyName[0] = gBabyName[0];
    sramBuffer.babyName[1] = gBabyName[1];
    sramBuffer.babyName[2] = gBabyName[2];
    sramBuffer.babyName[3] = gBabyName[3];
    sramBuffer.babyName[4] = gBabyName[4];
    sramBuffer.babyName[5] = gBabyName[5];

    sramBuffer.sickDays = gSickDays;
    sramBuffer.deadAnimalCount = deadAnimalCount;

    sramBuffer.mrsManaCow1Index = mrsManaCow1Index;
    sramBuffer.mrsManaCow2Index = mrsManaCow2Index;
    sramBuffer.mrsManaCow3Index = mrsManaCow3Index;

    sramBuffer.toolUseCounters[0] = gPlayer.toolUseCounters[0];
    sramBuffer.toolUseCounters[1] = gPlayer.toolUseCounters[1];
    sramBuffer.toolUseCounters[2] = gPlayer.toolUseCounters[2];
    sramBuffer.toolUseCounters[3] = gPlayer.toolUseCounters[3];
    sramBuffer.toolUseCounters[4] = gPlayer.toolUseCounters[4];

    sramBuffer.toolLevels[0] = gPlayer.toolLevels[0];
    sramBuffer.toolLevels[1] = gPlayer.toolLevels[1];
    sramBuffer.toolLevels[2] = gPlayer.toolLevels[2];
    sramBuffer.toolLevels[3] = gPlayer.toolLevels[3];
    sramBuffer.toolLevels[4] = gPlayer.toolLevels[4];

    sramBuffer.bottleContents = gPlayer.bottleContents;

    sramBuffer.tvChannelIndex = tvContext.channelIndex;
    sramBuffer.varietyShowEpisodeCounters[0] = tvContext.varietyShowEpisodeCounters[0];
    sramBuffer.varietyShowEpisodeCounters[1] = tvContext.varietyShowEpisodeCounters[1];
    sramBuffer.varietyShowEpisodeCounters[2] = tvContext.varietyShowEpisodeCounters[2];
    sramBuffer.varietyShowEpisodeCounters[3] = tvContext.varietyShowEpisodeCounters[3];
    sramBuffer.varietyShowEpisodeCounters[4] = tvContext.varietyShowEpisodeCounters[4];
    sramBuffer.varietyShowEpisodeCounters[5] = tvContext.varietyShowEpisodeCounters[5];
    sramBuffer.varietyShowEpisodeCounters[6] = tvContext.varietyShowEpisodeCounters[6];

    sramBuffer.recipesBits = recipesBits[0];
    sramBuffer.unk_DC = D_8016FB00;
    sramBuffer.albumBits = albumBits;

    sramBuffer.bornChickenIndex = bornChickenIndex;
    sramBuffer.bornAnimalIndex = bornAnimalIndex;

    sramBuffer.wife = gWife; 
    sramBuffer.babyAge = gBabyAge;
    sramBuffer.wifeConceptionCounter = gWifeConceptionCounter;
    sramBuffer.wifePregnancyCounter = gWifePregnancyCounter;

    sramBuffer.mariaHarrisBabyAge = mariaHarrisBabyAge;
    sramBuffer.mariaHarrisNewlywedCounter = mariaHarrisNewlywedCounter;
    sramBuffer.mariaHarrisPregnancyCounter = mariaHarrisPregnancyCounter;
    sramBuffer.popuriGrayBabyAge = popuriGrayBabyAge;
    sramBuffer.popuriGrayNewlywedCounter = popuriGrayNewlywedCounter;
    sramBuffer.popuriGrayPregnancyCounter = popuriGrayPregnancyCounter;
    sramBuffer.elliJeffBabyAge = elliJeffBabyAge;
    sramBuffer.elliJeffNewlywedCounter = elliJeffNewlywedCounter;
    sramBuffer.elliJeffPregnancyCounter = elliJeffPregnancyCounter;
    sramBuffer.annCliffBabyAge = annCliffBabyAge;
    sramBuffer.annCliffNewlywedCounter = annCliffNewlywedCounter;
    sramBuffer.annPregnancyCounter = annPregnancyCounter;
    sramBuffer.karenKaiBabyAge = karenKaiBabyAge;
    sramBuffer.karenKaiNewlywedCounter = karenKaiNewlywedCounter;
    sramBuffer.karenPregnancyCounter = karenPregnancyCounter;
    
    sramBuffer.dailyShippingBinValue = dailyShippingBinValue;
    sramBuffer.readMailBits = readMailBits[0];
    sramBuffer.unk_104 = D_801C3F3C;
    sramBuffer.unk_108 = D_801C3F40;
    sramBuffer.mailboxBits = mailboxBits[0];
    sramBuffer.unk_110 = D_8016FFF0;
    sramBuffer.unk_114 = D_8016FFF4;

    for (i = 0; i < MAX_TOOLBOX_SLOTS; i++) {
        *((u8*)buff + 0x380 + i) = gToolboxSlots[i];
    }

    for (i = 0; i < 32; i++) {
        *((u8*)buff + 0x3A0 + i) = freezerItemSlots[i];
    }

    for (i = 0; i < 32; i++) {
        *((u8*)buff + 0x3C0 + i) = cabinetItemSlots[i];
    }

    for (i = 0; i < MAX_RUCKSACK_SLOTS; i++) {
        *((u8*)buff + 0x400 + i) = gPlayer.belongingsSlots[i];
    }

    for (i = 0; i < MAX_TOOL_SLOTS_RUCKSACK; i++) {
        *((u8*)buff + 0x410 + i) = gPlayer.toolSlots[i];
    }

    for (i = 0; i < MAX_KEY_ITEMS; i++) {
        *((u8*)buff + 0x420 + i) = gPlayer.keyItemSlots[i];
    }

    for (i = 0; i < MAX_NPCS; i++) {
        *((u8*)buff + 0x480 + i) = npcAffection[i];
    }

    row = 0;
    i = 0;

    for (row = 0; row < 5; row++) {
        for (col = 0; col < 7; col++) {
            ((u8*)buff->calendarStickerGrid)[i] = calendarStickerGrid[row][col];
            i++;
        }
    } 

    buff->dogName[0] = dogInfo.name[0];
    buff->dogName[1] = dogInfo.name[1];
    buff->dogName[2] = dogInfo.name[2];
    buff->dogName[3] = dogInfo.name[3];
    buff->dogName[4] = dogInfo.name[4];
    buff->dogName[5] = dogInfo.name[5];
    buff->dogAffection = dogInfo.affection;
    buff->dogLocation = dogInfo.location;
    buff->dogCoordX = dogInfo.coordinates.x;
    buff->dogCoordZ = dogInfo.coordinates.z;
    buff->dogBestRacePlacement = dogInfo.bestRacePlacement;

    buff->horseName[0] = horseInfo.name[0];
    buff->horseName[1] = horseInfo.name[1];
    buff->horseName[2] = horseInfo.name[2];
    buff->horseName[3] = horseInfo.name[3];
    buff->horseName[4] = horseInfo.name[4];
    buff->horseName[5] = horseInfo.name[5];
    buff->horseAffection = horseInfo.affection;
    buff->horseLocation = horseInfo.location;
    buff->horseCoordX = horseInfo.coordinates.x;
    buff->horseCoordZ = horseInfo.coordinates.z;
    buff->horseGrown = horseInfo.grown;
    buff->horseAge = horseInfo.age;
    buff->horseBestRacePlacement = horseInfo.bestRacePlacement;
    buff->horseFlags = horseInfo.flags;
    
    for (i = 0; i < MAX_CHICKENS; i++) {
        *((u8*)buff + 0x600 + (i << 5)) = gChickens[i].name[0];
        *((u8*)buff + 0x601 + (i << 5)) = gChickens[i].name[1];
        *((u8*)buff + 0x602 + (i << 5)) = gChickens[i].name[2];
        *((u8*)buff + 0x603 + (i << 5)) = gChickens[i].name[3];
        *((u8*)buff + 0x604 + (i << 5)) = gChickens[i].name[4];
        *((u8*)buff + 0x605 + (i << 5)) = gChickens[i].name[5];
        *((u8*)buff + 0x607 + (i << 5)) = gChickens[i].location;
        *(f32*)((u8*)buff + (i << 5) + 0x608) = gChickens[i].coordinates.x;
        *(f32*)((u8*)buff + (i << 5) + 0x60C) = gChickens[i].coordinates.z;
        *((u8*)buff + 0x610 + (i << 5)) = gChickens[i].type;
        *((u8*)buff + 0x611 + (i << 5)) = gChickens[i].condition;
        *((u8*)buff + 0x612 + (i << 5)) = gChickens[i].typeCounter;
        *((u8*)buff + 0x613 + (i << 5)) = gChickens[i].conditionCounter;
        *(u16*)((u8*)buff + (i << 5) + 0x614) = gChickens[i].flags;
    }

    for (i = 0; i < MAX_FARM_ANIMALS; i++) {
        *((u8*)buff + 0x800 + (i << 5)) = gFarmAnimals[i].name[0];
        *((u8*)buff + 0x801 + (i << 5)) = gFarmAnimals[i].name[1];
        *((u8*)buff + 0x802 + (i << 5)) = gFarmAnimals[i].name[2];
        *((u8*)buff + 0x803 + (i << 5)) = gFarmAnimals[i].name[3];
        *((u8*)buff + 0x804 + (i << 5)) = gFarmAnimals[i].name[4];
        *((u8*)buff + 0x805 + (i << 5)) = gFarmAnimals[i].name[5];
        *((u8*)buff + 0x806 + (i << 5)) = gFarmAnimals[i].affection;
        *((u8*)buff + 0x807 + (i << 5)) = gFarmAnimals[i].location;
        *(f32*)((u8*)buff + (i << 5) + 0x808) = gFarmAnimals[i].coordinates.x;
        *(f32*)((u8*)buff + (i << 5) + 0x80C) = gFarmAnimals[i].coordinates.z;
        *((u8*)buff + 0x810 + (i << 5)) = gFarmAnimals[i].type;
        *((u8*)buff + 0x811 + (i << 5)) = gFarmAnimals[i].condition;
        *((u8*)buff + 0x812 + (i << 5)) = gFarmAnimals[i].typeCounter;
        *((u8*)buff + 0x813 + (i << 5)) = gFarmAnimals[i].conditionCounter;
        *(u16*)((u8*)buff + 0x814 + (i << 5)) = gFarmAnimals[i].flags;
        *((u8*)buff + 0x816 + (i << 5)) = gFarmAnimals[i].motherName[0];
        *((u8*)buff + 0x817 + (i << 5)) = gFarmAnimals[i].motherName[1];
        *((u8*)buff + 0x818 + (i << 5)) = gFarmAnimals[i].motherName[2];
        *((u8*)buff + 0x819 + (i << 5)) = gFarmAnimals[i].motherName[3];
        *((u8*)buff + 0x81A + (i << 5)) = gFarmAnimals[i].motherName[4];
        *((u8*)buff + 0x81B + (i << 5)) = gFarmAnimals[i].motherName[5];
        *((u8*)buff + 0x81C + (i << 5)) = gFarmAnimals[i].birthdaySeason;
        *((u8*)buff + 0x81D + (i << 5)) = gFarmAnimals[i].birthdayDayOfMonth;
        *((u8*)buff + 0x81E + (i << 5)) = gFarmAnimals[i].cowFestivalPlacement;
    }

    row = 0;
    idx = 0;

    for (row = 0; row < FIELD_HEIGHT; row++) {
        for (col = 0; col < FIELD_WIDTH; col++) {
            ((u8*)buff->farmFieldTiles)[idx] = farmFieldTiles[row][col];
            idx++;
        }
    }

    row = 0;
    idx = 0;

    for (row = 0; row < FIELD_HEIGHT; row++) {
        for (col = 0; col < FIELD_WIDTH; col++) {
            ((u8*)buff->greenhouseFieldTiles)[idx] = greenhouseFieldTiles[row][col];
            idx++;
        }
    }

    buff->lifeEventBits[0] = lifeEventBits[0];
    buff->lifeEventBits[1] = lifeEventBits[1];
    buff->lifeEventBits[2] = lifeEventBits[2];
    buff->lifeEventBits[3] = lifeEventBits[3];
    buff->lifeEventBits[4] = lifeEventBits[4];
    buff->lifeEventBits[5] = lifeEventBits[5];
    buff->lifeEventBits[6] = lifeEventBits[6];
    buff->lifeEventBits[7] = lifeEventBits[7];
    buff->lifeEventBits[8] = lifeEventBits[8];
    buff->lifeEventBits[9] = lifeEventBits[9];
    buff->lifeEventBits[10] = lifeEventBits[10];
    buff->lifeEventBits[11] = lifeEventBits[11];
    buff->lifeEventBits[12] = lifeEventBits[12];
    buff->lifeEventBits[13] = lifeEventBits[13];
    buff->lifeEventBits[14] = lifeEventBits[14];
    buff->lifeEventBits[15] = lifeEventBits[15];

    buff->specialDialogueBits[0] = specialDialogueBits[0];
    buff->specialDialogueBits[1] = specialDialogueBits[1];
    buff->specialDialogueBits[2] = specialDialogueBits[2];
    buff->specialDialogueBits[3] = specialDialogueBits[3];
    buff->specialDialogueBits[4] = specialDialogueBits[4];
    buff->specialDialogueBits[5] = specialDialogueBits[5];
    buff->specialDialogueBits[6] = specialDialogueBits[6];
    buff->specialDialogueBits[7] = specialDialogueBits[7];
    buff->specialDialogueBits[8] = specialDialogueBits[8];
    buff->specialDialogueBits[9] = specialDialogueBits[9];
    buff->specialDialogueBits[10] = specialDialogueBits[10];
    buff->specialDialogueBits[11] = specialDialogueBits[11];
    buff->specialDialogueBits[12] = specialDialogueBits[12];
    buff->specialDialogueBits[13] = specialDialogueBits[13];
    buff->specialDialogueBits[14] = specialDialogueBits[14];
    buff->specialDialogueBits[15] = specialDialogueBits[15];

    buff->checksum = calculateSaveChecksum(buff);

    sramWrite(devAddr, buff, SAVE_DATA_SIZE);

    result = FALSE;

    if (verifySramSignature(buff->signature)) {
        if (verifySaveChecksum(buff)) {
            result = TRUE;
        }
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/gameFile", handleSramOperation);

void handleSramOperation(u8 srcSlot, bool srcControllerPak, u8 destSlot, bool destControllerPak) {

    u32 devAddr;
    u32 vaddr;
    u32 sramOffset;

    sramOffset =  srcSlot << 12;

    devAddr = sramOffset + SRAM_START_ADDR;
    vaddr = SRAM_BUFFER;

    if (srcControllerPak == FALSE) {
        sramLoad(devAddr, vaddr, SAVE_DATA_SIZE);
    } else {

        resetControllerPakState();

        if (loadGameScreenContext.controllerPakEnabled) {
            readControllerPakFile(CONTROLLER_1, &loadGameScreenContext.controllerPakNoteNameA[(srcSlot * 4 + srcSlot) * 4 + srcSlot], &loadGameScreenContext.controllerPakNoteNameB[(srcSlot * 4 + srcSlot) * 4 + srcSlot - 5], 0, SAVE_DATA_SIZE, vaddr);
        }

    }

    sramOffset = destSlot << 12;
    devAddr = sramOffset + SRAM_START_ADDR;

    if (destControllerPak == FALSE) {
        sramWrite(devAddr, vaddr, SAVE_DATA_SIZE);
    } else {

        resetControllerPakState();

        if (loadGameScreenContext.controllerPakEnabled) {
            writeControllerPakFile(CONTROLLER_1, &loadGameScreenContext.controllerPakNoteNameA[(destSlot * 4 + destSlot) * 4 + destSlot], &loadGameScreenContext.controllerPakNoteNameB[(destSlot * 4 + destSlot) * 4 + destSlot - 5], 0, SAVE_DATA_SIZE, vaddr);
        }

    }

}

//INCLUDE_ASM("asm/nonmatchings/game/gameFile", deleteSaveSlot);

void deleteSaveSlot(u8 saveSlot, bool controllerPakEnabled) {

    u32 devAddr;
    u32 vaddr;
    u32 sramOffset;

    sramBuffer.signature[0] = 0;
    sramBuffer.signature[1] = 0;
    sramBuffer.signature[2] = 0;
    sramBuffer.signature[3] = 0;
    sramBuffer.signature[4] = 0;
    sramBuffer.signature[5] = 0;
    sramBuffer.signature[6] = 0;
    sramBuffer.signature[7] = 0;
    sramBuffer.signature[8] = 0;
    sramBuffer.signature[9] = 0;
    sramBuffer.signature[10] = 0;
    sramBuffer.signature[11] = 0;
    sramBuffer.signature[12] = 0;
    sramBuffer.signature[13] = 0;
    sramBuffer.signature[14] = 0;
    sramBuffer.signature[15] = 0;

    sramOffset =  saveSlot << 12;
    devAddr = sramOffset + SRAM_START_ADDR;
    vaddr = SRAM_BUFFER;

    if (controllerPakEnabled == FALSE) {
        sramWrite(devAddr, vaddr, SRAM_SIGNATURE_LENGTH);
    } else {

        resetControllerPakState();

        if (loadGameScreenContext.controllerPakEnabled) {
            deleteControllerPakFile(CONTROLLER_1, &loadGameScreenContext.controllerPakNoteNameA[(saveSlot * 4 + saveSlot) * 4 + saveSlot], &loadGameScreenContext.controllerPakNoteNameB[(saveSlot * 4 + saveSlot) * 4 + saveSlot - 5]);
        }
        
    }
    
}


/* farm ranking screen functions */

// INCLUDE_ASM("asm/nonmatchings/game/gameFile", loadFarmRankingScreen);

void loadFarmRankingScreen(void) {

    u8 i = 0;

    // 0 initialize strings
    for (i = 0; i < FARM_RANKING_SLOTS_WITH_TEMP; i++) {
        clearFarmRankingSlot(i);
    } 
    
    // abbreviated player names on first screen
    setGameVariableString(0, (u8*)&gFarmRankingData.farmNames[0], FARM_RANKING_NAME_LENGTH);
    setGameVariableString(1, (u8*)&gFarmRankingData.farmNames[1], FARM_RANKING_NAME_LENGTH);
    setGameVariableString(2, (u8*)&gFarmRankingData.farmNames[2], FARM_RANKING_NAME_LENGTH);
    setGameVariableString(3, (u8*)&gFarmRankingData.farmNames[3], FARM_RANKING_NAME_LENGTH);
    setGameVariableString(4, (u8*)&gFarmRankingData.farmNames[4], FARM_RANKING_NAME_LENGTH);
    
    // load game state from sram and write farm ranking screen strings
    loadFarmRankingFromSram(0);
    loadFarmRankingFromSram(1);
    loadFarmRankingFromSram(2);
    loadFarmRankingFromSram(3);
    loadFarmRankingFromSram(4);

    // set strings from game state
    loadTempRankingFromSave(0, FALSE);
    loadTempRankingFromSave(1, FALSE);
    loadTempRankingFromSave(2, FALSE);
    loadTempRankingFromSave(3, FALSE);
    // game pak
    loadTempRankingFromSave(0, TRUE);
    loadTempRankingFromSave(1, TRUE);

    // save/cache completion state into sram?
    saveFarmRankingToSram(0);
    saveFarmRankingToSram(1);
    saveFarmRankingToSram(2);
    saveFarmRankingToSram(3);
    saveFarmRankingToSram(4);

    // set up sprites and message boxes
    setupRankingListMessageBoxes(FALSE);

    // overlay screen rankings sprites
    loadFarmRankingsListScreen();
    // update sprite rgba
    fadeInFarmRankingScreen();

    setMainLoopCallbackFunctionIndex(FARM_RANKING_SCREEN);
    
    gFarmRankingData.screenState = FARM_RANKING_STATE_FADE_IN;
    gFarmRankingData.cursorIndex = 0;

    // unused  copies of scores
    unusedRankingScore1 = gFarmRankingData.scores[0];
    unusedRankingScore2 = gFarmRankingData.scores[1];
    unusedRankingScore3 = gFarmRankingData.scores[2];
    unusedRankingScore4 = gFarmRankingData.scores[3];
    unusedRankingScore5 = gFarmRankingData.scores[4];
    
}

// INCLUDE_ASM("asm/nonmatchings/game/gameFile", clearFarmRankingSlot);

// setup/reset farm ranking screen strings
void clearFarmRankingSlot(u8 slot) {

    u32 *ptr;
    u16* ptr2;
    f32* ptr3;
    u32 *ptr4;
    u32 *ptr5;

    gFarmRankingData.flags[slot] = 0;

    gFarmRankingData.farmNames[slot][0] = 0xF6;
    gFarmRankingData.farmNames[slot][1] = 0xF6;
    gFarmRankingData.farmNames[slot][2] = 0xF6;
    gFarmRankingData.farmNames[slot][3] = 0xF6;
    gFarmRankingData.farmNames[slot][4] = 0xF6;
    gFarmRankingData.farmNames[slot][5] = 0xF6;

    gFarmRankingData.playerNames[slot][0] = 0xF6;
    gFarmRankingData.playerNames[slot][1] = 0xF6;
    gFarmRankingData.playerNames[slot][2] = 0xF6;
    gFarmRankingData.playerNames[slot][3] = 0xF6;
    gFarmRankingData.playerNames[slot][4] = 0xF6;
    gFarmRankingData.playerNames[slot][5] = 0xF6;

    gFarmRankingData.wifeNames[slot][0] = 0xF6;
    gFarmRankingData.wifeNames[slot][1] = 0xF6;
    gFarmRankingData.wifeNames[slot][2] = 0xF6;
    gFarmRankingData.wifeNames[slot][3] = 0xF6;
    gFarmRankingData.wifeNames[slot][4] = 0xF6;
    gFarmRankingData.wifeNames[slot][5] = 0xF6;

    gFarmRankingData.babyNames[slot][0] = 0xF6;
    gFarmRankingData.babyNames[slot][1] = 0xF6;
    gFarmRankingData.babyNames[slot][2] = 0xF6;
    gFarmRankingData.babyNames[slot][3] = 0xF6;
    gFarmRankingData.babyNames[slot][4] = 0xF6;
    gFarmRankingData.babyNames[slot][5] = 0xF6;

    gFarmRankingData.dogNames[slot][0] = 0xF6;
    gFarmRankingData.dogNames[slot][1] = 0xF6;
    gFarmRankingData.dogNames[slot][2] = 0xF6;
    gFarmRankingData.dogNames[slot][3] = 0xF6;
    gFarmRankingData.dogNames[slot][4] = 0xF6;
    gFarmRankingData.dogNames[slot][5] = 0xF6;

    gFarmRankingData.horseNames[slot][0] = 0xF6;
    gFarmRankingData.horseNames[slot][1] = 0xF6;
    gFarmRankingData.horseNames[slot][2] = 0xF6;
    gFarmRankingData.horseNames[slot][3] = 0xF6;
    gFarmRankingData.horseNames[slot][4] = 0xF6;
    gFarmRankingData.horseNames[slot][5] = 0xF6;

    gFarmRankingData.years[slot] = 0;
    gFarmRankingData.seasons[slot] = 0;
    gFarmRankingData.mariaAffection[slot] = 0;
    gFarmRankingData.popuriAffection[slot] = 0;
    gFarmRankingData.elliAffection[slot] = 0;
    gFarmRankingData.annAffection[slot] = 0;
    gFarmRankingData.karenAffection[slot] = 0;
    gFarmRankingData.harrisAffection[slot] = 0;
    gFarmRankingData.grayAffection[slot] = 0;
    gFarmRankingData.jeffAffection[slot] = 0;
    gFarmRankingData.cliffAffection[slot] = 0;
    gFarmRankingData.kaiAffection[slot] = 0;
    gFarmRankingData.wifeAffection[slot] = 0;
    gFarmRankingData.babyAffection[slot] = 0;
    gFarmRankingData.dogAffection[slot] = 0;
    gFarmRankingData.horseAffection[slot] = 0;

    gFarmRankingData.farmAnimalAffection[slot][0] = 0;
    gFarmRankingData.farmAnimalAffection[slot][1] = 0;
    gFarmRankingData.farmAnimalAffection[slot][2] = 0;
    gFarmRankingData.farmAnimalAffection[slot][3] = 0;
    gFarmRankingData.farmAnimalAffection[slot][4] = 0;
    gFarmRankingData.farmAnimalAffection[slot][5] = 0;
    gFarmRankingData.farmAnimalAffection[slot][6] = 0;
    gFarmRankingData.farmAnimalAffection[slot][7] = 0;

    gFarmRankingData.chickenCounts[slot] = 0;

    gFarmRankingData.cropsShipped[slot] = 0;
    gFarmRankingData.eggsShipped[slot] = 0;
    gFarmRankingData.milkShipped[slot] = 0;
    gFarmRankingData.fishCaught[slot] = 0;

    gFarmRankingData.gold[slot] = 0;

    gFarmRankingData.grassTiles[slot] = 0;

    gFarmRankingData.maxStamina[slot] = 0;
    gFarmRankingData.photoCount[slot] = 0;
    gFarmRankingData.recipeCount[slot] = 0;
    gFarmRankingData.houseExtensions[slot] = 0;
    gFarmRankingData.happiness[slot] = 0;

    gFarmRankingData.scores[slot] = 0;

}

// INCLUDE_ASM("asm/nonmatchings/game/gameFile", setupRankingListMessageBoxes);

void setupRankingListMessageBoxes(bool noFadeIn) {

    deactivateMessageBox(0);
    initializeEmptyMessageBox(0, (u8*)MESSAGE_BOX_1_TEXT_BUFFER);
    setMessageBoxViewSpacePosition(0, -28.0f, 32.0f, 0.0f);
    setMessageBoxLineAndRowSizes(0, 10, 2);
    setMessageBoxSpacing(0, 0, 2);
    setMessageBoxFont(0, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
    setMessageBoxInterpolationWithFlags(0, -4, TEXT_RENDER_MODE_INSTANT);
    setMessageBoxSpriteIndices(0, MESSAGE_BOX_NO_SPRITE, 0, 0);
    setMessageBoxButtonMask(0, BUTTON_A);
    setMessageBoxScrollSpeed(0, 1);
    initializeMessageBox(0, TEXT_1_TEXT_INDEX, 7, MESSAGE_BOX_MODE_NO_INPUT);
    
    deactivateMessageBox(1);
    initializeEmptyMessageBox(1, (u8*)MESSAGE_BOX_2_TEXT_BUFFER);
    setMessageBoxViewSpacePosition(1, -28.0f, 0.0f, 0.0f);
    setMessageBoxLineAndRowSizes(1, 10, 2);
    setMessageBoxSpacing(1, 0, 2);
    setMessageBoxFont(1, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
    setMessageBoxInterpolationWithFlags(1, -4, TEXT_RENDER_MODE_INSTANT);
    setMessageBoxSpriteIndices(1, MESSAGE_BOX_NO_SPRITE, 0, 0);
    setMessageBoxButtonMask(1, BUTTON_A);
    setMessageBoxScrollSpeed(1, 1);
    initializeMessageBox(1, TEXT_1_TEXT_INDEX, 8, MESSAGE_BOX_MODE_NO_INPUT);
    
    deactivateMessageBox(2);
    initializeEmptyMessageBox(2, (u8*)MESSAGE_BOX_3_TEXT_BUFFER);
    setMessageBoxViewSpacePosition(2, -28.0f, -32.0f, 0.0f);
    setMessageBoxLineAndRowSizes(2, 10, 2);
    setMessageBoxSpacing(2, 0, 2);
    setMessageBoxFont(2, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
    setMessageBoxInterpolationWithFlags(2, -4, TEXT_RENDER_MODE_INSTANT);
    setMessageBoxSpriteIndices(2, MESSAGE_BOX_NO_SPRITE, 0, 0);
    setMessageBoxButtonMask(2, BUTTON_A);
    setMessageBoxScrollSpeed(2, 1);
    initializeMessageBox(2, TEXT_1_TEXT_INDEX, 9, MESSAGE_BOX_MODE_NO_INPUT);
    
    deactivateMessageBox(3);
    initializeEmptyMessageBox(3, (u8*)MESSAGE_BOX_4_TEXT_BUFFER);
    setMessageBoxViewSpacePosition(3, -28.0f, -64.0f, 0.0f);
    setMessageBoxLineAndRowSizes(3, 10, 2);
    setMessageBoxSpacing(3, 0, 2);
    setMessageBoxFont(3, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
    setMessageBoxInterpolationWithFlags(3, -4, TEXT_RENDER_MODE_INSTANT);
    setMessageBoxSpriteIndices(3, MESSAGE_BOX_NO_SPRITE, 0, 0);
    setMessageBoxButtonMask(3, BUTTON_A);
    setMessageBoxScrollSpeed(3, 1);
    initializeMessageBox(3, TEXT_1_TEXT_INDEX, 10, MESSAGE_BOX_MODE_NO_INPUT);
    
    deactivateMessageBox(4);
    initializeEmptyMessageBox(4, (u8*)MESSAGE_BOX_5_TEXT_BUFFER);
    setMessageBoxViewSpacePosition(4, -28.0f, -96.0f, 0.0f);
    setMessageBoxLineAndRowSizes(4, 10, 2);
    setMessageBoxSpacing(4, 0, 2);
    setMessageBoxFont(4, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
    setMessageBoxInterpolationWithFlags(4, -4, TEXT_RENDER_MODE_INSTANT);
    setMessageBoxSpriteIndices(4, MESSAGE_BOX_NO_SPRITE, 0, 0);
    setMessageBoxButtonMask(4, BUTTON_A);
    setMessageBoxScrollSpeed(4, 1);
    initializeMessageBox(4, TEXT_1_TEXT_INDEX, 11, MESSAGE_BOX_MODE_NO_INPUT);

    // render percentages
    if (gFarmRankingData.flags[0] & RANKING_FLAG_ACTIVE) {
        setNumberSprites(0, 137, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, (u8*)FARM_RANKINGS_TEXTURE_BUFFER, (u16*)FARM_RANKINGS_PALETTE_BUFFER, (AnimationFrameMetadata*)FARM_RANKINGS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)FARM_RANKINGS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 4, 0, RANKING_LIST_NUMBER_X, 40.0f, 16.0f, 10);
        dmaNumberSprites(0, gFarmRankingData.years[0], 1, 3);
        setNumberSprites(5, 139, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, (u8*)FARM_RANKINGS_TEXTURE_BUFFER, (u16*)FARM_RANKINGS_PALETTE_BUFFER, (AnimationFrameMetadata*)FARM_RANKINGS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)FARM_RANKINGS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 4, 0, 116.0f, 40.0f, 16.0f, 10);
        dmaNumberSprites(5, gFarmRankingData.scores[0], 2, 3);
    }

    if (gFarmRankingData.flags[1] & RANKING_FLAG_ACTIVE) {
        setNumberSprites(1, 142, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, (u8*)FARM_RANKINGS_TEXTURE_BUFFER, (u16*)FARM_RANKINGS_PALETTE_BUFFER, (AnimationFrameMetadata*)FARM_RANKINGS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)FARM_RANKINGS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 4, 0, RANKING_LIST_NUMBER_X, 8.0f, 16.0f, 10);
        dmaNumberSprites(1, gFarmRankingData.years[1], 1, 3);
        setNumberSprites(6, 144, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, (u8*)FARM_RANKINGS_TEXTURE_BUFFER, (u16*)FARM_RANKINGS_PALETTE_BUFFER, (AnimationFrameMetadata*)FARM_RANKINGS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)FARM_RANKINGS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 4, 0, 116.0f, 8.0f, 16.0f, 10);
        dmaNumberSprites(6, gFarmRankingData.scores[1], 2, 3);
    }
    
    if (gFarmRankingData.flags[2] & RANKING_FLAG_ACTIVE) {
        setNumberSprites(2, 147, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, (u8*)FARM_RANKINGS_TEXTURE_BUFFER, (u16*)FARM_RANKINGS_PALETTE_BUFFER, (AnimationFrameMetadata*)FARM_RANKINGS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)FARM_RANKINGS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 4, 0, RANKING_LIST_NUMBER_X, -24.0f, 16.0f, 10);
        dmaNumberSprites(2, gFarmRankingData.years[2], 1, 3);
        setNumberSprites(7, 149, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, (u8*)FARM_RANKINGS_TEXTURE_BUFFER, (u16*)FARM_RANKINGS_PALETTE_BUFFER, (AnimationFrameMetadata*)FARM_RANKINGS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)FARM_RANKINGS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 4, 0, 116.0f, -24.0f, 16.0f, 10);
        dmaNumberSprites(7, gFarmRankingData.scores[2], 2, 3);
    }
    if (gFarmRankingData.flags[3] & RANKING_FLAG_ACTIVE) {
        setNumberSprites(3, 152, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, (u8*)FARM_RANKINGS_TEXTURE_BUFFER, (u16*)FARM_RANKINGS_PALETTE_BUFFER, (AnimationFrameMetadata*)FARM_RANKINGS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)FARM_RANKINGS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 4, 0, RANKING_LIST_NUMBER_X, -56.0f, 16.0f, 10);
        dmaNumberSprites(3, gFarmRankingData.years[3], 1, 3);
        setNumberSprites(8, 154, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, (u8*)FARM_RANKINGS_TEXTURE_BUFFER, (u16*)FARM_RANKINGS_PALETTE_BUFFER, (AnimationFrameMetadata*)FARM_RANKINGS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)FARM_RANKINGS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 4, 0, 116.0f, -56.0f, 16.0f, 10);
        dmaNumberSprites(8, gFarmRankingData.scores[3], 2, 3);
    }
    
    if (gFarmRankingData.flags[4] & RANKING_FLAG_ACTIVE) {
        setNumberSprites(4, 157, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, (u8*)FARM_RANKINGS_TEXTURE_BUFFER, (u16*)FARM_RANKINGS_PALETTE_BUFFER, (AnimationFrameMetadata*)FARM_RANKINGS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)FARM_RANKINGS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 4, 0, RANKING_LIST_NUMBER_X, -88.0f, 16.0f, 10);
        dmaNumberSprites(4, gFarmRankingData.years[4], 1, 3);
        setNumberSprites(9, 159, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, (u8*)FARM_RANKINGS_TEXTURE_BUFFER, (u16*)FARM_RANKINGS_PALETTE_BUFFER, (AnimationFrameMetadata*)FARM_RANKINGS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)FARM_RANKINGS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 4, 0, 116.0f, -88.0f, 16.0f, 10);
        dmaNumberSprites(9, gFarmRankingData.scores[4], 2, 3);
    }
    
    setMessageBoxRGBA(0, 0, 0, 0, 0);
    setMessageBoxRGBA(1, 0, 0, 0, 0);
    setMessageBoxRGBA(2, 0, 0, 0, 0);
    setMessageBoxRGBA(3, 0, 0, 0, 0);
    setMessageBoxRGBA(4, 0, 0, 0, 0);

    setNumberSpritesRGBA(0, 0, 0, 0, 0);
    setNumberSpritesRGBA(1, 0, 0, 0, 0);
    setNumberSpritesRGBA(2, 0, 0, 0, 0);
    setNumberSpritesRGBA(3, 0, 0, 0, 0);
    setNumberSpritesRGBA(4, 0, 0, 0, 0);
    setNumberSpritesRGBA(5, 0, 0, 0, 0);
    setNumberSpritesRGBA(6, 0, 0, 0, 0);
    setNumberSpritesRGBA(7, 0, 0, 0, 0);
    setNumberSpritesRGBA(8, 0, 0, 0, 0);
    setNumberSpritesRGBA(9, 0, 0, 0, 0);
    
    if (noFadeIn == FALSE) {
        
        setMessageBoxRGBAWithTransition(0, 255, 255, 255, 255, 24);
        setMessageBoxRGBAWithTransition(1, 255, 255, 255, 255, 24);
        setMessageBoxRGBAWithTransition(2, 255, 255, 255, 255, 24);
        setMessageBoxRGBAWithTransition(3, 255, 255, 255, 255, 24);
        setMessageBoxRGBAWithTransition(4, 255, 255, 255, 255, 24);
        
        updateNumberSpriteRGBA(0, 255, 255, 255, 255, 24);
        updateNumberSpriteRGBA(1, 255, 255, 255, 255, 24);
        updateNumberSpriteRGBA(2, 255, 255, 255, 255, 24);
        updateNumberSpriteRGBA(3, 255, 255, 255, 255, 24);
        updateNumberSpriteRGBA(4, 255, 255, 255, 255, 24);
        updateNumberSpriteRGBA(5, 255, 255, 255, 255, 24);
        updateNumberSpriteRGBA(6, 255, 255, 255, 255, 24);
        updateNumberSpriteRGBA(7, 255, 255, 255, 255, 24);
        updateNumberSpriteRGBA(8, 255, 255, 255, 255, 24);
        updateNumberSpriteRGBA(9, 255, 255, 255, 255, 24);
        
    } else {
        
        setMessageBoxRGBA(0, 255, 255, 255, 255);
        setMessageBoxRGBA(1, 255, 255, 255, 255);
        setMessageBoxRGBA(2, 255, 255, 255, 255);
        setMessageBoxRGBA(3, 255, 255, 255, 255);
        setMessageBoxRGBA(4, 255, 255, 255, 255);

        setNumberSpritesRGBA(0, 255, 255, 255, 255);
        setNumberSpritesRGBA(1, 255, 255, 255, 255);
        setNumberSpritesRGBA(2, 255, 255, 255, 255);
        setNumberSpritesRGBA(3, 255, 255, 255, 255);
        setNumberSpritesRGBA(4, 255, 255, 255, 255);
        setNumberSpritesRGBA(5, 255, 255, 255, 255);
        setNumberSpritesRGBA(6, 255, 255, 255, 255);
        setNumberSpritesRGBA(7, 255, 255, 255, 255);
        setNumberSpritesRGBA(8, 255, 255, 255, 255);
        setNumberSpritesRGBA(9, 255, 255, 255, 255);
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/gameFile", setupRankingDetailMessageBoxes);

void setupRankingDetailMessageBoxes(u8 slot) {

    setGameVariableString(5, (u8*)&gFarmRankingData.farmNames[slot], FARM_RANKING_NAME_LENGTH);
    setGameVariableString(6, (u8*)&gFarmRankingData.farmNames[slot + 7], FARM_RANKING_NAME_LENGTH);
    setGameVariableString(7, (u8*)&gFarmRankingData.farmNames[slot + 14], FARM_RANKING_NAME_LENGTH);
    setGameVariableString(8, (u8*)&gFarmRankingData.farmNames[slot + 21], FARM_RANKING_NAME_LENGTH);
    setGameVariableString(9, (u8*)&gFarmRankingData.farmNames[slot + 28], FARM_RANKING_NAME_LENGTH);
    setGameVariableString(10, (u8*)&gFarmRankingData.farmNames[slot + 35], FARM_RANKING_NAME_LENGTH);

    deactivateMessageBox(0);
    
    initializeEmptyMessageBox(0, (u8*)MESSAGE_BOX_1_TEXT_BUFFER);
    setMessageBoxViewSpacePosition(0, -28.0f, 72.0f, 0.0f);
    setMessageBoxLineAndRowSizes(0, 10, 2);
    setMessageBoxSpacing(0, 0, 2);
    setMessageBoxFont(0, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
    setMessageBoxInterpolationWithFlags(0, -4, TEXT_RENDER_MODE_INSTANT);
    setMessageBoxSpriteIndices(0, MESSAGE_BOX_NO_SPRITE, 0, 0);
    setMessageBoxButtonMask(0, BUTTON_A);
    setMessageBoxScrollSpeed(0, 1);
    initializeMessageBox(0, TEXT_1_TEXT_INDEX, 12, MESSAGE_BOX_MODE_NO_INPUT);
    deactivateMessageBox(1);

    initializeEmptyMessageBox(1, (u8*)MESSAGE_BOX_2_TEXT_BUFFER);
    setMessageBoxViewSpacePosition(1, -40.0f, 40.0f, 0.0f);
    setMessageBoxLineAndRowSizes(1, 10, 2);
    setMessageBoxSpacing(1, 0, 2);
    setMessageBoxFont(1, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
    setMessageBoxInterpolationWithFlags(1, -4, TEXT_RENDER_MODE_INSTANT);
    setMessageBoxSpriteIndices(1, MESSAGE_BOX_NO_SPRITE, 0, 0);
    setMessageBoxButtonMask(1, BUTTON_A);
    setMessageBoxScrollSpeed(1, 1);

    initializeMessageBox(1, TEXT_1_TEXT_INDEX, 13, MESSAGE_BOX_MODE_NO_INPUT);

    if (gFarmRankingData.flags[slot] & RANKING_FLAG_MARRIED) {

        deactivateMessageBox(2);
        initializeEmptyMessageBox(2, (u8*)MESSAGE_BOX_3_TEXT_BUFFER);
        setMessageBoxViewSpacePosition(2, -40.0f, 24.0f, 0.0f);
        setMessageBoxLineAndRowSizes(2, 10, 2);
        setMessageBoxSpacing(2, 0, 2);
        setMessageBoxFont(2, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
        setMessageBoxInterpolationWithFlags(2, -4, TEXT_RENDER_MODE_INSTANT);
        setMessageBoxSpriteIndices(2, MESSAGE_BOX_NO_SPRITE, 0, 0);
        setMessageBoxButtonMask(2, BUTTON_A);
        setMessageBoxScrollSpeed(2, 1);
        initializeMessageBox(2, TEXT_1_TEXT_INDEX, 14, MESSAGE_BOX_MODE_NO_INPUT);

    }

    if (gFarmRankingData.flags[slot] & RANKING_FLAG_HAVE_BABY) {
        deactivateMessageBox(3);
        initializeEmptyMessageBox(3, (u8*)MESSAGE_BOX_4_TEXT_BUFFER);
        setMessageBoxViewSpacePosition(3, -40.0f, 8.0f, 0.0f);
        setMessageBoxLineAndRowSizes(3, 10, 2);
        setMessageBoxSpacing(3, 0, 2);
        setMessageBoxFont(3, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
        setMessageBoxInterpolationWithFlags(3, -4, TEXT_RENDER_MODE_INSTANT);
        setMessageBoxSpriteIndices(3, MESSAGE_BOX_NO_SPRITE, 0, 0);
        setMessageBoxButtonMask(3, BUTTON_A);
        setMessageBoxScrollSpeed(3, 1);
        initializeMessageBox(3, TEXT_1_TEXT_INDEX, 15, MESSAGE_BOX_MODE_NO_INPUT);
    }
    
    deactivateMessageBox(4);
    initializeEmptyMessageBox(4, (u8*)MESSAGE_BOX_5_TEXT_BUFFER);
    setMessageBoxViewSpacePosition(4, -40.0f, -8.0f, 0.0f);
    setMessageBoxLineAndRowSizes(4, 10, 2);
    setMessageBoxSpacing(4, 0, 2);
    setMessageBoxFont(4, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
    setMessageBoxInterpolationWithFlags(4, -4, TEXT_RENDER_MODE_INSTANT);
    setMessageBoxSpriteIndices(4, MESSAGE_BOX_NO_SPRITE, 0, 0);
    setMessageBoxButtonMask(4, BUTTON_A);
    setMessageBoxScrollSpeed(4, 1);
    initializeMessageBox(4, TEXT_1_TEXT_INDEX, 16, MESSAGE_BOX_MODE_NO_INPUT);

    if (gFarmRankingData.flags[slot] & RANKING_FLAG_HAVE_HORSE) {
        deactivateMessageBox(5);
        initializeEmptyMessageBox(5, (u8*)MESSAGE_BOX_6_TEXT_BUFFER);
        setMessageBoxViewSpacePosition(5, -40.0f, -24.0f, 0.0f);
        setMessageBoxLineAndRowSizes(5, 10, 2);
        setMessageBoxSpacing(5, 0, 2);
        setMessageBoxFont(5, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
        setMessageBoxInterpolationWithFlags(5, -4, TEXT_RENDER_MODE_INSTANT);
        setMessageBoxSpriteIndices(5, MESSAGE_BOX_NO_SPRITE, 0, 0);
        setMessageBoxButtonMask(5, BUTTON_A);
        setMessageBoxScrollSpeed(5, 1);
        initializeMessageBox(5, TEXT_1_TEXT_INDEX, 17, MESSAGE_BOX_MODE_NO_INPUT);
    }

    setNumberSprites(0, 137, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, (u8*)FARM_RANKINGS_TEXTURE_BUFFER, (u16*)FARM_RANKINGS_PALETTE_BUFFER, (AnimationFrameMetadata*)FARM_RANKINGS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)FARM_RANKINGS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 4, 0, RANKING_DETAIL_NUMBER_X1, 80.0f, 16.0f, 10);
    dmaNumberSprites(0, gFarmRankingData.years[slot], 1, 3);

    setNumberSprites(1, 139, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, (u8*)FARM_RANKINGS_TEXTURE_BUFFER, (u16*)FARM_RANKINGS_PALETTE_BUFFER, (AnimationFrameMetadata*)FARM_RANKINGS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)FARM_RANKINGS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 4, 0, 116.0f, 80.0f, 16.0f, 10);
    dmaNumberSprites(1, gFarmRankingData.scores[slot], 2, 3);

    setNumberSprites(2, 164, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, (u8*)FARM_RANKINGS_TEXTURE_BUFFER, (u16*)FARM_RANKINGS_PALETTE_BUFFER, (AnimationFrameMetadata*)FARM_RANKINGS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)FARM_RANKINGS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 4, 0, RANKING_DETAIL_NUMBER_X2, -32.0f, 16.0f, 10);
    dmaNumberSprites(2, gFarmRankingData.photoCount[slot], 1, 3);
    
    setNumberSprites(3, 166, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, (u8*)FARM_RANKINGS_TEXTURE_BUFFER, (u16*)FARM_RANKINGS_PALETTE_BUFFER, (AnimationFrameMetadata*)FARM_RANKINGS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)FARM_RANKINGS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 4, 0, RANKING_DETAIL_NUMBER_X2, -48.0f, 16.0f, 10);
    dmaNumberSprites(3, gFarmRankingData.recipeCount[slot], 1, 3);
    
    setNumberSprites(4, 168, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, (u8*)FARM_RANKINGS_TEXTURE_BUFFER, (u16*)FARM_RANKINGS_PALETTE_BUFFER, (AnimationFrameMetadata*)FARM_RANKINGS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)FARM_RANKINGS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 4, 0, RANKING_DETAIL_NUMBER_X2, -64.0f, 16.0f, 10);
    dmaNumberSprites(4, (gFarmRankingData.houseExtensions[slot] * 100) / 6, 2, 3);
    
    setNumberSprites(5, 171, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, (u8*)FARM_RANKINGS_TEXTURE_BUFFER, (u16*)FARM_RANKINGS_PALETTE_BUFFER, (AnimationFrameMetadata*)FARM_RANKINGS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)FARM_RANKINGS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 4, 0, RANKING_DETAIL_NUMBER_X2, -80.0f, 16.0f, 10);
    dmaNumberSprites(5, gFarmRankingData.grassTiles[slot], 2, 3);
    
    setNumberSprites(6, 142, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, (u8*)FARM_RANKINGS_TEXTURE_BUFFER, (u16*)FARM_RANKINGS_PALETTE_BUFFER, (AnimationFrameMetadata*)FARM_RANKINGS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)FARM_RANKINGS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 4, 0, RANKING_DETAIL_NUMBER_X3, 34.0f, 16.0f, 10);
    dmaNumberSprites(6, gFarmRankingData.cropsShipped[slot], 4, 3);
    
    setNumberSprites(7, 147, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, (u8*)FARM_RANKINGS_TEXTURE_BUFFER, (u16*)FARM_RANKINGS_PALETTE_BUFFER, (AnimationFrameMetadata*)FARM_RANKINGS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)FARM_RANKINGS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 4, 0, RANKING_DETAIL_NUMBER_X3, 6.0f, 16.0f, 10);
    dmaNumberSprites(7, gFarmRankingData.milkShipped[slot], 3, 3);
    
    setNumberSprites(8, 151, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, (u8*)FARM_RANKINGS_TEXTURE_BUFFER, (u16*)FARM_RANKINGS_PALETTE_BUFFER, (AnimationFrameMetadata*)FARM_RANKINGS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)FARM_RANKINGS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 4, 0, RANKING_DETAIL_NUMBER_X3, -22.0f, 16.0f, 10);
    dmaNumberSprites(8, gFarmRankingData.eggsShipped[slot], 3, 3);
    
    setNumberSprites(9, 155, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, (u8*)FARM_RANKINGS_TEXTURE_BUFFER, (u16*)FARM_RANKINGS_PALETTE_BUFFER, (AnimationFrameMetadata*)FARM_RANKINGS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)FARM_RANKINGS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 4, 0, RANKING_DETAIL_NUMBER_X3, -50.0f, 16.0f, 10);
    dmaNumberSprites(9, gFarmRankingData.fishCaught[slot], 2, 3);
    
    setNumberSprites(10, 158, (u32)&_rankingsTextureSegmentRomStart, (u32)&_rankingsTextureSegmentRomEnd, (u32)&_rankingsAssetsIndexSegmentRomStart, (u32)&_rankingsAssetsIndexSegmentRomEnd, (u8*)FARM_RANKINGS_TEXTURE_BUFFER, (u16*)FARM_RANKINGS_PALETTE_BUFFER, (AnimationFrameMetadata*)FARM_RANKINGS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)FARM_RANKINGS_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, 0, 4, 0, RANKING_DETAIL_NUMBER_X3, -78.0f, 16.0f, 10);
    dmaNumberSprites(10, gFarmRankingData.gold[slot], 5, 3);

    setMessageBoxRGBA(0, 255, 255, 255, 255);
    setMessageBoxRGBA(1, 255, 255, 255, 255);
    setMessageBoxRGBA(2, 255, 255, 255, 255);
    setMessageBoxRGBA(3, 255, 255, 255, 255);
    setMessageBoxRGBA(4, 255, 255, 255, 255);
    setMessageBoxRGBA(5, 255, 255, 255, 255);
    
    setNumberSpritesRGBA(0, 255, 255, 255, 255);
    setNumberSpritesRGBA(1, 255, 255, 255, 255);
    setNumberSpritesRGBA(2, 255, 255, 255, 255);
    setNumberSpritesRGBA(3, 255, 255, 255, 255);
    setNumberSpritesRGBA(4, 255, 255, 255, 255);
    setNumberSpritesRGBA(5, 255, 255, 255, 255);
    setNumberSpritesRGBA(6, 255, 255, 255, 255);
    setNumberSpritesRGBA(7, 255, 255, 255, 255);
    setNumberSpritesRGBA(8, 255, 255, 255, 255);
    setNumberSpritesRGBA(9, 255, 255, 255, 255);
    setNumberSpritesRGBA(10, 255, 255, 255, 255);
    
}

// INCLUDE_ASM("asm/nonmatchings/game/gameFile", farmRankingScreenCallback);

// farm ranking screen main loop callback
void farmRankingScreenCallback(void) {

    bool set = FALSE;

    switch (gFarmRankingData.screenState) {

        case FARM_RANKING_STATE_FADE_IN:

            if (checkSpriteRGBAUpdateFinished(FARM_RANKINGS_BACKGROUND)) {
                setFarmRankingCursorPosition(gFarmRankingData.cursorIndex);
                gFarmRankingData.screenState = FARM_RANKING_STATE_LIST;
            }

            break;

        case FARM_RANKING_STATE_LIST:
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
                
                if (!set) {
                    
                    if (gFarmRankingData.cursorIndex) {
                        gFarmRankingData.cursorIndex--;
                        playSfx(MOVE_CURSOR_SFX);
                    }
                    
                    set = TRUE;
                    
                }
                
            }
            
            if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH) && !set) {
                
                if (gFarmRankingData.cursorIndex != 4) {
                    gFarmRankingData.cursorIndex++;
                    playSfx(MOVE_CURSOR_SFX);
                }
                
                set = TRUE;
                
            }

            setFarmRankingCursorPosition(gFarmRankingData.cursorIndex);
            
            if (checkButtonPressed(CONTROLLER_1, BUTTON_A) && !set) {
                
                if (gFarmRankingData.flags[gFarmRankingData.cursorIndex] & RANKING_FLAG_ACTIVE) {
                    
                    deactivateSprite(CURSOR_HAND);
                    deactivateSprite(FARM_RANKINGS_TITLE);
                    deactivateSprite(FARM_RANKINGS_SLOT_1);
                    deactivateSprite(FARM_RANKINGS_SLOT_2);
                    deactivateSprite(FARM_RANKINGS_SLOT_3);
                    deactivateSprite(FARM_RANKINGS_SLOT_4);
                    deactivateSprite(FARM_RANKINGS_SLOT_5);
                    deactivateSprite(GAME_1_SEASON);
                    deactivateSprite(GAME_2_SEASON);
                    deactivateSprite(GAME_3_SEASON);
                    deactivateSprite(GAME_4_SEASON);
                    deactivateSprite(GAME_5_SEASON);
                    
                    deactivateMessageBox(0);
                    deactivateMessageBox(1);
                    deactivateMessageBox(2);
                    deactivateMessageBox(3);
                    deactivateMessageBox(4);
                    
                    deactivateNumberSprites(0);
                    deactivateNumberSprites(1);
                    deactivateNumberSprites(2);
                    deactivateNumberSprites(3);
                    deactivateNumberSprites(4);
                    deactivateNumberSprites(5);
                    deactivateNumberSprites(6);
                    deactivateNumberSprites(7);
                    deactivateNumberSprites(8);
                    deactivateNumberSprites(9);
                    
                    gFarmRankingData.screenState = FARM_RANKING_STATE_OPEN_DETAIL;
                    playSfx(SELECT_1_SFX);
                    
                }
            
                set = TRUE;
                
            }

            if (checkButtonPressed(CONTROLLER_1, BUTTON_B) && !set) {
                
                deactivateSprite(CURSOR_HAND);
                
                fadeOutFarmRankingScreen();

                setMessageBoxRGBAWithTransition(0, 0, 0, 0, 0, 24);
                setMessageBoxRGBAWithTransition(1, 0, 0, 0, 0, 24);
                setMessageBoxRGBAWithTransition(2, 0, 0, 0, 0, 24);
                setMessageBoxRGBAWithTransition(3, 0, 0, 0, 0, 24);
                setMessageBoxRGBAWithTransition(4, 0, 0, 0, 0, 24);
                updateNumberSpriteRGBA(0, 0, 0, 0, 0, 24);
                updateNumberSpriteRGBA(1, 0, 0, 0, 0, 24);
                updateNumberSpriteRGBA(2, 0, 0, 0, 0, 24);
                updateNumberSpriteRGBA(3, 0, 0, 0, 0, 24);
                updateNumberSpriteRGBA(4, 0, 0, 0, 0, 24);
                updateNumberSpriteRGBA(5, 0, 0, 0, 0, 24);
                updateNumberSpriteRGBA(6, 0, 0, 0, 0, 24);
                updateNumberSpriteRGBA(7, 0, 0, 0, 0, 24);
                updateNumberSpriteRGBA(8, 0, 0, 0, 0, 24);
                updateNumberSpriteRGBA(9, 0, 0, 0, 0, 24);
                
                gFarmRankingData.screenState = FARM_RANKING_STATE_EXIT;
                playSfx(SELECT_1_SFX);
                
            }

            break;

        case FARM_RANKING_STATE_OPEN_DETAIL:
            setupRankingDetailMessageBoxes(gFarmRankingData.cursorIndex);
            loadIndividualRankingScreen(gFarmRankingData.cursorIndex);
            gFarmRankingData.screenState = FARM_RANKING_STATE_DETAIL;
            break;

        case FARM_RANKING_STATE_DETAIL:

            if (checkButtonPressed(CONTROLLER_1, BUTTON_B) && !set) {
                
                deactivateSprite(FARM_RANKING_BANNER);
                deactivateSprite(FARM_RANKING_SLOT);
                deactivateSprite(PLAYER_ICON);
                deactivateSprite(WIFE_ICON);
                deactivateSprite(BABY_ICON);
                deactivateSprite(HORSE_ICON);
                deactivateSprite(WIFE_AFFECTION_LEVEL);
                deactivateSprite(BABY_AFFECTION_LEVEL);
                deactivateSprite(DOG_AFFECTION_LEVEL);
                deactivateSprite(HORSE_AFFECTION_LEVEL);
                deactivateSprite(FARM_RANKING_SEASON);
                
                deactivateMessageBox(0);
                deactivateMessageBox(1);
                deactivateMessageBox(2);
                deactivateMessageBox(3);
                deactivateMessageBox(4);
                deactivateMessageBox(5);
                
                deactivateNumberSprites(0);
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
                
                gFarmRankingData.screenState = FARM_RANKING_STATE_RETURN_TO_LIST;
                playSfx(SELECT_1_SFX);
                
            }
            
            break;
        
        case FARM_RANKING_STATE_RETURN_TO_LIST:
            setupRankingListMessageBoxes(TRUE);
            loadFarmRankingsListScreen();
            setFarmRankingScreenFullAlpha();

            gFarmRankingData.screenState = FARM_RANKING_STATE_LIST;
            break;

        case FARM_RANKING_STATE_EXIT:
            
            if (checkSpriteRGBAUpdateFinished(FARM_RANKINGS_BACKGROUND)) {
                
                closeOverlayScreen();
                
                deactivateSprite(FARM_RANKINGS_BACKGROUND);
                
                deactivateMessageBox(0);
                deactivateMessageBox(1);
                deactivateMessageBox(2);
                deactivateMessageBox(3);
                deactivateMessageBox(4);
                
                deactivateNumberSprites(0);
                deactivateNumberSprites(1);
                deactivateNumberSprites(2);
                deactivateNumberSprites(3);
                deactivateNumberSprites(4);
                deactivateNumberSprites(5);
                deactivateNumberSprites(6);
                deactivateNumberSprites(7);
                deactivateNumberSprites(8);
                deactivateNumberSprites(9);
                
                initializeLoadGameScreen(TRUE);
                
            }
            
            break;
                
        }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/gameFile", loadFarmRankingFromSram);

void loadFarmRankingFromSram(u8 slot) {

    FarmRankingsBuffer* buff = (FarmRankingsBuffer*)FARM_RANKINGS_BUFFER;
    u32 devAddr = ((slot << 8) + FARM_RANKING_SRAM_OFFSET) | SRAM_START_ADDR;

    sramLoad(devAddr, FARM_RANKINGS_BUFFER, FARM_RANKING_DATA_SIZE);

    if (verifySramSignature(buff->signature)) {
        
        if (verifyRankingChecksum((u8*)buff)) {

            gFarmRankingData.flags[slot] = RANKING_FLAG_ACTIVE;
            gFarmRankingData.flags[slot] = buff->flags;

            gFarmRankingData.farmNames[slot][0] = buff->farmName[0];
            gFarmRankingData.farmNames[slot][1] = buff->farmName[1];
            gFarmRankingData.farmNames[slot][2] = buff->farmName[2];
            gFarmRankingData.farmNames[slot][3] = buff->farmName[3];
            gFarmRankingData.farmNames[slot][4] = buff->farmName[4];
            gFarmRankingData.farmNames[slot][5] = buff->farmName[5];

            gFarmRankingData.playerNames[slot][0] = buff->playerName[0];
            gFarmRankingData.playerNames[slot][1] = buff->playerName[1];
            gFarmRankingData.playerNames[slot][2] = buff->playerName[2];
            gFarmRankingData.playerNames[slot][3] = buff->playerName[3];
            gFarmRankingData.playerNames[slot][4] = buff->playerName[4];
            gFarmRankingData.playerNames[slot][5] = buff->playerName[5];

            gFarmRankingData.wifeNames[slot][0] = buff->wifeName[0];
            gFarmRankingData.wifeNames[slot][1] = buff->wifeName[1];
            gFarmRankingData.wifeNames[slot][2] = buff->wifeName[2];
            gFarmRankingData.wifeNames[slot][3] = buff->wifeName[3];
            gFarmRankingData.wifeNames[slot][4] = buff->wifeName[4];
            gFarmRankingData.wifeNames[slot][5] = buff->wifeName[5];

            gFarmRankingData.babyNames[slot][0] = buff->babyName[0];
            gFarmRankingData.babyNames[slot][1] = buff->babyName[1];
            gFarmRankingData.babyNames[slot][2] = buff->babyName[2];
            gFarmRankingData.babyNames[slot][3] = buff->babyName[3];
            gFarmRankingData.babyNames[slot][4] = buff->babyName[4];
            gFarmRankingData.babyNames[slot][5] = buff->babyName[5];

            gFarmRankingData.dogNames[slot][0] = buff->dogName[0];
            gFarmRankingData.dogNames[slot][1] = buff->dogName[1];
            gFarmRankingData.dogNames[slot][2] = buff->dogName[2];
            gFarmRankingData.dogNames[slot][3] = buff->dogName[3];
            gFarmRankingData.dogNames[slot][4] = buff->dogName[4];
            gFarmRankingData.dogNames[slot][5] = buff->dogName[5];

            gFarmRankingData.horseNames[slot][0] = buff->horseName[0];
            gFarmRankingData.horseNames[slot][1] = buff->horseName[1];
            gFarmRankingData.horseNames[slot][2] = buff->horseName[2];
            gFarmRankingData.horseNames[slot][3] = buff->horseName[3];
            gFarmRankingData.horseNames[slot][4] = buff->horseName[4];
            gFarmRankingData.horseNames[slot][5] = buff->horseName[5];

            gFarmRankingData.years[slot] = buff->year;
            gFarmRankingData.seasons[slot] = buff->season;

            gFarmRankingData.mariaAffection[slot] = buff->mariaAffection;
            gFarmRankingData.popuriAffection[slot] = buff->popuriAffection;
            gFarmRankingData.elliAffection[slot] = buff->elliAffection;
            gFarmRankingData.annAffection[slot] = buff->annAffection;
            gFarmRankingData.karenAffection[slot] = buff->karenAffection;
            gFarmRankingData.harrisAffection[slot] = buff->harrisAffection;
            gFarmRankingData.grayAffection[slot] = buff->grayAffection;
            gFarmRankingData.jeffAffection[slot] = buff->jeffAffection;
            gFarmRankingData.cliffAffection[slot] = buff->cliffAffection;
            gFarmRankingData.kaiAffection[slot] = buff->kaiAffection;
            gFarmRankingData.wifeAffection[slot] = buff->wifeAffection;
            gFarmRankingData.babyAffection[slot] = buff->babyAffection;
            gFarmRankingData.dogAffection[slot] = buff->dogAffection;
            gFarmRankingData.horseAffection[slot] = buff->horseAffection;

            gFarmRankingData.farmAnimalAffection[slot][0] = buff->farmAnimalAffection[0];
            gFarmRankingData.farmAnimalAffection[slot][1] = buff->farmAnimalAffection[1];
            gFarmRankingData.farmAnimalAffection[slot][2] = buff->farmAnimalAffection[2];
            gFarmRankingData.farmAnimalAffection[slot][3] = buff->farmAnimalAffection[3];
            gFarmRankingData.farmAnimalAffection[slot][4] = buff->farmAnimalAffection[4];
            gFarmRankingData.farmAnimalAffection[slot][5] = buff->farmAnimalAffection[5];
            gFarmRankingData.farmAnimalAffection[slot][6] = buff->farmAnimalAffection[6];
            gFarmRankingData.farmAnimalAffection[slot][7] = buff->farmAnimalAffection[7];

            gFarmRankingData.chickenCounts[slot] = buff->chickenCount;
            gFarmRankingData.wife[slot] = buff->wife;

            gFarmRankingData.cropsShipped[slot] = buff->cropsShipped;
            gFarmRankingData.eggsShipped[slot] = buff->eggsShipped;
            gFarmRankingData.milkShipped[slot] = buff->milkShipped;
            gFarmRankingData.fishCaught[slot] = buff->fishCaught;
            gFarmRankingData.gold[slot] = buff->gold;

            gFarmRankingData.grassTiles[slot] = buff->grassTiles;
            gFarmRankingData.maxStamina[slot] = buff->maxStamina;
            gFarmRankingData.photoCount[slot] = buff->photoCount;
            gFarmRankingData.recipeCount[slot] = buff->recipeCount;
            gFarmRankingData.houseExtensions[slot] = buff->houseExtensions;
            gFarmRankingData.happiness[slot] = buff->happiness;
            gFarmRankingData.scores[slot] = buff->score;

            return;
            
        }
        
    }

    gFarmRankingData.flags[slot] = 0;

}

// save/cache top completion state into sram
//INCLUDE_ASM("asm/nonmatchings/game/gameFile", saveFarmRankingToSram);

void saveFarmRankingToSram(u8 slot) {

    u32 sramOffset = (slot << 8) + FARM_RANKING_SRAM_OFFSET;
    u32 devAddr = sramOffset + SRAM_START_ADDR;

    u32 cropsShipped;
    u32 eggsShipped;
    u32 milkShipped;
    u32 fishCaught;
    u32 gold;
    u16 grassTiles;
    
    FarmRankingsBuffer* buff = (FarmRankingsBuffer*)FARM_RANKINGS_BUFFER;

    // Write signature
    buff->signature[0] = sramSignature[0];
    farmRankingsBuffer.signature[1] = sramSignature[1];
    farmRankingsBuffer.signature[2] = sramSignature[2];
    farmRankingsBuffer.signature[3] = sramSignature[3];
    farmRankingsBuffer.signature[4] = sramSignature[4];
    farmRankingsBuffer.signature[5] = sramSignature[5];
    farmRankingsBuffer.signature[6] = sramSignature[6];
    farmRankingsBuffer.signature[7] = sramSignature[7];
    farmRankingsBuffer.signature[8] = sramSignature[8];
    farmRankingsBuffer.signature[9] = sramSignature[9];
    farmRankingsBuffer.signature[10] = sramSignature[10];
    farmRankingsBuffer.signature[11] = sramSignature[11];
    farmRankingsBuffer.signature[12] = sramSignature[12];
    farmRankingsBuffer.signature[13] = sramSignature[13];
    farmRankingsBuffer.signature[14] = sramSignature[14];
    farmRankingsBuffer.signature[15] = sramSignature[15];

    farmRankingsBuffer.flags = gFarmRankingData.flags[slot];

    farmRankingsBuffer.farmName[0] = gFarmRankingData.farmNames[slot][0];
    farmRankingsBuffer.farmName[1] = gFarmRankingData.farmNames[slot][1];
    farmRankingsBuffer.farmName[2] = gFarmRankingData.farmNames[slot][2];
    farmRankingsBuffer.farmName[3] = gFarmRankingData.farmNames[slot][3];
    farmRankingsBuffer.farmName[4] = gFarmRankingData.farmNames[slot][4];
    farmRankingsBuffer.farmName[5] = gFarmRankingData.farmNames[slot][5];

    farmRankingsBuffer.playerName[0] = gFarmRankingData.playerNames[slot][0];
    farmRankingsBuffer.playerName[1] = gFarmRankingData.playerNames[slot][1];
    farmRankingsBuffer.playerName[2] = gFarmRankingData.playerNames[slot][2];
    farmRankingsBuffer.playerName[3] = gFarmRankingData.playerNames[slot][3];
    farmRankingsBuffer.playerName[4] = gFarmRankingData.playerNames[slot][4];
    farmRankingsBuffer.playerName[5] = gFarmRankingData.playerNames[slot][5];

    farmRankingsBuffer.wifeName[0] = gFarmRankingData.wifeNames[slot][0];
    farmRankingsBuffer.wifeName[1] = gFarmRankingData.wifeNames[slot][1];
    farmRankingsBuffer.wifeName[2] = gFarmRankingData.wifeNames[slot][2];
    farmRankingsBuffer.wifeName[3] = gFarmRankingData.wifeNames[slot][3];
    farmRankingsBuffer.wifeName[4] = gFarmRankingData.wifeNames[slot][4];
    farmRankingsBuffer.wifeName[5] = gFarmRankingData.wifeNames[slot][5];

    farmRankingsBuffer.babyName[0] = gFarmRankingData.babyNames[slot][0];
    farmRankingsBuffer.babyName[1] = gFarmRankingData.babyNames[slot][1];
    farmRankingsBuffer.babyName[2] = gFarmRankingData.babyNames[slot][2];
    farmRankingsBuffer.babyName[3] = gFarmRankingData.babyNames[slot][3];
    farmRankingsBuffer.babyName[4] = gFarmRankingData.babyNames[slot][4];
    farmRankingsBuffer.babyName[5] = gFarmRankingData.babyNames[slot][5];

    farmRankingsBuffer.dogName[0] = gFarmRankingData.dogNames[slot][0];
    farmRankingsBuffer.dogName[1] = gFarmRankingData.dogNames[slot][1];
    farmRankingsBuffer.dogName[2] = gFarmRankingData.dogNames[slot][2];
    farmRankingsBuffer.dogName[3] = gFarmRankingData.dogNames[slot][3];
    farmRankingsBuffer.dogName[4] = gFarmRankingData.dogNames[slot][4];
    farmRankingsBuffer.dogName[5] = gFarmRankingData.dogNames[slot][5];

    farmRankingsBuffer.horseName[0] = gFarmRankingData.horseNames[slot][0];
    farmRankingsBuffer.horseName[1] = gFarmRankingData.horseNames[slot][1];
    farmRankingsBuffer.horseName[2] = gFarmRankingData.horseNames[slot][2];
    farmRankingsBuffer.horseName[3] = gFarmRankingData.horseNames[slot][3];
    farmRankingsBuffer.horseName[4] = gFarmRankingData.horseNames[slot][4];
    farmRankingsBuffer.horseName[5] = gFarmRankingData.horseNames[slot][5];

    farmRankingsBuffer.year = gFarmRankingData.years[slot];
    farmRankingsBuffer.season = gFarmRankingData.seasons[slot];

    farmRankingsBuffer.mariaAffection = gFarmRankingData.mariaAffection[slot];
    farmRankingsBuffer.popuriAffection = gFarmRankingData.popuriAffection[slot];
    farmRankingsBuffer.elliAffection = gFarmRankingData.elliAffection[slot];
    farmRankingsBuffer.annAffection = gFarmRankingData.annAffection[slot];
    farmRankingsBuffer.karenAffection = gFarmRankingData.karenAffection[slot];
    farmRankingsBuffer.harrisAffection = gFarmRankingData.harrisAffection[slot];
    farmRankingsBuffer.grayAffection = gFarmRankingData.grayAffection[slot];
    farmRankingsBuffer.jeffAffection = gFarmRankingData.jeffAffection[slot];
    farmRankingsBuffer.cliffAffection = gFarmRankingData.cliffAffection[slot];
    farmRankingsBuffer.kaiAffection = gFarmRankingData.kaiAffection[slot];
    farmRankingsBuffer.wifeAffection = gFarmRankingData.wifeAffection[slot];
    farmRankingsBuffer.babyAffection = gFarmRankingData.babyAffection[slot];
    farmRankingsBuffer.dogAffection = gFarmRankingData.dogAffection[slot];
    farmRankingsBuffer.horseAffection = gFarmRankingData.horseAffection[slot];

    farmRankingsBuffer.farmAnimalAffection[0] = gFarmRankingData.farmAnimalAffection[slot][0];
    farmRankingsBuffer.farmAnimalAffection[1] = gFarmRankingData.farmAnimalAffection[slot][1];
    farmRankingsBuffer.farmAnimalAffection[2] = gFarmRankingData.farmAnimalAffection[slot][2];
    farmRankingsBuffer.farmAnimalAffection[3] = gFarmRankingData.farmAnimalAffection[slot][3];
    farmRankingsBuffer.farmAnimalAffection[4] = gFarmRankingData.farmAnimalAffection[slot][4];
    farmRankingsBuffer.farmAnimalAffection[5] = gFarmRankingData.farmAnimalAffection[slot][5];
    farmRankingsBuffer.farmAnimalAffection[6] = gFarmRankingData.farmAnimalAffection[slot][6];
    farmRankingsBuffer.farmAnimalAffection[7] = gFarmRankingData.farmAnimalAffection[slot][7];

    farmRankingsBuffer.chickenCount = gFarmRankingData.chickenCounts[slot];
    farmRankingsBuffer.wife = gFarmRankingData.wife[slot];

    cropsShipped = gFarmRankingData.cropsShipped[slot];
    eggsShipped = gFarmRankingData.eggsShipped[slot];
    milkShipped = gFarmRankingData.milkShipped[slot];
    fishCaught = gFarmRankingData.fishCaught[slot];
    gold = gFarmRankingData.gold[slot];
    grassTiles = gFarmRankingData.grassTiles[slot];

    farmRankingsBuffer.cropsShipped = cropsShipped;
    farmRankingsBuffer.eggsShipped = eggsShipped;
    farmRankingsBuffer.milkShipped  = milkShipped;
    farmRankingsBuffer.fishCaught = fishCaught;
    farmRankingsBuffer.gold = gold;

    farmRankingsBuffer.grassTiles = grassTiles;
    
    farmRankingsBuffer.maxStamina = gFarmRankingData.maxStamina[slot];
    farmRankingsBuffer.photoCount = gFarmRankingData.photoCount[slot];
    farmRankingsBuffer.recipeCount = gFarmRankingData.recipeCount[slot];
    farmRankingsBuffer.houseExtensions = gFarmRankingData.houseExtensions[slot];
    farmRankingsBuffer.happiness = gFarmRankingData.happiness[slot];
    
    farmRankingsBuffer.score = gFarmRankingData.scores[slot];
    
    buff->checksum = calculateRankingChecksum(buff->signature);

    sramWrite(devAddr, buff, FARM_RANKING_DATA_SIZE);

}

// INCLUDE_ASM("asm/nonmatchings/game/gameFile", clearFarmRankingBuffer);

void clearFarmRankingBuffer(u8 slot) {

    farmRankingsBuffer.signature[0] = 0;
    farmRankingsBuffer.signature[1] = 0;
    farmRankingsBuffer.signature[2] = 0;
    farmRankingsBuffer.signature[3] = 0;
    farmRankingsBuffer.signature[4] = 0;
    farmRankingsBuffer.signature[5] = 0;
    farmRankingsBuffer.signature[6] = 0;
    farmRankingsBuffer.signature[7] = 0;
    farmRankingsBuffer.signature[8] = 0;
    farmRankingsBuffer.signature[9] = 0;
    farmRankingsBuffer.signature[10] = 0;
    farmRankingsBuffer.signature[11] = 0;
    farmRankingsBuffer.signature[12] = 0;
    farmRankingsBuffer.signature[13] = 0;
    farmRankingsBuffer.signature[14] = 0;
    farmRankingsBuffer.signature[15] = 0;

    sramWrite(((slot * FARM_RANKING_DATA_SIZE) + FARM_RANKING_SRAM_OFFSET) | SRAM_START_ADDR, (FarmRankingsBuffer*)FARM_RANKINGS_BUFFER, SRAM_SIGNATURE_LENGTH);

} 

// INCLUDE_ASM("asm/nonmatchings/game/gameFile", countActiveFarmRankings);

u8 countActiveFarmRankings(void) {

    u8 count = 0;

    if (gFarmRankingData.flags[0] & RANKING_FLAG_ACTIVE) {

loop:
        if (count < FARM_RANKING_SLOTS) {
            
            count++;
            
            if (gFarmRankingData.flags[count] & RANKING_FLAG_ACTIVE) {
                goto loop;
            }
            
        } 
    }

    return count;
    
}

static inline void setBabyAffection() {
    if (checkLifeEventBit(HAVE_BABY)) {
        gFarmRankingData.babyAffection[RANKING_TEMP_SLOT] = npcAffection[BABY];
        gFarmRankingData.tempFlags |= RANKING_FLAG_HAVE_BABY;
    } else {
        gFarmRankingData.babyAffection[RANKING_TEMP_SLOT] = 0;
    }
}

static inline void setHorseAffection() {
    if (checkLifeEventBit(HAVE_HORSE)) {
        gFarmRankingData.horseAffection[RANKING_TEMP_SLOT] = horseInfo.affection;
        gFarmRankingData.tempFlags |= RANKING_FLAG_HAVE_HORSE;
    } else {
        gFarmRankingData.horseAffection[RANKING_TEMP_SLOT] = 0;
    }
}

// INCLUDE_ASM("asm/nonmatchings/game/gameFile", loadTempRankingFromSave);

void loadTempRankingFromSave(u8 saveSlot, u8 controllerPakEnabled) {

    if (loadGameFromSram(saveSlot, controllerPakEnabled)) {

        gFarmRankingData.tempFlags = RANKING_FLAG_ACTIVE;
        
        gFarmRankingData.tempFarmName[0] = gFarmName[0];
        gFarmRankingData.tempFarmName[1] = gFarmName[1];
        gFarmRankingData.tempFarmName[2] = gFarmName[2];
        gFarmRankingData.tempFarmName[3] = gFarmName[3];
        gFarmRankingData.tempFarmName[4] = gFarmName[4];
        gFarmRankingData.tempFarmName[5] = gFarmName[5];
        
        gFarmRankingData.tempPlayerName[0] = gPlayer.name[0];
        gFarmRankingData.tempPlayerName[1] = gPlayer.name[1];
        gFarmRankingData.tempPlayerName[2] = gPlayer.name[2];
        gFarmRankingData.tempPlayerName[3] = gPlayer.name[3];
        gFarmRankingData.tempPlayerName[4] = gPlayer.name[4];
        gFarmRankingData.tempPlayerName[5] = gPlayer.name[5];
        
        gFarmRankingData.wife[RANKING_TEMP_SLOT] = gWife;

        if (checkLifeEventBit(MARRIED)) {
            
            setWifeNameString(gFarmRankingData.wife[RANKING_TEMP_SLOT]);
            
            gFarmRankingData.tempWifeName[0] = gWifeName[0];
            gFarmRankingData.tempWifeName[1] = gWifeName[1];
            gFarmRankingData.tempWifeName[2] = gWifeName[2];
            gFarmRankingData.tempWifeName[3] = gWifeName[3];
            gFarmRankingData.tempWifeName[4] = gWifeName[4];
            gFarmRankingData.tempWifeName[5] = gWifeName[5];
            
        }

        if (checkLifeEventBit(HAVE_BABY)) {
                
            gFarmRankingData.tempBabyName[0] = gBabyName[0];
            gFarmRankingData.tempBabyName[1] = gBabyName[1];
            gFarmRankingData.tempBabyName[2] = gBabyName[2];
            gFarmRankingData.tempBabyName[3] = gBabyName[3];
            gFarmRankingData.tempBabyName[4] = gBabyName[4];
            gFarmRankingData.tempBabyName[5] = gBabyName[5];
            
        }

        gFarmRankingData.tempDogName[0] = dogInfo.name[0];
        gFarmRankingData.tempDogName[1] = dogInfo.name[1];
        gFarmRankingData.tempDogName[2] = dogInfo.name[2];
        gFarmRankingData.tempDogName[3] = dogInfo.name[3];
        gFarmRankingData.tempDogName[4] = dogInfo.name[4];
        gFarmRankingData.tempDogName[5] = dogInfo.name[5];

        if (checkLifeEventBit(HAVE_HORSE)) {
            
            gFarmRankingData.tempHorseName[0] = horseInfo.name[0];
            gFarmRankingData.tempHorseName[1] = horseInfo.name[1];
            gFarmRankingData.tempHorseName[2] = horseInfo.name[2];
            gFarmRankingData.tempHorseName[3] = horseInfo.name[3];
            gFarmRankingData.tempHorseName[4] = horseInfo.name[4];
            gFarmRankingData.tempHorseName[5] = horseInfo.name[5];
            
        }

        gFarmRankingData.years[RANKING_TEMP_SLOT] = gYear;
        gFarmRankingData.seasons[RANKING_TEMP_SLOT] = gSeason;
        
        gFarmRankingData.mariaAffection[RANKING_TEMP_SLOT] = npcAffection[MARIA];
        gFarmRankingData.popuriAffection[RANKING_TEMP_SLOT] = npcAffection[POPURI];
        gFarmRankingData.elliAffection[RANKING_TEMP_SLOT] = npcAffection[ELLI];
        gFarmRankingData.annAffection[RANKING_TEMP_SLOT] = npcAffection[ANN];
        gFarmRankingData.karenAffection[RANKING_TEMP_SLOT] = npcAffection[KAREN];
        gFarmRankingData.harrisAffection[RANKING_TEMP_SLOT] = npcAffection[HARRIS];
        gFarmRankingData.grayAffection[RANKING_TEMP_SLOT] = npcAffection[GRAY];
        gFarmRankingData.jeffAffection[RANKING_TEMP_SLOT] = npcAffection[JEFF];
        gFarmRankingData.cliffAffection[RANKING_TEMP_SLOT] = npcAffection[CLIFF];
        gFarmRankingData.kaiAffection[RANKING_TEMP_SLOT] = npcAffection[KAI];

        if (checkLifeEventBit(MARRIED)) {
            gFarmRankingData.wifeAffection[RANKING_TEMP_SLOT] = npcAffection[gFarmRankingData.wife[RANKING_TEMP_SLOT]];
            gFarmRankingData.tempFlags |= RANKING_FLAG_MARRIED;
        } else {
            gFarmRankingData.wifeAffection[RANKING_TEMP_SLOT] = 0;
        }

        setBabyAffection();
        
        gFarmRankingData.dogAffection[RANKING_TEMP_SLOT] = dogInfo.affection;

        setHorseAffection();
        
        if (gFarmAnimals[0].flags & FARM_ANIMAL_ACTIVE) {
            gFarmRankingData.tempFarmAnimalAffection[0] = gFarmAnimals[0].affection;
        } else {
            gFarmRankingData.tempFarmAnimalAffection[0] = 0;
        }
                
        if (gFarmAnimals[1].flags & FARM_ANIMAL_ACTIVE) {
            gFarmRankingData.tempFarmAnimalAffection[1] = gFarmAnimals[1].affection;
        } else {
            gFarmRankingData.tempFarmAnimalAffection[1] = 0;
        }
                
        if (gFarmAnimals[2].flags & FARM_ANIMAL_ACTIVE) {
            gFarmRankingData.tempFarmAnimalAffection[2] = gFarmAnimals[2].affection;
        } else {
            gFarmRankingData.tempFarmAnimalAffection[2] = 0;
        }
                
        if (gFarmAnimals[3].flags & FARM_ANIMAL_ACTIVE) {
            gFarmRankingData.tempFarmAnimalAffection[3] = gFarmAnimals[3].affection;
        } else {
            gFarmRankingData.tempFarmAnimalAffection[3] = 0;
        }
                
        if (gFarmAnimals[4].flags & FARM_ANIMAL_ACTIVE) {
            gFarmRankingData.tempFarmAnimalAffection[4] = gFarmAnimals[4].affection;
        } else {
            gFarmRankingData.tempFarmAnimalAffection[4] = 0;
        }
                
        if (gFarmAnimals[5].flags & FARM_ANIMAL_ACTIVE) {
            gFarmRankingData.tempFarmAnimalAffection[5] = gFarmAnimals[5].affection;
        } else {
            gFarmRankingData.tempFarmAnimalAffection[5] = 0;
        }
                        
        if (gFarmAnimals[6].flags & FARM_ANIMAL_ACTIVE) {
            gFarmRankingData.tempFarmAnimalAffection[6] = gFarmAnimals[6].affection;
        } else {
            gFarmRankingData.tempFarmAnimalAffection[6] = 0;
        }
                
        if (gFarmAnimals[7].flags & FARM_ANIMAL_ACTIVE) {
            gFarmRankingData.tempFarmAnimalAffection[7] = gFarmAnimals[7].affection;
        } else {
            gFarmRankingData.tempFarmAnimalAffection[7] = 0;
        }

        gFarmRankingData.chickenCounts[RANKING_TEMP_SLOT] = getTotalChickenCount();

        gFarmRankingData.cropsShipped[RANKING_TEMP_SLOT] = gTotalCropsShipped;
        gFarmRankingData.eggsShipped[RANKING_TEMP_SLOT] = gTotalEggsShipped;
        gFarmRankingData.milkShipped[RANKING_TEMP_SLOT] = gTotalMilkShipped;
        gFarmRankingData.fishCaught[RANKING_TEMP_SLOT] = totalFishCaught;
        gFarmRankingData.gold[RANKING_TEMP_SLOT] = gGold;

        gFarmRankingData.maxStamina[RANKING_TEMP_SLOT] = gMaximumStamina;
        gFarmRankingData.happiness[RANKING_TEMP_SLOT] = gHappiness;
        
        setRankingGrassTiles(RANKING_TEMP_SLOT);
        countRankingPhotos(RANKING_TEMP_SLOT);
        setRankingRecipeCount(RANKING_TEMP_SLOT);
        countRankingHouseExtensions(RANKING_TEMP_SLOT);
        calculateFarmRankingScore(RANKING_TEMP_SLOT);
        
        if (!(findMatchingFarmRanking())) {
            sortFarmRankings();
        }
        
    } else {
        gFarmRankingData.tempFlags = 0;
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/gameFile", calculateFarmRankingScore);

void calculateFarmRankingScore(u8 slot) {
    
    f32 totalScore;
    s32 finalIntScore;
    
    gFarmRankingData.scores[slot] = 0.0f;

    // TODO: the (u32) manual casts are actually temp u32 variables

    totalScore = (((u32)gFarmRankingData.mariaAffection[slot] * 100) / MAX_AFFECTION);

    totalScore += (((u32)gFarmRankingData.popuriAffection[slot] * 100) / MAX_AFFECTION);

    totalScore += (((u32)gFarmRankingData.elliAffection[slot] * 100) / MAX_AFFECTION);

    totalScore += (((u32)gFarmRankingData.annAffection[slot] * 100) / MAX_AFFECTION);

    totalScore += (((u32)gFarmRankingData.karenAffection[slot] * 100) / MAX_AFFECTION);

    totalScore += (((u32)gFarmRankingData.harrisAffection[slot] * 100) / MAX_AFFECTION);

    totalScore += (((u32)gFarmRankingData.grayAffection[slot] * 100) / MAX_AFFECTION);

    totalScore += (((u32)gFarmRankingData.jeffAffection[slot] * 100) / MAX_AFFECTION);

    totalScore += (((u32)gFarmRankingData.cliffAffection[slot] * 100) / MAX_AFFECTION);

    totalScore += (((u32)gFarmRankingData.kaiAffection[slot] * 100) / MAX_AFFECTION);

    // copy/paste bug: should be wife affection
    totalScore += (((u32)gFarmRankingData.kaiAffection[slot] * 100) / MAX_AFFECTION);

    totalScore += (((u32)gFarmRankingData.babyAffection[slot] * 100) / MAX_AFFECTION);

    totalScore += (((u32)gFarmRankingData.dogAffection[slot] * 100) / MAX_AFFECTION);

    totalScore += (((u32)gFarmRankingData.horseAffection[slot] * 100) / MAX_AFFECTION);

    totalScore += (((u32)gFarmRankingData.farmAnimalAffection[slot][0] * 100) / MAX_AFFECTION);
    totalScore += (((u32)gFarmRankingData.farmAnimalAffection[slot][1] * 100) / MAX_AFFECTION);
    totalScore += (((u32)gFarmRankingData.farmAnimalAffection[slot][2] * 100) / MAX_AFFECTION);
    totalScore += (((u32)gFarmRankingData.farmAnimalAffection[slot][3] * 100) / MAX_AFFECTION);
    totalScore += (((u32)gFarmRankingData.farmAnimalAffection[slot][4] * 100) / MAX_AFFECTION);
    totalScore += (((u32)gFarmRankingData.farmAnimalAffection[slot][5] * 100) / MAX_AFFECTION);
    totalScore += (((u32)gFarmRankingData.farmAnimalAffection[slot][6] * 100) / MAX_AFFECTION);
    totalScore += (((u32)gFarmRankingData.farmAnimalAffection[slot][7] * 100) / MAX_AFFECTION);

    totalScore += (((u32)gFarmRankingData.chickenCounts[slot] * 100) / 6);

    totalScore += ((gFarmRankingData.cropsShipped[slot] * 1000) / 99999);

    totalScore += ((gFarmRankingData.eggsShipped[slot] * 500) / 9999);

    totalScore += ((gFarmRankingData.milkShipped[slot] * 500) / 9999);

    totalScore += ((gFarmRankingData.fishCaught[slot] * 500) / 999);

    totalScore += ((gFarmRankingData.gold[slot] * 1000) / MAX_GOLD);

    totalScore += (((u32)gFarmRankingData.maxStamina[slot] * 100) / MAX_STAMINA);

    totalScore += (((u32)gFarmRankingData.photoCount[slot] * 25) / 4);

    totalScore += (((u32)gFarmRankingData.recipeCount[slot] * 100) / 35);

    totalScore += (((u32)gFarmRankingData.houseExtensions[slot] * 100) / 6);

    totalScore += (((u32)gFarmRankingData.grassTiles[slot] * 400) / 480);

    totalScore += (((u32)gFarmRankingData.happiness[slot] * 400) / MAX_HAPPINESS);

    farmRankingRawScore = (u32)totalScore;
    
    gFarmRankingData.scores[slot] = totalScore / 70.0f;
    
}

// INCLUDE_ASM("asm/nonmatchings/game/gameFile", setRankingGrassTiles);

void setRankingGrassTiles(u8 slot) {
    gFarmRankingData.grassTiles[slot] = getFarmGrassTilesSum();
}

// INCLUDE_ASM("asm/nonmatchings/game/gameFile", countRankingPhotos);

void countRankingPhotos(u8 slot) {

    gFarmRankingData.photoCount[slot] = 0;

    if (albumBits & PHOTO_GRANDPA) {
        gFarmRankingData.photoCount[slot]++;
    }

    if (albumBits & PHOTO_SOWING_FESTIVAL) {
        gFarmRankingData.photoCount[slot]++;
    }

    if (albumBits & PHOTO_HORSE_RACE) {
        gFarmRankingData.photoCount[slot]++;
    }

    if (albumBits & PHOTO_COW_FESTIVAL) {
        gFarmRankingData.photoCount[slot]++;
    }

    if (albumBits & PHOTO_SEA_FESTIVAL) {
        gFarmRankingData.photoCount[slot]++;
    }

    if (albumBits & PHOTO_HOT_SPRINGS) {
        gFarmRankingData.photoCount[slot]++;
    }

    if (albumBits & PHOTO_DOG_RACE) {
        gFarmRankingData.photoCount[slot]++;
    }

    if (albumBits & PHOTO_WEDDING) {
        gFarmRankingData.photoCount[slot]++;
    }

    if (albumBits & PHOTO_BIRTH) {
        gFarmRankingData.photoCount[slot]++;
    }

    if (albumBits & PHOTO_MARIA_FIREFLIES) {
        gFarmRankingData.photoCount[slot]++;
    }

    if (albumBits & PHOTO_POPURI_BLUE_MIST) {
        gFarmRankingData.photoCount[slot]++;
    }

    if (albumBits & PHOTO_ELLI_ESSENCE_OF_MOONDROP) {
        gFarmRankingData.photoCount[slot]++;
    }

    if (albumBits & PHOTO_ANN_RABBIT) {
        gFarmRankingData.photoCount[slot]++;
    }

    if (albumBits & PHOTO_KAREN_KEIFU_FAIRIES) {
        gFarmRankingData.photoCount[slot]++;
    }

    if (albumBits & PHOTO_HOME_EXTENSIONS) {
        gFarmRankingData.photoCount[slot]++;
    }

    if (albumBits & PHOTO_PARTY) {
        gFarmRankingData.photoCount[slot]++;
    }

}

// INCLUDE_ASM("asm/nonmatchings/game/gameFile", setRankingRecipeCount);

void setRankingRecipeCount(u8 slot) {
    gFarmRankingData.recipeCount[slot] = getAcquiredRecipesTotal();
}

// INCLUDE_ASM("asm/nonmatchings/game/gameFile", countRankingHouseExtensions);

void countRankingHouseExtensions(u8 slot) {

    gFarmRankingData.houseExtensions[slot] = 0;

    if (checkLifeEventBit(HAVE_KITCHEN)) {
        gFarmRankingData.houseExtensions[slot]++;
    }
    if (checkLifeEventBit(HAVE_BATHROOM)) {
        gFarmRankingData.houseExtensions[slot]++;
    }
    if (checkLifeEventBit(HAVE_STAIRS)) {
        gFarmRankingData.houseExtensions[slot]++;
    }
    if (checkLifeEventBit(HAVE_GREENHOUSE)) {
        gFarmRankingData.houseExtensions[slot]++;
    }
    if (checkLifeEventBit(HAVE_LOG_TERRACE)) {
        gFarmRankingData.houseExtensions[slot]++;
    }
    if (checkLifeEventBit(HAVE_BABY_BED)) {
        gFarmRankingData.houseExtensions[slot]++;
    }

}

// INCLUDE_ASM("asm/nonmatchings/game/gameFile", sortFarmRankings);

// get highest percentage
void sortFarmRankings(void) {

    f32 bestScore, score;
    u8 i = 0;
    u8 j;
    u8 bestSlot = 0;

    while (i < FARM_RANKING_SLOTS) {
        
        bestSlot = i;

        bestScore = gFarmRankingData.scores[i];

        j = i + 1;
        
        while (j < 6) {

            score = gFarmRankingData.scores[j];

            if ((bestScore < score || !(gFarmRankingData.flags[bestSlot] & RANKING_FLAG_ACTIVE)) && gFarmRankingData.flags[j] & RANKING_FLAG_ACTIVE) {
                bestSlot = j;
                bestScore = score;
            }

            j++;

        } 
        
        // swap highest
        swapFarmRankingSlots(i, bestSlot);

        i++;
        
    } 
    
}

// INCLUDE_ASM("asm/nonmatchings/game/gameFile", findMatchingFarmRanking);

u8 findMatchingFarmRanking(void) {
    
    bool found = FALSE;
    u8 i = 0;

    while (i < FARM_RANKING_SLOTS && !found) {

        if (gFarmRankingData.tempFarmName[0] == gFarmRankingData.farmNames[i][0] &&
            gFarmRankingData.tempFarmName[1] == gFarmRankingData.farmNames[i][1] &&
            gFarmRankingData.tempFarmName[2] == gFarmRankingData.farmNames[i][2] &&
            gFarmRankingData.tempFarmName[3] == gFarmRankingData.farmNames[i][3] &&
            gFarmRankingData.tempFarmName[4] == gFarmRankingData.farmNames[i][4] &&
            gFarmRankingData.tempFarmName[5] == gFarmRankingData.farmNames[i][5] &&
            gFarmRankingData.tempPlayerName[0] == gFarmRankingData.playerNames[i][0] &&
            gFarmRankingData.tempPlayerName[1] == gFarmRankingData.playerNames[i][1] &&
            gFarmRankingData.tempPlayerName[2] == gFarmRankingData.playerNames[i][2] &&
            gFarmRankingData.tempPlayerName[3] == gFarmRankingData.playerNames[i][3] &&
            gFarmRankingData.tempPlayerName[4] == gFarmRankingData.playerNames[i][4] &&
            gFarmRankingData.tempPlayerName[5] == gFarmRankingData.playerNames[i][5]) {

            if (gFarmRankingData.scores[RANKING_TEMP_SLOT] >= gFarmRankingData.scores[i]) {
                copyFarmRankingSlot(i, RANKING_TEMP_SLOT);
#ifdef _JP
                found = TRUE;
#endif
            } else {
                found = TRUE;
            }
            
        }

        i++;

    } 

    return found;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/gameFile", swapFarmRankingSlots);

void swapFarmRankingSlots(u8 slotA, u8 slotB) {

    gFarmRankingData.swapFlags = gFarmRankingData.flags[slotA];

    gFarmRankingData.swapFarmName[0] = gFarmRankingData.farmNames[slotA][0];
    gFarmRankingData.swapFarmName[1] = gFarmRankingData.farmNames[slotA][1];
    gFarmRankingData.swapFarmName[2] = gFarmRankingData.farmNames[slotA][2];
    gFarmRankingData.swapFarmName[3] = gFarmRankingData.farmNames[slotA][3];
    gFarmRankingData.swapFarmName[4] = gFarmRankingData.farmNames[slotA][4];
    gFarmRankingData.swapFarmName[5] = gFarmRankingData.farmNames[slotA][5];

    gFarmRankingData.swapPlayerName[0] = gFarmRankingData.playerNames[slotA][0];
    gFarmRankingData.swapPlayerName[1] = gFarmRankingData.playerNames[slotA][1];
    gFarmRankingData.swapPlayerName[2] = gFarmRankingData.playerNames[slotA][2];
    gFarmRankingData.swapPlayerName[3] = gFarmRankingData.playerNames[slotA][3];
    gFarmRankingData.swapPlayerName[4] = gFarmRankingData.playerNames[slotA][4];
    gFarmRankingData.swapPlayerName[5] = gFarmRankingData.playerNames[slotA][5];

    gFarmRankingData.swapWifeName[0] = gFarmRankingData.wifeNames[slotA][0];
    gFarmRankingData.swapWifeName[1] = gFarmRankingData.wifeNames[slotA][1];
    gFarmRankingData.swapWifeName[2] = gFarmRankingData.wifeNames[slotA][2];
    gFarmRankingData.swapWifeName[3] = gFarmRankingData.wifeNames[slotA][3];
    gFarmRankingData.swapWifeName[4] = gFarmRankingData.wifeNames[slotA][4];
    gFarmRankingData.swapWifeName[5] = gFarmRankingData.wifeNames[slotA][5];

    gFarmRankingData.swapBabyName[0] = gFarmRankingData.babyNames[slotA][0];
    gFarmRankingData.swapBabyName[1] = gFarmRankingData.babyNames[slotA][1];
    gFarmRankingData.swapBabyName[2] = gFarmRankingData.babyNames[slotA][2];
    gFarmRankingData.swapBabyName[3] = gFarmRankingData.babyNames[slotA][3];
    gFarmRankingData.swapBabyName[4] = gFarmRankingData.babyNames[slotA][4];
    gFarmRankingData.swapBabyName[5] = gFarmRankingData.babyNames[slotA][5];

    gFarmRankingData.swapDogName[0] = gFarmRankingData.dogNames[slotA][0];
    gFarmRankingData.swapDogName[1] = gFarmRankingData.dogNames[slotA][1];
    gFarmRankingData.swapDogName[2] = gFarmRankingData.dogNames[slotA][2];
    gFarmRankingData.swapDogName[3] = gFarmRankingData.dogNames[slotA][3];
    gFarmRankingData.swapDogName[4] = gFarmRankingData.dogNames[slotA][4];
    gFarmRankingData.swapDogName[5] = gFarmRankingData.dogNames[slotA][5];

    gFarmRankingData.swapHorseName[0] = gFarmRankingData.horseNames[slotA][0];
    gFarmRankingData.swapHorseName[1] = gFarmRankingData.horseNames[slotA][1];
    gFarmRankingData.swapHorseName[2] = gFarmRankingData.horseNames[slotA][2];
    gFarmRankingData.swapHorseName[3] = gFarmRankingData.horseNames[slotA][3];
    gFarmRankingData.swapHorseName[4] = gFarmRankingData.horseNames[slotA][4];
    gFarmRankingData.swapHorseName[5] = gFarmRankingData.horseNames[slotA][5];

    gFarmRankingData.years[RANKING_SWAP_SLOT] = gFarmRankingData.years[slotA];
    gFarmRankingData.seasons[RANKING_SWAP_SLOT] = gFarmRankingData.seasons[slotA];

    gFarmRankingData.mariaAffection[RANKING_SWAP_SLOT] = gFarmRankingData.mariaAffection[slotA];
    gFarmRankingData.popuriAffection[RANKING_SWAP_SLOT] = gFarmRankingData.popuriAffection[slotA];
    gFarmRankingData.elliAffection[RANKING_SWAP_SLOT] = gFarmRankingData.elliAffection[slotA];
    gFarmRankingData.annAffection[RANKING_SWAP_SLOT] = gFarmRankingData.annAffection[slotA];
    gFarmRankingData.karenAffection[RANKING_SWAP_SLOT] = gFarmRankingData.karenAffection[slotA];
    gFarmRankingData.harrisAffection[RANKING_SWAP_SLOT] = gFarmRankingData.harrisAffection[slotA];
    gFarmRankingData.grayAffection[RANKING_SWAP_SLOT] = gFarmRankingData.grayAffection[slotA];
    gFarmRankingData.jeffAffection[RANKING_SWAP_SLOT] = gFarmRankingData.jeffAffection[slotA];
    gFarmRankingData.cliffAffection[RANKING_SWAP_SLOT] = gFarmRankingData.cliffAffection[slotA];
    gFarmRankingData.kaiAffection[RANKING_SWAP_SLOT] = gFarmRankingData.kaiAffection[slotA];
    gFarmRankingData.wifeAffection[RANKING_SWAP_SLOT] = gFarmRankingData.wifeAffection[slotA];
    gFarmRankingData.babyAffection[RANKING_SWAP_SLOT] = gFarmRankingData.babyAffection[slotA];
    gFarmRankingData.dogAffection[RANKING_SWAP_SLOT] = gFarmRankingData.dogAffection[slotA];
    gFarmRankingData.horseAffection[RANKING_SWAP_SLOT] = gFarmRankingData.horseAffection[slotA];

    gFarmRankingData.swapFarmAnimalAffection1[0] = gFarmRankingData.farmAnimalAffection[slotA][0];
    gFarmRankingData.swapFarmAnimalAffection1[1] = gFarmRankingData.farmAnimalAffection[slotA][1];
    gFarmRankingData.swapFarmAnimalAffection1[2] = gFarmRankingData.farmAnimalAffection[slotA][2];
    gFarmRankingData.swapFarmAnimalAffection1[3] = gFarmRankingData.farmAnimalAffection[slotA][3];
    gFarmRankingData.swapFarmAnimalAffection2[0] = gFarmRankingData.farmAnimalAffection[slotA][4];
    gFarmRankingData.swapFarmAnimalAffection2[1] = gFarmRankingData.farmAnimalAffection[slotA][5];
    gFarmRankingData.swapFarmAnimalAffection2[2] = gFarmRankingData.farmAnimalAffection[slotA][6];
    gFarmRankingData.swapFarmAnimalAffection2[3] = gFarmRankingData.farmAnimalAffection[slotA][7];

    gFarmRankingData.chickenCounts[RANKING_SWAP_SLOT] = gFarmRankingData.chickenCounts[slotA];
    gFarmRankingData.wife[RANKING_SWAP_SLOT] = gFarmRankingData.wife[slotA];

    gFarmRankingData.cropsShipped[RANKING_SWAP_SLOT] = gFarmRankingData.cropsShipped[slotA];
    gFarmRankingData.eggsShipped[RANKING_SWAP_SLOT] = gFarmRankingData.eggsShipped[slotA];
    gFarmRankingData.milkShipped[RANKING_SWAP_SLOT] = gFarmRankingData.milkShipped[slotA];
    gFarmRankingData.fishCaught[RANKING_SWAP_SLOT] = gFarmRankingData.fishCaught[slotA];
    gFarmRankingData.gold[RANKING_SWAP_SLOT] = gFarmRankingData.gold[slotA];

    gFarmRankingData.grassTiles[RANKING_SWAP_SLOT] = gFarmRankingData.grassTiles[slotA];
    gFarmRankingData.maxStamina[RANKING_SWAP_SLOT] = gFarmRankingData.maxStamina[slotA];
    gFarmRankingData.photoCount[RANKING_SWAP_SLOT] = gFarmRankingData.photoCount[slotA];
    gFarmRankingData.recipeCount[RANKING_SWAP_SLOT] = gFarmRankingData.recipeCount[slotA];
    gFarmRankingData.houseExtensions[RANKING_SWAP_SLOT] = gFarmRankingData.houseExtensions[slotA];
    gFarmRankingData.happiness[RANKING_SWAP_SLOT] = gFarmRankingData.happiness[slotA];
    gFarmRankingData.scores[RANKING_SWAP_SLOT] = gFarmRankingData.scores[slotA];

    // Step 2: Copy slotB to slotA
    gFarmRankingData.flags[slotA] = gFarmRankingData.flags[slotB];

    gFarmRankingData.farmNames[slotA][0] = gFarmRankingData.farmNames[slotB][0];
    gFarmRankingData.farmNames[slotA][1] = gFarmRankingData.farmNames[slotB][1];
    gFarmRankingData.farmNames[slotA][2] = gFarmRankingData.farmNames[slotB][2];
    gFarmRankingData.farmNames[slotA][3] = gFarmRankingData.farmNames[slotB][3];
    gFarmRankingData.farmNames[slotA][4] = gFarmRankingData.farmNames[slotB][4];
    gFarmRankingData.farmNames[slotA][5] = gFarmRankingData.farmNames[slotB][5];

    gFarmRankingData.playerNames[slotA][0] = gFarmRankingData.playerNames[slotB][0];
    gFarmRankingData.playerNames[slotA][1] = gFarmRankingData.playerNames[slotB][1];
    gFarmRankingData.playerNames[slotA][2] = gFarmRankingData.playerNames[slotB][2];
    gFarmRankingData.playerNames[slotA][3] = gFarmRankingData.playerNames[slotB][3];
    gFarmRankingData.playerNames[slotA][4] = gFarmRankingData.playerNames[slotB][4];
    gFarmRankingData.playerNames[slotA][5] = gFarmRankingData.playerNames[slotB][5];

    gFarmRankingData.wifeNames[slotA][0] = gFarmRankingData.wifeNames[slotB][0];
    gFarmRankingData.wifeNames[slotA][1] = gFarmRankingData.wifeNames[slotB][1];
    gFarmRankingData.wifeNames[slotA][2] = gFarmRankingData.wifeNames[slotB][2];
    gFarmRankingData.wifeNames[slotA][3] = gFarmRankingData.wifeNames[slotB][3];
    gFarmRankingData.wifeNames[slotA][4] = gFarmRankingData.wifeNames[slotB][4];
    gFarmRankingData.wifeNames[slotA][5] = gFarmRankingData.wifeNames[slotB][5];

    gFarmRankingData.babyNames[slotA][0] = gFarmRankingData.babyNames[slotB][0];
    gFarmRankingData.babyNames[slotA][1] = gFarmRankingData.babyNames[slotB][1];
    gFarmRankingData.babyNames[slotA][2] = gFarmRankingData.babyNames[slotB][2];
    gFarmRankingData.babyNames[slotA][3] = gFarmRankingData.babyNames[slotB][3];
    gFarmRankingData.babyNames[slotA][4] = gFarmRankingData.babyNames[slotB][4];
    gFarmRankingData.babyNames[slotA][5] = gFarmRankingData.babyNames[slotB][5];

    gFarmRankingData.dogNames[slotA][0] = gFarmRankingData.dogNames[slotB][0];
    gFarmRankingData.dogNames[slotA][1] = gFarmRankingData.dogNames[slotB][1];
    gFarmRankingData.dogNames[slotA][2] = gFarmRankingData.dogNames[slotB][2];
    gFarmRankingData.dogNames[slotA][3] = gFarmRankingData.dogNames[slotB][3];
    gFarmRankingData.dogNames[slotA][4] = gFarmRankingData.dogNames[slotB][4];
    gFarmRankingData.dogNames[slotA][5] = gFarmRankingData.dogNames[slotB][5];

    gFarmRankingData.horseNames[slotA][0] = gFarmRankingData.horseNames[slotB][0];
    gFarmRankingData.horseNames[slotA][1] = gFarmRankingData.horseNames[slotB][1];
    gFarmRankingData.horseNames[slotA][2] = gFarmRankingData.horseNames[slotB][2];
    gFarmRankingData.horseNames[slotA][3] = gFarmRankingData.horseNames[slotB][3];
    gFarmRankingData.horseNames[slotA][4] = gFarmRankingData.horseNames[slotB][4];
    gFarmRankingData.horseNames[slotA][5] = gFarmRankingData.horseNames[slotB][5];

    gFarmRankingData.years[slotA] = gFarmRankingData.years[slotB];
    gFarmRankingData.seasons[slotA] = gFarmRankingData.seasons[slotB];

    gFarmRankingData.mariaAffection[slotA] = gFarmRankingData.mariaAffection[slotB];
    gFarmRankingData.popuriAffection[slotA] = gFarmRankingData.popuriAffection[slotB];
    gFarmRankingData.elliAffection[slotA] = gFarmRankingData.elliAffection[slotB];
    gFarmRankingData.annAffection[slotA] = gFarmRankingData.annAffection[slotB];
    gFarmRankingData.karenAffection[slotA] = gFarmRankingData.karenAffection[slotB];
    gFarmRankingData.harrisAffection[slotA] = gFarmRankingData.harrisAffection[slotB];
    gFarmRankingData.grayAffection[slotA] = gFarmRankingData.grayAffection[slotB];
    gFarmRankingData.jeffAffection[slotA] = gFarmRankingData.jeffAffection[slotB];
    gFarmRankingData.cliffAffection[slotA] = gFarmRankingData.cliffAffection[slotB];
    gFarmRankingData.kaiAffection[slotA] = gFarmRankingData.kaiAffection[slotB];
    gFarmRankingData.wifeAffection[slotA] = gFarmRankingData.wifeAffection[slotB];
    gFarmRankingData.babyAffection[slotA] = gFarmRankingData.babyAffection[slotB];
    gFarmRankingData.dogAffection[slotA] = gFarmRankingData.dogAffection[slotB];
    gFarmRankingData.horseAffection[slotA] = gFarmRankingData.horseAffection[slotB];

    gFarmRankingData.farmAnimalAffection[slotA][0] = gFarmRankingData.farmAnimalAffection[slotB][0];
    gFarmRankingData.farmAnimalAffection[slotA][1] = gFarmRankingData.farmAnimalAffection[slotB][1];
    gFarmRankingData.farmAnimalAffection[slotA][2] = gFarmRankingData.farmAnimalAffection[slotB][2];
    gFarmRankingData.farmAnimalAffection[slotA][3] = gFarmRankingData.farmAnimalAffection[slotB][3];
    gFarmRankingData.farmAnimalAffection[slotA][4] = gFarmRankingData.farmAnimalAffection[slotB][4];
    gFarmRankingData.farmAnimalAffection[slotA][5] = gFarmRankingData.farmAnimalAffection[slotB][5];
    gFarmRankingData.farmAnimalAffection[slotA][6] = gFarmRankingData.farmAnimalAffection[slotB][6];
    gFarmRankingData.farmAnimalAffection[slotA][7] = gFarmRankingData.farmAnimalAffection[slotB][7];

    gFarmRankingData.chickenCounts[slotA] = gFarmRankingData.chickenCounts[slotB];
    gFarmRankingData.wife[slotA] = gFarmRankingData.wife[slotB];

    gFarmRankingData.cropsShipped[slotA] = gFarmRankingData.cropsShipped[slotB];
    gFarmRankingData.eggsShipped[slotA] = gFarmRankingData.eggsShipped[slotB];
    gFarmRankingData.milkShipped[slotA] = gFarmRankingData.milkShipped[slotB];
    gFarmRankingData.fishCaught[slotA] = gFarmRankingData.fishCaught[slotB];
    gFarmRankingData.gold[slotA] = gFarmRankingData.gold[slotB];

    gFarmRankingData.grassTiles[slotA] = gFarmRankingData.grassTiles[slotB];
    gFarmRankingData.maxStamina[slotA] = gFarmRankingData.maxStamina[slotB];
    gFarmRankingData.photoCount[slotA] = gFarmRankingData.photoCount[slotB];
    gFarmRankingData.recipeCount[slotA] = gFarmRankingData.recipeCount[slotB];
    gFarmRankingData.houseExtensions[slotA] = gFarmRankingData.houseExtensions[slotB];
    gFarmRankingData.happiness[slotA] = gFarmRankingData.happiness[slotB];
    gFarmRankingData.scores[slotA] = gFarmRankingData.scores[slotB];

    // Step 3: Copy swap slot to slotB
    gFarmRankingData.flags[slotB] = gFarmRankingData.swapFlags;

    gFarmRankingData.farmNames[slotB][0] = gFarmRankingData.swapFarmName[0];
    gFarmRankingData.farmNames[slotB][1] = gFarmRankingData.swapFarmName[1];
    gFarmRankingData.farmNames[slotB][2] = gFarmRankingData.swapFarmName[2];
    gFarmRankingData.farmNames[slotB][3] = gFarmRankingData.swapFarmName[3];
    gFarmRankingData.farmNames[slotB][4] = gFarmRankingData.swapFarmName[4];
    gFarmRankingData.farmNames[slotB][5] = gFarmRankingData.swapFarmName[5];

    gFarmRankingData.playerNames[slotB][0] = gFarmRankingData.swapPlayerName[0];
    gFarmRankingData.playerNames[slotB][1] = gFarmRankingData.swapPlayerName[1];
    gFarmRankingData.playerNames[slotB][2] = gFarmRankingData.swapPlayerName[2];
    gFarmRankingData.playerNames[slotB][3] = gFarmRankingData.swapPlayerName[3];
    gFarmRankingData.playerNames[slotB][4] = gFarmRankingData.swapPlayerName[4];
    gFarmRankingData.playerNames[slotB][5] = gFarmRankingData.swapPlayerName[5];

    gFarmRankingData.wifeNames[slotB][0] = gFarmRankingData.swapWifeName[0];
    gFarmRankingData.wifeNames[slotB][1] = gFarmRankingData.swapWifeName[1];
    gFarmRankingData.wifeNames[slotB][2] = gFarmRankingData.swapWifeName[2];
    gFarmRankingData.wifeNames[slotB][3] = gFarmRankingData.swapWifeName[3];
    gFarmRankingData.wifeNames[slotB][4] = gFarmRankingData.swapWifeName[4];
    gFarmRankingData.wifeNames[slotB][5] = gFarmRankingData.swapWifeName[5];

    gFarmRankingData.babyNames[slotB][0] = gFarmRankingData.swapBabyName[0];
    gFarmRankingData.babyNames[slotB][1] = gFarmRankingData.swapBabyName[1];
    gFarmRankingData.babyNames[slotB][2] = gFarmRankingData.swapBabyName[2];
    gFarmRankingData.babyNames[slotB][3] = gFarmRankingData.swapBabyName[3];
    gFarmRankingData.babyNames[slotB][4] = gFarmRankingData.swapBabyName[4];
    gFarmRankingData.babyNames[slotB][5] = gFarmRankingData.swapBabyName[5];

    gFarmRankingData.dogNames[slotB][0] = gFarmRankingData.swapDogName[0];
    gFarmRankingData.dogNames[slotB][1] = gFarmRankingData.swapDogName[1];
    gFarmRankingData.dogNames[slotB][2] = gFarmRankingData.swapDogName[2];
    gFarmRankingData.dogNames[slotB][3] = gFarmRankingData.swapDogName[3];
    gFarmRankingData.dogNames[slotB][4] = gFarmRankingData.swapDogName[4];
    gFarmRankingData.dogNames[slotB][5] = gFarmRankingData.swapDogName[5];

    gFarmRankingData.horseNames[slotB][0] = gFarmRankingData.swapHorseName[0];
    gFarmRankingData.horseNames[slotB][1] = gFarmRankingData.swapHorseName[1];
    gFarmRankingData.horseNames[slotB][2] = gFarmRankingData.swapHorseName[2];
    gFarmRankingData.horseNames[slotB][3] = gFarmRankingData.swapHorseName[3];
    gFarmRankingData.horseNames[slotB][4] = gFarmRankingData.swapHorseName[4];
    gFarmRankingData.horseNames[slotB][5] = gFarmRankingData.swapHorseName[5];

    gFarmRankingData.years[slotB] = gFarmRankingData.years[RANKING_SWAP_SLOT];
    gFarmRankingData.seasons[slotB] = gFarmRankingData.seasons[RANKING_SWAP_SLOT];

    gFarmRankingData.mariaAffection[slotB] = gFarmRankingData.mariaAffection[RANKING_SWAP_SLOT];
    gFarmRankingData.popuriAffection[slotB] = gFarmRankingData.popuriAffection[RANKING_SWAP_SLOT];
    gFarmRankingData.elliAffection[slotB] = gFarmRankingData.elliAffection[RANKING_SWAP_SLOT];
    gFarmRankingData.annAffection[slotB] = gFarmRankingData.annAffection[RANKING_SWAP_SLOT];
    gFarmRankingData.karenAffection[slotB] = gFarmRankingData.karenAffection[RANKING_SWAP_SLOT];
    gFarmRankingData.harrisAffection[slotB] = gFarmRankingData.harrisAffection[RANKING_SWAP_SLOT];
    gFarmRankingData.grayAffection[slotB] = gFarmRankingData.grayAffection[RANKING_SWAP_SLOT];
    gFarmRankingData.jeffAffection[slotB] = gFarmRankingData.jeffAffection[RANKING_SWAP_SLOT];
    gFarmRankingData.cliffAffection[slotB] = gFarmRankingData.cliffAffection[RANKING_SWAP_SLOT];
    gFarmRankingData.kaiAffection[slotB] = gFarmRankingData.kaiAffection[RANKING_SWAP_SLOT];
    gFarmRankingData.wifeAffection[slotB] = gFarmRankingData.wifeAffection[RANKING_SWAP_SLOT];
    gFarmRankingData.babyAffection[slotB] = gFarmRankingData.babyAffection[RANKING_SWAP_SLOT];
    gFarmRankingData.dogAffection[slotB] = gFarmRankingData.dogAffection[RANKING_SWAP_SLOT];
    gFarmRankingData.horseAffection[slotB] = gFarmRankingData.horseAffection[RANKING_SWAP_SLOT];

    gFarmRankingData.farmAnimalAffection[slotB][0] = gFarmRankingData.swapFarmAnimalAffection1[0];
    gFarmRankingData.farmAnimalAffection[slotB][1] = gFarmRankingData.swapFarmAnimalAffection1[1];
    gFarmRankingData.farmAnimalAffection[slotB][2] = gFarmRankingData.swapFarmAnimalAffection1[2];
    gFarmRankingData.farmAnimalAffection[slotB][3] = gFarmRankingData.swapFarmAnimalAffection1[3];
    gFarmRankingData.farmAnimalAffection[slotB][4] = gFarmRankingData.swapFarmAnimalAffection2[0];
    gFarmRankingData.farmAnimalAffection[slotB][5] = gFarmRankingData.swapFarmAnimalAffection2[1];
    gFarmRankingData.farmAnimalAffection[slotB][6] = gFarmRankingData.swapFarmAnimalAffection2[2];
    gFarmRankingData.farmAnimalAffection[slotB][7] = gFarmRankingData.swapFarmAnimalAffection2[3];

    gFarmRankingData.chickenCounts[slotB] = gFarmRankingData.chickenCounts[RANKING_SWAP_SLOT];
    gFarmRankingData.wife[slotB] = gFarmRankingData.wife[RANKING_SWAP_SLOT];

    gFarmRankingData.cropsShipped[slotB] = gFarmRankingData.cropsShipped[RANKING_SWAP_SLOT];
    gFarmRankingData.eggsShipped[slotB] = gFarmRankingData.eggsShipped[RANKING_SWAP_SLOT];
    gFarmRankingData.milkShipped[slotB] = gFarmRankingData.milkShipped[RANKING_SWAP_SLOT];
    gFarmRankingData.fishCaught[slotB] = gFarmRankingData.fishCaught[RANKING_SWAP_SLOT];
    gFarmRankingData.gold[slotB] = gFarmRankingData.gold[RANKING_SWAP_SLOT];

    gFarmRankingData.grassTiles[slotB] = gFarmRankingData.grassTiles[RANKING_SWAP_SLOT];
    gFarmRankingData.maxStamina[slotB] = gFarmRankingData.maxStamina[RANKING_SWAP_SLOT];
    gFarmRankingData.photoCount[slotB] = gFarmRankingData.photoCount[RANKING_SWAP_SLOT];
    gFarmRankingData.recipeCount[slotB] = gFarmRankingData.recipeCount[RANKING_SWAP_SLOT];
    gFarmRankingData.houseExtensions[slotB] = gFarmRankingData.houseExtensions[RANKING_SWAP_SLOT];
    gFarmRankingData.happiness[slotB] = gFarmRankingData.happiness[RANKING_SWAP_SLOT];
    gFarmRankingData.scores[slotB] = gFarmRankingData.scores[RANKING_SWAP_SLOT];
   
}

//INCLUDE_ASM("asm/nonmatchings/game/gameFile", copyFarmRankingSlot);

void copyFarmRankingSlot(u8 destSlot, u8 srcSlot) {

    gFarmRankingData.flags[destSlot] = gFarmRankingData.flags[srcSlot];

    gFarmRankingData.farmNames[destSlot][0] = gFarmRankingData.farmNames[srcSlot][0];
    gFarmRankingData.farmNames[destSlot][1] = gFarmRankingData.farmNames[srcSlot][1];
    gFarmRankingData.farmNames[destSlot][2] = gFarmRankingData.farmNames[srcSlot][2];
    gFarmRankingData.farmNames[destSlot][3] = gFarmRankingData.farmNames[srcSlot][3];
    gFarmRankingData.farmNames[destSlot][4] = gFarmRankingData.farmNames[srcSlot][4];
    gFarmRankingData.farmNames[destSlot][5] = gFarmRankingData.farmNames[srcSlot][5];

    gFarmRankingData.playerNames[destSlot][0] = gFarmRankingData.playerNames[srcSlot][0];
    gFarmRankingData.playerNames[destSlot][1] = gFarmRankingData.playerNames[srcSlot][1];
    gFarmRankingData.playerNames[destSlot][2] = gFarmRankingData.playerNames[srcSlot][2];
    gFarmRankingData.playerNames[destSlot][3] = gFarmRankingData.playerNames[srcSlot][3];
    gFarmRankingData.playerNames[destSlot][4] = gFarmRankingData.playerNames[srcSlot][4];
    gFarmRankingData.playerNames[destSlot][5] = gFarmRankingData.playerNames[srcSlot][5];

    gFarmRankingData.wifeNames[destSlot][0] = gFarmRankingData.wifeNames[srcSlot][0];
    gFarmRankingData.wifeNames[destSlot][1] = gFarmRankingData.wifeNames[srcSlot][1];
    gFarmRankingData.wifeNames[destSlot][2] = gFarmRankingData.wifeNames[srcSlot][2];
    gFarmRankingData.wifeNames[destSlot][3] = gFarmRankingData.wifeNames[srcSlot][3];
    gFarmRankingData.wifeNames[destSlot][4] = gFarmRankingData.wifeNames[srcSlot][4];
    gFarmRankingData.wifeNames[destSlot][5] = gFarmRankingData.wifeNames[srcSlot][5];

    gFarmRankingData.babyNames[destSlot][0] = gFarmRankingData.babyNames[srcSlot][0];
    gFarmRankingData.babyNames[destSlot][1] = gFarmRankingData.babyNames[srcSlot][1];
    gFarmRankingData.babyNames[destSlot][2] = gFarmRankingData.babyNames[srcSlot][2];
    gFarmRankingData.babyNames[destSlot][3] = gFarmRankingData.babyNames[srcSlot][3];
    gFarmRankingData.babyNames[destSlot][4] = gFarmRankingData.babyNames[srcSlot][4];
    gFarmRankingData.babyNames[destSlot][5] = gFarmRankingData.babyNames[srcSlot][5];

    gFarmRankingData.dogNames[destSlot][0] = gFarmRankingData.dogNames[srcSlot][0];
    gFarmRankingData.dogNames[destSlot][1] = gFarmRankingData.dogNames[srcSlot][1];
    gFarmRankingData.dogNames[destSlot][2] = gFarmRankingData.dogNames[srcSlot][2];
    gFarmRankingData.dogNames[destSlot][3] = gFarmRankingData.dogNames[srcSlot][3];
    gFarmRankingData.dogNames[destSlot][4] = gFarmRankingData.dogNames[srcSlot][4];
    gFarmRankingData.dogNames[destSlot][5] = gFarmRankingData.dogNames[srcSlot][5];

    gFarmRankingData.horseNames[destSlot][0] = gFarmRankingData.horseNames[srcSlot][0];
    gFarmRankingData.horseNames[destSlot][1] = gFarmRankingData.horseNames[srcSlot][1];
    gFarmRankingData.horseNames[destSlot][2] = gFarmRankingData.horseNames[srcSlot][2];
    gFarmRankingData.horseNames[destSlot][3] = gFarmRankingData.horseNames[srcSlot][3];
    gFarmRankingData.horseNames[destSlot][4] = gFarmRankingData.horseNames[srcSlot][4];
    gFarmRankingData.horseNames[destSlot][5] = gFarmRankingData.horseNames[srcSlot][5];

    gFarmRankingData.years[destSlot] = gFarmRankingData.years[srcSlot];
    gFarmRankingData.seasons[destSlot] = gFarmRankingData.seasons[srcSlot];
    gFarmRankingData.mariaAffection[destSlot] = gFarmRankingData.mariaAffection[srcSlot];
    gFarmRankingData.popuriAffection[destSlot] = gFarmRankingData.popuriAffection[srcSlot];
    gFarmRankingData.elliAffection[destSlot] = gFarmRankingData.elliAffection[srcSlot];
    gFarmRankingData.annAffection[destSlot] = gFarmRankingData.annAffection[srcSlot];
    gFarmRankingData.karenAffection[destSlot] = gFarmRankingData.karenAffection[srcSlot];
    gFarmRankingData.harrisAffection[destSlot] = gFarmRankingData.harrisAffection[srcSlot];
    gFarmRankingData.grayAffection[destSlot] = gFarmRankingData.grayAffection[srcSlot];
    gFarmRankingData.jeffAffection[destSlot] = gFarmRankingData.jeffAffection[srcSlot];
    gFarmRankingData.cliffAffection[destSlot] = gFarmRankingData.cliffAffection[srcSlot];
    gFarmRankingData.kaiAffection[destSlot] = gFarmRankingData.kaiAffection[srcSlot];
    gFarmRankingData.wifeAffection[destSlot] = gFarmRankingData.wifeAffection[srcSlot];
    gFarmRankingData.babyAffection[destSlot] = gFarmRankingData.babyAffection[srcSlot];
    gFarmRankingData.dogAffection[destSlot] = gFarmRankingData.dogAffection[srcSlot];

    gFarmRankingData.horseAffection[destSlot] = gFarmRankingData.horseAffection[srcSlot];

    gFarmRankingData.farmAnimalAffection[destSlot][0] = gFarmRankingData.farmAnimalAffection[srcSlot][0];
    gFarmRankingData.farmAnimalAffection[destSlot][1] = gFarmRankingData.farmAnimalAffection[srcSlot][1];
    gFarmRankingData.farmAnimalAffection[destSlot][2] = gFarmRankingData.farmAnimalAffection[srcSlot][2];
    gFarmRankingData.farmAnimalAffection[destSlot][3] = gFarmRankingData.farmAnimalAffection[srcSlot][3];
    gFarmRankingData.farmAnimalAffection[destSlot][4] = gFarmRankingData.farmAnimalAffection[srcSlot][4];
    gFarmRankingData.farmAnimalAffection[destSlot][5] = gFarmRankingData.farmAnimalAffection[srcSlot][5];
    gFarmRankingData.farmAnimalAffection[destSlot][6] = gFarmRankingData.farmAnimalAffection[srcSlot][6];
    gFarmRankingData.farmAnimalAffection[destSlot][7] = gFarmRankingData.farmAnimalAffection[srcSlot][7];

    gFarmRankingData.chickenCounts[destSlot] = gFarmRankingData.chickenCounts[srcSlot];

    gFarmRankingData.wife[destSlot] = gFarmRankingData.wife[srcSlot];

    gFarmRankingData.cropsShipped[destSlot] = gFarmRankingData.cropsShipped[srcSlot];
    gFarmRankingData.eggsShipped[destSlot] = gFarmRankingData.eggsShipped[srcSlot];
    gFarmRankingData.milkShipped[destSlot] = gFarmRankingData.milkShipped[srcSlot];
    gFarmRankingData.fishCaught[destSlot] = gFarmRankingData.fishCaught[srcSlot];

    gFarmRankingData.gold[destSlot] = gFarmRankingData.gold[srcSlot];

    gFarmRankingData.grassTiles[destSlot] = gFarmRankingData.grassTiles[srcSlot];

    gFarmRankingData.maxStamina[destSlot] = gFarmRankingData.maxStamina[srcSlot];
    gFarmRankingData.photoCount[destSlot] = gFarmRankingData.photoCount[srcSlot];
    gFarmRankingData.recipeCount[destSlot] = gFarmRankingData.recipeCount[srcSlot];
    gFarmRankingData.houseExtensions[destSlot] = gFarmRankingData.houseExtensions[srcSlot];
    gFarmRankingData.happiness[destSlot] = gFarmRankingData.happiness[srcSlot];

    gFarmRankingData.scores[destSlot] = gFarmRankingData.scores[srcSlot];

    clearFarmRankingSlot(srcSlot);

}