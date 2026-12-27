#include "common.h"
#include "yay0.h"

#include "system/sprite.h"

#include "system/graphic.h"
#include "system/spriteDMAManager.h"
#include "system/sceneGraph.h"

#include "mainproc.h"

// bss
u16 bitmapCounter;

BitmapObject bitmaps[MAX_BITMAPS];
Gfx spriteDisplayList[2][2176] __attribute__((aligned(16)));
Vtx bitmapVertices[2][128][4];

void initializeBitmaps(void) {

    u16 i, j, k;

    for (i = 0; i < MAX_BITMAPS; i++) {
        BitmapObject *bm = &bitmaps[i];
        bm->flags = 0;
        bm->renderingFlags = 0;
        bm->spriteNumber = 0;
        bm->vtxIndex = 0;
        bm->viewSpacePosition.x = 0;
        bm->viewSpacePosition.y = 0;
        bm->viewSpacePosition.z = 0;
        bm->scaling.x = 1.0f;
        bm->scaling.y = 1.0f;
        bm->scaling.z = 1.0f;
        bm->rotation.x = 0;
        bm->rotation.y = 0;
        bm->rotation.z = 0;
        bm->rgba.r = 255.0f;
        bm->rgba.g = 255.0f;
        bm->rgba.b = 255.0f;
        bm->rgba.a = 255.0f;
    }

    for (j = 0; j < 2; j++) {
        for (k = 0; k < 128; k++) {
            bitmapVertices[j][k][0].v.flag = 0;
            bitmapVertices[j][k][1].v.flag = 0;
            bitmapVertices[j][k][2].v.flag = 0;
            bitmapVertices[j][k][3].v.flag = 0;
        }
    }
    
    bitmapCounter = 0;

}

void resetBitmaps(void) {

    int i = 0;
    
    bitmapCounter = 0;

    while (i < MAX_BITMAPS) {
        bitmaps[i].flags = 0; 
        i++;
    } 

}

// unused
// u16 setBitmapWithSize(u8 *timg, u8 *pal, s32 width, s32 height, s32 fmt, s32 size, u32 arg6, u32 arg7, u16 flags) {
    
//     u16 result;
    
//     result = bitmapCounter;  
     
//     if (bitmapCounter < MAX_BITMAPS) {
//         bitmaps[bitmapCounter].timg = timg;
//         bitmaps[bitmapCounter].pal = pal;
//         bitmaps[bitmapCounter].width = width;
//         bitmaps[bitmapCounter].height = height;
//         bitmaps[bitmapCounter].fmt = fmt;
//         bitmaps[bitmapCounter].pixelSize = size; 
//         bitmaps[bitmapCounter].flags = flags | BITMAP_ACTIVE;
//         bitmaps[bitmapCounter].renderingFlags = 0;
//         bitmapCounter++;
//     } else { 
//         result = 0xFFFF;
//     }
    
//     return result;

// }

u16 setBitmap(u8 *timg, u16 *pal, u16 flags) {

    u16 bitmapIndex = bitmapCounter;
    
    if (bitmapCounter < MAX_BITMAPS) {
        BitmapObject *bm = &bitmaps[bitmapCounter];
        bm->flags = flags | BITMAP_ACTIVE;
        bm->renderingFlags = 0;
        bm->timg = timg;
        bm->pal = pal;
        bitmapCounter++;
    } else {
        bitmapIndex = 0xFFFF;
    }

    return bitmapIndex;
    
}

bool setBitmapAnchorAlignment(u16 index, u16 horizontalAlignment, u16 verticalAlignment) {

    BitmapObject *bm = &bitmaps[index];
    
    bool result = FALSE;

    u32 horizontalFlags;
    u32 verticalFlags;

    if (index < MAX_BITMAPS) {

        if (bm->flags & BITMAP_ACTIVE) {

            bm->renderingFlags &= ~BITMAP_ANCHOR_MASK;

            horizontalFlags = BITMAP_ANCHOR_H(horizontalAlignment);
            bm->renderingFlags |= horizontalFlags;

            verticalFlags = BITMAP_ANCHOR_V(verticalAlignment);
            bm->renderingFlags |= verticalFlags;

            result = TRUE;

        }
    }
    
    return result;

}

bool setBitmapAxisMapping(u16 index, u16 mode) {

    BitmapObject *bm = &bitmaps[index];
    
    bool result = FALSE;
    int temp;
    
    if (index < MAX_BITMAPS) {

        if (bm->flags & BITMAP_ACTIVE) {
            
            bm->renderingFlags &= ~BITMAP_AXIS_MAPPING_MASK;
            temp = BITMAP_AXIS(mode);
            bm->renderingFlags |= temp;
            
            result = TRUE;

        }
    }

    return result;

}

