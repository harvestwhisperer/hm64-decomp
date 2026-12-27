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

void initializeMessageBoxes(void) {

    u16 i = 0;

    for (i = 0; i < MAX_MESSAGE_BOXES; i++) {

        MessageBox *mb = &messageBoxes[i];

        mb->flags = 0;
        
        mb->textIndex = 0;
        
        mb->currentCompressionControlByte = 0;
        mb->compressionBitIndex = 0;

        mb->textInterpolationRate = 0;

        mb->scrollCount = 0;
        mb->totalLinesToPrint = 0;
        mb->currentCharCountOnLine = 0;
        mb->currentLineBeingPrinted = 0;

        mb->characterSpacing = 0;
        mb->lineSpacing = 0;

        mb->characterPrintSfx = MESSAGE_BOX_NO_SFX;
        mb->messageOpenSfx = MESSAGE_BOX_NO_SFX;
        mb->messageCloseSfx = MESSAGE_BOX_NO_SFX;

        mb->totalCharactersProcessed = 0;
        mb->charactersProcessedPerLine = 0;
        mb->defaultScrollSpeed = 0;
        mb->buttonMask = 0;
        mb->textAddressesIndex = 0;
 
        mb->fontContext.characterCellWidth = 0;
        mb->fontContext.characterCellHeight = 0;

        mb->viewSpacePosition.x = 0;
        mb->viewSpacePosition.y = 0;
        mb->viewSpacePosition.z = 0;

        mb->textBoxLineCharWidth = 0;
        mb->textBoxVisibleRows = 0;

        mb->currentRGBA.r = 255.0f;
        mb->currentRGBA.g = 255.0f;
        mb->currentRGBA.b = 255.0f;
        mb->currentRGBA.a = 255.0f;

        mb->targetRGBA.r = 255.0f;
        mb->targetRGBA.g = 255.0f;
        mb->targetRGBA.b = 255.0f;
        mb->targetRGBA.a = 255.0f;

        initializeInterpolator((Interpolator*)&messageBoxes[i].textInterpolator, 0, 0);
        initializeInterpolator((Interpolator*)&mb->scrollInterpolator, 0, 0);

        mb->unk_9D = 0;
        
    }

    for (i = 0; i < 3; i++) {
        
    }

    clearTextBuffer();
    
}

bool initializeEmptyMessageBox(u16 messageBoxIndex, u8* textBufferAddr) {

    MessageBox *mb = &messageBoxes[messageBoxIndex];
 
    bool set = FALSE;
    
    if (messageBoxIndex < MAX_MESSAGE_BOXES) {

        if (!(mb->flags & MESSAGE_BOX_ACTIVE)) {

            mb->currentCompressionControlByte = 0;
            mb->compressionBitIndex = 0;
 
            mb->scrollCount = 0;
            mb->totalLinesToPrint = 0;
            mb->currentCharCountOnLine = 0;
            mb->currentLineBeingPrinted = 0;

            mb->characterPrintSfx = MESSAGE_BOX_NO_SFX;
            mb->messageOpenSfx = MESSAGE_BOX_NO_SFX;
            mb->messageCloseSfx = MESSAGE_BOX_NO_SFX;

            mb->textBufferBase = textBufferAddr;
            
            mb->flags = MESSAGE_BOX_ACTIVE;

            initializeInterpolator((Interpolator*)&mb->scrollInterpolator, 0, 0);
            setMessageBoxBaseRGBA(messageBoxIndex, 255, 255, 255, 255);
            
            set = TRUE;        

        }
        
    }
    
    return set;
    
}

bool deactivateMessageBox(u16 index) {

    MessageBox *mb = &messageBoxes[index];

    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) {

        if (mb->flags & MESSAGE_BOX_ACTIVE) {
            
            mb->flags &= ~MESSAGE_BOX_ACTIVE;
            
            if (mb->flags & MESSAGE_BOX_HAS_DIALOGUE_WINDOW) {
                resetAnimationState(dialogueWindows[mb->dialogueWindowIndex].spriteIndex);
            }
            
            if (mb->flags & MESSAGE_BOX_HAS_CHARACTER_AVATAR) {
                resetAnimationState(characterAvatars[mb->characterAvatarIndex].spriteIndex);
            }
            
            result = TRUE;

        }
        
    }

    return result;
    
}

bool initializeMessageBox(u16 messageBoxIndex, u16 textAddressesIndex, u16 textIndex, u32 mode) {

    MessageBox *mb = &messageBoxes[messageBoxIndex];

    bool result = FALSE;

    u16 tempTextIndex;
    u32 textAddress;

    tempTextIndex = textIndex;
    
    if (messageBoxIndex < MAX_MESSAGE_BOXES) {
        
        if (mb->flags & MESSAGE_BOX_ACTIVE) {
            TextAddresses *ta = &textAddresses[textAddressesIndex];

            mb->textIndex = textIndex;
            mb->textAddressesIndex = textAddressesIndex;

            nuPiReadRom(ta->romIndexStart, ta->indexVaddr, ta->romIndexEnd - ta->romIndexStart);

            textAddress = getTextAddress(messageBoxIndex, mb->textIndex);
            nuPiReadRom(textAddress, mb->textBufferBase, getTextAddress(messageBoxIndex, mb->textIndex + 1) - textAddress);
            
            mb->totalLinesToPrint = countTextLines(messageBoxIndex, tempTextIndex);
            mb->currentCompressionControlByte = 0;
            mb->compressionBitIndex = 0;
            mb->scrollCount = 0;
            mb->currentCharCountOnLine = 0;
            mb->currentLineBeingPrinted = 0;
            mb->unk_9D = 0;

            mb->currentCharPtr = mb->textBufferBase;

            mb->flags &= ~MESSAGE_BOX_TEXT_COMPLETE;
            mb->flags &= ~MESSAGE_BOX_WAITING_AT_TEXT_END;
            mb->flags |= MESSAGE_BOX_INITIALIZED;

            mb->flags &= ~MESSAGE_BOX_MODE_NO_AUTO_RESET;
            mb->flags &= ~MESSAGE_BOX_MODE_KEEP_ANIMATION;
            mb->flags &= ~MESSAGE_BOX_MODE_NO_INPUT;
            mb->flags &= ~MESSAGE_BOX_SILENT;
            mb->flags &= ~0x20000;

            if (mode == MESSAGE_BOX_MODE_NO_AUTO_RESET) {
                mb->flags |= MESSAGE_BOX_MODE_NO_AUTO_RESET;
            }
            
            if (mode == MESSAGE_BOX_MODE_KEEP_ANIMATION) {
                mb->flags |= mode;
            }

            if (mode == MESSAGE_BOX_MODE_NO_INPUT) {
                mb->flags |= mode;
            }

            if (mode == MESSAGE_BOX_SILENT) {
                mb->flags |= mode;
            }

            if (mb->flags & MESSAGE_BOX_HAS_OVERLAY_ICON) {
                OverlayIcon *oi = &overlayIcons[mb->overlayIconIndex];
                dmaSprite(oi->spriteIndex, oi->romTextureStart, oi->romTextureEnd, oi->romIndexStart, oi->romIndexEnd, NULL, NULL, oi->vaddrTexture, NULL, oi->vaddrPalette, oi->vaddrAnimationFrameMetadata, oi->vaddrTextureToPaletteLookup, oi->vaddrSpritesheetIndex, 0, 0);
                setBilinearFiltering(oi->spriteIndex, TRUE);
                setSpriteColor(oi->spriteIndex, 255, 255, 255, 255);
                setSpriteAnchorAlignment(oi->spriteIndex, SPRITE_ANCHOR_CENTER, SPRITE_ANCHOR_CENTER);;
                setSpriteBlendMode(oi->spriteIndex, SPRITE_BLEND_ALPHA_DECAL);
            }

            if (mb->flags & MESSAGE_BOX_HAS_CHARACTER_AVATAR) {
                CharacterAvatar *ca = &characterAvatars[mb->characterAvatarIndex];
                dmaSprite(ca->spriteIndex, ca->romTextureStart, ca->romTextureEnd, ca->romAssetsIndexStart, ca->romAssetsIndexEnd, ca->romSpritesheetIndexStart, ca->romSpritesheetIndexEnd, ca->vaddrTexture1, ca->vaddrTexture2, ca->vaddrPalette, ca->vaddrAnimation, ca->vaddrSpriteToPalette, ca->vaddrSpritesheetIndex, 1, 0);
                setBilinearFiltering(ca->spriteIndex, TRUE);
                setSpriteColor(ca->spriteIndex, 255, 255, 255, 255);
                setSpriteAnchorAlignment(ca->spriteIndex, SPRITE_ANCHOR_CENTER, SPRITE_ANCHOR_CENTER);;
                setSpriteBlendMode(ca->spriteIndex, SPRITE_BLEND_ALPHA_DECAL);
            }

            if (mb->flags & MESSAGE_BOX_HAS_DIALOGUE_WINDOW) {
                DialogueWindow *dw = &dialogueWindows[mb->dialogueWindowIndex];
                dmaSprite(dw->spriteIndex, dw->romTextureStart, dw->romTextureEnd, dw->romIndexStart, dw->romIndexEnd, NULL, NULL, dw->vaddrTexture, NULL, dw->vaddrPalette, dw->vaddrAnimationFrameMetadata, dw->vaddrTextureToPaletteLookup, dw->vaddrSpritesheetIndex, 0, 0);
                setBilinearFiltering(dw->spriteIndex, TRUE);
                setSpriteColor(dw->spriteIndex, 255, 255, 255, 255);
                setSpriteAnchorAlignment(dw->spriteIndex, SPRITE_ANCHOR_CENTER, SPRITE_ANCHOR_CENTER);;
                setSpriteBlendMode(dw->spriteIndex, SPRITE_BLEND_ALPHA_DECAL);
                startSpriteAnimation(dw->spriteIndex, dw->spriteOffset, dw->flag);
                setSpriteViewSpacePosition(dw->spriteIndex, mb->viewSpacePosition.x + dw->coordinates.x, mb->viewSpacePosition.y + dw->coordinates.y, (mb->viewSpacePosition.z + dw->coordinates.z) - 2.0f);
            }

            setMessageBoxRGBA(messageBoxIndex, 255, 255, 255, 255);

            result = TRUE;
            
        }
    }

    return result;
    
}

