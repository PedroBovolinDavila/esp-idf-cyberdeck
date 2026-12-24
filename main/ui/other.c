#include "profile.h"
#include "view.h"
#include <stdio.h>
#include <string.h>
void other_view(const State *s,uint32_t now){
    if(s->screen==SECRET){
        sky(now);heart(64,20+now/300%2);label(64,32,HIDDEN_LINE1);label(64,43,HIDDEN_LINE2);label(64,54,HIDDEN_LINE3);
    } else if(s->screen==NETWORK){
        if(!s->setup && s->owner_tab && s->owner_pin[0]){
            label(64,19,"DONO / ANOTE O PIN");
            label(64,31,s->owner_pin);
            label(64,43,"SOME APOS LOGIN");
            label(64,55,"SETA PARA VOLTAR");
            return;
        }
        label(64,19,s->setup?"REDE STAR-SETUP":s->connected?"PESSOA / WIFI":"WIFI OFFLINE");
        label(64,30,s->setup?"192.168.4.1":s->connected?s->ip:"USE REDE 2.4 GHZ");
        if(s->setup || s->connected) label(64,41,s->pin);
        label(64,54,s->setup?"VOLTAR PARA SAIR":s->owner_pin[0]?"SETA DONO / OK WIFI":"OK CONFIGURA WIFI");
    } else if(s->screen==MEMORY){
        sky(now);
        if(!s->page){
            disk(64,30,12,1);
            for(int i=-6;i<=6;i++) invert(75,30+i,1,1);
            invert(59,25,2,2);invert(68,34,3,2);invert(61,37,1,1);
            label(64,46,MEMORY_DATE);label(64,56,MEMORY_PHASE);
        } else {
            label(64,21,MEMORY_PLACE);
            label(64,33,MEMORY_LABEL);
            heart(64,49);
        }
    } else {
        if(!s->letter[0]){
            label(64,24,"SEM CARTINHAS");
            label(64,40,"ABRA O PAINEL WIFI");
        } else {
            char part[61]={0};
            memcpy(part,s->letter+60*s->page,60);
            paragraph(part,18);
            if(strlen(s->letter)>60) label(64,56,s->page?"2/2":"1/2");
        }
    }
}
