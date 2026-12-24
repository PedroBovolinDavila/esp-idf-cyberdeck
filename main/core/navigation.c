#include "navigation.h"
#include "watch.h"

static void enter(State *s, Screen screen, uint32_t now) {
    s->screen = screen;
    s->entered = now;
    s->direction = 0;
}

void navigate(State *s, Key key, uint32_t now) {
    watch_tick(s,now);
    switch (s->screen) {
    case BOOT:
        if (key || now - s->entered >= BOOT_MS) enter(s, WELCOME, now);
        break;
    case WELCOME:
        if (key) enter(s, MENU, now);
        break;
    case MENU:
        if (key == LEFT || key == RIGHT) {
            s->direction = key == LEFT ? -1 : 1;
            s->app = (s->app + APP_COUNT + s->direction) % APP_COUNT;
            s->slide_start = now;
        } else if (key == BACK) enter(s, WELCOME, now);
        else if (key == OK) {
            enter(s, s->app == CLOCK_APP ? WATCH : PREVIEW, now);
            if (s->screen == WATCH && !s->valid) watch_key(s,OK);
        }
        break;
    case WATCH:
        if (key == BACK && !s->editing) enter(s,MENU,now);
        else watch_key(s,key);
        break;
    case PREVIEW:
        if (key == BACK || key == OK) enter(s, MENU, now);
        break;
    }
}
