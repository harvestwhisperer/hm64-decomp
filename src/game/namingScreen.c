#include "common.h"

#include "game/namingScreen.h"

#include "ld_symbols.h"

#include "system/audio.h"
#include "system/controller.h"
#include "system/dialogue.h"
#include "system/message.h"
#include "system/globalSprites.h"

#include "game/animals.h"
#include "game/game.h"
#include "game/gameAudio.h"
#include "game/gameStart.h"
#include "game/gameStatus.h"
#include "game/level.h"
#include "game/npc.h"
#include "game/player.h"
#include "game/time.h"
#include "game/transition.h"

#include "mainLoop.h"

#include "buffers/buffers.h"

#include "assetIndices/cutscenes.h"
#include "assetIndices/dialogues.h"
#include "assetIndices/sequences.h"
#include "assetIndices/sfxs.h"
#include "assetIndices/sprites.h"


// FIXME:
// instead of including the header, defining here because loadCutscene(u32) doesn't match in namingScreenCallback
extern void loadCutscene(void);
extern u16 gCutsceneIndex;

// bss
NamingScreenContext namingScreenContext;

// data
// japanese strings
u8 prohibitedNamesJP[13][6] = { 
    { 0x6E, 0x77, 0xE1, 0xFF, 0xFF, 0xFF },
    { 0x96, 0x94, 0x77, 0xFF, 0xFF, 0xFF },
    { 0x53, 0x77, 0x9D, 0xFF, 0xFF, 0xFF },
    { 0x76, 0x7D, 0xFF, 0xFF, 0xFF, 0xFF },
    { 0x55, 0x79, 0x7D, 0xFF, 0xFF, 0xFF },
    { 0x69, 0x77, 0x5C, 0xFF, 0xFF, 0xFF },
    { 0x80, 0x79, 0x51, 0xFF, 0xFF, 0xFF },
    { 0x84, 0x9F, 0x6B, 0xFF, 0xFF, 0xFF },
    { 0x57, 0x77, 0x6B, 0xFF, 0xFF, 0xFF },
    { 0x55, 0x51, 0xFF, 0xFF, 0xFF, 0xFF },
    { 0x58, 0x7D, 0x5F, 0xFF, 0xFF, 0xFF },
    { 0x74, 0x52, 0xFF, 0xFF, 0xFF, 0xFF },
    { 0x71, 0x51, 0xFF, 0xFF, 0xFF, 0xFF }
};

// columns x rows
u8 gridToCharacterMapJP1[15][6] = {
    { 0, 0x5, 0xA, 0xF, 0x14, 0x19 },
    { 0x1, 0x6, 0xB, 0x10, 0x15, 0x1A },
    { 0x2, 0x7, 0xC, 0x11, 0x16, 0x1B },
    { 0x3, 0x8, 0xD, 0x12, 0x17, 0x1C },
    { 0x4, 0x9, 0xE, 0x13, 0x18, 0x1D },
    { 0x1E, 0x23, 0x26, 0x2B, 0x4B, 0x47 },
    { 0x1F, 0xEE, 0x27, 0x2C, 0x4C, 0x48 },
    { 0x20, 0x24, 0x28, 0x2D, 0x4D, 0x49 },
    { 0x21, 0xEE, 0x29, 0xEE, 0x4E, 0x4A },
    { 0x22, 0x25, 0x2A, 0xEE, 0x4F, 0xE1 },
    { 0x2E, 0x33, 0x38, 0x3D, 0x42, 0xEE },
    { 0x2F, 0x34, 0x39, 0x3E, 0x43, 0xEE },
    { 0x30, 0x35, 0x3A, 0x3F, 0x44, 0xEE },
    { 0x31, 0x36, 0x3B, 0x40, 0x45, 0xEE },
    { 0x32, 0x37, 0x3C, 0x41, 0x46, 0xEE },
};

u8 gridToCharacterMapJP2[15][6] = {
    { 0x50, 0x55, 0x5A, 0x5F, 0x64, 0x69 },
    { 0x51, 0x56, 0x5B, 0x60, 0x65, 0x6A },
    { 0x52, 0x57, 0x5C, 0x61, 0x66, 0x6B },
    { 0x53, 0x58, 0x5D, 0x62, 0x67, 0x6C },
    { 0x54, 0x59, 0x5E, 0x63, 0x68, 0x6D },
    { 0x6E, 0x73, 0x76, 0x7B, 0x9C, 0x98 },
    { 0x6F, 0xEE, 0x77, 0x7C, 0x9D, 0x99 },
    { 0x70, 0x74, 0x78, 0x7D, 0x9E, 0x9A },
    { 0x71, 0xEE, 0x79, 0xEE, 0x9F, 0x9B },
    { 0x72, 0x75, 0x7A, 0x97, 0xA0, 0xE1 },
    { 0x7E, 0x83, 0x88, 0x8D, 0x92, 0xEE },
    { 0x7F, 0x84, 0x89, 0x8E, 0x93, 0xEE },
    { 0x80, 0x85, 0x8A, 0x8F, 0x94, 0xEE },
    { 0x81, 0x86, 0x8B, 0x90, 0x95, 0xEE },
    { 0x82, 0x87, 0x8C, 0x91, 0x96, 0xEE },
};

u8 gridToCharacterMapEN[15][6] = {
    { char_A, char_F, char_K,                char_P,      char_U,           char_Z     },
    { char_B, char_G, char_L,                char_Q,      char_V,           char_SPACE },
    { char_C, char_H, char_M,                char_R,      char_W,           char_SPACE },
    { char_D, char_I, char_N,                char_S,      char_X,           char_SPACE },
    { char_E, char_J, char_O,                char_T,      char_Y,           char_SPACE },
    { char_a, char_f, char_k,                char_p,      char_u,           char_z     },
    { char_b, char_g, char_l,                char_q,      char_v,           char_SPACE },
    { char_c, char_h, char_m,                char_r,      char_w,           char_SPACE },
    { char_d, char_i, char_n,                char_s,      char_x,           char_SPACE },
    { char_e, char_j, char_o,                char_t,      char_y,           char_SPACE },
    { char_1, char_6, char_QUESTION_MARK,    char_COMMA,  char_AMPERSAND,   char_SPACE },
    { char_2, char_7, char_EXCLAMATION_MARK, char_DOT,    char_HEART_1,     char_SPACE },
    { char_3, char_8, char_DASH,             char_SLASH,  char_HEART_2,     char_SPACE },
    { char_4, char_9, char_TILDE,            char_STAR_1, char_DROP,        char_SPACE },
    { char_5, char_0, char_PERIOD,           char_STAR_2, char_PAW_PRINT,   char_SPACE },
};

// forward declarations
void loadNameSelectionSprites(void);
bool selectCharacterOrConfirm(void);
void moveCursorLeft(void);
void moveCursorRight(void);
void moveCursorUp(void);
void moveCursorDown(void);
void deactivateNamingScreenSprites(void);
void updateBottomRowUI(void);
void snapCursorToOKButton(void);
void loadSeasonSelectionSprites(void);
void handleSeasonSelectionInput(void);
void moveSeasonCursorHorizontally(void);
void moveSeasonCursorVertically(void);
void handleNamingGridInput(void);
bool checkNameProhibited(void);


static inline int getSpriteIndexFromFlags(u16 flags) {
    int v = (flags & NAMING_SCREEN_NAME_POSITION_MASK) >> NAMING_SCREEN_NAME_POSITION_SHIFT;
    v -= 1;
    return v;
}

static inline void setSpriteIndexOnFlags(s32 index) {
    namingScreenContext.flags &= ~NAMING_SCREEN_NAME_POSITION_MASK;
    namingScreenContext.flags |= (index << NAMING_SCREEN_NAME_POSITION_SHIFT);
}

//INCLUDE_ASM("asm/nonmatchings/game/namingScreen", initializeNamingScreen);

