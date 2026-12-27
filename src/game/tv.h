#ifndef _TV_H_
#define _TV_H_

#include "common.h"

extern void initializeTVAssets(void);
extern void incrementVarietyShowCounter(void); 
extern void tvMainLoopCallback(void);

#define WEATHER_CHANNEL 0
#define NEWS_CHANNEL 1
#define EDUCATION_CHANNEL 2
#define STATIC_CHANNEL 3
#define VARIETY_CHANNEL 3

// TODO: finish adding these
// content
#define BLUE_SCREEN 0
#define SUNNY_FORECAST 1
#define RAIN_FORECAST 2
#define SNOW_FORECAST 3
#define TYPHOON_FORECAST 4
#define STATIC 19

#define STATIC_PICTURE 0
#define BLUE_SCREEN_PICTURE 1
#define EDUCATION_CHANNEL_PICTURE 2
#define SUNNY_FORECAST_PICTURE 3
#define RAIN_FORECAST_PICTURE 4
#define SNOW_FORECAST_PICTURE 5
#define TYPHOON_FORECAST_PICTURE 6
#define NEWS_SPRING_PICTURE 7
#define NEWS_SUMMER_PICTURE 8
#define NEWS_AUTUMN_PICTURE 9
#define NEWS_WINTER_PICTURE 10
#define CUT_THE_VILLAIN_PICTURE 11
#define SING_TONIGHT_PICTURE_1 12
#define SING_TONIGHT_PICTURE_2 13
#define THE_MONMON_SHOW_PICTURE 14
#define SPORTS_PICTURE 15
#define RED_STRING_OF_FATE_PICTURE_1 16
#define RED_STRING_OF_FATE_PICTURE_2 17
#define SECRET_SOLDIER_PICTURE 18
#define ICHIGO_PICTURE 19

#define NEWS_SPRING 5
#define NEWS_SUMMER 6
#define NEWS_AUTUMN 7
#define NEWS_WINTER 8
#define EDUCATIONAL_CHANNEL_1 9
#define EDUCATIONAL_CHANNEL_2 10
#define EDUCATIONAL_CHANNEL_3 11
#define VARIETY_CUT_THE_VILLAIN 12
#define VARIETY_SING_TONIGHT 13
#define VARIETY_THE_MONMON_SHOW 14
#define VARIETY_SPORTS 15
#define VARIETY_RED_STRING_OF_FATE 16
#define VARIETY_SECRET_SOLIDER 17
#define VARIETY_ICHIGO 18

#define TV_MODE_LOAD 0
#define TV_MODE_DIALOGUE 1
#define TV_MODE_WATCHING 2

#define TV_NO_TEXT 0xFF

// first text of each show (TV_TEXT_INDEX); the episode counter is added
#define CUT_THE_VILLAIN_TEXT_BASE 80
#define SING_TONIGHT_TEXT_BASE 90
#define THE_MONMON_SHOW_TEXT_BASE 100
#define SPORTS_TEXT_BASE 110
#define RED_STRING_OF_FATE_TEXT_BASE 120
#define SECRET_SOLDIER_TEXT_BASE 130
#define ICHIGO_TEXT_BASE 150

#define TV_SCREEN_MAP_OBJECT 9

// D_80170270
typedef struct {
    u16 textIndex;
    u8 contentIndex;
    u8 pictureIndex;
    u8 mode;
    u8 channelIndex;
    u8 varietyShowEpisodeCounters[7];
} TVContext;

extern TVContext tvContext;

#endif