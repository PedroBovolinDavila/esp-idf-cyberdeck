#pragma once
#include "tarot.h"
#include <stdint.h>
typedef enum { NONE, LEFT, RIGHT, BACK, OK } Key;
typedef enum { BOOT, WELCOME, MENU, PREVIEW, WATCH, ORACLE, NETWORK, MEMORY, INBOX, HOUSE, SECRET, EXTRA } Screen;
typedef enum { LETTER, TIME, STAR, PET, GAME, SETTINGS, TAROT, CLOCK_APP, FOCUS, DIARY, WISH, BADGES, SLEEP, APP_COUNT } App;
enum { BOOT_MS = 4000, SLIDE_MS = 220 };
typedef struct {
    Screen screen;
    App app;
    uint32_t entered, slide_start;
    int direction;
    unsigned greeting;
    uint32_t last_tick, fraction;
    int seconds, draft, editing, valid;
    Tarot tarot;
    char ip[16], pin[13], letter[121];
    int setup, request, page, synced, connected, latest;
    int reward;
    int mood, wishes, sessions, games, selection, round, score, active, won;
    uint32_t focus_left, focus_tick, game_tick;
    uint8_t moods[7];
    int decor, action, secret, reaction;
    uint32_t reaction_at;
    int wish_pending, wish_trigger, owner_tab;
    char owner_pin[13];
    uint32_t care_tick, feedback, sequence;
    int food, joy, energy, asleep, cared, notice;
} State;
void navigate(State *s, Key key, uint32_t now);
