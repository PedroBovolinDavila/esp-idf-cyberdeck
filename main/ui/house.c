#include "view.h"
#include <stdio.h>
static void meter(int x,int y,int value){
    box(x,y,26,6,0);rect(x+2,y+2,value*22/100,2);
}
void house_view(const State *s,uint32_t now){
    int t=now/360%2;
    int sick=s->food<15 || s->joy<15 || s->energy<15;
    if(s->action==5){
        label(31,20,"COMIDA");meter(81,20,s->food);
        label(31,31,"ALEGRIA");meter(81,31,s->joy);
        label(31,42,"ENERGIA");meter(81,42,s->energy);
        label(64,54,sick?"PRECISO DE COLO":"ESTOU BEM!");
        return;
    }
    box(5,18,27,25,0);moon(16,28,7);sparkle(21,25,2);
    rect(6,35,25,1);rect(17,35,1,7);
    if(s->decor==1) for(int i=0;i<4;i++) heart(40+i*14,18+(i%2)*2);
    if(s->decor==2) for(int i=0;i<4;i++) sparkle(40+i*14,21,2+(t+i)%2);
    if(s->decor==3) for(int i=0;i<4;i++) moon(40+i*14,21,3);
    int x=59;
    if(!s->companion) mascot(x,26+t,0,s->asleep?2600:now);
    else {
        disk(x-5,31+t,5,0);disk(x+5,31+t,5,0);
        box(x-12,34,25,13,1);
        for(int i=-4;i<=4;i+=6) invert(x+i,34,3,13);
        invert(x+8,38,2,s->asleep?1:3);
        rect(x-15,40,4,1);
    }
    if(sick) label(81,31,"!");
    else if(s->asleep) label(81,29-t,"Z");
    else heart(80,31-t);
    char stars[8];
    snprintf(stars,sizeof stars,"%d",s->reward%1000);
    diamond(101,24,3);label(115,21,stars);
    box(94,38,27,11,0);rect(97,33,8,5);rect(94,42,27,1);
    rect(3,49,122,1);
    const char *actions[]={"ALIMENTAR","DAR CARINHO",s->asleep?"ACORDAR":"DORMIR",
        s->companion?"VER COELHO":"VER ABELHA",s->decor?"TROCAR ENFEITE":"DECORAR 3 ESTRELAS","CUIDADOS"};
    label(64,54,s->notice==2?"FALTAM ESTRELAS":s->notice==1?"FEITO!":actions[s->action]);
}