inline void initializeNamingScreen(u8* name, u8 screenType) {

    s32 i = 0;
    
    namingScreenContext.screenType = screenType;
    namingScreenContext.selectedSeason = 0;

    namingScreenContext.name = name;

    for (i = 0; i < NAME_LENGTH; i++) {
        namingScreenContext.name[i] = char_TERMINATOR;
    } 

    loadNameSelectionSprites();

    setMessageBoxViewSpacePosition(MAIN_MESSAGE_BOX_INDEX, 0, -64.0f, 352.0f);
    setMessageBoxInterpolationWithFlags(MAIN_MESSAGE_BOX_INDEX, -4, TEXT_RENDER_MODE_CHARACTER);
    setMessageBoxSpriteIndices(MAIN_MESSAGE_BOX_INDEX, 1, 0, 0);
    
    namingScreenContext.dialogueIndex = screenType;

    stopCurrentAudioSequence(NAMING_SCREEN_THEME);
    setCurrentAudioSequence(NAMING_SCREEN_THEME);
    setAudioSequenceVolume(NAMING_SCREEN_THEME, SEQUENCE_VOLUME);

    setMainLoopCallbackFunctionIndex(NAMING_SCREEN);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/namingScreen", namingScreenCallback);

void namingScreenCallback(void) {

    s32 i;
    s32 screenState = (namingScreenContext.flags & NAMING_SCREEN_SCREEN_STATE_MASK) >> NAMING_SCREEN_SCREEN_STATE_SHIFT;
    s32 selectedSeason;

    if (globalSprites[LANDSCAPE_BACKGROUND].stateFlags & SPRITE_RGBA_IN_PROGRESS) {
        
        if (namingScreenContext.flags & NAMING_SCREEN_GOTO_SEASON_SELECT) {

            deactivateNamingScreenSprites();

            // message box
            deactivateMessageBox(3);

            loadSeasonSelectionSprites();

            namingScreenContext.flags &= ~NAMING_SCREEN_GOTO_SEASON_SELECT;

            return;

        }

        if (namingScreenContext.flags & NAMING_SCREEN_GOTO_SEASON_CONFIRM) {

            selectedSeason = namingScreenContext.selectedSeason;

            deactivateNamingScreenSprites();

            dmaSprite(NAMING_SCREEN_NAME_SIGN, &_namingScreen1TextureSegmentRomStart, &_namingScreen1TextureSegmentRomEnd, &_namingScreen1AssetsIndexSegmentRomStart, &_namingScreen1AssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_CONFIRMATION_SCREEN_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_CONFIRMATION_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_CONFIRMATION_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_CONFIRMATION_SCREEN_TEXTURE_TO_PALETTE_BUFFER, NULL, 0, FALSE);
            dmaSprite(NAMING_SCREEN_BIRTHDAY_SIGN, &_namingScreen1TextureSegmentRomStart, &_namingScreen1TextureSegmentRomEnd, &_namingScreen1AssetsIndexSegmentRomStart, &_namingScreen1AssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_CONFIRMATION_SCREEN_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_CONFIRMATION_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_CONFIRMATION_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_CONFIRMATION_SCREEN_TEXTURE_TO_PALETTE_BUFFER, NULL, 0, FALSE);

            dmaSprite(LANDSCAPE_BACKGROUND, &_namingScreenBackgroundTextureSegmentRomStart, &_namingScreenBackgroundTextureSegmentRomEnd, &_namingScreenBackgroundAssetsIndexSegmentRomStart, &_namingScreenBackgroundAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_BACKGROUND_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_BACKGROUND_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_BACKGROUND_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_BACKGROUND_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
            setBilinearFiltering(LANDSCAPE_BACKGROUND, TRUE);
            setSpriteScale(LANDSCAPE_BACKGROUND, 2.0f, 2.0f, 1.0f);

            startSpriteAnimation(NAMING_SCREEN_NAME_SIGN, 1, 0);
            startSpriteAnimation(NAMING_SCREEN_BIRTHDAY_SIGN, 2, 0);
            startSpriteAnimation(LANDSCAPE_BACKGROUND, 0, 0);

            setSpriteColor(NAMING_SCREEN_NAME_SIGN, 0, 0, 0, 0);
            setSpriteColor(NAMING_SCREEN_BIRTHDAY_SIGN, 0, 0, 0, 0);
            setSpriteColor(LANDSCAPE_BACKGROUND, 0, 0, 0, 0);

            updateSpriteRGBA(NAMING_SCREEN_NAME_SIGN, 255, 255, 255, 255, 8);
            updateSpriteRGBA(NAMING_SCREEN_BIRTHDAY_SIGN, 255, 255, 255, 255, 8);
            updateSpriteRGBA(LANDSCAPE_BACKGROUND, 255, 255, 255, 255, 8);

            namingScreenContext.dialogueIndex = NAMING_SCREEN_DIALOGUE_CONFIRM_NAME_AND_BIRTHDAY;
            namingScreenContext.flags &= ~NAMING_SCREEN_SCREEN_STATE_MASK;
            namingScreenContext.flags |= (NAMING_SCREEN_STATE_SEASON_CONFIRM << NAMING_SCREEN_SCREEN_STATE_SHIFT);

            initializeEmptyMessageBox(3, (u8*)MESSAGE_BOX_3_TEXT_BUFFER);
            setMessageBoxViewSpacePosition(3, 4.0f, 56.0f, 30.0f);
            setMessageBoxLineAndRowSizes(3, 6, 1);
            setMessageBoxSpacing(3, 0, 2);
            setMessageBoxFont(3, 14, 14, (u8*)FONT_TEXTURE_BUFFER, FONT_PALETTE_1_BUFFER);
            setMessageBoxInterpolationWithFlags(3, 1, TEXT_RENDER_MODE_LINE);
            setMessageBoxSpriteIndices(3, MESSAGE_BOX_NO_SPRITE, MESSAGE_BOX_NO_SPRITE, MESSAGE_BOX_NO_SPRITE);
            initializeMessageBox(3, NAMING_SCREEN_TEXT_INDEX, 13, MESSAGE_BOX_MODE_NO_INPUT);
            setMessageBoxRGBA(3, 0, 0, 0, 0);
            setMessageBoxRGBAWithTransition(3, 255, 255, 255, 255, 8);
            
            initializeEmptyMessageBox(4, (u8*)MESSAGE_BOX_4_TEXT_BUFFER);
            setMessageBoxViewSpacePosition(4, 4.0f, -10.0f, 30.0f);
            setMessageBoxLineAndRowSizes(4, 6, 1);
            setMessageBoxSpacing(4, 0, 2);
            setMessageBoxFont(4, 14, 14, (u8*)FONT_TEXTURE_BUFFER, FONT_PALETTE_1_BUFFER);
            setMessageBoxInterpolationWithFlags(4, 1, TEXT_RENDER_MODE_LINE);
            setMessageBoxSpriteIndices(4, MESSAGE_BOX_NO_SPRITE, MESSAGE_BOX_NO_SPRITE, MESSAGE_BOX_NO_SPRITE);
            initializeMessageBox(4, NAMING_SCREEN_TEXT_INDEX, selectedSeason + 14, MESSAGE_BOX_MODE_NO_INPUT);
            setMessageBoxRGBA(4, 0, 0, 0, 0);
            setMessageBoxRGBAWithTransition(4, 255, 255, 255, 255, 8);
            
            namingScreenContext.flags &= ~NAMING_SCREEN_GOTO_SEASON_CONFIRM;

            return;

        }

        if (namingScreenContext.flags & NAMING_SCREEN_RETURN_TO_NAMING) {

            deactivateNamingScreenSprites();
            deactivateMessageBox(3);
            deactivateMessageBox(4);
            loadNameSelectionSprites();

            namingScreenContext.dialogueIndex = NAMING_SCREEN_DIALOGUE_REENTER_NAME;
            namingScreenContext.flags &= ~NAMING_SCREEN_RETURN_TO_NAMING;

            return;

        }

         if (namingScreenContext.flags & NAMING_SCREEN_CONFIRM_AND_EXIT) {

            setGameVariableString(0, gPlayer.name, NAME_LENGTH);
            
            deactivateNamingScreenSprites();
            deactivateMessageBox(3);
            deactivateMessageBox(4);
            setMessageBoxSpriteIndices(MAIN_MESSAGE_BOX_INDEX, 0, 0, 0);
            setMessageBoxViewSpacePosition(MAIN_MESSAGE_BOX_INDEX, 24.0f, -64.0f, 352.0f);

             switch (namingScreenContext.screenType) {

                 case NAMING_SCREEN_TYPE_PLAYER:
                    initializeNamingScreen(gFarmName, NAMING_SCREEN_TYPE_FARM);
                    return;

                 case NAMING_SCREEN_TYPE_FARM:
                    initializeNamingScreen(dogInfo.name, NAMING_SCREEN_TYPE_DOG);
                    return;

                 case NAMING_SCREEN_TYPE_DOG:
                    startGame();
                    return;

                 case NAMING_SCREEN_TYPE_HORSE:
                    setLevelAudio(gBaseMapIndex, gSeason, gHour);
                    gCutsceneIndex = CUTSCENE_RANCH_HORSE_NAMING_FOLLOWUP;
                    loadCutscene();
                    exitOverlayScreen();
                    setLevelLighting(8, MAIN_GAME);

                    return;

                 case NAMING_SCREEN_TYPE_BABY:

                    setLevelAudio(gBaseMapIndex, gSeason, gHour);

                    switch (gWife) {
                        case MARIA:
                            gCutsceneIndex = CUTSCENE_HOUSE_MARIA_AFTER_BABY_NAMING;
                            clearSpecialDialogueBit(MARIA_PREGNANT_DIALOGUE);
                            break;
                        case POPURI:
                            gCutsceneIndex = CUTSCENE_HOUSE_POPURI_AFTER_BABY_NAMING;
                            clearSpecialDialogueBit(POPURI_PREGNANT_DIALOGUE);
                            break;
                        case ELLI:
                            gCutsceneIndex = CUTSCENE_HOUSE_ELLI_AFTER_BABY_NAMING;
                            clearSpecialDialogueBit(ELLI_PREGNANT_DIALOGUE);
                            break;
                        case ANN:
                            gCutsceneIndex = CUTSCENE_HOUSE_ANN_AFTER_BABY_NAMING;
                            clearSpecialDialogueBit(ANN_PREGNANT_DIALOGUE);
                            break;
                        case KAREN:
                            gCutsceneIndex = CUTSCENE_HOUSE_KAREN_AFTER_BABY_NAMING;
                            clearSpecialDialogueBit(KAREN_PREGNANT_DIALOGUE);
                            break;
                        }

                        loadCutscene();

                        exitOverlayScreen();
                        setLevelLighting(8, MAIN_GAME);

                    return;

                 case NAMING_SCREEN_TYPE_COW:
                 case NAMING_SCREEN_TYPE_SHEEP:
                 case NAMING_SCREEN_TYPE_CHICKEN:
                    setLevelAudio(gBaseMapIndex, gSeason, gHour);
                    exitOverlayScreen();
                    setLevelLighting(8, MAIN_GAME);
                    return;

             }

        } else {

            if (namingScreenContext.flags & NAMING_SCREEN_AUDIO_FADE_TRANSITION) {
                namingScreenContext.flags &= ~NAMING_SCREEN_AUDIO_FADE_TRANSITION;
                namingScreenContext.flags |= NAMING_SCREEN_CONFIRM_AND_EXIT;
                return;
            }
    
            if (namingScreenContext.dialogueIndex != 0xFFFF) {
                initializeDialogueSession(0, DIALOGUE_NAMING_SCREEN, namingScreenContext.dialogueIndex, 0);
                namingScreenContext.dialogueIndex = 0xFFFF;
                return;
            }
                 
            if (dialogues[0].sessionManager.flags & DIALOGUE_COMPLETED) {
                
                    switch (screenState) {

                        case NAMING_SCREEN_STATE_NAMING_GRID:
                            handleNamingGridInput();
                            return;

                        case NAMING_SCREEN_STATE_SEASON_SELECT:
                            handleSeasonSelectionInput();
                            return;

                        case NAMING_SCREEN_STATE_SEASON_CONFIRM:

                            if (dialogues[0].sessionManager.selectedMenuRow == 0) {

                                namingScreenContext.flags |= NAMING_SCREEN_CONFIRM_AND_EXIT;
                                
                                setMessageBoxRGBAWithTransition(3, 0, 0, 0, 0, 8);
                                setMessageBoxRGBAWithTransition(4, 0, 0, 0, 0, 8);
                                updateSpriteRGBA(NAMING_SCREEN_NAME_SIGN, 0, 0, 0, 0, 8);
                                updateSpriteRGBA(NAMING_SCREEN_BIRTHDAY_SIGN, 0, 0, 0, 0, 8);
                                updateSpriteRGBA(LANDSCAPE_BACKGROUND, 0, 0, 0, 0, 8);
                                
                                gPlayerBirthdaySeason = namingScreenContext.selectedSeason + 1;

                                return;
                                
                            }
    
                            namingScreenContext.flags |= NAMING_SCREEN_RETURN_TO_NAMING;

                            setMessageBoxRGBAWithTransition(3, 0, 0, 0, 0, 8);
                            setMessageBoxRGBAWithTransition(4, 0, 0, 0, 0, 8);
                            updateSpriteRGBA(NAMING_SCREEN_NAME_SIGN, 0, 0, 0, 0, 8);
                            updateSpriteRGBA(NAMING_SCREEN_BIRTHDAY_SIGN, 0, 0, 0, 0, 8);
                            updateSpriteRGBA(LANDSCAPE_BACKGROUND, 0, 0, 0, 0, 8);

                            return;

                        case NAMING_SCREEN_STATE_ANIMAL_CONFIRM:

                            if (dialogues[0].sessionManager.selectedMenuRow == 0) {

                                namingScreenContext.flags |= NAMING_SCREEN_CONFIRM_AND_EXIT;

                                setMessageBoxRGBAWithTransition(3, 0, 0, 0, 0, 8);
                                
                                updateSpriteRGBA(NAMING_SCREEN_CURSOR_HAND, 0, 0, 0, 0, 8);
                                updateSpriteRGBA(NAMING_SCREEN_CHARACTER_GRID, 0, 0, 0, 0, 8);
                                updateSpriteRGBA(NAMING_SCREEN_CURSOR_HIGHLIGHT, 0, 0, 0, 0, 8);
                                updateSpriteRGBA(NAMING_SCREEN_WINDOW, 0, 0, 0, 0, 8);
                                updateSpriteRGBA(LANDSCAPE_BACKGROUND, 0, 0, 0, 0, 8);
                                updateSpriteRGBA(131, 0, 0, 0, 0, 8);
                                updateSpriteRGBA(132, 0, 0, 0, 0, 8);
                                updateSpriteRGBA(133, 0, 0, 0, 0, 8);
                                updateSpriteRGBA(134, 0, 0, 0, 0, 8);
                                updateSpriteRGBA(135, 0, 0, 0, 0, 8);
                                updateSpriteRGBA(136, 0, 0, 0, 0, 8);
                                updateSpriteRGBA(137, 0, 0, 0, 0, 8);
                                updateSpriteRGBA(138, 0, 0, 0, 0, 8);
                                updateSpriteRGBA(139, 0, 0, 0, 0, 8);
                                updateSpriteRGBA(140, 0, 0, 0, 0, 8);
                                updateSpriteRGBA(141, 0, 0, 0, 0, 8);
                                updateSpriteRGBA(142, 0, 0, 0, 0, 8);
                                updateSpriteRGBA(NAMING_SCREEN_OK_BUTTON, 0, 0, 0, 0, 8);
    
                                if (namingScreenContext.screenType != NAMING_SCREEN_TYPE_FARM) {

                                    stopAudioSequenceWithDefaultFadeOut(NAMING_SCREEN_THEME);

                                    namingScreenContext.flags &= ~NAMING_SCREEN_CONFIRM_AND_EXIT;
                                    namingScreenContext.flags |= NAMING_SCREEN_AUDIO_FADE_TRANSITION;

                                }

                            } else {
                                namingScreenContext.flags &= ~NAMING_SCREEN_SCREEN_STATE_MASK;
                                setSpritePaletteIndex(NAMING_SCREEN_OK_BUTTON, OK_BUTTON_PALETTE_HIGHLIGHTED);
                            }
                            
                        return;
    
                    default:
                        return;

                }

            }
        }


    }

}

//INCLUDE_ASM("asm/nonmatchings/game/namingScreen", loadNameSelectionSprites);

void loadNameSelectionSprites(void) {

    s32 i = 0;

    dmaSprite(NAMING_SCREEN_CURSOR_HAND, &_dialogueButtonIconsTextureSegmentRomStart, &_dialogueButtonIconsTextureSegmentRomEnd, &_dialogueButtonIconsAssetsIndexSegmentRomStart, &_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u8*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    
    dmaSprite(NAMING_SCREEN_CHARACTER_GRID, &_namingScreen2TextureSegmentRomStart, &_namingScreen2TextureSegmentRomEnd, &_namingScreen2AssetsIndexSegmentRomStart, &_namingScreen2AssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    dmaSprite(NAMING_SCREEN_CURSOR_HIGHLIGHT, &_namingScreen2TextureSegmentRomStart, &_namingScreen2TextureSegmentRomEnd, &_namingScreen2AssetsIndexSegmentRomStart, &_namingScreen2AssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    dmaSprite(131, &_namingScreen2TextureSegmentRomStart, &_namingScreen2TextureSegmentRomEnd, &_namingScreen2AssetsIndexSegmentRomStart, &_namingScreen2AssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    dmaSprite(132, &_namingScreen2TextureSegmentRomStart, &_namingScreen2TextureSegmentRomEnd, &_namingScreen2AssetsIndexSegmentRomStart, &_namingScreen2AssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    dmaSprite(133, &_namingScreen2TextureSegmentRomStart, &_namingScreen2TextureSegmentRomEnd, &_namingScreen2AssetsIndexSegmentRomStart, &_namingScreen2AssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    dmaSprite(134, &_namingScreen2TextureSegmentRomStart, &_namingScreen2TextureSegmentRomEnd, &_namingScreen2AssetsIndexSegmentRomStart, &_namingScreen2AssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    dmaSprite(135, &_namingScreen2TextureSegmentRomStart, &_namingScreen2TextureSegmentRomEnd, &_namingScreen2AssetsIndexSegmentRomStart, &_namingScreen2AssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    dmaSprite(136, &_namingScreen2TextureSegmentRomStart, &_namingScreen2TextureSegmentRomEnd, &_namingScreen2AssetsIndexSegmentRomStart, &_namingScreen2AssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    dmaSprite(138, &_namingScreen2TextureSegmentRomStart, &_namingScreen2TextureSegmentRomEnd, &_namingScreen2AssetsIndexSegmentRomStart, &_namingScreen2AssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    dmaSprite(139, &_namingScreen2TextureSegmentRomStart, &_namingScreen2TextureSegmentRomEnd, &_namingScreen2AssetsIndexSegmentRomStart, &_namingScreen2AssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    dmaSprite(140, &_namingScreen2TextureSegmentRomStart, &_namingScreen2TextureSegmentRomEnd, &_namingScreen2AssetsIndexSegmentRomStart, &_namingScreen2AssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    dmaSprite(141, &_namingScreen2TextureSegmentRomStart, &_namingScreen2TextureSegmentRomEnd, &_namingScreen2AssetsIndexSegmentRomStart, &_namingScreen2AssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    dmaSprite(142, &_namingScreen2TextureSegmentRomStart, &_namingScreen2TextureSegmentRomEnd, &_namingScreen2AssetsIndexSegmentRomStart, &_namingScreen2AssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    dmaSprite(NAMING_SCREEN_WINDOW, &_namingScreen2TextureSegmentRomStart, &_namingScreen2TextureSegmentRomEnd, &_namingScreen2AssetsIndexSegmentRomStart, &_namingScreen2AssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    
    dmaSprite(LANDSCAPE_BACKGROUND, &_namingScreenBackgroundTextureSegmentRomStart, &_namingScreenBackgroundTextureSegmentRomEnd, &_namingScreenBackgroundAssetsIndexSegmentRomStart, &_namingScreenBackgroundAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_BACKGROUND_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_BACKGROUND_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_BACKGROUND_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_BACKGROUND_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    
    dmaSprite(NAMING_SCREEN_OK_BUTTON, &_dialogueButtonIconsTextureSegmentRomStart, &_dialogueButtonIconsTextureSegmentRomEnd, &_dialogueButtonIconsAssetsIndexSegmentRomStart, &_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)DIALOGUE_ICON_TEXTURE_BUFFER, NULL, (u8*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    
    setBilinearFiltering(NAMING_SCREEN_WINDOW, TRUE);
    setBilinearFiltering(LANDSCAPE_BACKGROUND, TRUE);

    setSpriteScale(LANDSCAPE_BACKGROUND, 2.0f, 2.0f, 1.0f);
    
    setSpriteViewSpacePosition(NAMING_SCREEN_CURSOR_HAND, 0.0f, 0.0f, -1.0f);
    setSpriteViewSpacePosition(NAMING_SCREEN_CHARACTER_GRID, 0.0f, -1.0f, 10.0f);
    setSpriteViewSpacePosition(NAMING_SCREEN_CURSOR_HIGHLIGHT, 0.0f, 0.0f, -2.0f);
    setSpriteViewSpacePosition(NAMING_SCREEN_WINDOW, 0.0f, 0.0f, 1.0f);
    setSpriteViewSpacePosition(131, 8.0f, 72.0f, 20.0f);
    setSpriteViewSpacePosition(132, 24.0f, 72.0f, 20.0f);
    setSpriteViewSpacePosition(133, 40.0f, 72.0f, 20.0f);
    setSpriteViewSpacePosition(134, 56.0f, 72.0f, 20.0f);
    setSpriteViewSpacePosition(135, 72.0f, 72.0f, 20.0f);
    setSpriteViewSpacePosition(136, 88.0f, 72.0f, 20.0f);
    setSpriteViewSpacePosition(138, 24.0f, 68.0f, 20.0f);
    setSpriteViewSpacePosition(139, 40.0f, 68.0f, 20.0f);
    setSpriteViewSpacePosition(140, 56.0f, 68.0f, 20.0f);
    setSpriteViewSpacePosition(141, 72.0f, 68.0f, 20.0f);
    setSpriteViewSpacePosition(142, 88.0f, 68.0f, 20.0f);
    setSpriteViewSpacePosition(NAMING_SCREEN_OK_BUTTON, 0.0f, 0.0f, 20.0f);
    
    startSpriteAnimation(NAMING_SCREEN_CURSOR_HAND, 3, 0);
#ifdef _JP
    startSpriteAnimation(NAMING_SCREEN_CHARACTER_GRID, 1, 0);
#else
    startSpriteAnimation(NAMING_SCREEN_CHARACTER_GRID, 1, 2);
#endif
    startSpriteAnimation(NAMING_SCREEN_CURSOR_HIGHLIGHT, 2, 0);
    startSpriteAnimation(NAMING_SCREEN_WINDOW, 0, 0);
    startSpriteAnimation(LANDSCAPE_BACKGROUND, 0, 0);
    startSpriteAnimation(131, 2, 0);
    startSpriteAnimation(132, 2, 0);
    startSpriteAnimation(133, 2, 0);
    startSpriteAnimation(134, 2, 0);
    startSpriteAnimation(135, 2, 0);
    startSpriteAnimation(136, 2, 0);
    startSpriteAnimation(138, 2, 1);
    startSpriteAnimation(139, 2, 1);
    startSpriteAnimation(140, 2, 1);
    startSpriteAnimation(141, 2, 1);
    startSpriteAnimation(142, 2, 1);
    startSpriteAnimation(NAMING_SCREEN_OK_BUTTON, 2, 0);
    setSpritePaletteIndex(NAMING_SCREEN_OK_BUTTON, OK_BUTTON_PALETTE_IDLE);
    
    setSpriteColor(NAMING_SCREEN_CURSOR_HAND, 0, 0, 0, 0);
    setSpriteColor(NAMING_SCREEN_CHARACTER_GRID, 0, 0, 0, 0);
    setSpriteColor(NAMING_SCREEN_CURSOR_HIGHLIGHT, 0, 0, 0, 0);
    setSpriteColor(NAMING_SCREEN_WINDOW, 0, 0, 0, 0);
    setSpriteColor(LANDSCAPE_BACKGROUND, 0, 0, 0, 0);
    setSpriteColor(131, 0, 0, 0, 0);
    setSpriteColor(132, 0, 0, 0, 0);
    setSpriteColor(133, 0, 0, 0, 0);
    setSpriteColor(134, 0, 0, 0, 0);
    setSpriteColor(135, 0, 0, 0, 0);
    setSpriteColor(136, 0, 0, 0, 0);
    setSpriteColor(137, 0, 0, 0, 0);
    setSpriteColor(138, 0, 0, 0, 0);
    setSpriteColor(139, 0, 0, 0, 0);
    setSpriteColor(140, 0, 0, 0, 0);
    setSpriteColor(141, 0, 0, 0, 0);
    setSpriteColor(142, 0, 0, 0, 0);
    setSpriteColor(NAMING_SCREEN_OK_BUTTON, 0, 0, 0, 0);
    
    updateSpriteRGBA(NAMING_SCREEN_CURSOR_HAND, 255, 255, 255, 255, 8);
    updateSpriteRGBA(NAMING_SCREEN_CHARACTER_GRID, 255, 255, 255, 255, 8);
    updateSpriteRGBA(NAMING_SCREEN_CURSOR_HIGHLIGHT, 255, 255, 255, 255, 8);
    updateSpriteRGBA(NAMING_SCREEN_WINDOW, 255, 255, 255, 255, 8);
    updateSpriteRGBA(LANDSCAPE_BACKGROUND, 255, 255, 255, 255, 8);
    updateSpriteRGBA(131, 255, 255, 255, 255, 8);
    updateSpriteRGBA(132, 255, 255, 255, 255, 8);
    updateSpriteRGBA(133, 255, 255, 255, 255, 8);
    updateSpriteRGBA(134, 255, 255, 255, 255, 8);
    updateSpriteRGBA(135, 255, 255, 255, 255, 8);
    updateSpriteRGBA(136, 255, 255, 255, 255, 8);
    updateSpriteRGBA(137, 255, 255, 255, 255, 8);
    updateSpriteRGBA(138, 255, 255, 255, 255, 8);
    updateSpriteRGBA(139, 255, 255, 255, 255, 8);
    updateSpriteRGBA(140, 255, 255, 255, 255, 8);
    updateSpriteRGBA(141, 255, 255, 255, 255, 8);
    updateSpriteRGBA(142, 255, 255, 255, 255, 8);
    updateSpriteRGBA(NAMING_SCREEN_OK_BUTTON, 255, 255, 255, 255, 8);

    namingScreenContext.gridY = 0;
    namingScreenContext.gridX = 0;
    namingScreenContext.unk_1C = 0;
#ifdef _JP
    namingScreenContext.flags = 0;
#else
    namingScreenContext.flags = NAMING_SCREEN_CHARSET_ENGLISH;
#endif

    namingScreenContext.cursor.x = -126.0f;
    namingScreenContext.cursor.y = 16.0f;
    namingScreenContext.shadow.x = -116.0f;
    namingScreenContext.shadow.y = 26.0f;

    for (i = 0; i < NAME_LENGTH; i++) {
        
        if (namingScreenContext.name[i] != char_TERMINATOR) {
            
            setSpriteColor(NAMING_SCREEN_SPRITES_BASE + i, 255, 255, 255, 255);
            resetAnimationState(NAMING_SCREEN_SPRITES_BASE + i);

            if (i != 5) {
               
                setSpriteColor(138 + i, 255, 255, 255, 255);
                resetAnimationState(138 + i);
                
            } 

            
        } else {
            break;
        }
    } 
      
    namingScreenContext.flags |= i << NAMING_SCREEN_NAME_POSITION_SHIFT;
    
    setGameVariableString(0, namingScreenContext.name, NAME_LENGTH);
    
    initializeEmptyMessageBox(3, (void*)MESSAGE_BOX_3_TEXT_BUFFER);
    setMessageBoxViewSpacePosition(3, 48.0f, 72.0f, 30.0f);
    
    setMessageBoxLineAndRowSizes(3, 6, 1);
    setMessageBoxSpacing(3, 2, 2);
    setMessageBoxFont(3, 14, 14, (u8*)FONT_TEXTURE_BUFFER, FONT_PALETTE_1_BUFFER);
    setMessageBoxInterpolationWithFlags(3, 1, TEXT_RENDER_MODE_LINE);
    setMessageBoxSpriteIndices(3, MESSAGE_BOX_NO_SPRITE, MESSAGE_BOX_NO_SPRITE, MESSAGE_BOX_NO_SPRITE);
    initializeMessageBox(3, NAMING_SCREEN_TEXT_INDEX, 13, MESSAGE_BOX_MODE_NO_INPUT);
    setMessageBoxRGBA(3, 0, 0, 0, 0);
    setMessageBoxRGBAWithTransition(3, 255, 255, 255, 255, 8);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/namingScreen", selectCharacterOrConfirm);

bool selectCharacterOrConfirm(void) {

    bool result = FALSE; 

    s32 charsetFlags;
    s32 previousCharsetFlags;
    s32 nextCharsetFlags;
    
    s32 characterPosition;
    u32 spriteIndex;
    u32 spriteIndex2;
    
    u8 character;
    s32 previousCharset, nextCharset;
    u32 namePosition;

    if (namingScreenContext.gridX >= 10 && namingScreenContext.gridY == 5) {

        charsetFlags = namingScreenContext.flags & NAMING_SCREEN_CHARSET_MASK;

        // navigate to other charset (japanese version)
        if (namingScreenContext.gridX == 10) {
            
            resetAnimationState(NAMING_SCREEN_CHARACTER_GRID);
            
            switch (charsetFlags) {
                case NAMING_SCREEN_CHARSET_HIRAGANA:
                    previousCharset = NAMING_SCREEN_CHARSET_ENGLISH;
                    previousCharsetFlags = NAMING_SCREEN_CHARSET_ENGLISH;
                    break;
                case NAMING_SCREEN_CHARSET_KATAKANA:
                    previousCharset = NAMING_SCREEN_CHARSET_HIRAGANA;
                    previousCharsetFlags = NAMING_SCREEN_CHARSET_HIRAGANA;
                    break;
                case NAMING_SCREEN_CHARSET_ENGLISH:
                    previousCharset = NAMING_SCREEN_CHARSET_KATAKANA;
                    previousCharsetFlags = NAMING_SCREEN_CHARSET_KATAKANA;
                    break;
            }    

            startSpriteAnimation(NAMING_SCREEN_CHARACTER_GRID, 1, previousCharset);
            charsetFlags = previousCharsetFlags;
        
        // navigate to other charset (japanese version)
        } else if (namingScreenContext.gridX == 11) {
            
            resetAnimationState(NAMING_SCREEN_CHARACTER_GRID);
                
            switch (charsetFlags) {
                case NAMING_SCREEN_CHARSET_HIRAGANA:
                    nextCharset = NAMING_SCREEN_CHARSET_KATAKANA;
                    nextCharsetFlags = NAMING_SCREEN_CHARSET_KATAKANA;
                    break;
                case NAMING_SCREEN_CHARSET_KATAKANA:
                    nextCharset = NAMING_SCREEN_CHARSET_ENGLISH;
                    nextCharsetFlags = NAMING_SCREEN_CHARSET_ENGLISH;
                    break;
                case NAMING_SCREEN_CHARSET_ENGLISH:
                    nextCharset = NAMING_SCREEN_CHARSET_HIRAGANA;
                    nextCharsetFlags = NAMING_SCREEN_CHARSET_HIRAGANA;
                    break;
            }    

            startSpriteAnimation(NAMING_SCREEN_CHARACTER_GRID, 1, nextCharset);
            charsetFlags = nextCharsetFlags;
                
        // ok button
        } else if (namingScreenContext.gridX == 12) {

            // get current character index
            namePosition = (namingScreenContext.flags & NAMING_SCREEN_NAME_POSITION_MASK) >> NAMING_SCREEN_NAME_POSITION_SHIFT;
                        
            resetAnimationState(NAMING_SCREEN_OK_BUTTON);
            startSpriteAnimation(NAMING_SCREEN_OK_BUTTON, 2, 2);
            setSpritePaletteIndex(NAMING_SCREEN_OK_BUTTON, OK_BUTTON_PALETTE_PRESSED);
            
            if (namePosition == 0) {

                initializeDialogueSession(0, DIALOGUE_NAMING_SCREEN, NAMING_SCREEN_DIALOGUE_EMPTY_NAME, 0);
                namingScreenContext.flags |= NAMING_SCREEN_EMPTY_NAME_ERROR;

#ifdef _JP
            } else if (!checkNameProhibited()) {
                initializeDialogueSession(0, DIALOGUE_NAMING_SCREEN, NAMING_SCREEN_DIALOGUE_PROHIBITED_NAME, 0);
                namingScreenContext.flags |= NAMING_SCREEN_EMPTY_NAME_ERROR;
                return FALSE;
#endif

            } else if (namingScreenContext.screenType == NAMING_SCREEN_TYPE_PLAYER) {
            
                setMessageBoxRGBAWithTransition(3, 0, 0, 0, 0, 8);
                updateSpriteRGBA(NAMING_SCREEN_CURSOR_HAND, 0, 0, 0, 0, 8);
                updateSpriteRGBA(NAMING_SCREEN_CHARACTER_GRID, 0, 0, 0, 0, 8);
                updateSpriteRGBA(NAMING_SCREEN_CURSOR_HIGHLIGHT, 0, 0, 0, 0, 8);
                updateSpriteRGBA(NAMING_SCREEN_WINDOW, 0, 0, 0, 0, 8);
                updateSpriteRGBA(LANDSCAPE_BACKGROUND, 0, 0, 0, 0, 8);
                updateSpriteRGBA(131, 0, 0, 0, 0, 8);
                updateSpriteRGBA(132, 0, 0, 0, 0, 8);
                updateSpriteRGBA(133, 0, 0, 0, 0, 8);
                updateSpriteRGBA(134, 0, 0, 0, 0, 8);
                updateSpriteRGBA(135, 0, 0, 0, 0, 8);
                updateSpriteRGBA(136, 0, 0, 0, 0, 8);
                updateSpriteRGBA(137, 0, 0, 0, 0, 8);
                updateSpriteRGBA(138, 0, 0, 0, 0, 8);
                updateSpriteRGBA(139, 0, 0, 0, 0, 8);
                updateSpriteRGBA(140, 0, 0, 0, 0, 8);
                updateSpriteRGBA(141, 0, 0, 0, 0, 8);
                updateSpriteRGBA(142, 0, 0, 0, 0, 8);
                updateSpriteRGBA(NAMING_SCREEN_OK_BUTTON, 0, 0, 0, 0, 8);
                
                namingScreenContext.flags |= NAMING_SCREEN_GOTO_SEASON_SELECT;
                result = TRUE;

            } else {

                namingScreenContext.flags |= (NAMING_SCREEN_STATE_ANIMAL_CONFIRM << NAMING_SCREEN_SCREEN_STATE_SHIFT);
                initializeDialogueSession(0, DIALOGUE_NAMING_SCREEN, NAMING_SCREEN_DIALOGUE_CONFIRM_NAME, 0);
            
            }

        }

        namingScreenContext.flags &= ~NAMING_SCREEN_CHARSET_MASK;
        namingScreenContext.flags |= (charsetFlags & NAMING_SCREEN_CHARSET_MASK);

    } else {

        characterPosition = ((namingScreenContext.flags & NAMING_SCREEN_NAME_POSITION_MASK) >> NAMING_SCREEN_NAME_POSITION_SHIFT);
        
        spriteIndex = NAMING_SCREEN_SPRITES_BASE + characterPosition;
        spriteIndex2 = 137 + characterPosition;
        
        switch (namingScreenContext.flags & NAMING_SCREEN_CHARSET_MASK) {

            case NAMING_SCREEN_CHARSET_HIRAGANA:
                character = gridToCharacterMapJP1[namingScreenContext.gridX][namingScreenContext.gridY];
                break;

            case NAMING_SCREEN_CHARSET_KATAKANA:
                character = gridToCharacterMapJP2[namingScreenContext.gridX][namingScreenContext.gridY];
                break;

            case NAMING_SCREEN_CHARSET_ENGLISH:
                character = gridToCharacterMapEN[namingScreenContext.gridX][namingScreenContext.gridY];
                break;

        }

        if (characterPosition == NAME_LENGTH) {
            namingScreenContext.name[5] = character;
        } else {
            namingScreenContext.name[characterPosition] = character;
        }

        characterPosition++;
        
        if (characterPosition < 7) {

            namingScreenContext.flags &= ~NAMING_SCREEN_NAME_POSITION_MASK;
            namingScreenContext.flags |= (characterPosition << NAMING_SCREEN_NAME_POSITION_SHIFT);
            
            resetAnimationState(spriteIndex);
            
            if (characterPosition != NAME_LENGTH) {
                resetAnimationState(spriteIndex2 + 1);
            }
            
        } else {
            return;
        }
        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/namingScreen", moveCursorLeft);

void moveCursorLeft(void) {

    namingScreenContext.cursor.x -= 16.0f;
    namingScreenContext.shadow.x -= 16.0f;

    if (namingScreenContext.gridX != 0) {
        if (!(namingScreenContext.gridX % 5)) {
            namingScreenContext.cursor.x -= 3.0f;
            namingScreenContext.shadow.x -= 3.0f;
        }
    } 

    namingScreenContext.gridX -= 1;
    
    if ((namingScreenContext.gridX << 24) < 0) {

        namingScreenContext.gridX = 14;
        namingScreenContext.cursor.x = 104.0f;
        namingScreenContext.shadow.x = 114.0f;
        
    }
    
    updateBottomRowUI();

}

//INCLUDE_ASM("asm/nonmatchings/game/namingScreen", moveCursorRight);

void moveCursorRight(void) {
        
    namingScreenContext.cursor.x += 16.0f;
    namingScreenContext.shadow.x += 16.0f;

    namingScreenContext.gridX++;

    if (namingScreenContext.gridX >= 15) {
        namingScreenContext.gridX = 0;
    }

    if (namingScreenContext.gridX != 0) {
        
        if ((namingScreenContext.gridX % 5) == 0) {
            namingScreenContext.cursor.x += 3.0f;
            namingScreenContext.shadow.x += 3.0f;
        }

    }

    if (namingScreenContext.gridX == 0) {
        namingScreenContext.cursor.x = -126.0f;
        namingScreenContext.shadow.x = -116.0f;
    }

    updateBottomRowUI();

}

//INCLUDE_ASM("asm/nonmatchings/game/namingScreen", moveCursorUp);

#ifdef _JP

void moveCursorUp(void) {

    f32 x;

    namingScreenContext.cursor.y += 16.0f;
    namingScreenContext.shadow.y += 16.0f;

    namingScreenContext.gridY--;

    if ((namingScreenContext.gridY << 24) < 0) {

        namingScreenContext.gridY = 5;
        namingScreenContext.cursor.y = -64.0f;
        namingScreenContext.shadow.y = -54.0f;

        snapCursorToOKButton();

    }

    if (namingScreenContext.gridX >= 10 && namingScreenContext.gridY == 4) {

        if (namingScreenContext.gridX == 11) {
            namingScreenContext.gridX = 12;
        } else if (namingScreenContext.gridX != 12 || namingScreenContext.savedGridX >= 13) {
            namingScreenContext.gridX = namingScreenContext.savedGridX;
        } else {
            namingScreenContext.gridX = 13;
        }

        x = namingScreenContext.gridX * 16.0f;

        namingScreenContext.cursor.y = -48.0f;
        namingScreenContext.shadow.y = -38.0f;
        namingScreenContext.cursor.x = x + -126.0f + 6.0f;
        namingScreenContext.shadow.x = x + -116.0f + 6.0f;

        resetAnimationState(NAMING_SCREEN_CURSOR_HIGHLIGHT);
        startSpriteAnimation(NAMING_SCREEN_CURSOR_HIGHLIGHT, 2, 0);

        resetAnimationState(NAMING_SCREEN_OK_BUTTON);
        startSpriteAnimation(NAMING_SCREEN_OK_BUTTON, 2, 0);

        setSpritePaletteIndex(NAMING_SCREEN_OK_BUTTON, OK_BUTTON_PALETTE_IDLE);

    }

}
#else
void moveCursorUp(void) {

    namingScreenContext.cursor.y += 16.0f;
    namingScreenContext.shadow.y += 16.0f;
    
    namingScreenContext.gridY -= 1;
    
    if ((namingScreenContext.gridY << 24) < 0) {
        
        namingScreenContext.gridY = 5;

        namingScreenContext.cursor.y = -64.0f;
        namingScreenContext.shadow.y = -54.0f;

        snapCursorToOKButton();

    }

    if (namingScreenContext.gridX >= 10 && namingScreenContext.gridY == 4) {

        namingScreenContext.gridX = namingScreenContext.savedGridX;

        namingScreenContext.cursor.y = -48.0f;
        namingScreenContext.shadow.y = -38.0f;

        namingScreenContext.cursor.x = (namingScreenContext.savedGridX * 16.0f) + -126.0f + 6.0f;
        namingScreenContext.shadow.x = (namingScreenContext.savedGridX * 16.0f) + -116.0f + 6.0f;
        
        resetAnimationState(NAMING_SCREEN_CURSOR_HIGHLIGHT);
        startSpriteAnimation(NAMING_SCREEN_CURSOR_HIGHLIGHT, 2, 0);

        resetAnimationState(NAMING_SCREEN_OK_BUTTON);
        startSpriteAnimation(NAMING_SCREEN_OK_BUTTON, 2, 0);
        
        setSpritePaletteIndex(NAMING_SCREEN_OK_BUTTON, OK_BUTTON_PALETTE_IDLE);
        
    }

}
#endif

//INCLUDE_ASM("asm/nonmatchings/game/namingScreen", moveCursorDown);

#ifdef _JP

void moveCursorDown(void) {

    f32 temp_f0;
    s8 temp_v0;
    u8 var_v0;

    namingScreenContext.cursor.y -= 16.0f;
    namingScreenContext.shadow.y -= 16.0f;
    
    namingScreenContext.gridY++;
    
    if (namingScreenContext.gridY >= 6) {
        
        namingScreenContext.gridY = 0;
        namingScreenContext.cursor.y = 16.0f;
        namingScreenContext.shadow.y = 26.0f;
        
        if (namingScreenContext.gridX >= 10) {
            
            if (namingScreenContext.gridX == 11) {
                namingScreenContext.gridX = 12;
            } else if ((namingScreenContext.gridX != 12) || (namingScreenContext.savedGridX < 13) == 0) {
               namingScreenContext.gridX = namingScreenContext.savedGridX;
            } else {
                namingScreenContext.gridX = 13;
            }

            namingScreenContext.cursor.x = (namingScreenContext.gridX * 16.0f) + -126.0f + 6.0f;
            namingScreenContext.shadow.x = (namingScreenContext.gridX * 16.0f) + -116.0f + 6.0f;
            
            resetAnimationState(NAMING_SCREEN_CURSOR_HIGHLIGHT);
            startSpriteAnimation(NAMING_SCREEN_CURSOR_HIGHLIGHT, 2, 0);
            resetAnimationState(NAMING_SCREEN_OK_BUTTON);
            startSpriteAnimation(NAMING_SCREEN_OK_BUTTON, 2, 0);
            setSpritePaletteIndex(NAMING_SCREEN_OK_BUTTON, OK_BUTTON_PALETTE_IDLE);
    
        }
    
    }
    
    snapCursorToOKButton();
    
}
#else
void moveCursorDown(void) {

    namingScreenContext.cursor.y -= 16.0f;
    namingScreenContext.shadow.y -= 16.0f;
    
    namingScreenContext.gridY += 1;
    
    if (namingScreenContext.gridY >= 6) {
        
        namingScreenContext.gridY = 0;

        namingScreenContext.cursor.y = 16.0f;
        namingScreenContext.shadow.y = 26.0f;

        if (namingScreenContext.gridX >= 10) {

            namingScreenContext.gridX = namingScreenContext.savedGridX;

            namingScreenContext.cursor.x = (namingScreenContext.gridX * 16.0f);
            namingScreenContext.cursor.x += -126.0f;
            namingScreenContext.cursor.x += 6.0f;
            
            namingScreenContext.shadow.x = (namingScreenContext.gridX * 16.0f);
            namingScreenContext.shadow.x += -116.0f;
            namingScreenContext.shadow.x += 6.0f;

            resetAnimationState(NAMING_SCREEN_CURSOR_HIGHLIGHT);
            startSpriteAnimation(NAMING_SCREEN_CURSOR_HIGHLIGHT, 2, 0);
            resetAnimationState(NAMING_SCREEN_OK_BUTTON);
            startSpriteAnimation(NAMING_SCREEN_OK_BUTTON, 2, 0);
            setSpritePaletteIndex(NAMING_SCREEN_OK_BUTTON, OK_BUTTON_PALETTE_IDLE);
            
        }

    }

    snapCursorToOKButton();

}
#endif

//INCLUDE_ASM("asm/nonmatchings/game/namingScreen", checkNameProhibited);

// used in JP; unused in US
bool checkNameProhibited(void) {
    
    bool started;
    bool mismatch;
    
    int i;
    int j;
    
    for (i = 0; i < 13; i++) {
        
        started = FALSE;
        mismatch = FALSE;
        
        for (j = 0; j < NAME_LENGTH; j++) {
            
            // skip leading blanks
            if (!started && (namingScreenContext.name[j] == char_SPACE || namingScreenContext.name[j] == char_TERMINATOR)) {
                continue;
            }
            
            started = TRUE;
            
            if (namingScreenContext.name[j] != prohibitedNamesJP[i][j]) {
                
                // a space in the name matches the terminator in the prohibited name
                if (namingScreenContext.name[j] != char_SPACE || prohibitedNamesJP[i][j] != char_TERMINATOR) {
                    mismatch = TRUE;
                    break;
                }
                
            }
            
        }
        
        if (!mismatch) {
            return FALSE;
        }
        
    }
    
    return TRUE;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/namingScreen", deactivateNamingScreenSprites);

void deactivateNamingScreenSprites(void) {

    s32 i = 128;

    while (i < 146) {
        deactivateSprite(i);
        i++;
    } 
    
}

// alternate
/*
void deactivateNamingScreenSprites(void) {

    s32 i;

    for (i = 128; i < 146; i++) {
        deactivateSprite(i);
    } 
    
}
*/

//INCLUDE_ASM("asm/nonmatchings/game/namingScreen", updateBottomRowUI);

#ifdef _JP
void updateBottomRowUI(void) {

    s8 columnOffset;

    if (namingScreenContext.gridY == 5) {
        
        columnOffset = namingScreenContext.gridX - 9;
        
        switch (columnOffset) {

            case 0:
                namingScreenContext.cursor.x = 21.0f;
                namingScreenContext.shadow.x = 31.0f;
                namingScreenContext.cursor.y = -64.0f;
                namingScreenContext.shadow.y = -54.0f;
                resetAnimationState(NAMING_SCREEN_CURSOR_HIGHLIGHT);
                startSpriteAnimation(NAMING_SCREEN_CURSOR_HIGHLIGHT, 2, 0);
                break;
            
            case 1:
                namingScreenContext.savedGridX = 10;
                namingScreenContext.cursor.x = 44.0f;
                namingScreenContext.shadow.x = 54.0f;
                namingScreenContext.cursor.y = -69.0f;
                namingScreenContext.shadow.y = -59.0f;
                resetAnimationState(NAMING_SCREEN_CURSOR_HIGHLIGHT);
                startSpriteAnimation(NAMING_SCREEN_CURSOR_HIGHLIGHT, 2, 2);
                break;
            
            case 2:
                namingScreenContext.savedGridX = 11;
                namingScreenContext.cursor.x = 70.0f;
                namingScreenContext.shadow.x = 80.0f;
                namingScreenContext.cursor.y = -69.0f;
                namingScreenContext.shadow.y = -59.0f;
                resetAnimationState(NAMING_SCREEN_CURSOR_HIGHLIGHT);
                startSpriteAnimation(NAMING_SCREEN_CURSOR_HIGHLIGHT, 2, 3);
                resetAnimationState(NAMING_SCREEN_OK_BUTTON);
                startSpriteAnimation(NAMING_SCREEN_OK_BUTTON, 2, 0);
                setSpritePaletteIndex(NAMING_SCREEN_OK_BUTTON, OK_BUTTON_PALETTE_IDLE);
                break;

            case 3:

                namingScreenContext.savedGridX = 12;

                namingScreenContext.cursor.x = 100.0f;
                namingScreenContext.cursor.y = -95.0f;
                
                resetAnimationState(NAMING_SCREEN_CURSOR_HIGHLIGHT);
                resetAnimationState(NAMING_SCREEN_OK_BUTTON);
                startSpriteAnimation(NAMING_SCREEN_OK_BUTTON, 2, 1);
                setSpritePaletteIndex(NAMING_SCREEN_OK_BUTTON, OK_BUTTON_PALETTE_HIGHLIGHTED); 

                break;

            case 4:
                
                namingScreenContext.gridX = 0;

                namingScreenContext.cursor.x = -126.0f;
                namingScreenContext.shadow.x = -116.0f;
                namingScreenContext.cursor.y = -64.0f;
                namingScreenContext.shadow.y = -54.0f;

                resetAnimationState(NAMING_SCREEN_CURSOR_HIGHLIGHT);
                startSpriteAnimation(NAMING_SCREEN_CURSOR_HIGHLIGHT, 2, 0);
                resetAnimationState(NAMING_SCREEN_OK_BUTTON);
                startSpriteAnimation(NAMING_SCREEN_OK_BUTTON, 2, 0);
                setSpritePaletteIndex(NAMING_SCREEN_OK_BUTTON, OK_BUTTON_PALETTE_IDLE);
                
                break;
            
            case 5:

                namingScreenContext.savedGridX = 13;
                namingScreenContext.gridX = 12;

                namingScreenContext.cursor.x = 100.0f;
                namingScreenContext.cursor.y = -95.0f;

                resetAnimationState(NAMING_SCREEN_CURSOR_HIGHLIGHT);
                resetAnimationState(NAMING_SCREEN_OK_BUTTON);
                startSpriteAnimation(NAMING_SCREEN_OK_BUTTON, 2, 1);
                setSpritePaletteIndex(NAMING_SCREEN_OK_BUTTON, OK_BUTTON_PALETTE_HIGHLIGHTED);
            
                break;
            
        }
    
    }
    
}
#else
void updateBottomRowUI(void) {

    s8 columnOffset;

    if (namingScreenContext.gridY == 5) {
        
        columnOffset = namingScreenContext.gridX - 9;
        
        switch (columnOffset) {

            case 0:
            case 2:
                namingScreenContext.savedGridX = 10;
                namingScreenContext.gridX = 9;
                
                resetAnimationState(NAMING_SCREEN_OK_BUTTON);
                startSpriteAnimation(NAMING_SCREEN_OK_BUTTON, 2, 0);
                setSpritePaletteIndex(NAMING_SCREEN_OK_BUTTON, OK_BUTTON_PALETTE_IDLE);

                namingScreenContext.cursor.x = 21.0f;
                namingScreenContext.shadow.x = 31.0f;
                namingScreenContext.cursor.y = -64.0f;
                namingScreenContext.shadow.y = -54.0f;
                
                resetAnimationState(NAMING_SCREEN_CURSOR_HIGHLIGHT);
                startSpriteAnimation(NAMING_SCREEN_CURSOR_HIGHLIGHT, 2, 0);
                break;

            case 1:

                namingScreenContext.gridX = 12;

            case 3:

                namingScreenContext.savedGridX = 13;

                namingScreenContext.cursor.x = 100.0f;
                namingScreenContext.cursor.y = -95.0f;
                
                resetAnimationState(NAMING_SCREEN_CURSOR_HIGHLIGHT);
                resetAnimationState(NAMING_SCREEN_OK_BUTTON);
                startSpriteAnimation(NAMING_SCREEN_OK_BUTTON, 2, 1);
                setSpritePaletteIndex(NAMING_SCREEN_OK_BUTTON, OK_BUTTON_PALETTE_HIGHLIGHTED); 

                break;

            case 4:
                
                namingScreenContext.gridX = 0;

                namingScreenContext.cursor.x = -126.0f;
                namingScreenContext.shadow.x = -116.0f;
                namingScreenContext.cursor.y = -64.0f;
                namingScreenContext.shadow.y = -54.0f;

                resetAnimationState(NAMING_SCREEN_CURSOR_HIGHLIGHT);
                startSpriteAnimation(NAMING_SCREEN_CURSOR_HIGHLIGHT, 2, 0);
                resetAnimationState(NAMING_SCREEN_OK_BUTTON);
                startSpriteAnimation(NAMING_SCREEN_OK_BUTTON, 2, 0);
                setSpritePaletteIndex(NAMING_SCREEN_OK_BUTTON, OK_BUTTON_PALETTE_IDLE);
                
                break;
            
            case 5:

                namingScreenContext.savedGridX = 13;
                namingScreenContext.gridX = 12;

                namingScreenContext.cursor.x = 100.0f;
                namingScreenContext.cursor.y = -95.0f;

                resetAnimationState(NAMING_SCREEN_CURSOR_HIGHLIGHT);
                resetAnimationState(NAMING_SCREEN_OK_BUTTON);
                startSpriteAnimation(NAMING_SCREEN_OK_BUTTON, 2, 1);
                setSpritePaletteIndex(NAMING_SCREEN_OK_BUTTON, OK_BUTTON_PALETTE_HIGHLIGHTED);
            
                break;
            
        }
    }
}
#endif

//INCLUDE_ASM("asm/nonmatchings/game/namingScreen", snapCursorToOKButton);

#ifdef _JP
void snapCursorToOKButton(void) {
    
    if (namingScreenContext.gridY == 5) {
    
        if (9 < namingScreenContext.gridX && namingScreenContext.gridX < 12) {
        
            namingScreenContext.savedGridX = namingScreenContext.gridX;
            namingScreenContext.gridX = 10;
            namingScreenContext.cursor.x = 44.0f;
            namingScreenContext.shadow.x = 54.0f;
            namingScreenContext.cursor.y = -69.0f;
            namingScreenContext.shadow.y = -59.0f;
            
            resetAnimationState(NAMING_SCREEN_CURSOR_HIGHLIGHT);
            startSpriteAnimation(NAMING_SCREEN_CURSOR_HIGHLIGHT, 2, 2);
        
        } else if (namingScreenContext.gridX == 12) {
            
            namingScreenContext.savedGridX = namingScreenContext.gridX;
            namingScreenContext.gridX = 11;
            namingScreenContext.cursor.x = 70.0f;
            namingScreenContext.shadow.x = 80.0f;
            namingScreenContext.cursor.y = -69.0f;
            namingScreenContext.shadow.y = -59.0f;
            
            resetAnimationState(NAMING_SCREEN_CURSOR_HIGHLIGHT);
            startSpriteAnimation(NAMING_SCREEN_CURSOR_HIGHLIGHT, 2, 3);
        
        } else if (namingScreenContext.gridX >= 13) {
        
            namingScreenContext.savedGridX = namingScreenContext.gridX;
            namingScreenContext.gridX = 12;
            namingScreenContext.cursor.x = 100.0f;
            namingScreenContext.cursor.y = -95.0f;
            
            resetAnimationState(NAMING_SCREEN_CURSOR_HIGHLIGHT);
            resetAnimationState(NAMING_SCREEN_OK_BUTTON);
            startSpriteAnimation(NAMING_SCREEN_OK_BUTTON, 2, 1);
            setSpritePaletteIndex(NAMING_SCREEN_OK_BUTTON, OK_BUTTON_PALETTE_HIGHLIGHTED);
        
        }
    
    }

}
#else
void snapCursorToOKButton(void) {
    
    if ((namingScreenContext.gridY == 5) && (namingScreenContext.gridX >= 10)) {

        namingScreenContext.savedGridX = namingScreenContext.gridX;
        
        namingScreenContext.gridX = 12;
        namingScreenContext.cursor.x = 100.0f;
        namingScreenContext.cursor.y = -95.0f;
        
        resetAnimationState(NAMING_SCREEN_CURSOR_HIGHLIGHT);
        resetAnimationState(NAMING_SCREEN_OK_BUTTON);
        startSpriteAnimation(NAMING_SCREEN_OK_BUTTON, 2, 1);
        setSpritePaletteIndex(NAMING_SCREEN_OK_BUTTON, OK_BUTTON_PALETTE_HIGHLIGHTED);
        
    }

}
#endif

//INCLUDE_ASM("asm/nonmatchings/game/namingScreen", handleNamingGridInput);


#ifdef _JP
void handleNamingGridInput(void) {
        
    bool set = FALSE;
    s32 index;
    s32 nextCharset, nextCharsetFlags;
    s32 previousCharset, previousCharsetFlags;
    s32 currentCharset;

    if (namingScreenContext.flags & NAMING_SCREEN_EMPTY_NAME_ERROR) {
        resetAnimationState(NAMING_SCREEN_OK_BUTTON);
        startSpriteAnimation(NAMING_SCREEN_OK_BUTTON, 2, 1);
        setSpritePaletteIndex(NAMING_SCREEN_OK_BUTTON, OK_BUTTON_PALETTE_HIGHLIGHTED);
        namingScreenContext.flags &= ~NAMING_SCREEN_EMPTY_NAME_ERROR;
    }

    if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_WEST)) {
        set = TRUE;
        moveCursorLeft();
        setSfx(MOVE_CURSOR_SFX + 1);
        setSfxVolume(INVALID_BUZZ_SFX, SFX_VOLUME);
    }

    if (!set) {
        if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_EAST)) {
            set = TRUE;
            moveCursorRight();
            setSfx(MOVE_CURSOR_SFX + 1);
            setSfxVolume(INVALID_BUZZ_SFX, SFX_VOLUME);
        }
    }

    if (!set) {
        if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
            set = TRUE;
            moveCursorDown();
            setSfx(MOVE_CURSOR_SFX + 1);
            setSfxVolume(INVALID_BUZZ_SFX, SFX_VOLUME);
        }
    }

    if (!set) {

        if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
            moveCursorUp();
            set = TRUE;
            setSfx(MOVE_CURSOR_SFX + 1);
            setSfxVolume(INVALID_BUZZ_SFX, SFX_VOLUME);
        }
    }

    if (!set) {

        if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

            set = TRUE;
            setSfx(SELECT_1_SFX + 1);
            setSfxVolume(CLOSE_SFX, SFX_VOLUME);

            if (selectCharacterOrConfirm()) {
                return;
            }
            
        }       
            
    }

    if (!set) {
            
        if (checkButtonPressed(CONTROLLER_1, BUTTON_B)) {

            set = TRUE;
            setSfx(SELECT_1_SFX + 1);
            setSfxVolume(CLOSE_SFX, SFX_VOLUME);
            
            index = getSpriteIndexFromFlags(namingScreenContext.flags);
            
            if (index >= 0) {
                
                namingScreenContext.name[index] = char_TERMINATOR;

                setSpriteIndexOnFlags(index);

                startSpriteAnimation(NAMING_SCREEN_SPRITES_BASE + index, 2, 0);
                
                if (index != 5) {
                    startSpriteAnimation(138 + index, 2, 1);
                }
                
            }
                
        }     
           
    } 

    if (!set) {
            
        if (checkButtonPressed(CONTROLLER_1, BUTTON_R)) {

            set = TRUE;
            currentCharset = namingScreenContext.flags & NAMING_SCREEN_CHARSET_MASK;
            
            setSfx(OPEN_SFX + 1);
            setSfxVolume(OPEN_SFX + 1, SFX_VOLUME);
            resetAnimationState(NAMING_SCREEN_CHARACTER_GRID);

            switch (currentCharset) {
                case NAMING_SCREEN_CHARSET_HIRAGANA:
                    nextCharset = NAMING_SCREEN_CHARSET_KATAKANA;
                    nextCharsetFlags = NAMING_SCREEN_CHARSET_KATAKANA;
                    break;
                case NAMING_SCREEN_CHARSET_KATAKANA:
                    nextCharset = NAMING_SCREEN_CHARSET_ENGLISH;
                    nextCharsetFlags = NAMING_SCREEN_CHARSET_ENGLISH;
                    break;
                case NAMING_SCREEN_CHARSET_ENGLISH:
                    nextCharset = NAMING_SCREEN_CHARSET_HIRAGANA;
                    nextCharsetFlags = NAMING_SCREEN_CHARSET_HIRAGANA;
                    break;
            }

            startSpriteAnimation(NAMING_SCREEN_CHARACTER_GRID, 1, nextCharset);
            namingScreenContext.flags &= ~NAMING_SCREEN_CHARSET_MASK;
            namingScreenContext.flags |= (nextCharsetFlags & NAMING_SCREEN_CHARSET_MASK);

        }

    }

    if (!set) {

        if (checkButtonPressed(CONTROLLER_1, BUTTON_Z)) {

            set = TRUE;
            currentCharset = namingScreenContext.flags & NAMING_SCREEN_CHARSET_MASK;
            setSfx(OPEN_SFX + 1);
            setSfxVolume(OPEN_SFX + 1, SFX_VOLUME);
            resetAnimationState(NAMING_SCREEN_CHARACTER_GRID);

            switch (currentCharset) {
                case NAMING_SCREEN_CHARSET_HIRAGANA:
                    previousCharset = NAMING_SCREEN_CHARSET_ENGLISH;
                    previousCharsetFlags = NAMING_SCREEN_CHARSET_ENGLISH;
                    break;
                case NAMING_SCREEN_CHARSET_KATAKANA:
                    previousCharset = NAMING_SCREEN_CHARSET_HIRAGANA;
                    previousCharsetFlags = NAMING_SCREEN_CHARSET_HIRAGANA;
                    break;
                case NAMING_SCREEN_CHARSET_ENGLISH:
                    previousCharset = NAMING_SCREEN_CHARSET_KATAKANA;
                    previousCharsetFlags = NAMING_SCREEN_CHARSET_KATAKANA;
                    break;
            }

            startSpriteAnimation(NAMING_SCREEN_CHARACTER_GRID, 1, previousCharset);
            namingScreenContext.flags &= ~NAMING_SCREEN_CHARSET_MASK;
            namingScreenContext.flags |= (previousCharsetFlags & NAMING_SCREEN_CHARSET_MASK);

        }

    }
    
    if (!set) { 
        
        if (checkButtonPressed(CONTROLLER_1, BUTTON_START)) {

            namingScreenContext.savedGridX = 14;
            namingScreenContext.gridX = 12;
            namingScreenContext.gridY = 5;
                    
            namingScreenContext.cursor.x = 100.0f;
            namingScreenContext.cursor.y = -95.0f;
            
            resetAnimationState(NAMING_SCREEN_CURSOR_HIGHLIGHT);
            resetAnimationState(NAMING_SCREEN_OK_BUTTON);
            startSpriteAnimation(NAMING_SCREEN_OK_BUTTON, 2, 1);
            setSpritePaletteIndex(NAMING_SCREEN_OK_BUTTON, OK_BUTTON_PALETTE_HIGHLIGHTED);
            
            setSfx(MOVE_CURSOR_SFX + 1);
            setSfxVolume(INVALID_BUZZ_SFX, SFX_VOLUME);
        
        }

    }

    setSpriteViewSpacePosition(NAMING_SCREEN_CURSOR_HAND, namingScreenContext.cursor.x, namingScreenContext.cursor.y, 20.0f);
    setSpriteViewSpacePosition(NAMING_SCREEN_CURSOR_HIGHLIGHT, namingScreenContext.shadow.x, namingScreenContext.shadow.y, 5.0f);

}
#else
void handleNamingGridInput(void) {
        
    bool set = FALSE;
    s32 index;

    if (namingScreenContext.flags & NAMING_SCREEN_EMPTY_NAME_ERROR) {
        resetAnimationState(NAMING_SCREEN_OK_BUTTON);
        startSpriteAnimation(NAMING_SCREEN_OK_BUTTON, 2, 1);
        setSpritePaletteIndex(NAMING_SCREEN_OK_BUTTON, OK_BUTTON_PALETTE_HIGHLIGHTED);
        namingScreenContext.flags &= ~NAMING_SCREEN_EMPTY_NAME_ERROR;
    }

    if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_WEST)) {
        set = TRUE;
        moveCursorLeft();
        setSfx(MOVE_CURSOR_SFX + 1);
        setSfxVolume(INVALID_BUZZ_SFX, SFX_VOLUME);
    }

    if (!set) {
        if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_EAST)) {
            set = TRUE;
            moveCursorRight();
            setSfx(MOVE_CURSOR_SFX + 1);
            setSfxVolume(INVALID_BUZZ_SFX, SFX_VOLUME);
        }
    }

    if (!set) {
        if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH)) {
            set = TRUE;
            moveCursorDown();
            setSfx(MOVE_CURSOR_SFX + 1);
            setSfxVolume(INVALID_BUZZ_SFX, SFX_VOLUME);
        }
    }

    if (!set) {

        if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {
            moveCursorUp();
            set = TRUE;
            setSfx(MOVE_CURSOR_SFX + 1);
            setSfxVolume(INVALID_BUZZ_SFX, SFX_VOLUME);
        }
    }

    if (!set) {

        if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

            set = TRUE;
            setSfx(SELECT_1_SFX + 1);
            setSfxVolume(CLOSE_SFX, SFX_VOLUME);

            if (selectCharacterOrConfirm()) {
                return;
            }
            
        }       
            
        
    }

    if (!set) {
            
        if (checkButtonPressed(CONTROLLER_1, BUTTON_B)) {

            set = TRUE;
            setSfx(SELECT_1_SFX + 1);
            setSfxVolume(CLOSE_SFX, SFX_VOLUME);
            
            index = getSpriteIndexFromFlags(namingScreenContext.flags);
            
            if (index >= 0) {
                
                namingScreenContext.name[index] = char_TERMINATOR;

                setSpriteIndexOnFlags(index);
                
                startSpriteAnimation(NAMING_SCREEN_SPRITES_BASE + index, 2, 0);
                
                if (index != 5) {
                    startSpriteAnimation(138 + index, 2, 1);
                }
                
            }
                
        }        
    } 
        
    if (!set) { 
        
        if (checkButtonPressed(CONTROLLER_1, BUTTON_START)) {

            namingScreenContext.savedGridX = 14;
            namingScreenContext.gridX = 12;
            namingScreenContext.gridY = 5;
                    
            namingScreenContext.cursor.x = 100.0f;
            namingScreenContext.cursor.y = -95.0f;
            
            resetAnimationState(NAMING_SCREEN_CURSOR_HIGHLIGHT);
            resetAnimationState(NAMING_SCREEN_OK_BUTTON);
            startSpriteAnimation(NAMING_SCREEN_OK_BUTTON, 2, 1);
            setSpritePaletteIndex(NAMING_SCREEN_OK_BUTTON, OK_BUTTON_PALETTE_HIGHLIGHTED);
            
            setSfx(MOVE_CURSOR_SFX + 1);
            setSfxVolume(INVALID_BUZZ_SFX, SFX_VOLUME);
        
        }

    }

    setSpriteViewSpacePosition(NAMING_SCREEN_CURSOR_HAND, namingScreenContext.cursor.x, namingScreenContext.cursor.y, 20.0f);
    setSpriteViewSpacePosition(NAMING_SCREEN_CURSOR_HIGHLIGHT, namingScreenContext.shadow.x, namingScreenContext.shadow.y, 5.0f);

}
#endif

//INCLUDE_ASM("asm/nonmatchings/game/namingScreen", loadSeasonSelectionSprites);

void loadSeasonSelectionSprites(void) {
    
    dmaSprite(NAMING_SCREEN_CURSOR_HAND, &_dialogueButtonIconsTextureSegmentRomStart, &_dialogueButtonIconsTextureSegmentRomEnd, &_dialogueButtonIconsAssetsIndexSegmentRomStart, &_dialogueButtonIconsAssetsIndexSegmentRomEnd, NULL, NULL, DIALOGUE_ICON_TEXTURE_BUFFER, 0, (u16*)DIALOGUE_ICON_PALETTE_BUFFER, (AnimationFrameMetadata*)DIALOGUE_ICON_ANIMATION_FRAME_METADATA_BUFFER, (u32*)DIALOGUE_ICON_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);
    
    // season names
    dmaSprite(131, &_calendarTextureSegmentRomStart, &_calendarTextureSegmentRomEnd, &_calendarAssetsIndexSegmentRomStart, &_calendarAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_SEASONS_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_SEASONS_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_SEASONS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_SEASONS_TEXTURE_TO_PALETTE_BUFFER, NULL, 0, FALSE);
    dmaSprite(132, &_calendarTextureSegmentRomStart, &_calendarTextureSegmentRomEnd, &_calendarAssetsIndexSegmentRomStart, &_calendarAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_SEASONS_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_SEASONS_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_SEASONS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_SEASONS_TEXTURE_TO_PALETTE_BUFFER, NULL, 0, FALSE);
    dmaSprite(133, &_calendarTextureSegmentRomStart, &_calendarTextureSegmentRomEnd, &_calendarAssetsIndexSegmentRomStart, &_calendarAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_SEASONS_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_SEASONS_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_SEASONS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_SEASONS_TEXTURE_TO_PALETTE_BUFFER, NULL, 0, FALSE);
    dmaSprite(134, &_calendarTextureSegmentRomStart, &_calendarTextureSegmentRomEnd, &_calendarAssetsIndexSegmentRomStart, &_calendarAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_SEASONS_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_SEASONS_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_SEASONS_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_SEASONS_TEXTURE_TO_PALETTE_BUFFER, NULL, 0, FALSE);
    
    dmaSprite(137, &_namingScreen1TextureSegmentRomStart, &_namingScreen1TextureSegmentRomEnd, &_namingScreen1AssetsIndexSegmentRomStart, &_namingScreen1AssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_CONFIRMATION_SCREEN_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_CONFIRMATION_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_CONFIRMATION_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_CONFIRMATION_SCREEN_TEXTURE_TO_PALETTE_BUFFER, NULL, 0, FALSE);
    dmaSprite(138, &_namingScreen1TextureSegmentRomStart, &_namingScreen1TextureSegmentRomEnd, &_namingScreen1AssetsIndexSegmentRomStart, &_namingScreen1AssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_CONFIRMATION_SCREEN_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_CONFIRMATION_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_CONFIRMATION_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_CONFIRMATION_SCREEN_TEXTURE_TO_PALETTE_BUFFER, NULL, 0, FALSE);
    dmaSprite(139, &_namingScreen1TextureSegmentRomStart, &_namingScreen1TextureSegmentRomEnd, &_namingScreen1AssetsIndexSegmentRomStart, &_namingScreen1AssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_CONFIRMATION_SCREEN_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_CONFIRMATION_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_CONFIRMATION_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_CONFIRMATION_SCREEN_TEXTURE_TO_PALETTE_BUFFER, NULL, 0, FALSE);
    dmaSprite(140, &_namingScreen1TextureSegmentRomStart, &_namingScreen1TextureSegmentRomEnd, &_namingScreen1AssetsIndexSegmentRomStart, &_namingScreen1AssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_CONFIRMATION_SCREEN_TEXTURE_BUFFER, NULL, (u16*)NAMING_SCREEN_CONFIRMATION_SCREEN_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_CONFIRMATION_SCREEN_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_CONFIRMATION_SCREEN_TEXTURE_TO_PALETTE_BUFFER, NULL, 0, FALSE);

    dmaSprite(LANDSCAPE_BACKGROUND, &_namingScreenBackgroundTextureSegmentRomStart, &_namingScreenBackgroundTextureSegmentRomEnd, &_namingScreenBackgroundAssetsIndexSegmentRomStart, &_namingScreenBackgroundAssetsIndexSegmentRomEnd, NULL, NULL, (u8*)NAMING_SCREEN_BACKGROUND_TEXTURE_BUFFER, 0, (u16*)NAMING_SCREEN_BACKGROUND_PALETTE_BUFFER, (AnimationFrameMetadata*)NAMING_SCREEN_BACKGROUND_ANIMATION_FRAME_METADATA_BUFFER, (u32*)NAMING_SCREEN_BACKGROUND_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, FALSE);

    setSpriteViewSpacePosition(NAMING_SCREEN_CURSOR_HAND, 0, 0, -1.0f);

    setSpriteViewSpacePosition(131, -48.0f, 0, 10.0f);
    setSpriteViewSpacePosition(132, 96.0f, 0, 10.0f);
    setSpriteViewSpacePosition(133, -48.0f, -48.0f, 10.0f);
    setSpriteViewSpacePosition(134, 96.0f, -48.0f, 10.0f);

    setSpriteViewSpacePosition(137, 0, 0, 5.0f);
    setSpriteViewSpacePosition(138, 0, 0, 5.0f);
    setSpriteViewSpacePosition(139, 0, 0, 5.0f);
    setSpriteViewSpacePosition(140, 0, 0, 5.0f);

    setSpritePaletteIndex(132, 0);
    setSpritePaletteIndex(133, 0);
    setSpritePaletteIndex(134, 0);
    setSpritePaletteIndex(138, 2);
    setSpritePaletteIndex(139, 3);
    setSpritePaletteIndex(140, 4);
    setBilinearFiltering(LANDSCAPE_BACKGROUND, TRUE);
    setSpriteScale(LANDSCAPE_BACKGROUND, 2.0f, 2.0f, 1.0f);
    startSpriteAnimation(NAMING_SCREEN_CURSOR_HAND, 3, 0);
    startSpriteAnimation(131, 4, 0);
    startSpriteAnimation(132, 4, 1);
    startSpriteAnimation(133, 4, 2);
    startSpriteAnimation(134, 4, 3);
    startSpriteAnimation(137, 0, 0);
    startSpriteAnimation(138, 0, 1);
    startSpriteAnimation(139, 0, 2);
    startSpriteAnimation(140, 0, 3);
    startSpriteAnimation(LANDSCAPE_BACKGROUND, 0, 0);
    setSpriteColor(NAMING_SCREEN_CURSOR_HAND, 0, 0, 0, 0);
    setSpriteColor(131, 0, 0, 0, 0);
    setSpriteColor(132, 0, 0, 0, 0);
    setSpriteColor(133, 0, 0, 0, 0);
    setSpriteColor(134, 0, 0, 0, 0);
    setSpriteColor(137, 0, 0, 0, 0);
    setSpriteColor(138, 0, 0, 0, 0);
    setSpriteColor(139, 0, 0, 0, 0);
    setSpriteColor(140, 0, 0, 0, 0);
    setSpriteColor(LANDSCAPE_BACKGROUND, 0, 0, 0, 0);
    
    updateSpriteRGBA(NAMING_SCREEN_CURSOR_HAND, 255, 255, 255, 255, 8);
    updateSpriteRGBA(131, 255, 255, 255, 255, 8);
    updateSpriteRGBA(132, 255, 255, 255, 255, 8);
    updateSpriteRGBA(133, 255, 255, 255, 255, 8);
    updateSpriteRGBA(134, 255, 255, 255, 255, 8);
    updateSpriteRGBA(137, 255, 255, 255, 255, 8);
    updateSpriteRGBA(138, 255, 255, 255, 255, 8);
    updateSpriteRGBA(139, 255, 255, 255, 255, 8);
    updateSpriteRGBA(140, 255, 255, 255, 255, 8);
    updateSpriteRGBA(LANDSCAPE_BACKGROUND, 255, 255, 255, 255, 8);
    
    namingScreenContext.selectedSeason = 0;
    namingScreenContext.dialogueIndex = NAMING_SCREEN_DIALOGUE_CHOOSE_BIRTH_SEASON;
    namingScreenContext.cursor.x = -128.0f;
    namingScreenContext.cursor.y = 52.0f;
    namingScreenContext.flags &= ~NAMING_SCREEN_SCREEN_STATE_MASK;
    namingScreenContext.flags |= (NAMING_SCREEN_STATE_SEASON_SELECT << NAMING_SCREEN_SCREEN_STATE_SHIFT);

}

//INCLUDE_ASM("asm/nonmatchings/game/namingScreen", handleSeasonSelectionInput);

void handleSeasonSelectionInput(void) {
    
    bool set = FALSE;

    if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTH) || checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTH)) {

        set = TRUE;

        moveSeasonCursorVertically();

        setSfx(MOVE_CURSOR_SFX + 1);
        setSfxVolume(INVALID_BUZZ_SFX, SFX_VOLUME);

    }

    if (!set) {

        if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_WEST) || checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_EAST)) {

            set = TRUE;

            moveSeasonCursorHorizontally();

            setSfx(MOVE_CURSOR_SFX + 1);
            setSfxVolume(INVALID_BUZZ_SFX, SFX_VOLUME);
        }

    }

    if (!set) {

        if (checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTHEAST) || checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_NORTHWEST) || checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTHEAST) || checkButtonRepeat(CONTROLLER_1, BUTTON_STICK_SOUTHWEST)) {

            set = TRUE;

            moveSeasonCursorVertically();
            moveSeasonCursorHorizontally();

            setSfx(MOVE_CURSOR_SFX + 1);
            setSfxVolume(INVALID_BUZZ_SFX, SFX_VOLUME);

        }
        
    }

    if (!set) {

        if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
            
            setSfx(SELECT_1_SFX + 1);
            setSfxVolume(CLOSE_SFX, SFX_VOLUME);

            updateSpriteRGBA(NAMING_SCREEN_CURSOR_HAND, 0, 0, 0, 0, 8);
            updateSpriteRGBA(131, 0, 0, 0, 0, 8);
            updateSpriteRGBA(132, 0, 0, 0, 0, 8);
            updateSpriteRGBA(133, 0, 0, 0, 0, 8);
            updateSpriteRGBA(134, 0, 0, 0, 0, 8);
            updateSpriteRGBA(137, 0, 0, 0, 0, 8);
            updateSpriteRGBA(138, 0, 0, 0, 0, 8);
            updateSpriteRGBA(139, 0, 0, 0, 0, 8);
            updateSpriteRGBA(140, 0, 0, 0, 0, 8);
            updateSpriteRGBA(LANDSCAPE_BACKGROUND, 0, 0, 0, 0, 8);

            namingScreenContext.flags |= NAMING_SCREEN_GOTO_SEASON_CONFIRM;

        }
    }
    
    setSpriteViewSpacePosition(NAMING_SCREEN_CURSOR_HAND, namingScreenContext.cursor.x, namingScreenContext.cursor.y, 20.0f);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/namingScreen", moveSeasonCursorVertically);

