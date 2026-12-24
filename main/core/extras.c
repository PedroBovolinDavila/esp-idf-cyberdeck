#include "extras.h"
#include <string.h>
static void award(State *s,int n){
    s->reward+=n;
    if(s->reward>999) s->reward=999;
}
void extras_tick(State *s,uint32_t now){
    if(!s->active) return;
    uint32_t elapsed=now-s->focus_tick;
    s->focus_tick=now;
    if(elapsed<s->focus_left) s->focus_left-=elapsed;
    else {
        s->active=0;s->focus_left=0;s->sessions++;award(s,3);
        s->notice=3;s->feedback=now;
    }
}
void extras_key(State *s,Key key,uint32_t now){
    int dir=(key==RIGHT)-(key==LEFT);
    switch(s->app){
    case FOCUS:
        if(key==OK){
            if(!s->focus_left) s->focus_left=25*60000;
            s->active^=1;s->focus_tick=now;
        }
        if(!s->active && dir) s->focus_left=dir>0?25*60000:5*60000;
        break;
    case DIARY:
        s->mood=(s->mood+dir+5)%5;
        if(key==OK){
            memmove(s->moods+1,s->moods,6);
            s->moods[0]=s->mood+1;
            s->feedback=now;s->notice=4;
        }
        break;
    case WISH:
        if(key==OK && (!s->wishes || now-s->game_tick>2000)){
            s->wishes++;s->game_tick=now;
        }
        break;
    case BADGES: s->selection=(s->selection+dir+5)%5;break;
    case STAR: s->selection=(s->selection+dir+6)%6;break;
    case GAME:
        s->selection=(s->selection+dir+3)%3;
        if(s->won && key==OK){
            s->round=s->score=s->won=0;s->game_tick=now;
        } else if(!s->won){
            int step=(now-s->game_tick)/850;
            if(step>=10){
                s->won=1;
                if(s->score>=6){award(s,2);s->games++;}
            }else if(key==OK && s->round!=step+1){
                if(s->selection==(step*step+step/3+s->games)%3)s->score++;
                s->round=step+1;
            }
        }
        break;
    default: break;
    }
}
