#ifndef _MESSAGE_H_
#define _MESSAGE_H_

#include "common.h"

#include "system/globalSprites.h"

#include "assetIndices/texts.h"

#define MAX_MESSAGE_BOXES 6
#define MAX_GAME_VARIABLE_STRINGS 64

#define MAIN_MESSAGE_BOX_INDEX 0

/* flags */
#define MESSAGE_BOX_ACTIVE 1
#define MESSAGE_BOX_INITIALIZED 2
#define MESSAGE_BOX_TEXT_COMPLETE 4
#define MESSAGE_BOX_TEXT_END_REACHED 8
#define MESSAGE_BOX_INTERPOLATION_MODE_1 0x10 
#define MESSAGE_BOX_INTERPOLATION_MODE_2 0x20
#define MESSAGE_BOX_SCROLLING_DOWN 0x40 
#define MESSAGE_BOX_SCROLLING_UP 0x80    
#define MESSAGE_BOX_PROCESSING_GAME_VARIABLE 0x100
#define MESSAGE_BOX_HAS_DIALOGUE_WINDOW 0x200
#define MESSAGE_BOX_HAS_OVERLAY_ICON 0x400
#define MESSAGE_BOX_BUTTON_PRESSED 0x800
#define MESSAGE_BOX_WAITING_WITH_ICON 0x1000
#define MESSAGE_BOX_NEEDS_INTERPOLATOR_INIT 0x2000
#define MESSAGE_BOX_WAITING_AT_TEXT_END 0x4000
#define MESSAGE_BOX_MODE_NO_AUTO_RESET 0x8000
#define MESSAGE_BOX_HAS_CHARACTER_AVATAR 0x10000
// 0x20000
#define MESSAGE_BOX_MODE_KEEP_ANIMATION 0x40000
#define MESSAGE_BOX_MODE_NO_INPUT 0x80000
#define MESSAGE_BOX_SILENT 0x100000
#define MESSAGE_BOX_RGBA_COMPLETE 0x200000

/* text printed per step: setMessageBoxInterpolationWithFlags modes, kept in the MESSAGE_BOX_INTERPOLATION_MODE bits */
#define TEXT_RENDER_MODE_CHARACTER 0
#define TEXT_RENDER_MODE_LINE 1
#define TEXT_RENDER_MODE_INSTANT 2 // up to the next scroll or wait
#define TEXT_RENDER_MODE_MANUAL_SCROLL 3 // one box, then scrollMessageBoxDown and scrollMessageBoxUp

#define MESSAGE_BOX_NO_SFX 0xFF
#define MESSAGE_BOX_NO_SPRITE 0xFF

#define INLINE_TEXT 0
#define STANDALONE 1

#define CHARACTER_CONTROL_LINEBREAK 0
#define CHARACTER_CONTROL_SOFTBREAK 1
#define CHARACTER_CONTROL_TEXT_END 2
#define CHARACTER_CONTROL_WAIT 3
#define CHARACTER_CONTROL_WAIT_WITH_ICON 4
#define CHARACTER_CONTROL_LOAD_TEXT 5
#define CHARACTER_CONTROL_UNUSED 6
#define CHARACTER_CONTROL_INSERT_GAME_VARIABLE 7
#define CHARACTER_CONTROL_WAIT_ALTERNATE 8
#define CHARACTER_CONTROL_CHARACTER_AVATAR 9

// text codes from here on are characters: code - offset = font index
#define CHARACTER_FONT_INDEX_OFFSET 0xB
// nothing to print
#define CHARACTER_NONE 0xFFFF

// TODO: add japanese characters
// 1 - 0xA0 = Japanese characters
#define char_A 0xA1
#define char_B 0xA2
#define char_C 0xA3
#define char_D 0xA4
#define char_E 0xA5
#define char_F 0xA6
#define char_G 0xA7
#define char_H 0xA8
#define char_I 0xA9
#define char_J 0xAA
#define char_K 0xAB
#define char_L 0xAC
#define char_M 0xAD
#define char_N 0xAE
#define char_O 0xAF
#define char_P 0xB0
#define char_Q 0xB1
#define char_R 0xB2
#define char_S 0xB3
#define char_T 0xB4
#define char_U 0xB5
#define char_V 0xB6
#define char_W 0xB7
#define char_X 0xB8
#define char_Y 0xB9
#define char_Z 0xBA
#define char_a 0xBB
#define char_b 0xBC
#define char_c 0xBD
#define char_d 0xBE
#define char_e 0xBF
#define char_f 0xC0
#define char_g 0xC1
#define char_h 0xC2
#define char_i 0xC3
#define char_j 0xC4
#define char_k 0xC5
#define char_l 0xC6
#define char_m 0xC7
#define char_n 0xC8
#define char_o 0xC9
#define char_p 0xCA
#define char_q 0xCB
#define char_r 0xCC
#define char_s 0xCD
#define char_t 0xCE
#define char_u 0xCF
#define char_v 0xD0
#define char_w 0xD1
#define char_x 0xD2
#define char_y 0xD3
#define char_z 0xD4
#define char_1 0xD5
#define char_2 0xD6
#define char_3 0xD7
#define char_4 0xD8
#define char_5 0xD9
#define char_6 0xDA
#define char_7 0xDB
#define char_8 0xDC
#define char_9 0xDD
#define char_0 0xDE
#define char_QUESTION_MARK 0xDF
#define char_EXCLAMATION_MARK 0xE0
#define char_DASH 0xE1
#define char_TILDE 0xE2
#define char_PERIOD 0xE3
#define char_COMMA 0xE4
#define char_DOT 0xE5
#define char_SLASH 0xE6
#define char_STAR_1 0xE7
#define char_STAR_2 0xE8
#define char_AMPERSAND 0xE9
#define char_HEART_1 0xEA
#define char_HEART_2 0xEB
#define char_DROP 0xEC
#define char_PAW_PRINT 0xED
#define char_SPACE 0xEE
#define char_TERMINATOR 0xFF

