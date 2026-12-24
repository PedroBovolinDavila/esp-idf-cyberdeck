#include "extras.h"
#include "house.h"
#include "navigation.h"
#include "watch.h"

static void enter(State *s, Screen screen, uint32_t now) {
    s->screen = screen;
    s->entered = now;
    s->direction = 0;
}

void navigate(State *s, Key key, uint32_t now) {
    watch_tick(s,now);
    house_tick(s,now);
    extras_tick(s,now);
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
            Screen target=EXTRA;
            s->selection=s->round=s->score=s->won=0;
            s->game_tick=now-3000;
            if(s->app==GAME) s->game_tick=now;
            if(s->app==SLEEP) s->asleep=1;
            if(s->app==CLOCK_APP) target=WATCH;
            if(s->app==TAROT) target=ORACLE;
            if(s->app==SETTINGS) target=NETWORK;
            if(s->app==TIME) target=MEMORY;
            if(s->app==LETTER) target=INBOX;
            if(s->app==PET) target=HOUSE;
            s->page=0;
            s->owner_tab=0;
            enter(s,target,now);
            if (s->screen == WATCH && !s->valid) watch_key(s,OK);
        }
        break;
    case ORACLE:{
        Stage old=s->tarot.stage;
        if(tarot_step(&s->tarot,key,now)) enter(s,MENU,now);
        if(old==FLIP && s->tarot.stage==READ){
            s->latest=1+s->tarot.drawn[s->tarot.cursor];
            if(s->reward<999) s->reward++;
        }
        break;
    }
    case NETWORK:
        if((key==LEFT || key==RIGHT) && !s->setup && s->owner_pin[0]) s->owner_tab^=1;
        if(key==OK && !s->owner_tab) s->request=1;
        if(key==BACK){ if(s->setup) s->request=1; else enter(s,MENU,now); }
        break;
    case EXTRA:
        if(key==BACK || (s->app==SLEEP && key)) enter(s,MENU,now);
        else extras_key(s,key,now);
        break;
    case HOUSE:
        if(key==BACK) enter(s,MENU,now);
        else house_key(s,key,now);
        break;
    case SECRET:
        if(key) enter(s,MEMORY,now);
        break;
    case MEMORY:
        if(key==RIGHT || key==LEFT) s->page^=1;
        if(key==BACK) enter(s,MENU,now);
        if(key==OK){
            if(s->secret && now-s->sequence<650){s->secret=0;enter(s,SECRET,now);}
            else {s->sequence=now;s->secret=1;}
        }
        break;
    case INBOX:
        if(key==RIGHT || key==LEFT) s->page^=1;
        if(key==BACK || key==OK) enter(s,MENU,now);
        break;
    case WATCH:
        if(s->synced){ if(key==BACK || key==OK) enter(s,MENU,now); break; }
        if (key == BACK && !s->editing) enter(s,MENU,now);
        else watch_key(s,key);
        break;
    case PREVIEW:
        if (key == BACK || key == OK) enter(s, MENU, now);
        break;
    }
}