bool setBitmapTriangleWinding(u16 index, u16 reverseWinding) {

    BitmapObject *bm = &bitmaps[index];

    bool result = FALSE;
    
    if (index < MAX_BITMAPS) {
        
        if (bm->flags & BITMAP_ACTIVE) {

            if (reverseWinding) {
                bm->renderingFlags |= SPRITE_RENDERING_REVERSE_WINDING;
            } else {
                bm->renderingFlags &= ~SPRITE_RENDERING_REVERSE_WINDING;
            }
            
            result = TRUE;

        }
    }

    return result;

}

bool setBitmapFlip(u16 index, bool flipHorizontal, bool flipVertical) {

    BitmapObject *bm = &bitmaps[index];
    
    bool result = FALSE;
    
    if (index < MAX_BITMAPS) {

        if (bm->flags & BITMAP_ACTIVE) {
    
            if (flipHorizontal) {
                bm->renderingFlags |= BITMAP_RENDERING_FLIP_HORIZONTAL;
            }
            
            if (flipVertical) {
               bm->renderingFlags |= BITMAP_RENDERING_FLIP_VERTICAL;
            }
            
            result = TRUE;

        }
    }
    
    return result;
    
}

bool setBitmapBlendMode(u16 index, u16 blendMode) {

    BitmapObject *bm = &bitmaps[index];

    bool result = FALSE;
    int temp;
    
    if (index < MAX_BITMAPS) {

        if (bm->flags & BITMAP_ACTIVE) {
            
            bm->renderingFlags &= ~BITMAP_BLEND_MODE_MASK;
            temp = BITMAP_BLEND(blendMode);
            bm->renderingFlags |= temp;
            
            result = TRUE;

        }
        
    }
    
    return result;
    
}

bool setBitmapViewSpacePosition(u16 index, f32 x, f32 y, f32 z) {

    BitmapObject *bm = &bitmaps[index];
    
    bool result = FALSE;
    
    if (index < MAX_BITMAPS) {
        
        if (bm->flags & BITMAP_ACTIVE) {

            bm->viewSpacePosition.x = x;
            bm->viewSpacePosition.y = y;
            bm->viewSpacePosition.z = z;

            result = TRUE;

        }
    }
    
    return result;

}

bool setBitmapScale(u16 index, f32 x, f32 y, f32 z) {

    BitmapObject *bm = &bitmaps[index];
    
    bool result = FALSE;
    
    if (index < MAX_BITMAPS) {
        
        if (bm->flags & BITMAP_ACTIVE) {

            bm->scaling.x = x;
            bm->scaling.y = y;
            bm->scaling.z = z;

            result = TRUE;

        }
    }
    
    return result;

}

bool setBitmapRotation(u16 index, f32 x, f32 y, f32 z) {

    BitmapObject *bm = &bitmaps[index];

    bool result = FALSE;

    if (index < MAX_BITMAPS) {
        
        if (bm->flags & BITMAP_ACTIVE) {

            bm->rotation.x = x;
            bm->rotation.y = y;
            bm->rotation.z = z;

            result = TRUE;

        }
    }
    
    return result;

}

bool setBitmapRGBA(u16 index, u8 r, u8 g, u8 b, u8 a) {

    BitmapObject *bm = &bitmaps[index];
    
    bool result = FALSE;
    
    if (index < MAX_BITMAPS) {
        
        if (bm->flags & BITMAP_ACTIVE) {
            
            bm->rgba.r = r;
            bm->rgba.g = g;
            bm->rgba.b = b;
            bm->rgba.a = a;
            
            result = TRUE;

        }
    }
    
    return result; 

}

bool setBitmapAnchor(u16 index, s16 anchorX, s16 anchorY) {

    BitmapObject *bm = &bitmaps[index];

    bool result = FALSE;
    
    if (index < MAX_BITMAPS) {
        
        if (bm->flags & BITMAP_ACTIVE) {
            
            bm->anchorX = anchorX;
            bm->anchorY = anchorY;
            
            result = TRUE;

        }
    }
    
    return result;
    
}

// Loads one compressed frame from a per-frame-compressed spritesheet into
// `timg` and returns the *decompressed* frame size. Callers that pack
// multiple layered frames back-to-back in RAM use the returned size as the
// RAM stride — getTextureLength(spritesheetIndex) returns the compressed
// length, which is correct for DMA but wrong for the RAM layout.
u32 setSpriteDMAInfo(u16 index, u32 *spritesheetIndex, u8 *timg, u8 *romAddr) {

    u32 offset = spritesheetIndex[index];
    u32 compressedLen = getTextureLength(index, spritesheetIndex);

    dmaReadRom((u32)romAddr + offset, timg, compressedLen);

    // Decompressed size lives at bytes 4..7 of the Yay0 header in yay0Scratch.
    return ((u32)yay0Scratch[4] << 24) | ((u32)yay0Scratch[5] << 16)
         | ((u32)yay0Scratch[6] << 8)  | (u32)yay0Scratch[7];

}

