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
    assert(s.app==CLOCK_APP);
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
        } else assert(s.screen==PREVIEW);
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
    puts("OK");
}
