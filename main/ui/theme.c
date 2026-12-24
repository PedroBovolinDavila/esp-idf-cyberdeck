#include "profile.h"
#include "view.h"
#include <string.h>

void sky(uint32_t t){
    for(int i=0;i<6;i++){
        int x=i<3?5+i*5:122-(i-3)*5;
        sparkle(x,22+((i*13)%22),(i+t/320)%3);
    }
}

void render(const State *s,uint32_t now){
    memset(frame,0,sizeof frame);
    if(s->screen==HOUSE){ house_view(s,now);return; }
    uint32_t t=now-s->entered;
    heart(9,5);
    label(39,4,DECK_NAME);
    for(int i=66;i<83;i+=4) rect(i,7,2,1);
    if(s->valid){
        digits(89,3,s->seconds/3600,2);
        digits(109,3,s->seconds/60%60,2);
        rect(105,5,2,2); rect(105,9,2,2);
    } else {
        sparkle(93,8,2); sparkle(105,6,4); sparkle(117,8,2);
    }
    rect(2,15,124,1);
    switch(s->screen){
    case BOOT: boot_view(t); break;
    case WELCOME: welcome_view(s->greeting,t); break;
    case MENU: menu_view(s,now); break;
    case PREVIEW: preview_view(s->app,t); break;
    case WATCH: watch_view(s,now); break;
    case ORACLE: tarot_view(s,now);break;
    case EXTRA: extras_view(s,now);break;
    case HOUSE: house_view(s,now);break;
    case SECRET: case NETWORK: case MEMORY: case INBOX: other_view(s,now);break;
    }
}
