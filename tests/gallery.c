#include "view.h"
#include <stdio.h>
#include <string.h>
static void snapshot(State *s,int t){
    render(s,t);
    fwrite(frame,1,sizeof frame,stdout);
}
int main(void){
    for(int i=0;i<18;i++){
        State s={.screen=i==0?BOOT:i==1?WELCOME:i==15?WATCH:i==16?ORACLE:i==17?HOUSE:MENU,
                 .app=i>=2&&i<15?i-2:TAROT,.valid=i>1,.seconds=70800,.greeting=1};
        s.tarot=(Tarot){.stage=READ,.drawn={18}};
        snapshot(&s,2540);
    }
    for(int id=0;id<78;id++){
        State s={.screen=ORACLE,.tarot={.stage=ALBUM,.cursor=id}};
        snapshot(&s,150);
    }
    State demo={.screen=ORACLE,.tarot={.seed=413}};
    for(int i=0;i<130;i++){
        Key k=(i==15 || i==72 || i==107)?OK:i==59?LEFT:NONE;
        navigate(&demo,k,i*60);
        snapshot(&demo,i*60);
    }
    State room={.screen=HOUSE,.valid=1,.seconds=71000,.reward=6};
    for(int i=0;i<160;i++){
        int key=NONE;
        if(i==34 || i==70 || i==116){
            room.action=i==34?1:i==70?3:2;
            key=OK;
        }
        navigate(&room,key,i*80);
        snapshot(&room,i*80);
    }
}
