#include "view.h"
#include <stdio.h>
static const char *moods[]={"TRISTE","CANSADA","CALMA","FELIZ","RADIANTE"};
static const char *reasons[]={
    "SEU JEITO DE FAZER O TEMPO ESQUECER DE PASSAR.",
    "A DOCURA DAS SUAS PALAVRAS.",
    "SUA RISADA QUE EU GUARDARIA NUM POTINHO.",
    "AS COISAS PEQUENAS QUE SO VOCE PERCEBE.",
    "CADA HISTORIA QUE VOCE ME CONTA.",
    "SEU JEITO DE FAZER UM DIA COMUM VIRAR POESIA."
};
static const char *badges[]={"ORACULO","DECORADORA","CONCENTRADA","SONHADORA","ESTRELA GUIA"};
void extras_view(const State *s,uint32_t now){
    char buf[22];
    uint32_t t=now-s->entered;
    switch(s->app){
    case STAR:
        heart(64,18+t/400%2);paragraph(reasons[s->selection],28);
        snprintf(buf,sizeof buf,"%d / 6",s->selection+1);label(64,56,buf);break;
    case FOCUS:{
        unsigned sec=s->focus_left?(s->focus_left+999)/1000:1500;
        digits(28,22,sec/60,4);digits(70,22,sec%60,4);
        rect(61,26,4,4);rect(61,35,4,4);
        rect(14,46,100,1);rect(14,45,sec/15,3);
        label(64,54,s->notice==3?"FIM! 3 ESTRELAS":s->active?"OK PAUSA":"OK INICIA");break;
    }
    case DIARY:
        label(64,18,s->notice==4?"SALVO!":moods[s->mood]);
        for(int i=0;i<7;i++){
            int x=13+17*i;
            if(s->moods[i]){
                disk(x,39,7,0);rect(x-3,36,1,2);rect(x+3,36,1,2);
                int dy=s->moods[i]-3;
                line(x-3,41,x,41+dy);line(x,41+dy,x+3,41);
            } else sparkle(x,39,1);
        }
        label(64,54,"OK REGISTRA HUMOR");break;
    case WISH:{
        sky(now);uint32_t flight=now-s->game_tick;
        if(s->wish_pending && flight>=2000){
            label(64,22,"ESCREVA NO CELULAR");
            label(64,36,s->connected?s->ip:"CONECTE O WIFI");
            label(64,51,"VEJA CONFIGURA#@ES");break;
        }
        if(flight<2000){
            int x=110-flight/20,y=22+flight/70;
            for(int i=0;i<3;i++)line(x+4,y+2*i,x+20,y-6+i*2);
            diamond(x,y,6);label(64,55,s->wish_pending?"ABRA O PAINEL":"DESEJOS");
        }else{
            snprintf(buf,sizeof buf,"%d DESEJOS",s->wishes);
            label(64,21,buf);sparkle(64,39,4+t/210%3);
            label(64,54,"OK PARA DESEJAR");
        }break;
    }
    case BADGES:{
        int unlocked[]={s->latest,s->decor,s->sessions,s->wishes,s->games};
        snprintf(buf,sizeof buf,"%d ESTRELAS",s->reward);
        label(64,18,buf);label(64,32,badges[s->selection]);
        label(64,46,unlocked[s->selection]?"CONQUISTADA!":"BLOQUEADA");
        for(int i=0;i<5;i++)sparkle(48+i*8,59,i==s->selection?3:0);
        break;
    }
    case GAME:{
        int step=(now-s->game_tick)/850;
        if(s->won){
            label(64,22,s->score>=6?"MAIS 2 ESTRELAS":"TENTE DE NOVO");
            snprintf(buf,sizeof buf,"%d / 10",s->score);label(64,36,buf);
            label(64,52,"OK PARA JOGAR");break;
        }
        for(int i=0;i<3;i++){
            int x=28+36*i;
            box(x-14,19,29,24,0);
            if(i==(step*step+step/3+s->games)%3) diamond(x,31,7);
            if(i==s->selection) rect(x-9,45,19,2);
        }
        label(64,53,s->round==step+1?"ESPERE...":"OK NA ESTRELA");break;
    }
    case SLEEP:
        moon(26,33,11);mascot(91,24,0,2600);
        label(109,23+t/600%2,"Z");
        sparkle(51,24,2+t/360%2);sparkle(64,41,2);label(64,54,"BOA NOITE!");
        break;
    default:break;
    }
}
