#include "common.h"

#include "system/audio.h"
#include "system/controller.h"
#include "system/dialogue.h"
#include "system/graphic.h"
#include "system/message.h"
#include "system/globalSprites.h"
#include "system/interpolation.h"
#include "system/math.h"
#include "system/sceneGraph.h"
#include "system/sprite.h"

#include "buffers/buffers.h"

#include "mainproc.h"

#include "ld_symbols.h"

// bss
MessageBox messageBoxes[MAX_MESSAGE_BOXES];
GameVariableString gameVariableStrings[MAX_GAME_VARIABLE_STRINGS];
TextAddresses textAddresses[TOTAL_TEXTS];

// text buffer of current displayed lines in game string characters; each line is size 0x20 (0x10 u16s)
// u16 linesBuffer[8][0x10]
// always 16 chars per line (filled with padding) 
u16 textBuffer[256];

FontData fontTexturesBuffer[2][256];
Vtx fontVertices[2][512][4];
Gfx messageBoxDisplayList[2][3072] __attribute__((aligned(16)));

u8* characterAvatarsAnimationsPtr;

CharacterAvatar characterAvatars[1];
DialogueWindow dialogueWindows[3];
OverlayIcon overlayIcons[2];

// rodata


// forward delcarations
bool setMessageBoxBaseRGBA(u16 index, u8 r, u8 g, u8 b, u8 a);
bool setMessageBoxRGBA(u16 index, u8 r, u8 g, u8 b, u8 a);
void clearTextBuffer(void);
bool clearMessageBoxTextBuffer(u16 index);
void updateScrollDownAnimation(u16 index);
u8 countTextLines(u16 index, u16 textIndex);
void advanceToLine(u16, u8); 
void updateScrollUpAnimation(u16 index);
void processText(u16);                               
void updateMessageBoxText(u16);                               
u16 readCompressedCharacter(u16 index);
u8 readGameVariableChar(u16 index);
Gfx* setupMessageBoxScissor(Gfx* dl, MessageBox* messageBox);
Gfx* renderMessageBoxLine(Gfx* dl, MessageBox* messageBox, u8 lineNumber, s32 totalProcessedCharacterCount); 
void addMessageCharSceneNode(MessageBox* messageBox, u8 line, Gfx* dl);    
u32 getTextAddress(u16 index, u16 textIndex);
void unpackFontCI2Data(u16, MessageBoxFont*, u8*);


//INCLUDE_ASM("asm/nonmatchings/system/message", initializeMessageBoxes);

