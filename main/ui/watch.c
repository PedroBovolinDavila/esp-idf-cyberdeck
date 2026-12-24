#include "view.h"

void watch_view(const State *s,uint32_t now){
    int m=s->editing?s->draft:s->seconds/60;
    sky(now);
    box(21,18,86,32,0);
    if(s->valid || s->editing){
        digits(30,23,m/60,4);
        digits(70,23,m%60,4);
        if(s->editing || s->seconds%2==0){
            rect(62,27,4,4); rect(62,35,4,4);
        }
        if(s->editing) rect(s->editing==1?30:70,45,28,2);
    } else label(64,30,"SEM HORA");
    label(64,54,s->editing==1?"AJUSTE A HORA":s->editing?"AJUSTE OS MINUTOS":s->synced?"HORA VIA WIFI":"OK PARA AJUSTAR");
}