bool setMessageBoxRGBA(u16 index, u8 r, u8 g, u8 b, u8 a) {

    MessageBox *mb = &messageBoxes[index];

    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) { 

        if (mb->flags & MESSAGE_BOX_ACTIVE) {

            mb->currentRGBA.r = (mb->baseRGBA.r * r) / 255.0f;
            mb->currentRGBA.g = (mb->baseRGBA.g * g) / 255.0f;
            mb->currentRGBA.b = (mb->baseRGBA.b * b) / 255.0f;
            mb->currentRGBA.a = (mb->baseRGBA.a * a) / 255.0f;

            mb->targetRGBA.r = (mb->baseRGBA.r * r) / 255.0f;
            mb->targetRGBA.g = (mb->baseRGBA.g * g) / 255.0f;
            mb->targetRGBA.b = (mb->baseRGBA.b * b) / 255.0f;
            mb->targetRGBA.a = (mb->baseRGBA.a * a) / 255.0f;

            result = TRUE;
     
        }
        
    }

    return result;
    
}

bool adjustMessageBoxTargetRGBA(u16 index, s8 r, s8 g, s8 b, s8 a) {

    MessageBox *mb = &messageBoxes[index];

    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) { 

        if (mb->flags & MESSAGE_BOX_ACTIVE) {

            mb->currentRGBA.r += r;
            mb->currentRGBA.g += g;
            mb->currentRGBA.b += b;
            mb->currentRGBA.a += a;

            result = TRUE;
            
        }
    }

    return result;

}

bool setMessageBoxRGBAWithTransition(u16 index, u8 r, u8 g, u8 b, u8 a, s16 rate) {

    MessageBox *mb = &messageBoxes[index];

    f32 difference;
    s16 absoluteRate = getAbsoluteValue(rate);

    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) { 

        if (mb->flags & MESSAGE_BOX_ACTIVE) {

            mb->targetRGBA.r = (mb->baseRGBA.r * r) / 255.0f;
            mb->targetRGBA.g = (mb->baseRGBA.g * g) / 255.0f;
            mb->targetRGBA.b = (mb->baseRGBA.b * b) / 255.0f;
            mb->targetRGBA.a = (mb->baseRGBA.a * a) / 255.0f;

            mb->flags &= ~MESSAGE_BOX_RGBA_COMPLETE;

            if (mb->targetRGBA.r < mb->currentRGBA.r) {
                difference = mb->currentRGBA.r - mb->targetRGBA.r;
            } else {
                difference = mb->targetRGBA.r - mb->currentRGBA.r;
            }

            mb->deltaRGBA.r = (difference * absoluteRate) / mb->baseRGBA.r;

            if (mb->targetRGBA.g < mb->currentRGBA.g) {
                difference = mb->currentRGBA.g - mb->targetRGBA.g;
            } else {
                difference = mb->targetRGBA.g - mb->currentRGBA.g;
            }

            mb->deltaRGBA.g = (difference * absoluteRate) / mb->baseRGBA.g;

            if (mb->targetRGBA.b < mb->currentRGBA.b) {
                difference = mb->currentRGBA.b - mb->targetRGBA.b;
            } else {
                difference = mb->targetRGBA.b - mb->currentRGBA.b;
            }

            mb->deltaRGBA.b = (difference * absoluteRate) / mb->baseRGBA.b;

            if (mb->targetRGBA.a < mb->currentRGBA.a) {
                difference = mb->currentRGBA.a - mb->targetRGBA.a;
            } else {
                difference = mb->targetRGBA.a - mb->currentRGBA.a;
            }

            mb->deltaRGBA.a = (difference * absoluteRate) / mb->baseRGBA.a;

            if (mb->flags & MESSAGE_BOX_HAS_DIALOGUE_WINDOW) {
                updateSpriteRGBA(dialogueWindows[mb->dialogueWindowIndex].spriteIndex, 
                    r, g, b, a, absoluteRate);
            }

            if (mb->flags & MESSAGE_BOX_HAS_CHARACTER_AVATAR) {
                updateSpriteRGBA(characterAvatars[mb->characterAvatarIndex].spriteIndex, 
                    r, g, b, a, absoluteRate);
            }

            if (mb->flags & MESSAGE_BOX_HAS_OVERLAY_ICON) {
                updateSpriteRGBA(overlayIcons[mb->overlayIconIndex].spriteIndex, 
                    r, g, b, a, absoluteRate);
            }
            
            result = TRUE;
        
        }

    }

    return result;

}

// unused
// bool setMessageBoxAlphaWithTransition(u16 index, u8 a, s16 rate) {

//     bool result;
//     s16 absoluteRate;
//     f32 difference;

//     absoluteRate = getAbsoluteValue(rate);

//     result = FALSE;
    
//     if (index < MAX_MESSAGE_BOXES) {

//         if (messageBoxes[index].flags & MESSAGE_BOX_ACTIVE) {

//             messageBoxes[index].targetRGBA.a = (messageBoxes[index].baseRGBA.a * a) / 255.0f;

//             messageBoxes[index].flags &= ~(MESSAGE_BOX_RGBA_COMPLETE);

//             if (messageBoxes[index].targetRGBA.a < messageBoxes[index].currentRGBA.a) {
//                 difference = messageBoxes[index].currentRGBA.a - messageBoxes[index].targetRGBA.a;
//             } else {
//                 difference = messageBoxes[index].targetRGBA.a - messageBoxes[index].currentRGBA.a;
//             }

//             messageBoxes[index].deltaRGBA.a = (difference * absoluteRate) / messageBoxes[index].baseRGBA.a;

//             result = TRUE;
            
