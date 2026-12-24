#include "view.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

static void clear_card(int x,int y,int w){
    for(int i=x-w/2;i<=x+w/2;i++)for(int j=y;j<y+27;j++)
        if((unsigned)i<128 && (unsigned)j<64) frame[i+128*(j/8)] &= ~(1<<(j%8));
}
static void back(int x,int y,int w){
    clear_card(x,y,w);
    if(w<=3){rect(x,y,2,27);return;}
    box(x-w/2,y,w,27,0);
    if(w>12){
        diamond(x,y+13,5);
        sparkle(x,y+4,1);sparkle(x,y+22,1);
    }
}
static void particles(int t){
    for(int i=0;i<14;i++){
        int a=(t/20+i*23)%46;
        sparkle(4+(i*37)%120,62-a,a%15==1?2:0);
    }
}
void tarot_view(const State *s,uint32_t now){
    const Tarot *t=&s->tarot;
    int ms=(now-t->since)%60000;
    static const char *modes[]={"UMA CARTA","TRES CARTAS","ALBUM"};
    if(t->stage==CHOOSE){
        sky(now);icon(TAROT,64,17,now);
        label(64,54,modes[t->mode]);
        for(int i=0;i<5;i++){rect(26+i,31-i,2,1);rect(26+i,31+i,2,1);rect(100-i,31-i,2,1);rect(100-i,31+i,2,1);}
        return;
    }
    if(t->stage==SHUFFLE){
        particles(ms);
        for(int i=0;i<3;i++){
            float a=ms*.008f+i*2.0944f;
            int x=64+40*sinf(a),y=22+4*cosf(a);
            back(x,y,17);
        }
        label(64,55,"EMBARALHANDO...");
        return;
    }
    if(t->stage==PICK || t->stage==FLIP){
        sky(now);
        for(int i=0;i<3;i++){
            int x=30+i*34;
            if(t->stage==PICK){
                int dy=i==t->slot?0:5;
                back(x,18+dy,19);
                if(!dy) heart(x,46);
            } else if(i==t->slot){
                if(ms<430) back(x+(64-x)*ms/430,25,19-18*ms/430);
                else {
                    int radius=(ms-430)/12;
                    card_art(t->drawn[t->cursor],64,40);
                    for(int a=radius+1;a<=17;a++)for(int b=18;b<62;b++){
                        frame[64-a+128*(b/8)] &= ~(1<<(b%8));
                        frame[64+a+128*(b/8)] &= ~(1<<(b%8));
                    }
                    for(int p=0;p<6;p++) sparkle((p%2?87:41)+(p%2?1:-1)*radius/2,24+(p/2)*14,1+ms/100%3);
                }
            } else if(ms<350) back(x,23+ms/8,19);
        }
        if(t->stage==PICK) label(64,56,"ESCOLHA UMA CARTA");
        return;
    }
    int id=t->stage==ALBUM?t->cursor:t->drawn[t->cursor];
    if(t->detail){
        label(64,18,cards[id].name);
        rect(16,27,96,1);
        paragraph(cards[id].message,29);
        return;
    }
    card_art(id,23,40);
    char name[32],idx[20];
    snprintf(name,sizeof name,"%s",cards[id].name);
    char *suffix=strstr(name," DE ");
    if(!suffix && strlen(name)>13) suffix=strchr(name,' ');
    if(suffix) *suffix++=0;
    if(t->stage==ALBUM) snprintf(idx,sizeof idx,"%02d / 78",id+1);
    else snprintf(idx,sizeof idx,"%s",t->mode?((const char*[]){"ONTEM","HOJE","AMANHA"})[t->cursor]:"SUA CARTA");
    label(85,19,idx);
    label(85,suffix?30:34,name);
    if(suffix) label(85,39,suffix);
    label(85,53,"OK PARA LER");
    sparkle(48,21,1+ms/230%2);sparkle(121,21,2-ms/230%2);
}
