#include "watch.h"

void watch_tick(State *s, uint32_t now) {
    uint64_t elapsed = (uint32_t)(now-s->last_tick) + (uint64_t)s->fraction;
    s->last_tick = now;
    if (!s->valid) return;
    s->seconds = (s->seconds + elapsed/1000) % 86400;
    s->fraction = elapsed%1000;
}

void watch_key(State *s, Key key) {
    if (key == BACK) s->editing = 0;
    if (key == OK) {
        if (!s->editing) s->draft = s->valid ? s->seconds/60 : 720;
        if (++s->editing == 3) {
            s->seconds = s->draft*60;
            s->valid = 1;
            s->fraction = s->editing = 0;
        }
    }
    if (!s->editing || (key != RIGHT && key != LEFT)) return;
    int delta = key == RIGHT ? 1 : -1;
    if (s->editing == 1) s->draft = (s->draft+1440+60*delta)%1440;
    else s->draft = s->draft/60*60 + (s->draft%60+60+delta)%60;
}
