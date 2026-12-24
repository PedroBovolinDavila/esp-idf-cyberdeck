#include "house.h"
static int cap(int v){return v<0?0:v>100?100:v;}
void house_tick(State *s,uint32_t now){
    if(!s->cared){
        s->food=85;s->joy=80;s->energy=90;s->cared=1;s->care_tick=now;
    }
    unsigned steps=(now-s->care_tick)/60000;
    if(steps){
        s->care_tick+=60000*steps;
        int m=steps;
        s->food=cap(s->food-m);
        s->joy=cap(s->joy-m);
        s->energy=cap(s->energy+(s->asleep?4:-1)*m);
        if(s->energy==100) s->asleep=0;
    }
    if(now-s->reaction_at>3200)s->reaction=0;
    if(now-s->feedback>1200) s->notice=0;
}
void house_key(State *s,Key key,uint32_t now){
    if(key==RIGHT || key==LEFT){
        s->action=(s->action+(key==RIGHT?1:5))%6;
        s->notice=0;
    }
    if(key!=OK) return;
    s->feedback=now;s->notice=1;
    s->reaction=s->action+1;s->reaction_at=now;
    if(s->action<2)s->asleep=0;
    switch(s->action){
    case 0: s->food=cap(s->food+25);break;
    case 1: s->joy=cap(s->joy+25);break;
    case 2: s->asleep^=1;break;
    case 3: s->asleep=0;s->joy=cap(s->joy+15);s->energy=cap(s->energy-3);break;
    case 4:
        if(!s->decor && s->reward<3) s->notice=2;
        else if(!s->decor){s->reward-=3;s->decor=1;}
        else s->decor=s->decor%3+1;
        break;
    case 5: s->notice=0;break;
    }
}
