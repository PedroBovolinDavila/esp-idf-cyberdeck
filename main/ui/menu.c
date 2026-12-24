#include "view.h"
static const char *names[APP_COUNT]={
    "CARTINHAS","NOSSO TEMPO","MOTIVOS","BICHINHO VIRTUAL",
    "JOGOS","CONFIGURA#@ES","TAROT","RELOGIO"
};

void menu_view(const State *s,uint32_t now){
    uint32_t t=now-s->entered, elapsed=now-s->slide_start;
    int rem=elapsed<SLIDE_MS ? SLIDE_MS-elapsed : 0;
    int shift=s->direction*128*rem*rem/(SLIDE_MS*SLIDE_MS);
    int hop=rem*(SLIDE_MS-rem)/2500;
    for(int i=-1;i<=1;i++){
        int c=64+shift+128*i;
        if(c<-63 || c>191) continue;
        App app=(s->app+APP_COUNT+i)%APP_COUNT;
        icon(app,c-14,18+(t/520)%2);
        mascot(c+17,21-hop,0,t);
        if(t%2400<1200) heart(c+3,19+t/400%3);
        else sparkle(c+4,23,2);
        sparkle(c-38,24,1+t/350%3);
        sparkle(c+37,36,3-t/350%3);
        label(c,48,names[app]);
    }
    for(int i=0;i<5;i++){
        rect(5+i,31-i,2,1); rect(5+i,31+i,2,1);
        rect(121-i,31-i,2,1); rect(121-i,31+i,2,1);
    }
    for(int i=0;i<APP_COUNT;i++){
        int x=32+i*9;
        if(i==s->app) heart(x,58);
        else rect(x-1,60,3,2);
    }
}
void preview_view(App app,uint32_t t){
    sky(t);
    icon(app,64,18);
    label(64,45,names[app]);
    label(64,55,"EM CONSTRU#~O");
}