//         }
        
//     }

//     return result;
    
// }

bool checkMessageBoxRGBAComplete(u16 index) {

    MessageBox *mb = &messageBoxes[index];

    bool result = FALSE;

    if (index < MAX_MESSAGE_BOXES) {

        if (mb->flags & MESSAGE_BOX_ACTIVE) {
            result = (mb->flags >> 21) & 1;
        }
        
    }

    return result;
    
}

bool setMessageBoxBaseRGBA(u16 index, u8 r, u8 g, u8 b, u8 a) {

    MessageBox *mb = &messageBoxes[index];

    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) {

        if (mb->flags & MESSAGE_BOX_ACTIVE) {

            mb->baseRGBA.r = r;
            mb->baseRGBA.g = g;
            mb->baseRGBA.b = b;
            mb->baseRGBA.a = a;

            result = TRUE;
            
        }
        
    }

    return result;
    
}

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

bool resetMessageBoxAnimation(u16 index) {

    MessageBox *mb = &messageBoxes[index];

    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) {

        if (mb->flags & MESSAGE_BOX_ACTIVE) {

            if (!(mb->flags & MESSAGE_BOX_MODE_NO_AUTO_RESET) && !(mb->flags & MESSAGE_BOX_MODE_KEEP_ANIMATION) && !(mb->flags & MESSAGE_BOX_MODE_NO_INPUT)) {
                mb->flags &= ~(MESSAGE_BOX_INITIALIZED | MESSAGE_BOX_TEXT_END_REACHED);
            }

            if ((mb->flags & MESSAGE_BOX_HAS_DIALOGUE_WINDOW) && !(mb->flags & MESSAGE_BOX_MODE_NO_AUTO_RESET) && !(mb->flags & MESSAGE_BOX_MODE_KEEP_ANIMATION) && !(mb->flags & MESSAGE_BOX_MODE_NO_INPUT)) {

                resetAnimationState(dialogueWindows[mb->dialogueWindowIndex].spriteIndex);

                if (mb->flags & MESSAGE_BOX_HAS_CHARACTER_AVATAR) {
                    resetAnimationState(characterAvatars[mb->characterAvatarIndex].spriteIndex);        
                }
            
            }

            result = TRUE;
            
        }
        
    }

    return result;
    
}

// unused
// bool setMessageBoxInterpolationRate(u16 index, s16 rate) {

//     bool result = FALSE;
    
//     if (index < MAX_MESSAGE_BOXES && (messageBoxes[index].flags & MESSAGE_BOX_ACTIVE)) {

//         messageBoxes[index].textInterpolationRate = rate;

//         initializeInterpolator((Interpolator*)&messageBoxes[index].textInterpolator, rate, 0);

//         result = TRUE;
            
//     }

//     return result;
    
// }

bool setTextAddresses(u16 textAddressesIndex, u32 romIndexStart, u32 romIndexEnd, u32 romTextStart, u32 indexVaddr) {

    TextAddresses *ta = &textAddresses[textAddressesIndex];

    bool result = FALSE;

    if (textAddressesIndex < TOTAL_TEXTS) {

        ta->romIndexStart = romIndexStart;
        ta->romIndexEnd = romIndexEnd;
        ta->indexVaddr = indexVaddr;
        ta->romTextStart = romTextStart;

        result = TRUE;

    }

    return result;

}

bool setMessageBoxInterpolationWithFlags(u16 index, s16 rate, u8 interpolationMode) {

    MessageBox *mb = &messageBoxes[index];
    
    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) {
        
        if (mb->flags & MESSAGE_BOX_ACTIVE) {

            mb->textInterpolationRate = rate;
            initializeInterpolator((Interpolator*)&messageBoxes[index].textInterpolator, rate, 0);

            mb->flags &= ~(MESSAGE_BOX_INTERPOLATION_MODE_1 | MESSAGE_BOX_INTERPOLATION_MODE_2);

            switch (interpolationMode) {

                case TEXT_RENDER_MODE_CHARACTER:
                    break;

                case TEXT_RENDER_MODE_LINE:
                    mb->flags |= MESSAGE_BOX_INTERPOLATION_MODE_1;
                    break;

                case TEXT_RENDER_MODE_INSTANT:
                    mb->flags |= MESSAGE_BOX_INTERPOLATION_MODE_2;
                    break;                    

                case TEXT_RENDER_MODE_MANUAL_SCROLL:
                    mb->flags |= (MESSAGE_BOX_INTERPOLATION_MODE_1 | MESSAGE_BOX_INTERPOLATION_MODE_2);
                    break;               
                
            }
            
            result = TRUE;
        
        }
    
    }

    return result;
    
}

bool setMessageBoxFont(u16 index, u8 characterCellWidth, u8 characterCellHeight, u8* compressedCI2FontData, u16* fontPalettePtr) {

    MessageBox *mb = &messageBoxes[index];
    
    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) {
        
        if (mb->flags & MESSAGE_BOX_ACTIVE) {

            mb->fontContext.characterCellWidth = characterCellWidth;
            mb->fontContext.characterCellHeight = characterCellHeight;
            mb->fontContext.compressedCI2FontData = compressedCI2FontData;
            mb->fontContext.fontPalettePtr = fontPalettePtr;
             
            result = TRUE;
            
        }

    }
    
    return result;
    
}

bool setMessageBoxSfx(u16 index, u32 characterPrintSfx, u32 messageOpenSfx, u32 messageCloseSfx) {

    MessageBox *mb = &messageBoxes[index];

    bool result = FALSE;

    if (index < MAX_MESSAGE_BOXES) {

        if (mb->flags & MESSAGE_BOX_ACTIVE) {

            mb->characterPrintSfx = characterPrintSfx;
            mb->messageOpenSfx = messageOpenSfx;
            mb->messageCloseSfx = messageCloseSfx;

            result = TRUE;
        
        }
    
    }

    return result;
    
}

bool setMessageBoxViewSpacePosition(u16 index, f32 x, f32 y, f32 z) {

    MessageBox *mb = &messageBoxes[index];

    bool result = FALSE;

    if (index < MAX_MESSAGE_BOXES) {

        if (mb->flags & MESSAGE_BOX_ACTIVE) {
            
            mb->viewSpacePosition.x = x;
            mb->viewSpacePosition.y = y;
            mb->viewSpacePosition.z = z;
            
            result = TRUE;

        }

    }

    return result;

}

bool setMessageBoxLineAndRowSizes(u16 index, u8 lineCharWidth, u8 visibleRows) {

    MessageBox *mb = &messageBoxes[index];

    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) {

        if (mb->flags & MESSAGE_BOX_ACTIVE) {

            mb->textBoxLineCharWidth = lineCharWidth;
            mb->textBoxVisibleRows = visibleRows;

            result = TRUE;
            
        }
    }
    
    return result;

}

bool setMessageBoxSpacing(u16 index, u8 charSpacing, u8 lineSpacing) {

    MessageBox *mb = &messageBoxes[index];

    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) {

        if (mb->flags & MESSAGE_BOX_ACTIVE) {

            mb->characterSpacing = charSpacing;
            mb->lineSpacing = lineSpacing;
            
            result = TRUE;
            
        }

    }
    
    return result;
    
}

bool setMessageBoxSpriteIndices(u16 index, u8 dialogueWindowIndex, u8 overlayIconIndex, u8 characterAvatarIndex) {

    MessageBox *mb = &messageBoxes[index];

    bool result = FALSE;
    
    if (index < MAX_MESSAGE_BOXES) {

        if (mb->flags & MESSAGE_BOX_ACTIVE) { 
            
            mb->dialogueWindowIndex = dialogueWindowIndex;
            mb->overlayIconIndex = overlayIconIndex;
            mb->characterAvatarIndex = characterAvatarIndex;

            if (mb->dialogueWindowIndex != MESSAGE_BOX_NO_SPRITE) {
                mb->flags |= MESSAGE_BOX_HAS_DIALOGUE_WINDOW;
            } else {
                mb->flags &= ~MESSAGE_BOX_HAS_DIALOGUE_WINDOW;
            }

            if (mb->overlayIconIndex != MESSAGE_BOX_NO_SPRITE) {
                mb->flags |= MESSAGE_BOX_HAS_OVERLAY_ICON;
            } else {
                mb->flags &= ~MESSAGE_BOX_HAS_OVERLAY_ICON;
            }

            if (mb->characterAvatarIndex != MESSAGE_BOX_NO_SPRITE) {
                mb->flags |= MESSAGE_BOX_HAS_CHARACTER_AVATAR;
            } else {
                mb->flags &= ~MESSAGE_BOX_HAS_CHARACTER_AVATAR;
            }

            result = TRUE;
        
        }

    }

    return result;
    
}

