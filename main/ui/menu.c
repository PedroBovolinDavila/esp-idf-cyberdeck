#include "view.h"
static const char *names[APP_COUNT]={
    "CARTINHAS","CEU NOSSO","MOTIVOS","CASINHA",
    "JOGOS","CONFIGURA#@ES","TAROT","RELOGIO","FOCO","DIARIO","DESEJOS","CONQUISTAS","SONINHO"
};

void menu_view(const State *s,uint32_t now){
    uint32_t t=now-s->entered, elapsed=now-s->slide_start;
    int rem=elapsed<SLIDE_MS ? SLIDE_MS-elapsed : 0;
    int shift=s->direction*128*rem*rem/(SLIDE_MS*SLIDE_MS);
    for(int i=-1;i<=1;i++){
        int c=64+shift+128*i;
        if(c<-63 || c>191) continue;
        App app=(s->app+APP_COUNT+i)%APP_COUNT;
        icon(app,c,17+(t/630)%2,t);
        sparkle(c-43,24,1+t/350%3);
        sparkle(c+43,39,3-t/350%3);
        label(c,49,names[app]);
    }
    for(int i=0;i<5;i++){
        rect(5+i,31-i,2,1); rect(5+i,31+i,2,1);
        rect(121-i,31-i,2,1); rect(121-i,31+i,2,1);
    }
    for(int i=0;i<APP_COUNT;i++){
        int x=64+(i-6)*8;
        if(i==s->app) heart(x,58);
        else rect(x,60,2,2);
    }
}
void preview_view(App app,uint32_t t){
    sky(t);
    icon(app,64,16,t);
    label(64,46,names[app]);
    label(64,55,"EM CONSTRU#~O");
}