// Size in RAM of a picture that setSpriteDMAInfo() loaded earlier, from the picture's own header: what
// setSpriteDMAInfo() returned for it then. Pictures are padded to 8 bytes.
u32 getLoadedTextureLength(u8 *timg) {

    u32 length = (timg[4] | (timg[5] << 8)) * (timg[6] | (timg[7] << 8)); // width * height, byte swapped

    // 4 bits per pixel; the same test as in setBitmapFormat()
    if (((timg[3] >> 4) & 0xF) == 1) {
        length /= 2;
    }

    return (length + 8 + 7) & ~7;

}

u32 getTextureLength(u16 spriteIndex, u32 spritesheetIndex[]) {
    
    u16 counter = spriteIndex + 1;
    
    // check if next sprite has same address (some sprites are reused with different palettes)
    if (spritesheetIndex[counter] == spritesheetIndex[spriteIndex]) {
        
        while (spritesheetIndex[counter] == spritesheetIndex[spriteIndex]) {
            counter++;
        } 
        
    }
    
    return spritesheetIndex[counter] - spritesheetIndex[spriteIndex];
    
}

inline Gfx* setBitmapBlendModeDisplayList(Gfx* dl, u16 blendMode) {

    switch (blendMode) {
        case SPRITE_BLEND_DEFAULT:
            break;
        case SPRITE_BLEND_OPAQUE:
            gDPSetCombineMode(dl++, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
            gDPSetRenderMode(dl++, G_RM_AA_ZB_OPA_SURF, G_RM_NOOP2);
            break;
        //  Alpha-modulated blending (for fading/transparency control)
        case SPRITE_BLEND_ALPHA_MODULATED:
            gDPSetCombineMode(dl++, G_CC_MODULATEIA, G_CC_MODULATEIA);
            gDPSetRenderMode(dl++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
            break;
        // Alpha-decal with Z-buffer (for sprites with baked alpha)
        case SPRITE_BLEND_ALPHA_DECAL:
            gDPSetCombineMode(dl++, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
            gDPSetRenderMode(dl++, G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2);
            break;
        // Alpha-decal without Z-buffer
        case SPRITE_BLEND_ALPHA_DECAL_NO_Z:
            gDPSetCombineMode(dl++, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
            gDPSetRenderMode(dl++, G_RM_AA_TEX_EDGE, G_RM_AA_TEX_EDGE2);
            break;
    }
    
    return dl++;

}

inline void calculateSceneNodePosition(Vec3f* calculatedPosition, BitmapObject* sprite) {
    
    s32 width;
    s32 height;
    f32 scaleX;
    f32 scaleY;
    s32 scaledWidth;
    s32 scaledHeight;

    width = sprite->width;
    scaleX = sprite->scaling.x;
    height = sprite->height;
    scaleY = sprite->scaling.y;
    
    calculatedPosition->x = sprite->viewSpacePosition.x;
    calculatedPosition->y = sprite->viewSpacePosition.y;
    calculatedPosition->z = sprite->viewSpacePosition.z;

    scaledWidth = (width / 2) * scaleX;
    scaledHeight  = (height / 2) * scaleY;

    if (((sprite->renderingFlags >> BITMAP_ANCHOR_H_SHIFT) & 3) == SPRITE_ANCHOR_POSITIVE) {
        calculatedPosition->x = sprite->viewSpacePosition.x + scaledWidth;
    }
    if (((sprite->renderingFlags >> BITMAP_ANCHOR_H_SHIFT) & 3) == SPRITE_ANCHOR_NEGATIVE) {
        calculatedPosition->x = sprite->viewSpacePosition.x - scaledWidth;
    }
    if (((sprite->renderingFlags >> BITMAP_ANCHOR_V_SHIFT) & 3) == SPRITE_ANCHOR_POSITIVE) {
        calculatedPosition->y = sprite->viewSpacePosition.y + scaledHeight;
    }
    if (((sprite->renderingFlags >> BITMAP_ANCHOR_V_SHIFT) & 3) == SPRITE_ANCHOR_NEGATIVE) {
        calculatedPosition->y = sprite->viewSpacePosition.y - scaledHeight;
    }

}

Gfx* generateBitmapDisplayList(Gfx* dl, BitmapObject* bitmap, u16 spriteNumber) {

    u16 vtxIndex;

    u32 textureByteOffset;
    u16 textureOffset;
    u16 textureHeight;
    u16 bytesPerRow;
    u16 textureSize;

    u16 remainingSize;
    
    bitmap->spriteNumber = spriteNumber;

    dl = setBitmapBlendModeDisplayList(dl, (bitmap->renderingFlags >> BITMAP_BLEND_SHIFT) & 7);

    gSPTexture(dl++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);

    if (bitmap->flags & BITMAP_USE_BILINEAR_FILTERING) {
        gDPSetTextureFilter(dl++, G_TF_BILERP);
    } else {
        gDPSetTextureFilter(dl++, G_TF_POINT);
    }
    
    switch (bitmap->pixelSize) {
        
        case G_IM_SIZ_4b:
            textureHeight = 4096 / bitmap->width;
            bytesPerRow = bitmap->width / 2;
            break;
            
        case G_IM_SIZ_8b:
            textureHeight = 2048 / bitmap->width;
            bytesPerRow = bitmap->width;
            break;
        
        case G_IM_SIZ_16b:
            textureHeight = 2048 / bitmap->width;
            bytesPerRow = bitmap->width * 2;
            break;
            
        case G_IM_SIZ_32b:
            textureHeight = 2048 / bitmap->width;
            bytesPerRow = bitmap->width * 4;
            break;

    }
    
    remainingSize = bitmap->height;

    textureOffset = 0;
    textureByteOffset = 0;
    vtxIndex = 0;
    
    do {
    
        textureSize = remainingSize;
    
        if (textureSize > textureHeight) {
          textureSize = textureHeight;
        }
        
        setupBitmapVertices((&bitmapVertices[gGraphicsBufferIndex][bitmap->spriteNumber + vtxIndex]), 
            bitmap->width, 
            bitmap->height, 
            textureSize, 
            textureOffset, 
            bitmap->renderingFlags & BITMAP_RENDERING_FLIP_HORIZONTAL, 
            bitmap->renderingFlags & BITMAP_RENDERING_FLIP_VERTICAL, 
            bitmap->anchorX,
            bitmap->anchorY, 
            bitmap->renderingFlags, 
            bitmap->rgba.r, 
            bitmap->rgba.g, 
            bitmap->rgba.b, 
            bitmap->rgba.a
        );

        dl = loadBitmapTexture(dl, bitmap, textureByteOffset, textureSize);

        gSPVertex(dl++, &bitmapVertices[gGraphicsBufferIndex][bitmap->spriteNumber + vtxIndex][0], 4, 0);

        // append triangle commands
        if (bitmap->renderingFlags & SPRITE_RENDERING_REVERSE_WINDING) {
          gSP2Triangles(dl++, 0, 2, 1, 0, 0, 3, 2, 0);
        }
        else {
          gSP2Triangles(dl++, 0, 1, 2, 0, 0, 2, 3, 0);
        }
            
        remainingSize -= textureSize;
        textureOffset += textureSize;
        vtxIndex++;

        textureByteOffset += textureSize * bytesPerRow;
        gDPPipeSync(dl++);

    } while (remainingSize);

    gSPEndDisplayList(dl++);
    bitmap->vtxIndex = vtxIndex;
    
    return dl;
    
}

static void processBitmapSceneNode(BitmapObject* sprite, Gfx *dl) {

    Vec3f vec;

    u16 spriteIndex; 

    // adjust scaling if needed
    calculateSceneNodePosition(&vec, sprite);

    spriteIndex = addSceneNode(dl, (sprite->flags & (0x8 | SCENE_NODE_UPDATE_SCALE | SCENE_NODE_UPDATE_ROTATION | SCENE_NODE_TRANSFORM_EXEMPT)) | SCENE_NODE_Z_OFFSET);

    addSceneNodePosition(spriteIndex, vec.x, vec.y, vec.z);
    addSceneNodeScaling(spriteIndex, sprite->scaling.x, sprite->scaling.y, sprite->scaling.z);
    addSceneNodeRotation(spriteIndex, sprite->rotation.x, sprite->rotation.y, sprite->rotation.z);

}

void updateBitmaps(void) {

    u16 i;

    Gfx *dlStartPosition;
    Gfx *dl = spriteDisplayList[gGraphicsBufferIndex];

    u16 spriteNumber = 0;
    
    for (i = 0; i < MAX_BITMAPS; i++) {
        BitmapObject *bm = &bitmaps[i];

        if (bm->flags & BITMAP_ACTIVE) {

            setBitmapFormat(bm, bm->timg, bm->pal);

            dlStartPosition = dl;
            dl = generateBitmapDisplayList(dl, bm, spriteNumber);

            processBitmapSceneNode(bm, dlStartPosition);

            spriteNumber += bm->vtxIndex;
            bm->flags &= ~BITMAP_ACTIVE;

       }
   }

    if (dl - spriteDisplayList[gGraphicsBufferIndex] >= 2176) {
        __assert("EX", "s:/system/sprite.c", 820);
    }

}