bool setDialogueWindowSprite(u16 index, u16 spriteIndex, u32 romTextureStart, u32 romTextureEnd, u32 romIndexStart, u32 romIndexEnd, u8* vaddrTexture, u16* vaddrPalette, AnimationFrameMetadata* vaddrAnimationFrameMetadata, u8* vaddrTextureToPaletteLookup, u32 vaddrSpritesheetIndex, u16 spriteOffset, u8 flag, f32 x, f32 y, f32 z) {

    DialogueWindow *dw = &dialogueWindows[index];

    bool result = FALSE;

    if (index < 3) {

        dw->romTextureStart = romTextureStart;
        dw->romTextureEnd = romTextureEnd;
        dw->romIndexStart = romIndexStart;
        dw->romIndexEnd = romIndexEnd;

        dw->vaddrTexture = vaddrTexture;
        dw->vaddrPalette = vaddrPalette;
        dw->vaddrAnimationFrameMetadata = vaddrAnimationFrameMetadata;
        dw->vaddrTextureToPaletteLookup = vaddrTextureToPaletteLookup;

        dw->vaddrSpritesheetIndex = vaddrSpritesheetIndex;

        dw->spriteIndex = spriteIndex;
        dw->spriteOffset = spriteOffset;

        dw->flag= flag;

        dw->coordinates.x = x;
        dw->coordinates.y = y;
        dw->coordinates.z = z;
        
        result = TRUE;
        
    }
    
    return result;
    
}

bool setOverlayIconSprite(u16 index, u16 spriteIndex, u32 romTextureStart, u32 romTextureEnd, u32 romIndexStart, u32 romIndexEnd, 
    u8* vaddrTexture, u16* vaddrPalette, AnimationFrameMetadata* vaddrAnimationFrameMetadata, u8* vaddrTextureToPaletteLookup, 
    u32 vaddrSpritesheetIndex, u16 offset, u8 flag, f32 x, f32 y, f32 z) {

    OverlayIcon *oi = &overlayIcons[index];

    bool result = FALSE;
    
    if (index < 2) {

        oi->romTextureStart = romTextureStart;
        oi->romTextureEnd = romTextureEnd;
        oi->romIndexStart = romIndexStart;
        oi->romIndexEnd = romIndexEnd;

        oi->vaddrTexture = vaddrTexture;
        oi->vaddrPalette = vaddrPalette;
        oi->vaddrAnimationFrameMetadata = vaddrAnimationFrameMetadata;
        oi->vaddrTextureToPaletteLookup = vaddrTextureToPaletteLookup;

        oi->vaddrSpritesheetIndex = vaddrSpritesheetIndex;
        oi->spriteIndex = spriteIndex;

        oi->spriteOffset = offset;
        
        oi->flag = flag;

        oi->coordinates.x = x;
        oi->coordinates.y = y;
        oi->coordinates.z = z;
        
        result = TRUE;
        
    }

    return result;
    
}

bool setCharacterAvatarSprite(u16 index, u16 spriteIndex, u32 romTextureStart, u32 romTextureEnd, 
    u32 romAssetsIndexStart, u32 romAssetsIndexEnd, 
    u32 romSpritesheetIndexStart, u32 romSpritesheetIndexEnd, 
    u8* vaddrTexture1, u8* vaddrTexture2, 
    u16* vaddrPalette, void* vaddrAnimation, 
    void* vaddrSpriteToPalette, void* vaddrSpritesheetIndex, 
    f32 x, f32 y, f32 z) {

    CharacterAvatar *ca = &characterAvatars[index];

    bool result = FALSE;

    if (index == 0) {
        
        ca->romTextureStart = romTextureStart;
        ca->romTextureEnd = romTextureEnd;
        ca->romAssetsIndexStart = romAssetsIndexStart;
        ca->romAssetsIndexEnd = romAssetsIndexEnd;
        ca->romSpritesheetIndexStart = romSpritesheetIndexStart;
        ca->romSpritesheetIndexEnd = romSpritesheetIndexEnd;
  
        ca->vaddrTexture1 = vaddrTexture1;
        ca->vaddrTexture2 = vaddrTexture2;
        ca->vaddrPalette = vaddrPalette;
        ca->vaddrAnimation = vaddrAnimation;
        ca->vaddrSpriteToPalette = vaddrSpriteToPalette;
        ca->vaddrSpritesheetIndex = vaddrSpritesheetIndex;

        ca->spriteIndex = spriteIndex;

        ca->coordinates.x = x;
        ca->coordinates.y = y;
        ca->coordinates.z = z;

        result = TRUE;
        
    }
    
    return result;
    
}

void setCharacterAvatarAnimationsPtr(u8* animationsPtr) {
    characterAvatarsAnimationsPtr = animationsPtr;
}

bool setMessageBoxButtonMask(u16 index, u16 buttonMask) {

    MessageBox *mb = &messageBoxes[index];

    bool result = FALSE;

    if (index < MAX_MESSAGE_BOXES) {
        if (mb->flags & MESSAGE_BOX_ACTIVE) {
            mb->buttonMask = buttonMask;
            result = TRUE;
        }
    }

    return result;
    
}

bool setMessageBoxScrollSpeed(u16 index, s16 speed) {

    MessageBox *mb = &messageBoxes[index];

    bool result = FALSE;

    if (index < MAX_MESSAGE_BOXES) {

        if (mb->flags & MESSAGE_BOX_ACTIVE) {
            mb->defaultScrollSpeed = speed;
            result = TRUE;
        }
    }

    return result;
    
}

bool setGameVariableString(u16 index, u8* ptr, s8 length) {

    bool result = FALSE;

    if (index < MAX_GAME_VARIABLE_STRINGS) {
        
        gameVariableStrings[index].ptr = ptr;
        gameVariableStrings[index].maxLength = length;

        result = TRUE;

    }
    
    return result;
    
}

// set number string for game variables based on their current quantity
bool convertNumberToGameVariableString(u16 index, u32 number, u8 terminatorType) {

    GameVariableString *gvs = &gameVariableStrings[index];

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

    digitPosition = gvs->maxLength - 1;

    do {

        divisor = powersOfTen[digitPosition];
        extractedDigit = unprocessedDigits / divisor;
        unprocessedDigits %= divisor;

        // first non-zero significant digit or force output of a 0 if no value
        if (extractedDigit != 0 || digitPosition == 0) {
            startedOutputting = TRUE;
            gvs->ptr[position] = digitCharacterCodes[extractedDigit];
        } else if (startedOutputting) {
            gvs->ptr[position] = digitCharacterCodes[extractedDigit];
        } else if (digitPosition == 0) {
            gvs->ptr[position] = digitCharacterCodes[extractedDigit];
        // leading zeros
        } else if (terminatorType == STANDALONE) {
            gvs->ptr[position] = char_SPACE;
        } else {
            gvs->ptr[position] = char_TERMINATOR;
        }

        position++;

    } while (digitPosition--);

    return FALSE;

}

void clearTextBuffer(void) {

    u16 i;

    for (i = 0; i < 256; i++) {
        textBuffer[i] = char_SPACE;
    }
    
}

