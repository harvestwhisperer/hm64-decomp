#ifndef _INITIALIZE_2_H_
#define _INITIALIZE_2_H_

#include "common.h"

/* entity slot layouts (initializeEntityInstances) */
#define ENTITY_LAYOUT_FARM 0
#define ENTITY_LAYOUT_DEFAULT 1
#define ENTITY_LAYOUT_FESTIVAL 2
#define ENTITY_LAYOUT_COW_FESTIVAL 3

/* loadLevel modes */
#define LOAD_LEVEL_KEEP_PLAYER_POSITION 0
#define LOAD_LEVEL_AT_SPAWN_POINT 1
#define LOAD_LEVEL_SKIP_NPCS_AND_ANIMALS 2

extern inline void launchIntroCutscene(u16 cutsceneIndex, u16 spawnPoint, u8 entityLayout);
extern void loadLevel(u8 loadMode);
extern void resumeGameplay(void);
extern void pauseGameplay();    
extern void initializeEntityInstances(u8 entityLayout);
extern void exitOverlayScreen(void);
extern void openOverlayScreen();   

extern void startNewDay(void);
extern void mainGameLoopCallback(void);

#endif