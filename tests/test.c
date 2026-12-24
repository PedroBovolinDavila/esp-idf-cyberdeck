#include "room.h"
#include "view.h"
#include <assert.h>
#include <stdio.h>
int main(void){
    State s={0};
    navigate(&s,NONE,3999);
    assert(s.screen==BOOT);
    navigate(&s,NONE,4000);
    assert(s.screen==WELCOME);
    for(Key k=LEFT;k<=OK;k++){
        navigate(&s,k,4010);
        assert(s.screen==MENU);
        navigate(&s,BACK,4020);
    }
    navigate(&s,LEFT,4030);
    navigate(&s,LEFT,4040);
    assert(s.app==SLEEP);
    for(int i=0;i<APP_COUNT;i++){
        navigate(&s,RIGHT,4050);
        assert(s.app==i);
        for(int t=0;t<300;t++) render(&s,4050+t);
        navigate(&s,OK,4400);
        if(i==CLOCK_APP){
            assert(s.screen==WATCH && s.editing==1);
            navigate(&s,RIGHT,4410); navigate(&s,OK,4420);
            navigate(&s,LEFT,4430); navigate(&s,OK,4440);
            assert(s.seconds==13*3600+59*60);
            navigate(&s,NONE,6440); assert(s.seconds==14*3600-58);
        } else if(i==TAROT) assert(s.screen==ORACLE);
        render(&s,4400);
        navigate(&s,BACK,4500);
        assert(s.screen==MENU);
    }
    for(int screen=BOOT;screen<=WELCOME;screen++){
        s=(State){.screen=screen};
        for(int t=0;t<4000;t+=10) render(&s,t);
    }
    s=(State){.valid=1,.seconds=86399,.last_tick=UINT32_MAX-499};
    navigate(&s,NONE,500); assert(s.seconds==0);
    s.screen=WATCH; navigate(&s,OK,501); navigate(&s,LEFT,502);
    assert(s.draft==1380); navigate(&s,BACK,503);
    assert(!s.editing && s.seconds==0);
    for(int id=0;id<78;id++){
        assert(cards[id].name && cards[id].message);
        s=(State){.screen=ORACLE,.tarot={.stage=ALBUM,.cursor=id}};
        render(&s,500);navigate(&s,OK,510);render(&s,530);
    }
    for(int seed=0;seed<128;seed++){
        s=(State){.screen=ORACLE,.tarot={.mode=1,.seed=seed}};
        navigate(&s,OK,10); navigate(&s,NONE,1850);
        for(int j=0;j<3;j++){
            assert(s.tarot.stage==PICK);navigate(&s,RIGHT,2000+j*2000);
            navigate(&s,OK,2100+j*2000);navigate(&s,NONE,3100+j*2000);
            assert(s.tarot.stage==READ);navigate(&s,OK,3200+j*2000);navigate(&s,OK,3300+j*2000);
            for(int k=0;k<j;k++)assert(s.tarot.drawn[k]!=s.tarot.drawn[j]);
        }
        assert(s.reward==3);
    }
    s=(State){.screen=EXTRA,.app=FOCUS};
    navigate(&s,OK,5);navigate(&s,BACK,10);navigate(&s,NONE,1500005);
    assert(s.sessions==1 && s.reward==3);
    s.screen=HOUSE;s.action=4;navigate(&s,OK,1500010);assert(s.decor==1 && !s.reward);
    s.screen=MEMORY;navigate(&s,OK,1500020);navigate(&s,OK,1500300);assert(s.screen==SECRET);
    s.screen=EXTRA;s.app=DIARY;navigate(&s,RIGHT,1500310);navigate(&s,OK,1500320);assert(s.moods[0]==2);
    for(int a=0;a<APP_COUNT;a++){
        s=(State){.screen=MENU,.app=a};navigate(&s,OK,10);
        for(int j=0;j<250;j++){navigate(&s,NONE,j*50+11);render(&s,j*50+11);}
    }
    s=(State){.screen=HOUSE,.valid=1,.seconds=12*3600};
    assert(!room_scene(&s,0).night);
    for(int j=0;j<27000;j+=33){navigate(&s,NONE,j);render(&s,j);}
    assert(room_scene(&s,17000).ball);assert(room_scene(&s,24000).affection);
    s.action=2;navigate(&s,OK,28000);assert(room_scene(&s,28100).bunny.pose==NAP);
    s.action=3;navigate(&s,OK,29000);assert(room_scene(&s,29100).puppy.pose==PLAY);
    s=(State){.screen=EXTRA,.app=WISH};navigate(&s,OK,5000);assert(s.wish_trigger && !s.wishes);
    puts("OK");
}