bool clearMessageBoxTextBuffer(u16 index) {

    MessageBox *mb = &messageBoxes[index];

    u16 i;
    u16 cellCount;
    u32 temp2;

    bool result = FALSE;

    if (index < MAX_MESSAGE_BOXES) {

        if (mb->flags & MESSAGE_BOX_ACTIVE) {

            cellCount = mb->textBoxLineCharWidth * mb->textBoxVisibleRows;

            if (((mb->flags >> 4) & 3) / 3) {
                cellCount += mb->textBoxLineCharWidth;
            }

            for (i = 0; i < cellCount; i++) {
                textBuffer[mb->totalCharactersProcessed + i] = char_SPACE;
            }
        
            result = TRUE;
            
        }

    }

    return result;
    
}

bool scrollMessageBoxDown(u16 index) {

    MessageBox *mb = &messageBoxes[index];

    bool result = FALSE;

    if (index < MAX_MESSAGE_BOXES) { 

        if ((mb->flags & MESSAGE_BOX_ACTIVE) && (mb->flags & MESSAGE_BOX_INITIALIZED) && !(mb->flags & (MESSAGE_BOX_SCROLLING_DOWN | MESSAGE_BOX_SCROLLING_UP))) {

            if (mb->totalLinesToPrint + 1 != mb->scrollCount + mb->textBoxVisibleRows) {

                initializeInterpolator((Interpolator*)&mb->scrollInterpolator, mb->defaultScrollSpeed, 0);

                mb->flags |= MESSAGE_BOX_SCROLLING_DOWN;
                mb->flags &= ~MESSAGE_BOX_TEXT_END_REACHED;

                mb->currentLineBeingPrinted++;
                
                // handle next line/scroll
                advanceToLine(index, mb->scrollCount + mb->textBoxVisibleRows + 1);
                
                mb->currentCharPtr--;
                
                result = TRUE ;
                
            }
        }
    }

    return result;
    
}

bool scrollMessageBoxUp(u16 index) {

    MessageBox *mb = &messageBoxes[index];

    bool result = FALSE;

    if (index < MAX_MESSAGE_BOXES) { 

        if ((mb->flags & MESSAGE_BOX_ACTIVE) && (mb->flags & MESSAGE_BOX_INITIALIZED) && !(mb->flags & (MESSAGE_BOX_SCROLLING_DOWN | MESSAGE_BOX_SCROLLING_UP))) {

            if (mb->scrollCount) {

                initializeInterpolator((Interpolator*)&mb->scrollInterpolator, mb->defaultScrollSpeed, 0);

                mb->flags |= MESSAGE_BOX_SCROLLING_UP;
                mb->flags &= ~MESSAGE_BOX_TEXT_END_REACHED;

                mb->scrollCount--;
                mb->currentLineBeingPrinted++;
                
                // handle next line/scroll
                advanceToLine(index, mb->scrollCount + mb->textBoxVisibleRows + 1);
                
                mb->currentCharPtr--;
                
                result = TRUE;
                
            }

        }

    }

    return result;

}

bool checkMoreLinesToPrint(u16 index) {

    MessageBox *mb = &messageBoxes[index];

    bool result = FALSE;

    if (index < MAX_MESSAGE_BOXES) { 

        if ((mb->flags & MESSAGE_BOX_ACTIVE) && (mb->flags & MESSAGE_BOX_INITIALIZED)) {
            result = mb->totalLinesToPrint + 1 != mb->scrollCount + mb->textBoxVisibleRows;
        }
        
    }

    return result;
    
}

u8 checkMessageBoxScrolled(u16 index) {

    MessageBox *mb = &messageBoxes[index];

    u8 count = 0;

    if (index < MAX_MESSAGE_BOXES) {
        if (mb->flags & MESSAGE_BOX_ACTIVE && mb->flags & MESSAGE_BOX_INITIALIZED) {
            count = mb->scrollCount != 0;
        }
    }

    return count;
    
}

void updateScrollDownAnimation(u16 index) {

    MessageBox *mb = &messageBoxes[index];

    calculateInterpolatorStep((Interpolator*)&mb->scrollInterpolator);

    // FIXME: probably a u16 return value
    if ((u16)getInterpolatorValue((Interpolator*)&mb->scrollInterpolator) >= mb->fontContext.characterCellHeight + mb->lineSpacing) {

        mb->flags &= ~MESSAGE_BOX_SCROLLING_DOWN;

        initializeInterpolator((Interpolator*)&mb->scrollInterpolator, 0, 0);

        mb->scrollCount++;
        mb->currentLineBeingPrinted--;
        
    }
       
}

void updateScrollUpAnimation(u16 index) {

    MessageBox *mb = &messageBoxes[index];

    calculateInterpolatorStep((Interpolator*)&mb->scrollInterpolator);

    if ((u16)getInterpolatorValue((Interpolator*)&mb->scrollInterpolator) >= mb->fontContext.characterCellHeight + mb->lineSpacing) {

        mb->flags &= ~MESSAGE_BOX_SCROLLING_UP;

        initializeInterpolator((Interpolator*)&mb->scrollInterpolator, 0, 0);

        mb->currentLineBeingPrinted--;
        
    }

}

