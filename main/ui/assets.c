#include "view.h"
void sparkle(int x,int y,int r){
    rect(x-r,y,2*r+1,1);
    rect(x,y-r,1,2*r+1);
    if(r>=3) rect(x-1,y-1,3,3);
}

void mascot(int x,int y,int cat,uint32_t t){
    int blink=t%2700>2550;
    for(int side=-1;side<=1;side+=2){
        int ear=x+side*6;
        if(cat){
            for(int i=0;i<6;i++){
                rect(ear+side*2,y+3+i,2,1);
                rect(ear+side*(2-i),y+3+i,2,1);
            }
        } else {
            int tilt=(t/500+side+1)%3==0;
            rect(ear-1+tilt,y,3,1);
            rect(ear-2+tilt,y+1,1,7);
            rect(ear+2+tilt,y+1,1,7);
            rect(ear+tilt,y+3,1,4);
        }
        rect(x+side*9,y+9,1,8);
        rect(x+side*8,y+17,1,1);
        rect(x+side*7,y+18,1,1);
        rect(x+side*4-1,y+11,3,blink?1:4);
        if(!blink) invert(x+side*4-1,y+11,1,1);
        if(cat) rect(x+side*11,y+14,2,1);
        rect(x+side*7-1,y+15,2,1);
        rect(x+side*6-1,y+20+(side==1?t/240%2:0),4,2);
    }
    rect(x-8,y+8,17,1);
    rect(x-6,y+19,13,1);
    rect(x-1,y+14,3,1);
    rect(x,y+15,1,1);
    rect(x-2,y+16,2,1);
    rect(x+1,y+16,2,1);
}