void moveSeasonCursorVertically(void) {

    u16 currentSeason;
    u16 newSeason;

    currentSeason = namingScreenContext.selectedSeason;
    
    setSpritePaletteIndex(NAMING_SCREEN_SPRITES_BASE + currentSeason, 0);
    
    if (namingScreenContext.cursor.y == 52.0f) {
        namingScreenContext.cursor.y -= 48.0f;
        newSeason = currentSeason + 2;
    } else {
        newSeason = currentSeason - 2;
        namingScreenContext.cursor.y += 48.0f;
    }
    
    setSpritePaletteIndex(NAMING_SCREEN_SPRITES_BASE + newSeason, newSeason + 1);
    
    namingScreenContext.selectedSeason = newSeason;

}

//INCLUDE_ASM("asm/nonmatchings/game/namingScreen", moveSeasonCursorHorizontally);

void moveSeasonCursorHorizontally(void) {

    u16 currentSeason;
    u16 newSeason;

    currentSeason = namingScreenContext.selectedSeason;
    
    setSpritePaletteIndex(NAMING_SCREEN_SPRITES_BASE + currentSeason, 0);
    
    if (namingScreenContext.cursor.x == -128.0f) {
        namingScreenContext.cursor.x += 144.0f;
        newSeason = currentSeason + 1;
    } else {
        newSeason = currentSeason - 1;
        namingScreenContext.cursor.x -= 144.0f;
    }
 
    setSpritePaletteIndex(NAMING_SCREEN_SPRITES_BASE + newSeason, newSeason + 1);
    namingScreenContext.selectedSeason = newSeason;

}