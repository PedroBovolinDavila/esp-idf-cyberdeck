#include "view.h"
#include <stdio.h>
int main(void){
    for(int i=0;i<12;i++){
        State s={.screen=i==0?BOOT:i==1?WELCOME:i==10?WATCH:i==11?PREVIEW:MENU,
                 .app=i>=2&&i<10?i-2:TAROT,.valid=i>1,.seconds=70800,.greeting=1};
        render(&s,2540);
        fwrite(frame,1,sizeof frame,stdout);
    }
}
