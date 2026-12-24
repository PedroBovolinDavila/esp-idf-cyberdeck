#pragma once
#include <stdint.h>
typedef enum { NONE, LEFT, RIGHT, BACK, OK } Key;
typedef enum { BOOT, WELCOME, MENU, PREVIEW, WATCH } Screen;
typedef enum { LETTER, TIME, STAR, PET, GAME, SETTINGS, TAROT, CLOCK_APP, APP_COUNT } App;
enum { BOOT_MS = 4000, SLIDE_MS = 220 };
typedef struct {
    Screen screen;
    App app;
    uint32_t entered, slide_start;
    int direction;
    unsigned greeting;
    uint32_t last_tick, fraction;
    int seconds, draft, editing, valid;
} State;
void navigate(State *s, Key key, uint32_t now);
