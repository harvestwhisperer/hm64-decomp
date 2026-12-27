#include "common.h"

#include "game/weather.h"

#include "ld_symbols.h"

#include "system/globalSprites.h"
#include "system/map.h"
#include "system/mapController.h"
#include "system/math.h"
#include "system/sprite.h"

#include "game/game.h"
#include "game/gameStatus.h"
#include "game/time.h"

#include "assetIndices/sprites.h"

#include "buffers/buffers.h"

// bss
u8 gWeather;
u8 gForecast;

u8 weatherLightingAdjustments[5][4] = { 
    { 255, 255, 255, 255 }, // sunny
    { 176, 176, 192, 176 }, // rain
    { 255, 255, 255, 255 }, // rain alternate
    { 176, 176, 192, 176 }, // snow
    { 255, 255, 255, 255 } // typhoon
};


//INCLUDE_ASM("asm/nonmatchings/game/weather", setWeatherSprites);

void setWeatherSprites(void) {
    
    u8 i;
    
    u16 animationIndex = ((gWeather == RAIN || gWeather == UNUSED_RAIN) == FALSE) ? 0xFF : 0;

    if (gWeather == SNOW) {
        animationIndex = 1;
    }
    
    if (animationIndex != 0xFF) {

        for (i = 0; i < MAX_WEATHER_TEXTURES; i++) {
        
            dmaSprite(WEATHER_SPRITES_BASE + i, &_rainTextureSegmentRomStart, &_rainTextureSegmentRomEnd, &_rainAssetsIndexSegmentRomStart, &_rainAssetsIndexSegmentRomEnd, 0, 0, (void*)WEATHER_SPRITE_TEXTURE_BUFFER, NULL, WEATHER_SPRITE_PALETTE_BUFFER, WEATHER_SPRITE_ANIMATION_FRAME_METADATA_BUFFER, WEATHER_TEXTURE_TO_PALETTE_LOOKUP_BUFFER, NULL, 0, TRUE);
            setSpriteScale(WEATHER_SPRITES_BASE + i, 1.0f, 1.0f, 1.0f);
            setSpriteBlendMode(WEATHER_SPRITES_BASE + i, SPRITE_BLEND_ALPHA_DECAL_NO_Z);
            setSpriteColor(WEATHER_SPRITES_BASE + i, 255, 255, 255, 255);
            
            setMapWeatherSprite(MAIN_MAP_INDEX, i + 3, WEATHER_SPRITES_BASE + i, animationIndex);

        }
    }
}

//INCLUDE_ASM("asm/nonmatchings/game/weather", setForecast);

void setForecast(void) {
    
    u8 i;
    u8 currentScore;
    u8 score;
    
    // weights for weather types depending on season for forecasting
    // percents out of 100
    // i.e., sunny will be 85% of the forecasts in spring
    u8 forecastProbabilities[4][5] = {
        { 85, 15, 0, 0, 0 }, // SPRING
        { 85, 10, 0, 0, 5 }, // SUMMER
        { 85, 15, 0, 0, 0 }, // AUTUMN
        { 70, 0, 30, 0, 0 } // WINTER
    };

    // alternate weights; used if the WEATHER_WISH or HAVE_TURTLE_FIGURINE life event bit is set
    u8 forecastProbabilitiesAlternate[4][5] = {
        { 85, 15, 0, 0, 0 }, // SPRING
        { 85, 13, 0, 0, 2 }, // SUMMER
        { 85, 15, 0, 0, 0 }, // AUTUMN
        { 70, 0, 30, 0, 0 } // WINTER
    };

    score = getRandomNumberInRange(1, 100);
    
    currentScore = 0;
    i = 0;

    do {
        
        if (checkLifeEventBit(WEATHER_WISH) || checkLifeEventBit(HAVE_TURTLE_FIGURINE)) {
           currentScore += forecastProbabilitiesAlternate[gSeasonTomorrow-1][i];
        } else {
            currentScore += forecastProbabilities[gSeasonTomorrow-1][i];
        }
        
        i++;
        
    } while (i < 5 && currentScore < score);
    
    gForecast = i;

}

//INCLUDE_ASM("asm/nonmatchings/game/weather", setWeatherLighting);

Vec4f setWeatherLighting(u8 weather) {

    Vec4f lightingRGBA;
    
    lightingRGBA.r = weatherLightingAdjustments[weather - 1][0];
    lightingRGBA.g = weatherLightingAdjustments[weather - 1][1];
    lightingRGBA.b = weatherLightingAdjustments[weather - 1][2];
    lightingRGBA.a = weatherLightingAdjustments[weather - 1][3];
        
    return lightingRGBA;

}