u8 countTextLines(u16 index, u16 textIndex) {

    MessageBox *mb = &messageBoxes[index];
    
    u8 result = 0;
    
    bool done = FALSE;

    u8 lineCharCount = 0;
    u8 lineCount = 0;

    u8 i;
    u8 gameVariableStringIndex;
    
    mb->currentCompressionControlByte = 0;
    mb->compressionBitIndex = 0;
    mb->maxCharsPerLine = 0;
    mb->totalLines = 0;
    mb->currentCharPtr = mb->textBufferBase;
    
    do {

        switch (readCompressedCharacter(index)) {

            case CHARACTER_CONTROL_LINEBREAK:

                if (mb->maxCharsPerLine < lineCharCount) {
                    mb->maxCharsPerLine = lineCharCount;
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

                if (mb->maxCharsPerLine < lineCharCount) {
                    mb->maxCharsPerLine = lineCharCount;
                }

                done = TRUE;
                lineCount++;

                break;

            case CHARACTER_CONTROL_INSERT_GAME_VARIABLE: {
                GameVariableString *gvs;

                gameVariableStringIndex = *mb->currentCharPtr;
                mb->currentCharPtr++;

                gvs = &gameVariableStrings[gameVariableStringIndex];

                if (gvs->ptr[0] != char_TERMINATOR) {

                    i = 0;

                    while ((gvs->ptr[i] != char_TERMINATOR) && (i < gvs->maxLength)) {
                        i++;
                        // get length of string
                        lineCharCount++;
                    }

                }

                break;
            }

            case CHARACTER_CONTROL_WAIT:
            case CHARACTER_CONTROL_CHARACTER_AVATAR:
                mb->currentCharPtr++;
                break;

            default:
                lineCharCount++;
                break;

        }

    } while (!done);

    mb->totalLines = lineCount;

    return result;
    
}

void advanceToLine(u16 index, u8 linesToSkip) {

    MessageBox *mb = &messageBoxes[index];
    
    u8 i;
    u8 position;
    u16 character;

    bool processingGameVariableString = FALSE;

    i = 0;
    
    mb->currentCompressionControlByte = 0;
    mb->compressionBitIndex = 0;

    mb->currentCharPtr = mb->textBufferBase;

    while (i < linesToSkip) {

        if (processingGameVariableString) {

            GameVariableString *gvs = &gameVariableStrings[mb->gameVariableStringIndex];

            position++;

            while ((gvs->ptr[position] == char_TERMINATOR) && (position < gvs->maxLength)) {
                position++;
            }

            character = char_SPACE;

            if (position == gvs->maxLength) {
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
                mb->currentCharPtr++;
                break;

            case CHARACTER_CONTROL_WAIT:
                mb->currentCharPtr++;
                break;

            case CHARACTER_CONTROL_CHARACTER_AVATAR:
                mb->currentCharPtr++;
                break;

        }

    }

}

void processText(u16 index) {

    MessageBox *mb = &messageBoxes[index];
    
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
    
    switch ((mb->flags >> 4) & 3) {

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

    originalCharPtr = mb->currentCharPtr;
    
    characterPositionOnLine = 0;
    
    advanceToLine(index, mb->scrollCount);

    currentLine = 0;
    processingGameVariableString = FALSE;

    while (mb->currentCharPtr < originalCharPtr || processingGameVariableString) {
        
        if (processingGameVariableString) {
            GameVariableString *gvs = &gameVariableStrings[gameVariableStringIndex];

            character = gvs->ptr[gameVariableStringPosition];
            gameVariableStringPosition++;

            while (gvs->ptr[gameVariableStringPosition] == char_TERMINATOR &&
                   gameVariableStringPosition < gvs->maxLength) {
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

                    mb->currentCharPtr--;

                } else if (!(mb->flags & MESSAGE_BOX_WAITING_AT_TEXT_END) ||
                          (mb->savedCharPtr != mb->currentCharPtr)) {
                    
                    characterPositionOnLine = 0;
                    currentLine++;
                    
                }
                
                break;

            case CHARACTER_CONTROL_WAIT:
                mb->currentCharPtr++;
                break;

            // set up game variable printing
            case CHARACTER_CONTROL_INSERT_GAME_VARIABLE:
                
                if (mb->gameVariableStringPtr == mb->currentCharPtr) {
                    
                    mb->currentCharPtr++;
                    gameVariableStringIndex = mb->gameVariableStringIndex;
                    gameVariableStringLength = mb->gameVariableStringLength;
                    processingGameVariableString = 2;
                    
                } else {
                    
                    gameVariableStringIndex = *mb->currentCharPtr;
                    mb->currentCharPtr++;
                    gameVariableStringLength = gameVariableStrings[gameVariableStringIndex].maxLength;
                    processingGameVariableString = TRUE;
                }

                gameVariableStringPosition = 0;
                
                break;

            case CHARACTER_CONTROL_CHARACTER_AVATAR:
                mb->currentCharPtr++;
                break;
            
            // update text buffer, converting from ROM char to font index 
            default:
                textBuffer[mb->totalCharactersProcessed + 
                                   (currentLine * mb->textBoxLineCharWidth) + 
                                   characterPositionOnLine] = character - CHARACTER_FONT_INDEX_OFFSET;

                characterPositionOnLine++;

                break;

            case CHARACTER_CONTROL_WAIT_WITH_ICON:
            case CHARACTER_NONE:
                break;

        }
    }
    
}

void updateMessageBoxText(u16 index) {

    MessageBox *mb = &messageBoxes[index];
    
    Swap16 swap;

    u8 lastRowOffset;
    u8 temp2;

    u16 character;

    u8 animationIndex;

    u8 renderMode;
    u8 currentLine;
        
    bool continueProcessing;
        
    switch ((mb->flags >> 4) & 3) {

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

    lastRowOffset = (((mb->flags >> 4) & 3) / 3) ^ 1;

    continueProcessing = FALSE;
    
    while (!continueProcessing) {
        
        if (mb->flags & MESSAGE_BOX_PROCESSING_GAME_VARIABLE) {
            
            character = readGameVariableChar(index);

            if (character == char_TERMINATOR) {
                character = CHARACTER_NONE;
            } else {
                character += CHARACTER_FONT_INDEX_OFFSET;
            }

        } else if ((mb->flags & MESSAGE_BOX_WAITING_WITH_ICON) || (mb->flags & MESSAGE_BOX_WAITING_AT_TEXT_END)) {

            if (mb->flags & MESSAGE_BOX_WAITING_WITH_ICON) {
                character = CHARACTER_CONTROL_WAIT_WITH_ICON;
            } else {
                character = CHARACTER_CONTROL_TEXT_END;
            }
            
        } else {
            character = readCompressedCharacter(index);
        }
        
        switch (character) {
            
            case CHARACTER_CONTROL_LINEBREAK:
                
                currentLine = mb->currentLineBeingPrinted;
                
                // Check if need to scroll
                if (currentLine >= (mb->textBoxVisibleRows - lastRowOffset)) {

                    if (renderMode != TEXT_RENDER_MODE_MANUAL_SCROLL) {

                        if (checkButtonHeld(CONTROLLER_1, mb->buttonMask) || (renderMode == TEXT_RENDER_MODE_INSTANT)) {
                            // fast scroll if button held
                            initializeInterpolator(&mb->scrollInterpolator, 4, 0);
                        } else {
                            // default scroll speed
                            initializeInterpolator(&mb->scrollInterpolator, mb->defaultScrollSpeed, 0);
                        }
                        
                        mb->flags |= MESSAGE_BOX_SCROLLING_DOWN;
                        mb->currentLineBeingPrinted++;
                                
                    } else {
                        mb->flags |= MESSAGE_BOX_TEXT_END_REACHED;
                    }
                        
                    temp2 = renderMode;
                    temp2 -= 2;
                    
                    if (temp2 < 2) {
                        continueProcessing = TRUE;
                    }
                        
                } else {
                    mb->currentLineBeingPrinted++;
                }   
            
                mb->currentCharCountOnLine = 0;

                if (renderMode < TEXT_RENDER_MODE_INSTANT) {
                    continueProcessing = TRUE;
                }
                
                break;
                    
            case CHARACTER_CONTROL_SOFTBREAK:
                    
                clearMessageBoxTextBuffer(index);
                
                mb->currentCharCountOnLine = 0;
                mb->scrollCount += mb->currentLineBeingPrinted + 1;
                mb->currentLineBeingPrinted = 0;
                
                continueProcessing = TRUE;
                
                break;
                    
            case CHARACTER_CONTROL_TEXT_END:

                if (renderMode == TEXT_RENDER_MODE_MANUAL_SCROLL) {
                    mb->flags |= MESSAGE_BOX_TEXT_END_REACHED;
                } else {

                    mb->flags |= MESSAGE_BOX_WAITING_AT_TEXT_END;
                    mb->savedCharPtr = mb->currentCharPtr;
                    
                    if ((mb->flags & MESSAGE_BOX_HAS_OVERLAY_ICON) && !(mb->flags & MESSAGE_BOX_MODE_NO_INPUT)) {
                        OverlayIcon *oi = &overlayIcons[mb->overlayIconIndex];

                        startSpriteAnimation(oi->spriteIndex,
                                overlayIcons[mb->overlayIconIndex + 1].spriteOffset,
                                overlayIcons[mb->overlayIconIndex + 1].flag
                        );

                        setSpriteViewSpacePosition(oi->spriteIndex,
                        mb->viewSpacePosition.x + oi->coordinates.x,
                            mb->viewSpacePosition.y + oi->coordinates.y,
                            mb->viewSpacePosition.z + oi->coordinates.z + 1.0f);

                    }
                    
                    if ((mb->flags & MESSAGE_BOX_BUTTON_PRESSED) || (mb->flags & MESSAGE_BOX_SILENT)) {

                        mb->flags &= ~MESSAGE_BOX_WAITING_AT_TEXT_END;
                        mb->flags |= MESSAGE_BOX_TEXT_COMPLETE;
                        
                        if (!(mb->flags & MESSAGE_BOX_MODE_KEEP_ANIMATION)) {
                            resetMessageBoxAnimation(index);
                        }
                        
                        resetAnimationState(overlayIcons[mb->overlayIconIndex].spriteIndex);
                        
                        // play close sound effect
                        if (!(mb->flags & MESSAGE_BOX_SILENT) && (mb->characterPrintSfx != MESSAGE_BOX_NO_SFX)) {
                            setSfx(mb->messageCloseSfx + 1);
                            setSfxVolume(mb->messageCloseSfx + 1, 128);
                        }
                        
                    }
                }
                
                mb->currentCharCountOnLine = 0;
                continueProcessing = TRUE;
                
                break;
                
            case CHARACTER_CONTROL_WAIT:

                initializeInterpolator(&messageBoxes[index].textInterpolator, -(s16)*mb->currentCharPtr, 0);

                mb->currentCharPtr++;
                mb->flags |= MESSAGE_BOX_NEEDS_INTERPOLATOR_INIT;
                continueProcessing = TRUE;
                
                break;
                
            case CHARACTER_CONTROL_WAIT_WITH_ICON:
                
                mb->flags |= MESSAGE_BOX_WAITING_WITH_ICON;
                mb->savedCharPtr = mb->currentCharPtr;
                
                if (mb->flags & MESSAGE_BOX_HAS_OVERLAY_ICON) {
                    OverlayIcon *oi = &overlayIcons[mb->overlayIconIndex];

                    startSpriteAnimation(oi->spriteIndex, oi->spriteOffset, oi->flag);
                    setSpriteViewSpacePosition(oi->spriteIndex,
                    mb->viewSpacePosition.x + oi->coordinates.x,
                    mb->viewSpacePosition.y + oi->coordinates.y,
                    mb->viewSpacePosition.z + oi->coordinates.z + 1.0f);

                }
                
                if (mb->flags & MESSAGE_BOX_BUTTON_PRESSED) {
                    
                    mb->flags &= ~MESSAGE_BOX_BUTTON_PRESSED;
                    mb->flags &= ~MESSAGE_BOX_WAITING_WITH_ICON;
                    
                    resetAnimationState(overlayIcons[mb->overlayIconIndex].spriteIndex);

                    if (mb->characterPrintSfx != MESSAGE_BOX_NO_SFX) {
                        setSfx(mb->messageOpenSfx + 1);
                        setSfxVolume(mb->messageOpenSfx + 1, 0x80);
                    }
                    
                } else {
                    continueProcessing = TRUE;
                }
                
                break;
                
            case CHARACTER_CONTROL_LOAD_TEXT:
                
                // Read dialogue index (2 bytes, little endian)
                swap.byte[1] = *mb->currentCharPtr;
                mb->currentCharPtr++;
                swap.byte[0] = *mb->currentCharPtr;
                mb->currentCharPtr++;
                
                mb->textIndex = swap.halfword;
                
                // Reset text state
                mb->currentCompressionControlByte = 0;
                mb->compressionBitIndex = 0;
                mb->currentCharCountOnLine = 0;
                mb->currentLineBeingPrinted = 0;
                mb->scrollCount = 0;
                mb->totalLinesToPrint = 0;
                
                mb->currentCharPtr = mb->textBufferBase;
                
                break;
                
            case CHARACTER_CONTROL_UNUSED:
                break;
            
            case CHARACTER_CONTROL_INSERT_GAME_VARIABLE:

                mb->gameVariableStringPtr = mb->currentCharPtr;
                
                swap.byte[0] = *mb->currentCharPtr;
                
                mb->currentCharPtr++;
                
                mb->gameVariableStringIndex = swap.byte[0];
                
                mb->gameVariableStringLength = 0;
                
                mb->flags |= MESSAGE_BOX_PROCESSING_GAME_VARIABLE;
                
                break;
                
            case CHARACTER_CONTROL_WAIT_ALTERNATE: 

                mb->flags |= MESSAGE_BOX_WAITING_AT_TEXT_END;
                mb->savedCharPtr = mb->currentCharPtr;
                
                if (mb->flags & MESSAGE_BOX_BUTTON_PRESSED) {
                    mb->flags = (mb->flags & ~MESSAGE_BOX_WAITING_AT_TEXT_END) | MESSAGE_BOX_TEXT_COMPLETE;
                } else {
                    continueProcessing = TRUE;
                }
            
                break;
                
            case CHARACTER_CONTROL_CHARACTER_AVATAR: {
                CharacterAvatar *ca = &characterAvatars[mb->characterAvatarIndex];

                animationIndex = *mb->currentCharPtr;
                mb->currentCharPtr++;

                resetAnimationState(ca->spriteIndex);
                startSpriteAnimation(ca->spriteIndex, characterAvatarsAnimationsPtr[animationIndex], 0);

                setSpriteViewSpacePosition(ca->spriteIndex,
                    mb->viewSpacePosition.x + ca->coordinates.x,
                    mb->viewSpacePosition.y + ca->coordinates.y,
                    mb->viewSpacePosition.z + ca->coordinates.z - 1.0f);

                break;
            }

            case CHARACTER_NONE:
                break;

            case 10:
                break;
                
            default:
                
                textBuffer[mb->totalCharactersProcessed + 
                    (mb->currentLineBeingPrinted * mb->textBoxLineCharWidth) + 
                    mb->currentCharCountOnLine] = character - CHARACTER_FONT_INDEX_OFFSET;

                mb->currentCharCountOnLine++;

                if (renderMode != TEXT_RENDER_MODE_CHARACTER) break;

                if (mb->characterPrintSfx != MESSAGE_BOX_NO_SFX) {

                    // skip space characters
                    if ((character - CHARACTER_FONT_INDEX_OFFSET) != char_SPACE) {

                        setSfx(mb->characterPrintSfx + 1);
                        setSfxVolume(mb->characterPrintSfx + 1, 128);

                    }
            
                }
        
                continueProcessing = TRUE;
            
                break;
                
        }
            
    } 

    calculateInterpolatorStep((Interpolator*)&messageBoxes[index].textInterpolator);

}

u16 readCompressedCharacter(u16 index) {

    MessageBox *mb = &messageBoxes[index];

    u8 controlByteBitMasks[8] = { 0x80, 0x40, 0x20, 0x10, 8, 4, 2, 1 };

    u16 character;

    Swap16 swap;

    // every 8 characters, store control byte (which determines how to read 8 character stream)
    if ((mb->compressionBitIndex % 8) == 0) {
        mb->currentCompressionControlByte = *mb->currentCharPtr;        
        mb->currentCharPtr++;
    }
    
    // get two-byte value if needed
    if (mb->currentCompressionControlByte & controlByteBitMasks[mb->compressionBitIndex % 8]) {

        swap.byte[1] = *mb->currentCharPtr;
        mb->currentCharPtr++;

        swap.byte[0] = *mb->currentCharPtr;
        mb->currentCharPtr++;

        character = swap.halfword;

    } else {
        character = *mb->currentCharPtr; 
        mb->currentCharPtr++;
    }

    // only reset on new text
    mb->compressionBitIndex++;

    return character;
    
}

u8 readGameVariableChar(u16 index) {

    MessageBox *mb = &messageBoxes[index];
    GameVariableString *gvs = &gameVariableStrings[mb->gameVariableStringIndex];

    u8 result;

    result = gvs->ptr[mb->gameVariableStringLength];

    mb->gameVariableStringLength++;

    while (gvs->ptr[mb->gameVariableStringLength] == char_TERMINATOR
        && mb->gameVariableStringLength < gvs->maxLength) {

        mb->gameVariableStringLength++;

    }

    if (mb->gameVariableStringLength == gvs->maxLength) {
        mb->flags &= ~MESSAGE_BOX_PROCESSING_GAME_VARIABLE;
    }

    return result;
    
}

// returns rom address for text
u32 getTextAddress(u16 index, u16 textIndex) {

    MessageBox *mb = &messageBoxes[index];

    u32 result = textAddresses[mb->textAddressesIndex].romTextStart;

    result += textAddresses[mb->textAddressesIndex].indexVaddr[textIndex];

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

Gfx* setupMessageBoxScissor(Gfx* dl, MessageBox* messageBox) {

    u16 ulx, uly, lrx, lry;
    u16 halfCellSize;

    gDPSetCombineMode(dl++, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
    gDPSetRenderMode(dl++, G_RM_TEX_EDGE, G_RM_TEX_EDGE2);

    halfCellSize = (messageBox->fontContext.characterCellWidth / 2);

    ulx = messageBox->viewSpacePosition.x + 160.0f - halfCellSize - ((messageBox->textBoxLineCharWidth * messageBox->fontContext.characterCellWidth) / 2) + halfCellSize - ((messageBox->textBoxLineCharWidth * messageBox->characterSpacing) / 2);

    halfCellSize = (messageBox->fontContext.characterCellHeight / 2);

    uly = 120.0f - messageBox->viewSpacePosition.y - halfCellSize - (messageBox->textBoxVisibleRows * messageBox->fontContext.characterCellHeight / 2) + halfCellSize - (messageBox->textBoxVisibleRows * messageBox->lineSpacing / 2);

    lrx = ulx  + (messageBox->textBoxLineCharWidth * messageBox->fontContext.characterCellWidth) 
        + (messageBox->textBoxLineCharWidth * messageBox->characterSpacing);

    lry = uly + (messageBox->textBoxVisibleRows * messageBox->fontContext.characterCellHeight) 
        + (messageBox->textBoxVisibleRows * messageBox->lineSpacing);

    gDPSetScissor(dl++, G_SC_NON_INTERLACE, ulx, uly, lrx, lry);

    gDPSetTextureFilter(dl++, G_TF_BILERP);

    return dl++;
    
}

Gfx* renderMessageBoxLine(Gfx* dl, MessageBox* messageBox, u8 lineNumber, s32 totalProcessedCharacterCount) {

    FontBitmap sprite;
    
    u16 charOffset;

    u32 flags;

    u16 characterCount = 0;
    u8 i = 0;
    
    while (i < messageBox->textBoxLineCharWidth) {

        charOffset = i + (lineNumber * messageBox->textBoxLineCharWidth);
        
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

            gSPVertex(dl++, &fontVertices[gGraphicsBufferIndex][messageBox->totalCharactersProcessed + charOffset][0], 4, 0);

            gSP2Triangles(dl++, 0, 1, 2, 0, 0, 2, 3, 0);
            gDPPipeSync(dl++);

        }

        characterCount++;
        i++;

    }

    gDPPipeSync(dl++);
    gSPEndDisplayList(dl++);

    messageBox->charactersProcessedPerLine += characterCount;
    
    return dl++;
    
}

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

    MessageBox *mb = &messageBoxes[i];
    
    // bug: never initialized in the original
    u8 count = 0;

    if (mb->currentRGBA.r < mb->targetRGBA.r) {

        mb->currentRGBA.r += mb->deltaRGBA.r;

            if (mb->currentRGBA.r >= mb->targetRGBA.r) {
                mb->currentRGBA.r = mb->targetRGBA.r;
            } else {
                count++;
        }

    }

    if (mb->currentRGBA.r > mb->targetRGBA.r) {

        mb->currentRGBA.r -= mb->deltaRGBA.r;

        if (mb->currentRGBA.r <= mb->targetRGBA.r) {
                mb->currentRGBA.r = mb->targetRGBA.r;
            } else {
                count++;
            }
            
    }

    if (mb->currentRGBA.g < mb->targetRGBA.g) {

        mb->currentRGBA.g += mb->deltaRGBA.g;

        if (mb->currentRGBA.g >= mb->targetRGBA.g) {
            mb->currentRGBA.g = mb->targetRGBA.g;
            } else {
                count++;
            }
            
    }

    if (mb->currentRGBA.g > mb->targetRGBA.g) {

        mb->currentRGBA.g -= mb->deltaRGBA.g;

        if (mb->currentRGBA.g <= mb->targetRGBA.g) {
            mb->currentRGBA.g = mb->targetRGBA.g;
        } else {
            count++;
        }
        
    }

    if (mb->currentRGBA.b < mb->targetRGBA.b) {

        mb->currentRGBA.b += mb->deltaRGBA.b;

        if (mb->currentRGBA.b >= mb->targetRGBA.b) {
            mb->currentRGBA.b = mb->targetRGBA.b;
        } else {
            count++;
        }
    
    }

    if (mb->currentRGBA.b > mb->targetRGBA.b) {

        mb->currentRGBA.b -= mb->deltaRGBA.b;

        if (mb->currentRGBA.b <= mb->targetRGBA.b) {
            mb->currentRGBA.b = mb->targetRGBA.b;
        } else {
            count++;
        }
        
    }

    if (mb->currentRGBA.a < mb->targetRGBA.a) {

    mb->currentRGBA.a += mb->deltaRGBA.a;

        if (mb->currentRGBA.a >= mb->targetRGBA.a) {
            mb->currentRGBA.a = mb->targetRGBA.a;
        } else {
            count++;
        }
        
    }

    if (mb->currentRGBA.a > mb->targetRGBA.a) {

        mb->currentRGBA.a -= mb->deltaRGBA.a;

        if (mb->currentRGBA.a <= mb->targetRGBA.a) {
            mb->currentRGBA.a = mb->targetRGBA.a;
        } else {
            count++;
    }
    
    }
    
    return count;
    
}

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

        MessageBox *mb = &messageBoxes[i];

        if (mb->flags & MESSAGE_BOX_ACTIVE) {

            if (updateMessageBoxRGBA(i) == 0) {
                mb->flags |= MESSAGE_BOX_RGBA_COMPLETE;
            } 

            mb->totalCharactersProcessed = totalProcessedCharacterCount;

            if (!(mb->flags & MESSAGE_BOX_TEXT_COMPLETE) && (mb->flags & MESSAGE_BOX_INITIALIZED)) {

                if (!(mb->flags & MESSAGE_BOX_TEXT_END_REACHED)) {

                    // reset message buffer
                    clearMessageBoxTextBuffer(i);

                    if (mb->flags & MESSAGE_BOX_SCROLLING_DOWN) {
                        updateScrollDownAnimation(i);
                    }                    

                    if (mb->flags & MESSAGE_BOX_SCROLLING_UP) {
                        updateScrollUpAnimation(i);
                    }    

                    processText(i);

                    if (!(mb->flags & (MESSAGE_BOX_SCROLLING_DOWN | MESSAGE_BOX_SCROLLING_UP))) {

                        textUpdateCount = calculateInterpolatorStep((Interpolator*)&messageBoxes[i].textInterpolator);
                        j = 0;
                        
                        if (checkButtonPressed(CONTROLLER_1, mb->buttonMask)) {

                            if (!(mb->flags & MESSAGE_BOX_MODE_NO_INPUT)) {
                                mb->flags |= MESSAGE_BOX_BUTTON_PRESSED;
                            }
                            
                        }

                        if (checkButtonHeld(CONTROLLER_1, mb->buttonMask) && !(mb->flags & MESSAGE_BOX_SILENT)) {
                            textUpdateCount = 1;
                        }

                        while (j < textUpdateCount) {

                            if (mb->flags & MESSAGE_BOX_NEEDS_INTERPOLATOR_INIT) {
                                initializeInterpolator((Interpolator*)&messageBoxes[i].textInterpolator, mb->textInterpolationRate, 0);
                                mb->flags &= ~MESSAGE_BOX_NEEDS_INTERPOLATOR_INIT;    
                            }

                            updateMessageBoxText(i);
                            mb->flags &= ~MESSAGE_BOX_BUTTON_PRESSED;    
                            j++;
                            
                        }
                        
                    }

        }
                
            }

            mb->charactersProcessedPerLine = 0;

            // divide by max lines per text box
            extraLines = ((mb->flags >> 4) & 3) / 3;

            dlStartingPosition = dl;
            dl = setupMessageBoxScissor(dl, mb);

            k = 0;
            
            if (mb->textBoxVisibleRows + extraLines) {

                do {

                    dl = renderMessageBoxLine(dl, mb, k, totalProcessedCharacterCount);
                    addMessageCharSceneNode(mb, k, dlStartingPosition);
                    
                    dlStartingPosition = dl;
                    k++;
                    
                } while (k < mb->textBoxVisibleRows + extraLines);
                
            }

            // updated by renderMessageBoxLine
            totalProcessedCharacterCount += mb->charactersProcessedPerLine;
            
        }
        
    }

#ifdef DEBUG
    if (dl - messageBoxDisplayList[gGraphicsBufferIndex] >= 3072) {
        __assert("EX", "s:/system/message.c", 2524);
    }
#endif
    
}