// TODO: finish adding
// 0xD5-0xDF = numbers
// 0xDF-0xFF = symbols

typedef struct {
    u8 timg[6];
    u32 pad[30];
} FontData;

typedef struct {
	u8 *timg;
	u16 *pal;
	s32 width; 
	s32 height;
	u32 fmt;
	s32 pixelSize;
} FontBitmap;

typedef struct {
    u8* ptr;
    u8 maxLength;
} GameVariableString;

// count: 0x49
// 0x80183200
typedef struct {
    u32 romIndexStart;
    u32 romIndexEnd;
    u32 *indexVaddr;
    u32 romTextStart;
} TextAddresses;

typedef struct {
    u32 romTextureStart;
    u32 romTextureEnd;
    u32 romIndexStart;
    u32 romIndexEnd;
    u8* vaddrTexture;
    u16* vaddrPalette;
    AnimationFrameMetadata* vaddrAnimationFrameMetadata;;
    u8* vaddrTextureToPaletteLookup;
    u32 vaddrSpritesheetIndex;
    Vec3f coordinates;
    u16 spriteIndex;
    u16 spriteOffset;
    u8 flag; // 0x8013D58C
} OverlayIcon;

typedef struct {
    u32 romTextureStart;
	u32 romTextureEnd;
	u32 romAssetsIndexStart;
	u32 romAssetsIndexEnd;
	u32 romSpritesheetIndexStart;
	u32 romSpritesheetIndexEnd;
	u8* vaddrTexture1;
	u32* vaddrTexture2;
	u16* vaddrPalette;
	AnimationFrameMetadata* vaddrAnimation;
	u32* vaddrSpriteToPalette;
	u32* vaddrSpritesheetIndex;
	Vec3f coordinates;
	u16 spriteIndex;
} CharacterAvatar;

// D_80180728
typedef struct {
    u32 romTextureStart;
    u32 romTextureEnd;
    u32 romIndexStart;
    u32 romIndexEnd;
    u8* vaddrTexture;
    u16* vaddrPalette;
    AnimationFrameMetadata* vaddrAnimationFrameMetadata;
    u32* vaddrTextureToPaletteLookup;
    u32 vaddrSpritesheetIndex;
    u32 unused[0x11];
    Vec3f coordinates;
    u16 spriteIndex;
    u16 spriteOffset;
    u8 flag;
    u32 padding;
} DialogueWindow;

typedef struct {
    s16 rate;
    s16 frameRate;
    s16 accumulatedValue;
} MessageBoxInterpolator;

// 0x80188BC8
typedef struct {
    u8 *compressedCI2FontData;
    u16 *fontPalettePtr;
    u8 characterCellWidth;
    u8 characterCellHeight;
} MessageBoxFont;

// 0x80188B70
typedef struct {
    u8 *textBufferBase;
    Vec4f baseRGBA; // Base color multiplier
    Vec4f currentRGBA; // Current color value
    Vec4f targetRGBA; // Target color for interpolation
    Vec4f deltaRGBA; // Per-frame color delta
    u8 *savedCharPtr; // backup/store char
    u8 *gameVariableStringPtr;
    Vec3f viewSpacePosition;
    MessageBoxFont fontContext; // 0x58
    MessageBoxInterpolator textInterpolator; // 0x64
    MessageBoxInterpolator scrollInterpolator; // 0x6A
    u32 characterPrintSfx;
    u32 messageOpenSfx;
    u32 messageCloseSfx;
    s16 textInterpolationRate; // 0x7C
    u16 textIndex;
    u16 totalCharactersProcessed;
    u16 charactersProcessedPerLine; // might be characters processed per message
    s16 defaultScrollSpeed;
    u16 buttonMask;
    u16 textAddressesIndex;
    u8* currentCharPtr; // as font indices
    u8 currentCompressionControlByte;
    u8 compressionBitIndex;
    u8 textBoxLineCharWidth; // seemingly in character units
    u8 textBoxVisibleRows; // number of lines before scrolling
    u8 scrollCount; // 0x94
    u8 totalLinesToPrint; // 0 = first line
    u8 currentCharCountOnLine; // 0x96
    u8 currentLineBeingPrinted; // 0x97
    u8 dialogueWindowIndex; // 0x98
    u8 overlayIconIndex; // 0x99
    u8 characterAvatarIndex; // 0x9A
    u8 characterSpacing; // 0x9B
    u8 lineSpacing; // 0x9C
    u8 unk_9D; // Unknown counter (reset when printing starts)
    u8 gameVariableStringIndex; // index
    u8 gameVariableStringLength;
    u8 maxCharsPerLine; // Maximum characters on widest line
    u8 totalLines; // Total number of lines in message
    u16 unk_A2; // Unused
    u32 flags;
} MessageBox;

