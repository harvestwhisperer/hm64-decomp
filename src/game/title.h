#ifndef _TITLE_H_
#define _TITLE_H_

#include "common.h"

/* title screen modes */
#define TITLE_MODE_PUSH_START 0
#define TITLE_MODE_SCROLL_TO_MENU 1
#define TITLE_MODE_SETUP_MENU 2
#define TITLE_MODE_MENU 3
#define TITLE_MODE_EXIT_TO_SELECTION 4
#define TITLE_MODE_EXIT_TO_DEMO 5

/* title screen menu rows */
#define TITLE_MENU_PLAY 0
#define TITLE_MENU_HOW_TO_PLAY 1

// demo cutscenes index
extern u8 demoCutsceneIndex;

extern void titleScreenMainLoopCallback();
extern void initializeTitleScreen(u8 skipToMenu);

#endif