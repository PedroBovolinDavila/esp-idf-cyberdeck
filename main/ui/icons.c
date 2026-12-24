#include "view.h"

// All icons use a 27 by 25 pixel canvas centered on x.
void icon(App app,int x,int y){
    switch(app){
    case LETTER:
        box(x-13,y+4,27,19,0);
        for(int i=0;i<9;i++){
            rect(x-12+i,y+6+i,2,1); rect(x+11-i,y+6+i,2,1);
            if(i<6){
                rect(x-11+i,y+20-i,2,1); rect(x+10-i,y+20-i,2,1);
            }
        }
        heart(x,y+11);
        break;
    case TIME:
        box(x-11,y+4,23,20,0);
        rect(x-10,y+8,21,2);
        for(int i=-6;i<=6;i+=12) rect(x+i-1,y+1,3,6);
        heart(x,y+13);
        rect(x-7,y+13,2,2); rect(x+6,y+13,2,2);
        break;
    case STAR:
        // Three trails behind a four-point shooting star.
        for(int i=0;i<9;i++){
            rect(x-12+i,y+16-i,1,2);
            rect(x-10+i,y+20-i,1,2);
            rect(x-6+i,y+22-i,1,2);
        }
        for(int i=-8;i<=8;i++){
            int d=i<0?-i:i;
            int r=d==0?8:d==1?5:d==2?3:d==3?2:d<6?1:0;
            rect(x+4-r,y+9+i,2*r+1,1);
        }
        invert(x+3,y+8,3,3);
        sparkle(x-9,y+4,2); sparkle(x+10,y+19,2);
        break;
    case PET:
        mascot(x,y+1,1,900);
        rect(x-2,y+4,5,1);
        break;
    case GAME:
        box(x-13,y+5,27,15,0);
        for(int i=-9;i<=9;i+=18) box(x+i-3,y+18,7,5,1);
        rect(x-10,y+11,7,2); rect(x-8,y+9,2,6);
        rect(x+4,y+12,3,3); rect(x+8,y+9,3,3);
        rect(x-1,y+15,3,1);
        break;
    case SETTINGS:
        for(int i=0;i<3;i++){
            int line=y+5+i*7, knob=x+(i==0?-5:i==1?6:-1);
            rect(x-11,line,23,1);
            box(knob-3,line-3,7,7,1);
            invert(knob-1,line-1,3,3);
        }
        break;
    case TAROT:
        box(x-10,y,17,23,0);
        rect(x+9,y+4,1,18); rect(x-6,y+24,14,1);
        sparkle(x-2,y+11,5);
        rect(x-7,y+3,2,2); rect(x+2,y+18,2,2);
        sparkle(x+12,y+2,1);
        break;
    case CLOCK_APP:
        box(x-10,y+4,21,18,0);
        box(x-12,y,8,4,1); box(x+5,y,8,4,1);
        rect(x-1,y+7,2,7); rect(x,y+12,6,2);
        rect(x-8,y+22,3,2); rect(x+6,y+22,3,2);
        break;
    default: break;
    }
}