void initializeMessageBoxes(void) {

    u16 i = 0;

    for (i = 0; i < MAX_MESSAGE_BOXES; i++) {

        messageBoxes[i].flags = 0;
        
        messageBoxes[i].textIndex = 0;
        
        messageBoxes[i].currentCompressionControlByte = 0;
        messageBoxes[i].compressionBitIndex = 0;
         
        messageBoxes[i].textInterpolationRate = 0;

        messageBoxes[i].scrollCount = 0;
        messageBoxes[i].totalLinesToPrint = 0;
        messageBoxes[i].currentCharCountOnLine = 0;
        messageBoxes[i].currentLineBeingPrinted = 0;

        messageBoxes[i].characterSpacing = 0;
        messageBoxes[i].lineSpacing = 0;

        messageBoxes[i].characterPrintSfx = MESSAGE_BOX_NO_SFX;
        messageBoxes[i].messageOpenSfx = MESSAGE_BOX_NO_SFX;
        messageBoxes[i].messageCloseSfx = MESSAGE_BOX_NO_SFX;

        messageBoxes[i].totalCharactersProcessed = 0;
        messageBoxes[i].charactersProcessedPerLine = 0;
        messageBoxes[i].defaultScrollSpeed = 0;
        messageBoxes[i].buttonMask = 0;
        messageBoxes[i].textAddressesIndex = 0;
 
        messageBoxes[i].fontContext.characterCellWidth = 0;
        messageBoxes[i].fontContext.characterCellHeight = 0;

        messageBoxes[i].viewSpacePosition.x = 0;
        messageBoxes[i].viewSpacePosition.y = 0;
        messageBoxes[i].viewSpacePosition.z = 0;

        messageBoxes[i].textBoxLineCharWidth = 0;
        messageBoxes[i].textBoxVisibleRows = 0;

        messageBoxes[i].currentRGBA.r = 255.0f;
        messageBoxes[i].currentRGBA.g = 255.0f;
        messageBoxes[i].currentRGBA.b = 255.0f;
        messageBoxes[i].currentRGBA.a = 255.0f;

        messageBoxes[i].targetRGBA.r = 255.0f;
        messageBoxes[i].targetRGBA.g = 255.0f;
        messageBoxes[i].targetRGBA.b = 255.0f;
        messageBoxes[i].targetRGBA.a = 255.0f;
       
        initializeInterpolator((Interpolator*)&messageBoxes[i].textInterpolator, 0, 0);
        initializeInterpolator((Interpolator*)&messageBoxes[i].scrollInterpolator, 0, 0);
         
        messageBoxes[i].unk_9D = 0;
        
    }

    for (i = 0; i < 3; i++) {
        
    }

    clearTextBuffer();
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", initializeEmptyMessageBox);

bool initializeEmptyMessageBox(u16 messageBoxIndex, u8* textBufferAddr) {
 
    bool set = FALSE;
    
    if (messageBoxIndex < MAX_MESSAGE_BOXES) {

        if (!(messageBoxes[messageBoxIndex].flags & MESSAGE_BOX_ACTIVE)) {

            messageBoxes[messageBoxIndex].currentCompressionControlByte = 0;
            messageBoxes[messageBoxIndex].compressionBitIndex = 0;
 
            messageBoxes[messageBoxIndex].scrollCount = 0;
            messageBoxes[messageBoxIndex].totalLinesToPrint = 0;
            messageBoxes[messageBoxIndex].currentCharCountOnLine = 0;
            messageBoxes[messageBoxIndex].currentLineBeingPrinted = 0;

            messageBoxes[messageBoxIndex].characterPrintSfx = MESSAGE_BOX_NO_SFX;
            messageBoxes[messageBoxIndex].messageOpenSfx = MESSAGE_BOX_NO_SFX;
            messageBoxes[messageBoxIndex].messageCloseSfx = MESSAGE_BOX_NO_SFX;

            messageBoxes[messageBoxIndex].textBufferBase = textBufferAddr;
            
            messageBoxes[messageBoxIndex].flags = MESSAGE_BOX_ACTIVE;

            initializeInterpolator((Interpolator*)&messageBoxes[messageBoxIndex].scrollInterpolator, 0, 0);
            setMessageBoxBaseRGBA(messageBoxIndex, 255, 255, 255, 255);
            
            set = TRUE;        

        }
        
    }
    
    return set;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", deactivateMessageBox);

bool deactivateMessageBox(u16 index) {

    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) {

        if (messageBoxes[index].flags & MESSAGE_BOX_ACTIVE) {
            
            messageBoxes[index].flags &= ~MESSAGE_BOX_ACTIVE;
            
            if (messageBoxes[index].flags & MESSAGE_BOX_HAS_DIALOGUE_WINDOW) {
                resetAnimationState(dialogueWindows[messageBoxes[index].dialogueWindowIndex].spriteIndex);
            }
            
            if (messageBoxes[index].flags & MESSAGE_BOX_HAS_CHARACTER_AVATAR) {
                resetAnimationState(characterAvatars[messageBoxes[index].characterAvatarIndex].spriteIndex);
            }
            
            result = TRUE;

        }
        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", initializeMessageBox);

bool initializeMessageBox(u16 messageBoxIndex, u16 textAddressesIndex, u16 textIndex, u32 mode) {

    bool result = FALSE;

    u16 tempTextIndex;
    u32 textAddress;

    tempTextIndex = textIndex;
    
    if (messageBoxIndex < MAX_MESSAGE_BOXES) {
        
        if (messageBoxes[messageBoxIndex].flags & MESSAGE_BOX_ACTIVE) {

            messageBoxes[messageBoxIndex].textIndex = textIndex;
            messageBoxes[messageBoxIndex].textAddressesIndex = textAddressesIndex;
            
            nuPiReadRom(textAddresses[textAddressesIndex].romIndexStart, textAddresses[textAddressesIndex].indexVaddr, textAddresses[textAddressesIndex].romIndexEnd - textAddresses[textAddressesIndex].romIndexStart);

            textAddress = getTextAddress(messageBoxIndex, messageBoxes[messageBoxIndex].textIndex);
            nuPiReadRom(textAddress, messageBoxes[messageBoxIndex].textBufferBase, getTextAddress(messageBoxIndex, messageBoxes[messageBoxIndex].textIndex + 1) - textAddress);
            
            messageBoxes[messageBoxIndex].totalLinesToPrint = countTextLines(messageBoxIndex, tempTextIndex);
            messageBoxes[messageBoxIndex].currentCompressionControlByte = 0;
            messageBoxes[messageBoxIndex].compressionBitIndex = 0;
            messageBoxes[messageBoxIndex].scrollCount = 0;
            messageBoxes[messageBoxIndex].currentCharCountOnLine = 0;
            messageBoxes[messageBoxIndex].currentLineBeingPrinted = 0;
            messageBoxes[messageBoxIndex].unk_9D = 0;

            messageBoxes[messageBoxIndex].currentCharPtr = messageBoxes[messageBoxIndex].textBufferBase;

            messageBoxes[messageBoxIndex].flags &= ~MESSAGE_BOX_TEXT_COMPLETE;
            messageBoxes[messageBoxIndex].flags &= ~MESSAGE_BOX_WAITING_AT_TEXT_END;
            messageBoxes[messageBoxIndex].flags |= MESSAGE_BOX_INITIALIZED;

            messageBoxes[messageBoxIndex].flags &= ~MESSAGE_BOX_MODE_NO_AUTO_RESET;
            messageBoxes[messageBoxIndex].flags &= ~MESSAGE_BOX_MODE_KEEP_ANIMATION;
            messageBoxes[messageBoxIndex].flags &= ~MESSAGE_BOX_MODE_NO_INPUT;
            messageBoxes[messageBoxIndex].flags &= ~MESSAGE_BOX_SILENT;
            messageBoxes[messageBoxIndex].flags &= ~0x20000;

            if (mode == MESSAGE_BOX_MODE_NO_AUTO_RESET) {
                messageBoxes[messageBoxIndex].flags |= MESSAGE_BOX_MODE_NO_AUTO_RESET;
            }
            
            if (mode == MESSAGE_BOX_MODE_KEEP_ANIMATION) {
                messageBoxes[messageBoxIndex].flags |= mode;
            }

            if (mode == MESSAGE_BOX_MODE_NO_INPUT) {
                messageBoxes[messageBoxIndex].flags |= mode;
            }

            if (mode == MESSAGE_BOX_SILENT) {
                messageBoxes[messageBoxIndex].flags |= mode;
            }

            if (messageBoxes[messageBoxIndex].flags & MESSAGE_BOX_HAS_OVERLAY_ICON) {
                dmaSprite(overlayIcons[messageBoxes[messageBoxIndex].overlayIconIndex].spriteIndex, overlayIcons[messageBoxes[messageBoxIndex].overlayIconIndex].romTextureStart, overlayIcons[messageBoxes[messageBoxIndex].overlayIconIndex].romTextureEnd, overlayIcons[messageBoxes[messageBoxIndex].overlayIconIndex].romIndexStart, overlayIcons[messageBoxes[messageBoxIndex].overlayIconIndex].romIndexEnd, NULL, NULL, overlayIcons[messageBoxes[messageBoxIndex].overlayIconIndex].vaddrTexture, NULL, overlayIcons[messageBoxes[messageBoxIndex].overlayIconIndex].vaddrPalette, overlayIcons[messageBoxes[messageBoxIndex].overlayIconIndex].vaddrAnimationFrameMetadata, overlayIcons[messageBoxes[messageBoxIndex].overlayIconIndex].vaddrTextureToPaletteLookup, overlayIcons[messageBoxes[messageBoxIndex].overlayIconIndex].vaddrSpritesheetIndex, 0, 0);
                setBilinearFiltering(overlayIcons[messageBoxes[messageBoxIndex].overlayIconIndex].spriteIndex, TRUE);
                setSpriteColor(overlayIcons[messageBoxes[messageBoxIndex].overlayIconIndex].spriteIndex, 255, 255, 255, 255);
                setSpriteAnchorAlignment(overlayIcons[messageBoxes[messageBoxIndex].overlayIconIndex].spriteIndex, SPRITE_ANCHOR_CENTER, SPRITE_ANCHOR_CENTER);;
                setSpriteBlendMode(overlayIcons[messageBoxes[messageBoxIndex].overlayIconIndex].spriteIndex, SPRITE_BLEND_ALPHA_DECAL);
            }

            if (messageBoxes[messageBoxIndex].flags & MESSAGE_BOX_HAS_CHARACTER_AVATAR) {
                dmaSprite(characterAvatars[messageBoxes[messageBoxIndex].characterAvatarIndex].spriteIndex, characterAvatars[messageBoxes[messageBoxIndex].characterAvatarIndex].romTextureStart, characterAvatars[messageBoxes[messageBoxIndex].characterAvatarIndex].romTextureEnd, characterAvatars[messageBoxes[messageBoxIndex].characterAvatarIndex].romAssetsIndexStart, characterAvatars[messageBoxes[messageBoxIndex].characterAvatarIndex].romAssetsIndexEnd, characterAvatars[messageBoxes[messageBoxIndex].characterAvatarIndex].romSpritesheetIndexStart, characterAvatars[messageBoxes[messageBoxIndex].characterAvatarIndex].romSpritesheetIndexEnd, characterAvatars[messageBoxes[messageBoxIndex].characterAvatarIndex].vaddrTexture1, characterAvatars[messageBoxes[messageBoxIndex].characterAvatarIndex].vaddrTexture2, characterAvatars[messageBoxes[messageBoxIndex].characterAvatarIndex].vaddrPalette, characterAvatars[messageBoxes[messageBoxIndex].characterAvatarIndex].vaddrAnimation, characterAvatars[messageBoxes[messageBoxIndex].characterAvatarIndex].vaddrSpriteToPalette, characterAvatars[messageBoxes[messageBoxIndex].characterAvatarIndex].vaddrSpritesheetIndex, 1, 0);
                setBilinearFiltering(characterAvatars[messageBoxes[messageBoxIndex].characterAvatarIndex].spriteIndex, TRUE);
                setSpriteColor(characterAvatars[messageBoxes[messageBoxIndex].characterAvatarIndex].spriteIndex, 255, 255, 255, 255);
                setSpriteAnchorAlignment(characterAvatars[messageBoxes[messageBoxIndex].characterAvatarIndex].spriteIndex, SPRITE_ANCHOR_CENTER, SPRITE_ANCHOR_CENTER);;
                setSpriteBlendMode(characterAvatars[messageBoxes[messageBoxIndex].characterAvatarIndex].spriteIndex, SPRITE_BLEND_ALPHA_DECAL);
            }

            if (messageBoxes[messageBoxIndex].flags & MESSAGE_BOX_HAS_DIALOGUE_WINDOW) {
                dmaSprite(dialogueWindows[messageBoxes[messageBoxIndex].dialogueWindowIndex].spriteIndex, dialogueWindows[messageBoxes[messageBoxIndex].dialogueWindowIndex].romTextureStart, dialogueWindows[messageBoxes[messageBoxIndex].dialogueWindowIndex].romTextureEnd, dialogueWindows[messageBoxes[messageBoxIndex].dialogueWindowIndex].romIndexStart, dialogueWindows[messageBoxes[messageBoxIndex].dialogueWindowIndex].romIndexEnd, NULL, NULL, dialogueWindows[messageBoxes[messageBoxIndex].dialogueWindowIndex].vaddrTexture, NULL, dialogueWindows[messageBoxes[messageBoxIndex].dialogueWindowIndex].vaddrPalette, dialogueWindows[messageBoxes[messageBoxIndex].dialogueWindowIndex].vaddrAnimationFrameMetadata, dialogueWindows[messageBoxes[messageBoxIndex].dialogueWindowIndex].vaddrTextureToPaletteLookup, dialogueWindows[messageBoxes[messageBoxIndex].dialogueWindowIndex].vaddrSpritesheetIndex, 0, 0);
                setBilinearFiltering(dialogueWindows[messageBoxes[messageBoxIndex].dialogueWindowIndex].spriteIndex, TRUE);
                setSpriteColor(dialogueWindows[messageBoxes[messageBoxIndex].dialogueWindowIndex].spriteIndex, 255, 255, 255, 255);
                setSpriteAnchorAlignment(dialogueWindows[messageBoxes[messageBoxIndex].dialogueWindowIndex].spriteIndex, SPRITE_ANCHOR_CENTER, SPRITE_ANCHOR_CENTER);;
                setSpriteBlendMode(dialogueWindows[messageBoxes[messageBoxIndex].dialogueWindowIndex].spriteIndex, SPRITE_BLEND_ALPHA_DECAL);
                startSpriteAnimation(dialogueWindows[messageBoxes[messageBoxIndex].dialogueWindowIndex].spriteIndex, dialogueWindows[messageBoxes[messageBoxIndex].dialogueWindowIndex].spriteOffset, dialogueWindows[messageBoxes[messageBoxIndex].dialogueWindowIndex].flag);
                setSpriteViewSpacePosition(dialogueWindows[messageBoxes[messageBoxIndex].dialogueWindowIndex].spriteIndex, messageBoxes[messageBoxIndex].viewSpacePosition.x + dialogueWindows[messageBoxes[messageBoxIndex].dialogueWindowIndex].coordinates.x, messageBoxes[messageBoxIndex].viewSpacePosition.y + dialogueWindows[messageBoxes[messageBoxIndex].dialogueWindowIndex].coordinates.y, (messageBoxes[messageBoxIndex].viewSpacePosition.z + dialogueWindows[messageBoxes[messageBoxIndex].dialogueWindowIndex].coordinates.z) - 2.0f);
            }

            setMessageBoxRGBA(messageBoxIndex, 255, 255, 255, 255);

            result = TRUE;
            
        }
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", setMessageBoxRGBA);

bool setMessageBoxRGBA(u16 index, u8 r, u8 g, u8 b, u8 a) {

    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) { 

        if (messageBoxes[index].flags & MESSAGE_BOX_ACTIVE) {
            
            messageBoxes[index].currentRGBA.r = (messageBoxes[index].baseRGBA.r * r) / 255.0f;
            messageBoxes[index].currentRGBA.g = (messageBoxes[index].baseRGBA.g * g) / 255.0f;
            messageBoxes[index].currentRGBA.b = (messageBoxes[index].baseRGBA.b * b) / 255.0f;
            messageBoxes[index].currentRGBA.a = (messageBoxes[index].baseRGBA.a * a) / 255.0f;
    
            messageBoxes[index].targetRGBA.r = (messageBoxes[index].baseRGBA.r * r) / 255.0f;
            messageBoxes[index].targetRGBA.g = (messageBoxes[index].baseRGBA.g * g) / 255.0f;
            messageBoxes[index].targetRGBA.b = (messageBoxes[index].baseRGBA.b * b) / 255.0f;
            messageBoxes[index].targetRGBA.a = (messageBoxes[index].baseRGBA.a * a) / 255.0f;
    
            result = TRUE;
     
        }
        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", adjustMessageBoxTargetRGBA);

bool adjustMessageBoxTargetRGBA(u16 index, s8 r, s8 g, s8 b, s8 a) {

    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) { 

        if (messageBoxes[index].flags & MESSAGE_BOX_ACTIVE) {

            messageBoxes[index].currentRGBA.r += r;
            messageBoxes[index].currentRGBA.g += g;
            messageBoxes[index].currentRGBA.b += b;
            messageBoxes[index].currentRGBA.a += a;
            
            result = TRUE;
            
        }
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/message", setMessageBoxRGBAWithTransition);

bool setMessageBoxRGBAWithTransition(u16 index, u8 r, u8 g, u8 b, u8 a, s16 rate) {

    f32 difference;
    s16 absoluteRate = getAbsoluteValue(rate);

    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) { 

        if (messageBoxes[index].flags & MESSAGE_BOX_ACTIVE) {

            messageBoxes[index].targetRGBA.r = (messageBoxes[index].baseRGBA.r * r) / 255.0f;
            messageBoxes[index].targetRGBA.g = (messageBoxes[index].baseRGBA.g * g) / 255.0f;
            messageBoxes[index].targetRGBA.b = (messageBoxes[index].baseRGBA.b * b) / 255.0f;
            messageBoxes[index].targetRGBA.a = (messageBoxes[index].baseRGBA.a * a) / 255.0f;
            
            messageBoxes[index].flags &= ~MESSAGE_BOX_RGBA_COMPLETE;

            if (messageBoxes[index].targetRGBA.r < messageBoxes[index].currentRGBA.r) {
                difference = messageBoxes[index].currentRGBA.r - messageBoxes[index].targetRGBA.r;
            } else {
                difference = messageBoxes[index].targetRGBA.r - messageBoxes[index].currentRGBA.r;
            }

            messageBoxes[index].deltaRGBA.r = (difference * absoluteRate) / messageBoxes[index].baseRGBA.r;
            
            if (messageBoxes[index].targetRGBA.g < messageBoxes[index].currentRGBA.g) {
                difference = messageBoxes[index].currentRGBA.g - messageBoxes[index].targetRGBA.g;
            } else {
                difference = messageBoxes[index].targetRGBA.g - messageBoxes[index].currentRGBA.g;
            }

            messageBoxes[index].deltaRGBA.g = (difference * absoluteRate) / messageBoxes[index].baseRGBA.g;
            
            if (messageBoxes[index].targetRGBA.b < messageBoxes[index].currentRGBA.b) {
                difference = messageBoxes[index].currentRGBA.b - messageBoxes[index].targetRGBA.b;
            } else {
                difference = messageBoxes[index].targetRGBA.b - messageBoxes[index].currentRGBA.b;
            }

            messageBoxes[index].deltaRGBA.b = (difference * absoluteRate) / messageBoxes[index].baseRGBA.b;

            if (messageBoxes[index].targetRGBA.a < messageBoxes[index].currentRGBA.a) {
                difference = messageBoxes[index].currentRGBA.a - messageBoxes[index].targetRGBA.a;
            } else {
                difference = messageBoxes[index].targetRGBA.a - messageBoxes[index].currentRGBA.a;
            }

            messageBoxes[index].deltaRGBA.a = (difference * absoluteRate) / messageBoxes[index].baseRGBA.a;
        
            if (messageBoxes[index].flags & MESSAGE_BOX_HAS_DIALOGUE_WINDOW) {
                updateSpriteRGBA(dialogueWindows[messageBoxes[index].dialogueWindowIndex].spriteIndex, 
                    r, g, b, a, absoluteRate);
            }

            if (messageBoxes[index].flags & MESSAGE_BOX_HAS_CHARACTER_AVATAR) {
                updateSpriteRGBA(characterAvatars[messageBoxes[index].characterAvatarIndex].spriteIndex, 
                    r, g, b, a, absoluteRate);
            }

            if (messageBoxes[index].flags & MESSAGE_BOX_HAS_OVERLAY_ICON) {
                updateSpriteRGBA(overlayIcons[messageBoxes[index].overlayIconIndex].spriteIndex, 
                    r, g, b, a, absoluteRate);
            }
            
            result = TRUE;
        
        }

    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/message", setMessageBoxAlphaWithTransition);

// unused
bool setMessageBoxAlphaWithTransition(u16 index, u8 a, s16 rate) {

    bool result;
    s16 absoluteRate;
    f32 difference;

    absoluteRate = getAbsoluteValue(rate);

    result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) {

        if (messageBoxes[index].flags & MESSAGE_BOX_ACTIVE) {

            messageBoxes[index].targetRGBA.a = (messageBoxes[index].baseRGBA.a * a) / 255.0f;

            messageBoxes[index].flags &= ~(MESSAGE_BOX_RGBA_COMPLETE);

            if (messageBoxes[index].targetRGBA.a < messageBoxes[index].currentRGBA.a) {
                difference = messageBoxes[index].currentRGBA.a - messageBoxes[index].targetRGBA.a;
            } else {
                difference = messageBoxes[index].targetRGBA.a - messageBoxes[index].currentRGBA.a;
            }

            messageBoxes[index].deltaRGBA.a = (difference * absoluteRate) / messageBoxes[index].baseRGBA.a;

            result = TRUE;
            
        }
        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", checkMessageBoxRGBAComplete);

bool checkMessageBoxRGBAComplete(u16 index) {

    bool result = FALSE;

    if (index < MAX_MESSAGE_BOXES) {

        if (messageBoxes[index].flags & MESSAGE_BOX_ACTIVE) {
            result = (messageBoxes[index].flags >> 21) & 1;
        }
        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", setMessageBoxBaseRGBA);

bool setMessageBoxBaseRGBA(u16 index, u8 r, u8 g, u8 b, u8 a) {

    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) {

        if (messageBoxes[index].flags & MESSAGE_BOX_ACTIVE) {

            messageBoxes[index].baseRGBA.r = r;
            messageBoxes[index].baseRGBA.g = g;
            messageBoxes[index].baseRGBA.b = b;
            messageBoxes[index].baseRGBA.a = a;

            result = TRUE;
            
        }
        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", checkAnyMessageBoxTextFinished);

bool checkAnyMessageBoxTextFinished(void) {

    u16 i;
    bool result = FALSE;

    for (i = 0; i < MAX_MESSAGE_BOXES; i++) {

        if (messageBoxes[i].flags & MESSAGE_BOX_TEXT_COMPLETE) {
            result = TRUE;
        }
        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", resetMessageBoxAnimation);

bool resetMessageBoxAnimation(u16 index) {

    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) {

        if (messageBoxes[index].flags & MESSAGE_BOX_ACTIVE) {

            if (!(messageBoxes[index].flags & MESSAGE_BOX_MODE_NO_AUTO_RESET) && !(messageBoxes[index].flags & MESSAGE_BOX_MODE_KEEP_ANIMATION) && !(messageBoxes[index].flags & MESSAGE_BOX_MODE_NO_INPUT)) {
                messageBoxes[index].flags &= ~(MESSAGE_BOX_INITIALIZED | MESSAGE_BOX_TEXT_END_REACHED);
            }

            if ((messageBoxes[index].flags & MESSAGE_BOX_HAS_DIALOGUE_WINDOW) && !(messageBoxes[index].flags & MESSAGE_BOX_MODE_NO_AUTO_RESET) && !(messageBoxes[index].flags & MESSAGE_BOX_MODE_KEEP_ANIMATION) && !(messageBoxes[index].flags & MESSAGE_BOX_MODE_NO_INPUT)) {

                resetAnimationState(dialogueWindows[messageBoxes[index].dialogueWindowIndex].spriteIndex);

                if (messageBoxes[index].flags & MESSAGE_BOX_HAS_CHARACTER_AVATAR) {
                    resetAnimationState(characterAvatars[messageBoxes[index].characterAvatarIndex].spriteIndex);        
                }
            
            }

            result = TRUE;
            
        }
        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", setMessageBoxInterpolationRate);

// unused
bool setMessageBoxInterpolationRate(u16 index, s16 rate) {

    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES && (messageBoxes[index].flags & MESSAGE_BOX_ACTIVE)) {

        messageBoxes[index].textInterpolationRate = rate;
        
        initializeInterpolator((Interpolator*)&messageBoxes[index].textInterpolator, rate, 0);
        
        result = TRUE;
            
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", setTextAddresses);

bool setTextAddresses(u16 textAddressesIndex, u32 romIndexStart, u32 romIndexEnd, u32 romTextStart, u32 indexVaddr) {

    bool result = FALSE;

    if (textAddressesIndex < TOTAL_TEXTS) {

        textAddresses[textAddressesIndex].romIndexStart = romIndexStart;
        textAddresses[textAddressesIndex].romIndexEnd = romIndexEnd;
        textAddresses[textAddressesIndex].indexVaddr = indexVaddr;
        textAddresses[textAddressesIndex].romTextStart = romTextStart;
        
        result = TRUE;
        
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", setMessageBoxInterpolationWithFlags);

bool setMessageBoxInterpolationWithFlags(u16 index, s16 rate, u8 interpolationMode) {
    
    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) {
        
        if (messageBoxes[index].flags & MESSAGE_BOX_ACTIVE) {

            messageBoxes[index].textInterpolationRate = rate;
            initializeInterpolator((Interpolator*)&messageBoxes[index].textInterpolator, rate, 0);

            messageBoxes[index].flags &= ~(MESSAGE_BOX_INTERPOLATION_MODE_1 | MESSAGE_BOX_INTERPOLATION_MODE_2);

            switch (interpolationMode) {

                case TEXT_RENDER_MODE_CHARACTER:
                    break;
                
                case TEXT_RENDER_MODE_LINE:
                    messageBoxes[index].flags |= MESSAGE_BOX_INTERPOLATION_MODE_1;
                    break;

                case TEXT_RENDER_MODE_INSTANT:
                    messageBoxes[index].flags |= MESSAGE_BOX_INTERPOLATION_MODE_2;
                    break;                    

                case TEXT_RENDER_MODE_MANUAL_SCROLL:
                    messageBoxes[index].flags |= (MESSAGE_BOX_INTERPOLATION_MODE_1 | MESSAGE_BOX_INTERPOLATION_MODE_2);
                    break;               
                
            }
            
            result = TRUE;
        
        }
    
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", setMessageBoxFont);

bool setMessageBoxFont(u16 index, u8 characterCellWidth, u8 characterCellHeight, u8* compressedCI2FontData, u16* fontPalettePtr) {
    
    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) {
        
        if (messageBoxes[index].flags & MESSAGE_BOX_ACTIVE) {
            
            messageBoxes[index].fontContext.characterCellWidth = characterCellWidth;
            messageBoxes[index].fontContext.characterCellHeight = characterCellHeight;
            messageBoxes[index].fontContext.compressedCI2FontData = compressedCI2FontData;
            messageBoxes[index].fontContext.fontPalettePtr = fontPalettePtr;
             
            result = TRUE;
            
        }

    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", setMessageBoxSfx);

bool setMessageBoxSfx(u16 index, u32 characterPrintSfx, u32 messageOpenSfx, u32 messageCloseSfx) {

    bool result = FALSE;

    if (index < MAX_MESSAGE_BOXES) {

        if (messageBoxes[index].flags & MESSAGE_BOX_ACTIVE) {

            messageBoxes[index].characterPrintSfx = characterPrintSfx;
            messageBoxes[index].messageOpenSfx = messageOpenSfx;
            messageBoxes[index].messageCloseSfx = messageCloseSfx;
            
            result = TRUE;
        
        }
    
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", setMessageBoxViewSpacePosition);

bool setMessageBoxViewSpacePosition(u16 index, f32 x, f32 y, f32 z) {

    bool result = FALSE;

    if (index < MAX_MESSAGE_BOXES) {

        if (messageBoxes[index].flags & MESSAGE_BOX_ACTIVE) {
            
            messageBoxes[index].viewSpacePosition.x = x;
            messageBoxes[index].viewSpacePosition.y = y;
            messageBoxes[index].viewSpacePosition.z = z;
            
            result = TRUE;

        }

    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/message", setMessageBoxLineAndRowSizes);

bool setMessageBoxLineAndRowSizes(u16 index, u8 lineCharWidth, u8 visibleRows) {

    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) {

        if (messageBoxes[index].flags & MESSAGE_BOX_ACTIVE) {

            messageBoxes[index].textBoxLineCharWidth = lineCharWidth;
            messageBoxes[index].textBoxVisibleRows = visibleRows;
            
            result = TRUE;
            
        }
    }
    
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/message", setMessageBoxSpacing);

bool setMessageBoxSpacing(u16 index, u8 charSpacing, u8 lineSpacing) {

    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) {

        if (messageBoxes[index].flags & MESSAGE_BOX_ACTIVE) {

            messageBoxes[index].characterSpacing = charSpacing;
            messageBoxes[index].lineSpacing = lineSpacing;
            
            result = TRUE;
            
        }

    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", setMessageBoxSpriteIndices);

bool setMessageBoxSpriteIndices(u16 index, u8 dialogueWindowIndex, u8 overlayIconIndex, u8 characterAvatarIndex) {

    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) {

        if (messageBoxes[index].flags & MESSAGE_BOX_ACTIVE) { 
            
            messageBoxes[index].dialogueWindowIndex = dialogueWindowIndex;
            messageBoxes[index].overlayIconIndex = overlayIconIndex;
            messageBoxes[index].characterAvatarIndex = characterAvatarIndex;
 
            if (messageBoxes[index].dialogueWindowIndex != MESSAGE_BOX_NO_SPRITE) {
                messageBoxes[index].flags |= MESSAGE_BOX_HAS_DIALOGUE_WINDOW;
            } else {
                messageBoxes[index].flags &= ~MESSAGE_BOX_HAS_DIALOGUE_WINDOW;
            }

            if (messageBoxes[index].overlayIconIndex != MESSAGE_BOX_NO_SPRITE) {
                messageBoxes[index].flags |= MESSAGE_BOX_HAS_OVERLAY_ICON;
            } else {
                messageBoxes[index].flags &= ~MESSAGE_BOX_HAS_OVERLAY_ICON;
            }

            if (messageBoxes[index].characterAvatarIndex != MESSAGE_BOX_NO_SPRITE) {
                messageBoxes[index].flags |= MESSAGE_BOX_HAS_CHARACTER_AVATAR;
            } else {
                messageBoxes[index].flags &= ~MESSAGE_BOX_HAS_CHARACTER_AVATAR;
            }

            result = TRUE;
        
        }

    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", setDialogueWindowSprite);

bool setDialogueWindowSprite(u16 index, u16 spriteIndex, u32 romTextureStart, u32 romTextureEnd, u32 romIndexStart, u32 romIndexEnd, u8* vaddrTexture, u16* vaddrPalette, AnimationFrameMetadata* vaddrAnimationFrameMetadata, u8* vaddrTextureToPaletteLookup, u32 vaddrSpritesheetIndex, u16 spriteOffset, u8 flag, f32 x, f32 y, f32 z) {

    bool result = FALSE;

    if (index < 3) {

        dialogueWindows[index].romTextureStart = romTextureStart;
        dialogueWindows[index].romTextureEnd = romTextureEnd;
        dialogueWindows[index].romIndexStart = romIndexStart;
        dialogueWindows[index].romIndexEnd = romIndexEnd;

        dialogueWindows[index].vaddrTexture = vaddrTexture;
        dialogueWindows[index].vaddrPalette = vaddrPalette;
        dialogueWindows[index].vaddrAnimationFrameMetadata = vaddrAnimationFrameMetadata;
        dialogueWindows[index].vaddrTextureToPaletteLookup = vaddrTextureToPaletteLookup;

        dialogueWindows[index].vaddrSpritesheetIndex = vaddrSpritesheetIndex;

        dialogueWindows[index].spriteIndex = spriteIndex;
        dialogueWindows[index].spriteOffset = spriteOffset;

        dialogueWindows[index].flag= flag;

        dialogueWindows[index].coordinates.x = x;
        dialogueWindows[index].coordinates.y = y;
        dialogueWindows[index].coordinates.z = z;
        
        result = TRUE;
        
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", setOverlayIconSprite);

bool setOverlayIconSprite(u16 index, u16 spriteIndex, u32 romTextureStart, u32 romTextureEnd, u32 romIndexStart, u32 romIndexEnd, 
    u8* vaddrTexture, u16* vaddrPalette, AnimationFrameMetadata* vaddrAnimationFrameMetadata, u8* vaddrTextureToPaletteLookup, 
    u32 vaddrSpritesheetIndex, u16 offset, u8 flag, f32 x, f32 y, f32 z) {

    bool result = FALSE;
    
    if (index < 2) {

        overlayIcons[index].romTextureStart = romTextureStart;
        overlayIcons[index].romTextureEnd = romTextureEnd;
        overlayIcons[index].romIndexStart = romIndexStart;
        overlayIcons[index].romIndexEnd = romIndexEnd;

        overlayIcons[index].vaddrTexture = vaddrTexture;
        overlayIcons[index].vaddrPalette = vaddrPalette;
        overlayIcons[index].vaddrAnimationFrameMetadata = vaddrAnimationFrameMetadata;
        overlayIcons[index].vaddrTextureToPaletteLookup = vaddrTextureToPaletteLookup;

        overlayIcons[index].vaddrSpritesheetIndex = vaddrSpritesheetIndex;
        overlayIcons[index].spriteIndex = spriteIndex;

        overlayIcons[index].spriteOffset = offset;
        
        overlayIcons[index].flag = flag;

        overlayIcons[index].coordinates.x = x;
        overlayIcons[index].coordinates.y = y;
        overlayIcons[index].coordinates.z = z;
        
        result = TRUE;
        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", setCharacterAvatarSprite);

bool setCharacterAvatarSprite(u16 index, u16 spriteIndex, u32 romTextureStart, u32 romTextureEnd, 
    u32 romAssetsIndexStart, u32 romAssetsIndexEnd, 
    u32 romSpritesheetIndexStart, u32 romSpritesheetIndexEnd, 
    u8* vaddrTexture1, u8* vaddrTexture2, 
    u16* vaddrPalette, void* vaddrAnimation, 
    void* vaddrSpriteToPalette, void* vaddrSpritesheetIndex, 
    f32 x, f32 y, f32 z) {

    bool result = FALSE;

    if (index == 0) {
        
        characterAvatars[index].romTextureStart = romTextureStart;
        characterAvatars[index].romTextureEnd = romTextureEnd;
        characterAvatars[index].romAssetsIndexStart = romAssetsIndexStart;
        characterAvatars[index].romAssetsIndexEnd = romAssetsIndexEnd;
        characterAvatars[index].romSpritesheetIndexStart = romSpritesheetIndexStart;
        characterAvatars[index].romSpritesheetIndexEnd = romSpritesheetIndexEnd;
  
        characterAvatars[index].vaddrTexture1 = vaddrTexture1;
        characterAvatars[index].vaddrTexture2 = vaddrTexture2;
        characterAvatars[index].vaddrPalette = vaddrPalette;
        characterAvatars[index].vaddrAnimation = vaddrAnimation;
        characterAvatars[index].vaddrSpriteToPalette = vaddrSpriteToPalette;
        characterAvatars[index].vaddrSpritesheetIndex = vaddrSpritesheetIndex;

        characterAvatars[index].spriteIndex = spriteIndex;

        characterAvatars[index].coordinates.x = x;
        characterAvatars[index].coordinates.y = y;
        characterAvatars[index].coordinates.z = z;

        result = TRUE;
        
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", setCharacterAvatarAnimationsPtr);

void setCharacterAvatarAnimationsPtr(u8* animationsPtr) {
    characterAvatarsAnimationsPtr = animationsPtr;
}

//INCLUDE_ASM("asm/nonmatchings/system/message", setMessageBoxButtonMask);

bool setMessageBoxButtonMask(u16 index, u16 buttonMask) {

    bool result = FALSE;

    if (index < MAX_MESSAGE_BOXES) {
        if (messageBoxes[index].flags & MESSAGE_BOX_ACTIVE) {
            messageBoxes[index].buttonMask = buttonMask;
            result = TRUE;
        }
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", setMessageBoxScrollSpeed);

bool setMessageBoxScrollSpeed(u16 index, s16 speed) {

    bool result = FALSE;

    if (index < MAX_MESSAGE_BOXES) {

        if (messageBoxes[index].flags & MESSAGE_BOX_ACTIVE) {
            messageBoxes[index].defaultScrollSpeed = speed;
            result = TRUE;
        }
    }

    return result;
    
}


//INCLUDE_ASM("asm/nonmatchings/system/message", setGameVariableString);

bool setGameVariableString(u16 index, u8* ptr, s8 length) {

    bool result = FALSE;

    if (index < MAX_GAME_VARIABLE_STRINGS) {
        
        gameVariableStrings[index].ptr = ptr;
        gameVariableStrings[index].maxLength = length;

        result = TRUE;

    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", convertNumberToGameVariableString);

// set number string for game variables based on their current quantity
bool convertNumberToGameVariableString(u16 index, u32 number, u8 terminatorType) {
    
    u32 powersOfTen[8] = { 1, 10, 100, 1000, 10000, 100000, 1000000, 10000000 };
    u8 digitCharacterCodes[10] = { char_0, char_1, char_2, char_3, char_4, char_5, char_6, char_7, char_8, char_9 };
    
    u8 digitPosition;
    u8 position;
    bool startedOutputting;
    
    u32 divisor;
    u32 extractedDigit;
    u32 unprocessedDigits;
    
    
    unprocessedDigits = number;
    position = 0;
    startedOutputting = FALSE;
    
    digitPosition = gameVariableStrings[index].maxLength - 1;
    
    do {

        divisor = powersOfTen[digitPosition];
        extractedDigit = unprocessedDigits / divisor;
        unprocessedDigits %= divisor;
        
        // first non-zero significant digit or force output of a 0 if no value
        if (extractedDigit != 0 || digitPosition == 0) {
            startedOutputting = TRUE;
            gameVariableStrings[index].ptr[position] = digitCharacterCodes[extractedDigit];
        } else if (startedOutputting) {
            gameVariableStrings[index].ptr[position] = digitCharacterCodes[extractedDigit];
        } else if (digitPosition == 0) {
            gameVariableStrings[index].ptr[position] = digitCharacterCodes[extractedDigit];
        // leading zeros
        } else if (terminatorType == STANDALONE) {
            gameVariableStrings[index].ptr[position] = char_SPACE;
        } else {
            gameVariableStrings[index].ptr[position] = char_TERMINATOR;
        }

        position++;

    } while (digitPosition--);
    
    return FALSE;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", clearTextBuffer);

void clearTextBuffer(void) {

    u16 i;

    for (i = 0; i < 256; i++) {
        textBuffer[i] = char_SPACE;
    }
    
}
 
//INCLUDE_ASM("asm/nonmatchings/system/message", clearMessageBoxTextBuffer);

bool clearMessageBoxTextBuffer(u16 index) {

    u16 i;
    u16 cellCount;
    u32 temp2;

    bool result = FALSE;

    if (index < MAX_MESSAGE_BOXES) {

        if (messageBoxes[index].flags & MESSAGE_BOX_ACTIVE) {

            cellCount = messageBoxes[index].textBoxLineCharWidth * messageBoxes[index].textBoxVisibleRows;

            if (((messageBoxes[index].flags >> 4) & 3) / 3) {
                cellCount += messageBoxes[index].textBoxLineCharWidth;
            }

            for (i = 0; i < cellCount; i++) {
                textBuffer[messageBoxes[index].totalCharactersProcessed + i] = char_SPACE;
            }
        
            result = TRUE;
            
        }

    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", scrollMessageBoxDown);

bool scrollMessageBoxDown(u16 index) {

    bool result = FALSE;

    if (index < MAX_MESSAGE_BOXES) { 

        if ((messageBoxes[index].flags & MESSAGE_BOX_ACTIVE) && (messageBoxes[index].flags & MESSAGE_BOX_INITIALIZED) && !(messageBoxes[index].flags & (MESSAGE_BOX_SCROLLING_DOWN | MESSAGE_BOX_SCROLLING_UP))) {

            if (messageBoxes[index].totalLinesToPrint + 1 != messageBoxes[index].scrollCount + messageBoxes[index].textBoxVisibleRows) {
 
                initializeInterpolator((Interpolator*)&messageBoxes[index].scrollInterpolator, messageBoxes[index].defaultScrollSpeed, 0);

                messageBoxes[index].flags |= MESSAGE_BOX_SCROLLING_DOWN;
                messageBoxes[index].flags &= ~MESSAGE_BOX_TEXT_END_REACHED;

                messageBoxes[index].currentLineBeingPrinted++;
                
                // handle next line/scroll
                advanceToLine(index, messageBoxes[index].scrollCount + messageBoxes[index].textBoxVisibleRows + 1);
                
                messageBoxes[index].currentCharPtr--;
                
                result = TRUE ;
                
            }
        }
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", scrollMessageBoxUp);

bool scrollMessageBoxUp(u16 index) {

    bool result = FALSE;

    if (index < MAX_MESSAGE_BOXES) { 

        if ((messageBoxes[index].flags & MESSAGE_BOX_ACTIVE) && (messageBoxes[index].flags & MESSAGE_BOX_INITIALIZED) && !(messageBoxes[index].flags & (MESSAGE_BOX_SCROLLING_DOWN | MESSAGE_BOX_SCROLLING_UP))) {

            if (messageBoxes[index].scrollCount) {

                initializeInterpolator((Interpolator*)&messageBoxes[index].scrollInterpolator, messageBoxes[index].defaultScrollSpeed, 0);

                messageBoxes[index].flags |= MESSAGE_BOX_SCROLLING_UP;
                messageBoxes[index].flags &= ~MESSAGE_BOX_TEXT_END_REACHED;

                messageBoxes[index].scrollCount--;
                messageBoxes[index].currentLineBeingPrinted++;
                
                // handle next line/scroll
                advanceToLine(index, messageBoxes[index].scrollCount + messageBoxes[index].textBoxVisibleRows + 1);
                
                messageBoxes[index].currentCharPtr--;
                
                result = TRUE;
                
            }

        }

    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/message", checkMoreLinesToPrint);

bool checkMoreLinesToPrint(u16 index) {

    bool result = FALSE;

    if (index < MAX_MESSAGE_BOXES) { 

        if ((messageBoxes[index].flags & MESSAGE_BOX_ACTIVE) && (messageBoxes[index].flags & MESSAGE_BOX_INITIALIZED)) {
            result = messageBoxes[index].totalLinesToPrint + 1 != messageBoxes[index].scrollCount + messageBoxes[index].textBoxVisibleRows;
        }
        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", checkMessageBoxScrolled);
 
u8 checkMessageBoxScrolled(u16 index) {

    u8 count = 0;

    if (index < MAX_MESSAGE_BOXES) {
        if (messageBoxes[index].flags & MESSAGE_BOX_ACTIVE && messageBoxes[index].flags & MESSAGE_BOX_INITIALIZED) {
            count = messageBoxes[index].scrollCount != 0;
        }
    }

    return count;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", updateScrollDownAnimation);

void updateScrollDownAnimation(u16 index) {

    calculateInterpolatorStep((Interpolator*)&messageBoxes[index].scrollInterpolator);

    // FIXME: probably a u16 return value
    if ((u16)getInterpolatorValue((Interpolator*)&messageBoxes[index].scrollInterpolator) >= messageBoxes[index].fontContext.characterCellHeight + messageBoxes[index].lineSpacing) {

        messageBoxes[index].flags &= ~MESSAGE_BOX_SCROLLING_DOWN;
         
        initializeInterpolator((Interpolator*)&messageBoxes[index].scrollInterpolator, 0, 0);
 
        messageBoxes[index].scrollCount++;
        messageBoxes[index].currentLineBeingPrinted--;
        
    }
       
}

//INCLUDE_ASM("asm/nonmatchings/system/message", updateScrollUpAnimation);

void updateScrollUpAnimation(u16 index) {

    calculateInterpolatorStep((Interpolator*)&messageBoxes[index].scrollInterpolator);

    if ((u16)getInterpolatorValue((Interpolator*)&messageBoxes[index].scrollInterpolator) >= messageBoxes[index].fontContext.characterCellHeight + messageBoxes[index].lineSpacing) {

        messageBoxes[index].flags &= ~MESSAGE_BOX_SCROLLING_UP;
        
        initializeInterpolator((Interpolator*)&messageBoxes[index].scrollInterpolator, 0, 0);

        messageBoxes[index].currentLineBeingPrinted--;
        
    }

}


//INCLUDE_ASM("asm/nonmatchings/system/message", countTextLines);

u8 countTextLines(u16 index, u16 textIndex) {
    
    u8 result = 0;
    
    bool done = FALSE;
    
    u8 lineCharCount = 0;
    u8 lineCount = 0;
    
    u8 i;
    u8 gameVariableStringIndex;
    
    messageBoxes[index].currentCompressionControlByte = 0;
    messageBoxes[index].compressionBitIndex = 0;
    messageBoxes[index].maxCharsPerLine = 0;
    messageBoxes[index].totalLines = 0;
    messageBoxes[index].currentCharPtr = messageBoxes[index].textBufferBase;
    
    do {

        switch (readCompressedCharacter(index)) {

            case CHARACTER_CONTROL_LINEBREAK:

                if (messageBoxes[index].maxCharsPerLine < lineCharCount) {
                    messageBoxes[index].maxCharsPerLine = lineCharCount;
                }

                lineCharCount = 0;
                result += 1;
                lineCount++;

                break;

            case CHARACTER_CONTROL_SOFTBREAK:
                result += 1;
                lineCount++;
                break;

            case CHARACTER_CONTROL_TEXT_END:

                if (messageBoxes[index].maxCharsPerLine < lineCharCount) {
                    messageBoxes[index].maxCharsPerLine = lineCharCount;
                }

                done = TRUE;
                lineCount++;

                break;

            case CHARACTER_CONTROL_INSERT_GAME_VARIABLE:

                gameVariableStringIndex = *messageBoxes[index].currentCharPtr;
                messageBoxes[index].currentCharPtr++;
                
                if (gameVariableStrings[gameVariableStringIndex].ptr[0] != char_TERMINATOR) {
                    
                    i = 0;
                    
                    while ((gameVariableStrings[gameVariableStringIndex].ptr[i] != char_TERMINATOR) && (i < gameVariableStrings[gameVariableStringIndex].maxLength)) {
                        i++;
                        // get length of string
                        lineCharCount++;
                    }

                }

                break;

            case CHARACTER_CONTROL_WAIT:
            case CHARACTER_CONTROL_CHARACTER_AVATAR:
                messageBoxes[index].currentCharPtr++;
                break;

            default:
                lineCharCount++;
                break;

        }

    } while (!done);
    
    messageBoxes[index].totalLines = lineCount;
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", advanceToLine);

void advanceToLine(u16 index, u8 linesToSkip) {
    
    u8 i;
    u8 position;
    u16 character;

    bool processingGameVariableString = FALSE;

    i = 0;
    
    messageBoxes[index].currentCompressionControlByte = 0;
    messageBoxes[index].compressionBitIndex = 0;

    messageBoxes[index].currentCharPtr = messageBoxes[index].textBufferBase;
    
    while (i < linesToSkip) {

        if (processingGameVariableString) {
            
            position++;
            
            while ((gameVariableStrings[messageBoxes[index].gameVariableStringIndex].ptr[position] == char_TERMINATOR) && (position < gameVariableStrings[messageBoxes[index].gameVariableStringIndex].maxLength)) {
                position++;
            }
            
            character = char_SPACE;
            
            if (position == gameVariableStrings[messageBoxes[index].gameVariableStringIndex].maxLength) {
                processingGameVariableString = FALSE;
            }
            
        } else {
            // loop back to here until done
            character = readCompressedCharacter(index);
        }
        
        // handle control character
        switch (character) {

            case CHARACTER_CONTROL_TEXT_END:
                i = linesToSkip;
                break;

            case CHARACTER_CONTROL_LINEBREAK:
                i++;
                break;

            case CHARACTER_CONTROL_SOFTBREAK:
                i++;
                break;

            case CHARACTER_CONTROL_INSERT_GAME_VARIABLE:
                position = 0;
                processingGameVariableString = TRUE;
                messageBoxes[index].currentCharPtr++;
                break;

            case CHARACTER_CONTROL_WAIT:
                messageBoxes[index].currentCharPtr++;
                break;

            case CHARACTER_CONTROL_CHARACTER_AVATAR:
                messageBoxes[index].currentCharPtr++;
                break;

        }

    }

}

//INCLUDE_ASM("asm/nonmatchings/system/message", processText);

void processText(u16 index) {
    
    u8* originalCharPtr;
    
    u8 characterPositionOnLine;
    u8 currentLine;
    
    u8 gameVariableStringIndex;
    u8 gameVariableStringPosition;
    u8 gameVariableStringLength;
    bool processingGameVariableString;
    
    u16 character;
    u8 renderMode;
    u16 bufferPosition;
    
    switch ((messageBoxes[index].flags >> 4) & 3) {
            
        case TEXT_RENDER_MODE_CHARACTER:
            renderMode = TEXT_RENDER_MODE_CHARACTER;
            break;
        case TEXT_RENDER_MODE_LINE:
            renderMode = TEXT_RENDER_MODE_LINE;
            break;
        case TEXT_RENDER_MODE_INSTANT:
            renderMode = TEXT_RENDER_MODE_INSTANT;
            break;
        case TEXT_RENDER_MODE_MANUAL_SCROLL:
            renderMode = TEXT_RENDER_MODE_MANUAL_SCROLL;
            break;

    }

    originalCharPtr = messageBoxes[index].currentCharPtr;
    
    characterPositionOnLine = 0;
    
    advanceToLine(index, messageBoxes[index].scrollCount);

    currentLine = 0;
    processingGameVariableString = FALSE;

    while (messageBoxes[index].currentCharPtr < originalCharPtr || processingGameVariableString) {
        
        if (processingGameVariableString) {

            character = gameVariableStrings[gameVariableStringIndex].ptr[gameVariableStringPosition];
            gameVariableStringPosition++;
            
            while (gameVariableStrings[gameVariableStringIndex].ptr[gameVariableStringPosition] == char_TERMINATOR && 
                   gameVariableStringPosition < gameVariableStrings[gameVariableStringIndex].maxLength) {
                gameVariableStringPosition++;
            }
            
            if (character != char_TERMINATOR) {
                character += CHARACTER_FONT_INDEX_OFFSET;
            } else {
                character = CHARACTER_NONE;
            }
            
            if (gameVariableStringPosition == gameVariableStringLength) {
                processingGameVariableString = FALSE;
            }
            
        } else {
            character = readCompressedCharacter(index);
        }

        switch (character) {

            case CHARACTER_CONTROL_LINEBREAK:
                characterPositionOnLine = 0;
                currentLine++;
                break;
            
            // clear and start new line (overwrite text box)
            case CHARACTER_CONTROL_SOFTBREAK:

                clearMessageBoxTextBuffer(index);
                characterPositionOnLine = 0;
                currentLine = 0;
                break;
                    
            case CHARACTER_CONTROL_TEXT_END:

                if (renderMode == TEXT_RENDER_MODE_MANUAL_SCROLL) {
                    
                    messageBoxes[index].currentCharPtr--;
                    
                } else if (!(messageBoxes[index].flags & MESSAGE_BOX_WAITING_AT_TEXT_END) || 
                          (messageBoxes[index].savedCharPtr != messageBoxes[index].currentCharPtr)) {
                    
                    characterPositionOnLine = 0;
                    currentLine++;
                    
                }
                
                break;

            case CHARACTER_CONTROL_WAIT:
                messageBoxes[index].currentCharPtr++;
                break;

            // set up game variable printing
            case CHARACTER_CONTROL_INSERT_GAME_VARIABLE:
                
                if (messageBoxes[index].gameVariableStringPtr == messageBoxes[index].currentCharPtr) {
                    
                    messageBoxes[index].currentCharPtr++;
                    gameVariableStringIndex = messageBoxes[index].gameVariableStringIndex;
                    gameVariableStringLength = messageBoxes[index].gameVariableStringLength;
                    processingGameVariableString = 2;
                    
                } else {
                    
                    gameVariableStringIndex = *messageBoxes[index].currentCharPtr;
                    messageBoxes[index].currentCharPtr++;
                    gameVariableStringLength = gameVariableStrings[gameVariableStringIndex].maxLength;
                    processingGameVariableString = TRUE;
                }

                gameVariableStringPosition = 0;
                
                break;

            case CHARACTER_CONTROL_CHARACTER_AVATAR:
                messageBoxes[index].currentCharPtr++;
                break;
            
            // update text buffer, converting from ROM char to font index 
            default:
                textBuffer[messageBoxes[index].totalCharactersProcessed + 
                                   (currentLine * messageBoxes[index].textBoxLineCharWidth) + 
                                   characterPositionOnLine] = character - CHARACTER_FONT_INDEX_OFFSET;
                
                characterPositionOnLine++;

                break;

            case CHARACTER_CONTROL_WAIT_WITH_ICON:
            case CHARACTER_NONE:
                break;

        }
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", updateMessageBoxText);

void updateMessageBoxText(u16 index) {
    
    Swap16 swap;

    u8 lastRowOffset;
    u8 temp2;

    u16 character;

    u8 animationIndex;

    u8 renderMode;
    u8 currentLine;
        
    bool continueProcessing;
        
    switch ((messageBoxes[index].flags >> 4) & 3) {
                
        case TEXT_RENDER_MODE_CHARACTER:
            renderMode = TEXT_RENDER_MODE_CHARACTER;
            break;
        case TEXT_RENDER_MODE_LINE:
            renderMode = TEXT_RENDER_MODE_LINE;
            break;
        case TEXT_RENDER_MODE_INSTANT:
            renderMode = TEXT_RENDER_MODE_INSTANT;
            break;
        case TEXT_RENDER_MODE_MANUAL_SCROLL:
            renderMode = TEXT_RENDER_MODE_MANUAL_SCROLL;
            break;
                
    }

    lastRowOffset = (((messageBoxes[index].flags >> 4) & 3) / 3) ^ 1;
    
    continueProcessing = FALSE;
    
    while (!continueProcessing) {
        
        if (messageBoxes[index].flags & MESSAGE_BOX_PROCESSING_GAME_VARIABLE) {
            
            character = readGameVariableChar(index);
            
            if (character == char_TERMINATOR) {
                character = CHARACTER_NONE;
            } else {
                character += CHARACTER_FONT_INDEX_OFFSET;
            }
            
        } else if ((messageBoxes[index].flags & MESSAGE_BOX_WAITING_WITH_ICON) || (messageBoxes[index].flags & MESSAGE_BOX_WAITING_AT_TEXT_END)) {
            
            if (messageBoxes[index].flags & MESSAGE_BOX_WAITING_WITH_ICON) {
                character = CHARACTER_CONTROL_WAIT_WITH_ICON;
            } else {
                character = CHARACTER_CONTROL_TEXT_END;
            }
            
        } else {
            character = readCompressedCharacter(index);
        }
        
        switch (character) {
            
            case CHARACTER_CONTROL_LINEBREAK:
                
                currentLine = messageBoxes[index].currentLineBeingPrinted;
                
                // Check if need to scroll
                if (currentLine >= (messageBoxes[index].textBoxVisibleRows - lastRowOffset)) {
                    
                    if (renderMode != TEXT_RENDER_MODE_MANUAL_SCROLL) {
                                
                        if (checkButtonHeld(CONTROLLER_1, messageBoxes[index].buttonMask) || (renderMode == TEXT_RENDER_MODE_INSTANT)) {
                            // fast scroll if button held
                            initializeInterpolator(&messageBoxes[index].scrollInterpolator, 4, 0);
                        } else {
                            // default scroll speed
                            initializeInterpolator(&messageBoxes[index].scrollInterpolator, messageBoxes[index].defaultScrollSpeed, 0);
                        }
                        
                        messageBoxes[index].flags |= MESSAGE_BOX_SCROLLING_DOWN;
                        messageBoxes[index].currentLineBeingPrinted++;
                                
                    } else {
                        messageBoxes[index].flags |= MESSAGE_BOX_TEXT_END_REACHED;
                    }
                        
                    temp2 = renderMode;
                    temp2 -= 2;
                    
                    if (temp2 < 2) {
                        continueProcessing = TRUE;
                    }
                        
                } else {
                    messageBoxes[index].currentLineBeingPrinted++;
                }   
            
                messageBoxes[index].currentCharCountOnLine = 0;
                
                if (renderMode < TEXT_RENDER_MODE_INSTANT) {
                    continueProcessing = TRUE;
                }
                
                break;
                    
            case CHARACTER_CONTROL_SOFTBREAK:
                    
                clearMessageBoxTextBuffer(index);
                
                messageBoxes[index].currentCharCountOnLine = 0;
                messageBoxes[index].scrollCount += messageBoxes[index].currentLineBeingPrinted + 1;
                messageBoxes[index].currentLineBeingPrinted = 0;
                
                continueProcessing = TRUE;
                
                break;
                    
            case CHARACTER_CONTROL_TEXT_END:
                
                if (renderMode == TEXT_RENDER_MODE_MANUAL_SCROLL) {
                    messageBoxes[index].flags |= MESSAGE_BOX_TEXT_END_REACHED;
                } else {
                
                    messageBoxes[index].flags |= MESSAGE_BOX_WAITING_AT_TEXT_END;
                    messageBoxes[index].savedCharPtr = messageBoxes[index].currentCharPtr;
                    
                    if ((messageBoxes[index].flags & MESSAGE_BOX_HAS_OVERLAY_ICON) && !(messageBoxes[index].flags & MESSAGE_BOX_MODE_NO_INPUT)) {
                        
                        startSpriteAnimation(overlayIcons[messageBoxes[index].overlayIconIndex].spriteIndex, 
                                overlayIcons[messageBoxes[index].overlayIconIndex + 1].spriteOffset, 
                                overlayIcons[messageBoxes[index].overlayIconIndex + 1].flag
                        );
                        
                        setSpriteViewSpacePosition(overlayIcons[messageBoxes[index].overlayIconIndex].spriteIndex, 
                        messageBoxes[index].viewSpacePosition.x + overlayIcons[messageBoxes[index].overlayIconIndex].coordinates.x,
                            messageBoxes[index].viewSpacePosition.y + overlayIcons[messageBoxes[index].overlayIconIndex].coordinates.y,
                            messageBoxes[index].viewSpacePosition.z + overlayIcons[messageBoxes[index].overlayIconIndex].coordinates.z + 1.0f);
                            
                    }
                    
                    if ((messageBoxes[index].flags & MESSAGE_BOX_BUTTON_PRESSED) || (messageBoxes[index].flags & MESSAGE_BOX_SILENT)) {
                        
                        // FIXME: dead code
                        __asm__ __volatile__("" : : : "memory");
                        
                        messageBoxes[index].flags &= ~MESSAGE_BOX_WAITING_AT_TEXT_END;
                        messageBoxes[index].flags |= MESSAGE_BOX_TEXT_COMPLETE;
                        
                        if (!(messageBoxes[index].flags & MESSAGE_BOX_MODE_KEEP_ANIMATION)) {
                            resetMessageBoxAnimation(index);
                        }
                        
                        resetAnimationState(overlayIcons[messageBoxes[index].overlayIconIndex].spriteIndex);
                        
                        // play close sound effect
                        if (!(messageBoxes[index].flags & MESSAGE_BOX_SILENT) && (messageBoxes[index].characterPrintSfx != MESSAGE_BOX_NO_SFX)) {
                            setSfx(messageBoxes[index].messageCloseSfx + 1);
                            setSfxVolume(messageBoxes[index].messageCloseSfx + 1, 128);
                        }
                        
                    }
                }
                
                messageBoxes[index].currentCharCountOnLine = 0;
                continueProcessing = TRUE;
                
                break;
                
            case CHARACTER_CONTROL_WAIT:
                
                initializeInterpolator(&messageBoxes[index].textInterpolator, -(s16)*messageBoxes[index].currentCharPtr, 0);
                
                messageBoxes[index].currentCharPtr++;
                messageBoxes[index].flags |= MESSAGE_BOX_NEEDS_INTERPOLATOR_INIT;
                continueProcessing = TRUE;
                
                break;
                
            case CHARACTER_CONTROL_WAIT_WITH_ICON:
                
                messageBoxes[index].flags |= MESSAGE_BOX_WAITING_WITH_ICON;
                messageBoxes[index].savedCharPtr = messageBoxes[index].currentCharPtr;
                
                if (messageBoxes[index].flags & MESSAGE_BOX_HAS_OVERLAY_ICON) {
                    
                    startSpriteAnimation(overlayIcons[messageBoxes[index].overlayIconIndex].spriteIndex, overlayIcons[messageBoxes[index].overlayIconIndex].spriteOffset, overlayIcons[messageBoxes[index].overlayIconIndex].flag);
                    setSpriteViewSpacePosition(overlayIcons[messageBoxes[index].overlayIconIndex].spriteIndex,
                    messageBoxes[index].viewSpacePosition.x + overlayIcons[messageBoxes[index].overlayIconIndex].coordinates.x,
                    messageBoxes[index].viewSpacePosition.y + overlayIcons[messageBoxes[index].overlayIconIndex].coordinates.y,
                    messageBoxes[index].viewSpacePosition.z + overlayIcons[messageBoxes[index].overlayIconIndex].coordinates.z + 1.0f);
                
                }
                
                if (messageBoxes[index].flags & MESSAGE_BOX_BUTTON_PRESSED) {
                    
                    messageBoxes[index].flags &= ~MESSAGE_BOX_BUTTON_PRESSED;
                    messageBoxes[index].flags &= ~MESSAGE_BOX_WAITING_WITH_ICON;
                    
                    resetAnimationState(overlayIcons[messageBoxes[index].overlayIconIndex].spriteIndex);
                    
                    if (messageBoxes[index].characterPrintSfx != MESSAGE_BOX_NO_SFX) {
                        setSfx(messageBoxes[index].messageOpenSfx + 1);
                        setSfxVolume(messageBoxes[index].messageOpenSfx + 1, 128);
                    }
                    
                } else {
                    continueProcessing = TRUE;
                }
                
                break;
                
            case CHARACTER_CONTROL_LOAD_TEXT:
                
                // Read dialogue index (2 bytes, little endian)
                swap.byte[1] = *messageBoxes[index].currentCharPtr;
                messageBoxes[index].currentCharPtr++;
                swap.byte[0] = *messageBoxes[index].currentCharPtr;
                messageBoxes[index].currentCharPtr++;
                
                messageBoxes[index].textIndex = swap.halfword;
                
                // Reset text state
                messageBoxes[index].currentCompressionControlByte = 0;
                messageBoxes[index].compressionBitIndex = 0;
                messageBoxes[index].currentCharCountOnLine = 0;
                messageBoxes[index].currentLineBeingPrinted = 0;
                messageBoxes[index].scrollCount = 0;
                messageBoxes[index].totalLinesToPrint = 0;
                
                messageBoxes[index].currentCharPtr = messageBoxes[index].textBufferBase;
                
                break;
                
            case CHARACTER_CONTROL_UNUSED:
                break;
            
            case CHARACTER_CONTROL_INSERT_GAME_VARIABLE:

                messageBoxes[index].gameVariableStringPtr = messageBoxes[index].currentCharPtr;
                
                swap.byte[0] = *messageBoxes[index].currentCharPtr;
                
                messageBoxes[index].currentCharPtr++;
                
                messageBoxes[index].gameVariableStringIndex = swap.byte[0];
                
                messageBoxes[index].gameVariableStringLength = 0;
                
                messageBoxes[index].flags |= MESSAGE_BOX_PROCESSING_GAME_VARIABLE;
                
                break;
                
            case CHARACTER_CONTROL_WAIT_ALTERNATE: 
            
                messageBoxes[index].flags |= MESSAGE_BOX_WAITING_AT_TEXT_END;
                messageBoxes[index].savedCharPtr = messageBoxes[index].currentCharPtr;
                
                if (messageBoxes[index].flags & MESSAGE_BOX_BUTTON_PRESSED) {
                    messageBoxes[index].flags = (messageBoxes[index].flags & ~MESSAGE_BOX_WAITING_AT_TEXT_END) | MESSAGE_BOX_TEXT_COMPLETE;
                } else {
                    continueProcessing = TRUE;
                }
            
                break;
                
            case CHARACTER_CONTROL_CHARACTER_AVATAR:
                
                animationIndex = *messageBoxes[index].currentCharPtr;
                messageBoxes[index].currentCharPtr++;
                
                resetAnimationState(characterAvatars[messageBoxes[index].characterAvatarIndex].spriteIndex);
                startSpriteAnimation(characterAvatars[messageBoxes[index].characterAvatarIndex].spriteIndex, characterAvatarsAnimationsPtr[animationIndex], 0);
                
                setSpriteViewSpacePosition(characterAvatars[messageBoxes[index].characterAvatarIndex].spriteIndex,
                    messageBoxes[index].viewSpacePosition.x + characterAvatars[messageBoxes[index].characterAvatarIndex].coordinates.x,
                    messageBoxes[index].viewSpacePosition.y + characterAvatars[messageBoxes[index].characterAvatarIndex].coordinates.y,
                    messageBoxes[index].viewSpacePosition.z + characterAvatars[messageBoxes[index].characterAvatarIndex].coordinates.z - 1.0f);
                    
                break;
                
            case CHARACTER_NONE:
                break;

            case 10:
                break;
                
            default:
                
                textBuffer[messageBoxes[index].totalCharactersProcessed + 
                    (messageBoxes[index].currentLineBeingPrinted * messageBoxes[index].textBoxLineCharWidth) + 
                    messageBoxes[index].currentCharCountOnLine] = character - CHARACTER_FONT_INDEX_OFFSET;
                
                messageBoxes[index].currentCharCountOnLine++;
                
                if (renderMode != TEXT_RENDER_MODE_CHARACTER) break;
                
                if (messageBoxes[index].characterPrintSfx != MESSAGE_BOX_NO_SFX) {
                    
                    // skip space characters
                    if ((character - CHARACTER_FONT_INDEX_OFFSET) != char_SPACE) {
                            
                        setSfx(messageBoxes[index].characterPrintSfx + 1);
                        setSfxVolume(messageBoxes[index].characterPrintSfx + 1, 128);
                        
                    }
            
                }
        
                continueProcessing = TRUE;
            
                break;
                
        }
            
    } 
    
    calculateInterpolatorStep((Interpolator*)&messageBoxes[index].textInterpolator);
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", readCompressedCharacter);

u16 readCompressedCharacter(u16 index) {
    
    u8 controlByteBitMasks[8] = { 0x80, 0x40, 0x20, 0x10, 8, 4, 2, 1 };

    u16 character;
    
    Swap16 swap;
    

    // every 8 characters, store control byte (which determines how to read 8 character stream)
    if ((messageBoxes[index].compressionBitIndex % 8) == 0) {
        messageBoxes[index].currentCompressionControlByte = *messageBoxes[index].currentCharPtr;        
        messageBoxes[index].currentCharPtr++;
    }
    
    // get two-byte value if needed
    if (messageBoxes[index].currentCompressionControlByte & controlByteBitMasks[messageBoxes[index].compressionBitIndex % 8]) {
        
        swap.byte[1] = *messageBoxes[index].currentCharPtr;
        messageBoxes[index].currentCharPtr++;
        
        swap.byte[0] = *messageBoxes[index].currentCharPtr;
        messageBoxes[index].currentCharPtr++;
        
        character = swap.halfword;
        
    } else {
        character = *messageBoxes[index].currentCharPtr; 
        messageBoxes[index].currentCharPtr++;
    }

    // only reset on new text
    messageBoxes[index].compressionBitIndex++;

    return character;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", readGameVariableChar);

u8 readGameVariableChar(u16 index) {

    u8 result;

    result = gameVariableStrings[messageBoxes[index].gameVariableStringIndex].ptr[messageBoxes[index].gameVariableStringLength];
    
    messageBoxes[index].gameVariableStringLength++;
    
    while (gameVariableStrings[messageBoxes[index].gameVariableStringIndex].ptr[messageBoxes[index].gameVariableStringLength] == char_TERMINATOR 
        && messageBoxes[index].gameVariableStringLength < gameVariableStrings[messageBoxes[index].gameVariableStringIndex].maxLength) {
       
        messageBoxes[index].gameVariableStringLength++;
    
    } 

    if (messageBoxes[index].gameVariableStringLength == gameVariableStrings[messageBoxes[index].gameVariableStringIndex].maxLength) {
        messageBoxes[index].flags &= ~MESSAGE_BOX_PROCESSING_GAME_VARIABLE;
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", getTextAddress);

// returns rom address for text
u32 getTextAddress(u16 index, u16 textIndex) {

    u32 result = textAddresses[messageBoxes[index].textAddressesIndex].romTextStart;

    result += textAddresses[messageBoxes[index].textAddressesIndex].indexVaddr[textIndex];

    return result;
    
}

static inline void swapTop(u8* source, u8* dest) {

    u8 temp;
    
    // 0xC0 = 1100 0000
    // 0x30 = 0011 0000

    // 1100 0000 --> 0011 0000
    temp = ((*source) & 0xC0) >> 2;
    *dest = temp;
    // 0011 0000 --> 0000 0011
    *dest |= ((*source) & 0x30) >> 4;
    
}

static inline void swapBottom(u8* source, u8* dest) {

    u8 temp;

    // 0xC = 1100
    // 0x3 = 0011

    // 1100 --> 0011 0000
    temp = ((*source) & 0xC) << 2;
    *dest = temp;
    *dest |= *source & 3;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", unpackFontCI2Data);

// outputs CI2 data (pixel values range from 0-3, corresponding to one of four palettes)
void unpackFontCI2Data(u16 characterIndex, MessageBoxFont* fontContext, u8 outputBuffer[]) {

    u8 i;

    u8 *source;
    u8 *out;

    source = fontContext->compressedCI2FontData + 3;

    source = &source[characterIndex * 0x40];
    
    out = outputBuffer; 
    
    i = 0;
    
    if (fontContext->characterCellWidth) {

        // process 4 bytes, output 8
        do {

            // byte 1
            swapTop(source, out);
            swapBottom(source, ++out);
            source--;

            // byte 2
            swapTop(source, ++out);
            swapBottom(source, ++out);
            source--;

            // byte 3
            swapTop(source, ++out);
            swapBottom(source, ++out);
            source--;

            // byte 4; only process top nibble
            swapTop(source, ++out);
            
            // skip last nibble
            source += 7;
            out++;
            
            i++;
            
        } while (i < fontContext->characterCellWidth);

    }
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", setupMessageBoxScissor);

Gfx* setupMessageBoxScissor(Gfx* dl, MessageBox* messageBox) {

    u16 ulx, uly, lrx, lry;
    u16 halfCellSize;
    

    *dl++ = (Gfx)gsDPSetCombineMode(G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
    *dl++ = (Gfx)gsDPSetRenderMode(G_RM_TEX_EDGE, G_RM_TEX_EDGE2);

    halfCellSize = (messageBox->fontContext.characterCellWidth / 2);

    ulx = messageBox->viewSpacePosition.x + 160.0f - halfCellSize - ((messageBox->textBoxLineCharWidth * messageBox->fontContext.characterCellWidth) / 2) + halfCellSize - ((messageBox->textBoxLineCharWidth * messageBox->characterSpacing) / 2);

    halfCellSize = (messageBox->fontContext.characterCellHeight / 2);

    uly = 120.0f - messageBox->viewSpacePosition.y - halfCellSize - (messageBox->textBoxVisibleRows * messageBox->fontContext.characterCellHeight / 2) + halfCellSize - (messageBox->textBoxVisibleRows * messageBox->lineSpacing / 2);
    
    lrx = ulx  + (messageBox->textBoxLineCharWidth * messageBox->fontContext.characterCellWidth) 
        + (messageBox->textBoxLineCharWidth * messageBox->characterSpacing);

    lry = uly + (messageBox->textBoxVisibleRows * messageBox->fontContext.characterCellHeight) 
        + (messageBox->textBoxVisibleRows * messageBox->lineSpacing);

    *dl++ = (Gfx)gsDPSetScissor(G_SC_NON_INTERLACE, ulx, uly, lrx, lry);

    *dl++ = (Gfx)gsDPSetTextureFilter(G_TF_BILERP);

    return dl++;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", renderMessageBoxLine);

Gfx* renderMessageBoxLine(Gfx* dl, MessageBox* messageBox, u8 lineNumber, s32 totalProcessedCharacterCount) {

    FontBitmap sprite;
    
    
    u16 charOffset;

    u32 flags;

    u16 characterCount = 0;
    u8 i = 0;
    
    u32 i2;
    
    while (i < messageBox->textBoxLineCharWidth) {

        // FIXME: seems fake
        i2 = i; 
        charOffset = i2 + (lineNumber * messageBox->textBoxLineCharWidth);
        
        unpackFontCI2Data(
            textBuffer[messageBox->totalCharactersProcessed + charOffset], 
            &messageBox->fontContext.compressedCI2FontData, 
            fontTexturesBuffer[gGraphicsBufferIndex][messageBox->totalCharactersProcessed + charOffset].timg
        );
        
        if (messageBox->flags & MESSAGE_BOX_INITIALIZED) {

            flags = (BITMAP_ANCHOR_H(SPRITE_ANCHOR_CENTER) | BITMAP_ANCHOR_V(SPRITE_ANCHOR_CENTER) | BITMAP_AXIS(SPRITE_BILLBOARD_XY) | BITMAP_BLEND(SPRITE_BLEND_OPAQUE));

            setupBitmapVertices(
                &fontVertices[gGraphicsBufferIndex][messageBox->totalCharactersProcessed + charOffset][0],
                messageBox->fontContext.characterCellWidth,
                messageBox->fontContext.characterCellHeight,
                messageBox->fontContext.characterCellHeight,
                0,
                0,
                0,
                ((messageBox->fontContext.characterCellWidth + messageBox->characterSpacing)*i),
                0,
                flags,
                messageBox->currentRGBA.r,
                messageBox->currentRGBA.g,
                messageBox->currentRGBA.b,
                messageBox->currentRGBA.a
            );

            sprite.timg = fontTexturesBuffer[gGraphicsBufferIndex][messageBox->totalCharactersProcessed + charOffset].timg;

            setBitmapFormatAndSize((BitmapObject*)&sprite, messageBox->fontContext.fontPalettePtr);

            sprite.width = messageBox->fontContext.characterCellWidth;
            sprite.height = messageBox->fontContext.characterCellHeight;
            sprite.fmt = G_IM_FMT_CI; // CI2
            sprite.pixelSize = G_IM_SIZ_4b;

            dl = loadBitmapTexture(dl, (BitmapObject*)&sprite, 0, sprite.height);
            
            *dl++ = (Gfx)gsSPVertex(&fontVertices[gGraphicsBufferIndex][messageBox->totalCharactersProcessed + charOffset][0], 4, 0);
            
            *dl++ = (Gfx)gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0);
            *dl++ = (Gfx)gsDPPipeSync();
            
        }

        characterCount++;
        i++;

    }

    *dl++ = (Gfx)gsDPPipeSync();
    *dl++ = (Gfx)gsSPEndDisplayList();

    messageBox->charactersProcessedPerLine += characterCount;
    
    return dl++;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", addMessageCharSceneNode);

void addMessageCharSceneNode(MessageBox* messageBox, u8 line, Gfx* dl) {

    Vec3f vec;

    f32 scrollStartOffset, scrollOffset;
    u16 sceneNodeIndex;
    
    if (messageBox->flags & MESSAGE_BOX_SCROLLING_UP) {
        scrollStartOffset = messageBox->fontContext.characterCellHeight + messageBox->lineSpacing;
    } else {
        scrollStartOffset = 0.0f;
    }

    if (messageBox->flags & MESSAGE_BOX_SCROLLING_UP) {
        scrollOffset = -(f32)getInterpolatorValue((Interpolator*)&messageBox->scrollInterpolator);
    } else {
        scrollOffset = getInterpolatorValue((Interpolator*)&messageBox->scrollInterpolator);
    }
    
    sceneNodeIndex = addSceneNode(dl, (0x8 | SCENE_NODE_TRANSFORM_EXEMPT));
    
    vec.x = messageBox->viewSpacePosition.x 
        - ((messageBox->textBoxLineCharWidth * messageBox->fontContext.characterCellWidth) / 2) 
        + (messageBox->fontContext.characterCellWidth / 2) 
        - ((messageBox->textBoxLineCharWidth * messageBox->characterSpacing) / 2);

    vec.y = messageBox->viewSpacePosition.y + scrollOffset + scrollStartOffset
        + (-line * messageBox->fontContext.characterCellHeight)
        + (-line * messageBox->lineSpacing) 
        + ((messageBox->textBoxVisibleRows * messageBox->fontContext.characterCellHeight) / 2)
        - (messageBox->fontContext.characterCellHeight / 2)
        + ((messageBox->textBoxVisibleRows * messageBox->lineSpacing) / 2);

    vec.z = messageBox->viewSpacePosition.z + 16.0f;

    addSceneNodePosition(sceneNodeIndex, vec.x, vec.y, vec.z);
    
}


static inline u8 updateMessageBoxRGBA(u16 i) {
    
    // bug: never initialized
    u8 count;

    if (messageBoxes[i].currentRGBA.r < messageBoxes[i].targetRGBA.r) {

        messageBoxes[i].currentRGBA.r += messageBoxes[i].deltaRGBA.r;
        
            if (messageBoxes[i].currentRGBA.r >= messageBoxes[i].targetRGBA.r) {
                messageBoxes[i].currentRGBA.r = messageBoxes[i].targetRGBA.r;
            } else {
                count++;
        }

    }

    if (messageBoxes[i].currentRGBA.r > messageBoxes[i].targetRGBA.r) {
        
        messageBoxes[i].currentRGBA.r -= messageBoxes[i].deltaRGBA.r;

        if (messageBoxes[i].currentRGBA.r <= messageBoxes[i].targetRGBA.r) {
                messageBoxes[i].currentRGBA.r = messageBoxes[i].targetRGBA.r;
            } else {
                count++;
            }
            
    }
    
    if (messageBoxes[i].currentRGBA.g < messageBoxes[i].targetRGBA.g) {
        
        messageBoxes[i].currentRGBA.g += messageBoxes[i].deltaRGBA.g;
        
        if (messageBoxes[i].currentRGBA.g >= messageBoxes[i].targetRGBA.g) {
            messageBoxes[i].currentRGBA.g = messageBoxes[i].targetRGBA.g;
            } else {
                count++;
            }
            
    }

    if (messageBoxes[i].currentRGBA.g > messageBoxes[i].targetRGBA.g) {
        
        messageBoxes[i].currentRGBA.g -= messageBoxes[i].deltaRGBA.g;
        
        if (messageBoxes[i].currentRGBA.g <= messageBoxes[i].targetRGBA.g) {
            messageBoxes[i].currentRGBA.g = messageBoxes[i].targetRGBA.g;
        } else {
            count++;
        }
        
    }

    if (messageBoxes[i].currentRGBA.b < messageBoxes[i].targetRGBA.b) {
        
        messageBoxes[i].currentRGBA.b += messageBoxes[i].deltaRGBA.b;
        
        if (messageBoxes[i].currentRGBA.b >= messageBoxes[i].targetRGBA.b) {
            messageBoxes[i].currentRGBA.b = messageBoxes[i].targetRGBA.b;
        } else {
            count++;
        }
    
    }

    if (messageBoxes[i].currentRGBA.b > messageBoxes[i].targetRGBA.b) {
        
        messageBoxes[i].currentRGBA.b -= messageBoxes[i].deltaRGBA.b;
        
        if (messageBoxes[i].currentRGBA.b <= messageBoxes[i].targetRGBA.b) {
            messageBoxes[i].currentRGBA.b = messageBoxes[i].targetRGBA.b;
        } else {
            count++;
        }
        
    }
    
    if (messageBoxes[i].currentRGBA.a < messageBoxes[i].targetRGBA.a) {

    messageBoxes[i].currentRGBA.a += messageBoxes[i].deltaRGBA.a;

        if (messageBoxes[i].currentRGBA.a >= messageBoxes[i].targetRGBA.a) {
            messageBoxes[i].currentRGBA.a = messageBoxes[i].targetRGBA.a;
        } else {
            count++;
        }
        
    }
    
    if (messageBoxes[i].currentRGBA.a > messageBoxes[i].targetRGBA.a) {
        
        messageBoxes[i].currentRGBA.a -= messageBoxes[i].deltaRGBA.a;

        if (messageBoxes[i].currentRGBA.a <= messageBoxes[i].targetRGBA.a) {
            messageBoxes[i].currentRGBA.a = messageBoxes[i].targetRGBA.a;
        } else {
            count++;
    }
    
    }
    
    return count;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/message", updateMessageBox);

void updateMessageBox(void) {
    
    u16 i = 0;
    u16 j;
    u8 k;

    u8 extraLines;
    
    Gfx* dl;
    Gfx* dlStartingPosition;
    
    s16 textUpdateCount;
    u16 totalProcessedCharacterCount;

    dl = messageBoxDisplayList[gGraphicsBufferIndex];

    totalProcessedCharacterCount = 0;
    
    for (i = 0; i < MAX_MESSAGE_BOXES; i++) {

        if (messageBoxes[i].flags & MESSAGE_BOX_ACTIVE) {

            if (updateMessageBoxRGBA(i) == 0) {
                messageBoxes[i].flags |= MESSAGE_BOX_RGBA_COMPLETE;
            } 

            messageBoxes[i].totalCharactersProcessed = totalProcessedCharacterCount;

            if (!(messageBoxes[i].flags & MESSAGE_BOX_TEXT_COMPLETE) && (messageBoxes[i].flags & MESSAGE_BOX_INITIALIZED)) {

                if (!(messageBoxes[i].flags & MESSAGE_BOX_TEXT_END_REACHED)) {

                    // reset message buffer
                    clearMessageBoxTextBuffer(i);

                    if (messageBoxes[i].flags & MESSAGE_BOX_SCROLLING_DOWN) {
                        updateScrollDownAnimation(i);
                    }                    

                    if (messageBoxes[i].flags & MESSAGE_BOX_SCROLLING_UP) {
                        updateScrollUpAnimation(i);
                    }    

                    processText(i);

                    if (!(messageBoxes[i].flags & (MESSAGE_BOX_SCROLLING_DOWN | MESSAGE_BOX_SCROLLING_UP))) {

                        textUpdateCount = calculateInterpolatorStep((Interpolator*)&messageBoxes[i].textInterpolator);
                        j = 0;
                        
                        if (checkButtonPressed(CONTROLLER_1, messageBoxes[i].buttonMask)) {

                            if (!(messageBoxes[i].flags & MESSAGE_BOX_MODE_NO_INPUT)) {
                                messageBoxes[i].flags |= MESSAGE_BOX_BUTTON_PRESSED;
                            }
                            
                        }

                        if (checkButtonHeld(CONTROLLER_1, messageBoxes[i].buttonMask) && !(messageBoxes[i].flags & MESSAGE_BOX_SILENT)) {
                            textUpdateCount = 1;
                        }

                        while (j < textUpdateCount) {

                            if (messageBoxes[i].flags & MESSAGE_BOX_NEEDS_INTERPOLATOR_INIT) {
                                initializeInterpolator((Interpolator*)&messageBoxes[i].textInterpolator, messageBoxes[i].textInterpolationRate, 0);
                                messageBoxes[i].flags &= ~MESSAGE_BOX_NEEDS_INTERPOLATOR_INIT;    
                            }

                            updateMessageBoxText(i);
                            messageBoxes[i].flags &= ~MESSAGE_BOX_BUTTON_PRESSED;    
                            j++;
                            
                        }
                        
                    }
                    
                
                }
                
            }

            messageBoxes[i].charactersProcessedPerLine = 0;

            // divide by max lines per text box
            extraLines = ((messageBoxes[i].flags >> 4) & 3) / 3;

            dlStartingPosition = dl;
            dl = setupMessageBoxScissor(dl, &messageBoxes[i]);

            k = 0;
            
            if (messageBoxes[i].textBoxVisibleRows + extraLines) {

                do {

                    dl = renderMessageBoxLine(dl, &messageBoxes[i], k, totalProcessedCharacterCount);
                    addMessageCharSceneNode(&messageBoxes[i], k, dlStartingPosition);
                    
                    dlStartingPosition = dl;
                    k++;
                    
                } while (k < messageBoxes[i].textBoxVisibleRows + extraLines);
                
            }

            // updated by renderMessageBoxLine
            totalProcessedCharacterCount += messageBoxes[i].charactersProcessedPerLine;
            
        }
        
    }

    if (dl - messageBoxDisplayList[gGraphicsBufferIndex] >= 3072) {
        __assert("EX", "s:/system/message.c", 2524);
    }
    
}