extern void initializeMessageBoxes();  
extern bool initializeEmptyMessageBox(u16 messageBoxIndex, u8* textBufferAddr);
extern bool deactivateMessageBox(u16 index);                      
extern bool initializeMessageBox(u16 messageBoxIndex, u16 textAddressesIndex, u16 textIndex, u32 mode);     
extern bool setMessageBoxRGBA(u16 index, u8 r, u8 g, u8 b, u8 a);        
extern bool setMessageBoxRGBAWithTransition(u16 index, u8 r, u8 g, u8 b, u8 a, s16 rate);     
extern bool checkMessageBoxRGBAComplete(u16 index);           
extern bool resetMessageBoxAnimation(u16 index);  
extern bool setTextAddresses(u16 textAddressesIndex, u32 romIndexStart, u32 romIndexEnd, u32 romTextStart, u32 indexVaddr) ; 
extern bool checkAnyMessageBoxTextFinished();  
extern bool setMessageBoxInterpolationWithFlags(u16 index, s16 rate, u8 interpolationMode);                           
extern bool setMessageBoxFont(u16 index, u8 characterCellWidth, u8 characterCellHeight, u8* compressedCI2FontData, u16* fontPalettePtr);             
extern bool setMessageBoxSfx(u16 index, u32 characterPrintSfx, u32 messageOpenSfx, u32 messageCloseSfx);        
extern bool setMessageBoxViewSpacePosition(u16 index, f32 x, f32 y, f32 z);                        
extern bool setMessageBoxLineAndRowSizes(u16 index, u8 lineCharWidth, u8 visibleRows);                           
extern bool setMessageBoxSpacing(u16 index, u8 charSpacing, u8 lineSpacing);                        
extern bool setMessageBoxSpriteIndices(u16 index, u8 dialogueWindowIndex, u8 overlayIconIndex, u8 characterAvatarIndex);    
extern bool setDialogueWindowSprite(u16 index, u16 spriteIndex, u32 romTextureStart, u32 romTextureEnd, u32 romIndexStart, u32 romIndexEnd, u8* vaddrTexture, u16* vaddrPalette, AnimationFrameMetadata* vaddrAnimationFrameMetadata, u8* vaddrTextureToPaletteLookup, u32 vaddrSpritesheetIndex, u16 spriteOffset, u8 flag, f32 x, f32 y, f32 z);                    
extern bool setOverlayIconSprite(u16 index, u16 spriteIndex, u32 romTextureStart, u32 romTextureEnd, u32 romIndexStart, u32 romIndexEnd, u8* vaddrTexture, u16* vaddrPalette, AnimationFrameMetadata* vaddrAnimationFrameMetadata, u8* vaddrTextureToPaletteLookup, u32 vaddrSpritesheetIndex, u16 offset, u8 flag, f32 x, f32 y, f32 z);
extern bool setCharacterAvatarSprite(u16 index, u16 spriteIndex, u32 romTextureStart, u32 romTextureEnd, u32 romAssetsIndexStart, u32 romAssetsIndexEnd, u32 romSpritesheetIndexStart, u32 romSpritesheetIndexEnd, u8* vaddrTexture, u8* vaddrTexture2, u16* vaddrPalette, void* vaddrAnimation, void* vaddrSpriteToPalette, void* vaddrSpritesheetIndex, f32 x, f32 y, f32 z);          
extern void setCharacterAvatarAnimationsPtr(u8* animationsPtr);
extern bool setMessageBoxButtonMask(u16 index, u16 buttonMask);                    
extern bool setMessageBoxScrollSpeed(u16 index, s16 speed);                      
extern bool setGameVariableString(u16 index, u8* ptr, s8 length);  
extern u8 convertNumberToGameVariableString(u16 index, u32 number, u8 terminatorType);
extern bool scrollMessageBoxDown(u16 index);
extern bool scrollMessageBoxUp(u16 index);
extern bool checkMoreLinesToPrint(u16 index);
extern u8 checkMessageBoxScrolled(u16 index);
extern void updateMessageBox();
extern void updateDialogues();


extern MessageBox messageBoxes[MAX_MESSAGE_BOXES];
extern TextAddresses textAddresses[TOTAL_TEXTS];

extern CharacterAvatar characterAvatars[1];
extern DialogueWindow dialogueWindows[3];
extern OverlayIcon overlayIcons[2];

#endif