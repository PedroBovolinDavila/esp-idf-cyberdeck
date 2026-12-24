#include "view.h"
#include <math.h>

static void wings(int x,int y,int flap){
    for(int s=-1;s<=1;s+=2){
        for(int i=0;i<3;i++){
            int h=y+i*4, end=x+s*(32-i*4);
            line(x+16*s,h,end,h-4+flap);
            line(end,h-4+flap,end-s,h+flap);
            line(end-s,h+flap,x+16*s,h+4);
        }
    }
}
static void bee(int x,int y,int flap){
    disk(x-2,y-4,2,0); disk(x+2,y-4-flap,2,0);
    box(x-5,y-2,11,6,1);
    invert(x-2,y-2,1,6); invert(x+1,y-2,1,6); invert(x+3,y,1,1);
}
void icon(App app,int x,int y,uint32_t t){
    int b=(t/320)%2, pulse=(t/190)%3;
    switch(app){
    case LETTER:
        wings(x,y+10,b*2);
        box(x-16,y+5,33,22,0);
        line(x-15,y+7,x-4,y+16); line(x+15,y+7,x+4,y+16);
        line(x-14,y+24,x-6,y+17); line(x+14,y+24,x+6,y+17);
        heart(x,y+13); heart(x-6,y+b); sparkle(x+7,y+2,2);
        break;
    case TIME:
        for(int s=-1;s<=1;s+=2){
            line(x,y+14,x+9*s,y+10); line(x+9*s,y+10,x+23*s,y+10);
            line(x+23*s,y+10,x+23*s,y+22); line(x+23*s,y+22,x+10*s,y+22);
            for(int j=0;j<=3;j+=3){
                line(x+10*s,y+22+j,x,y+26+j);
                line(x+10*s,y+22+j,x+22*s,y+22+j);
            }
            for(int j=0;j<3;j++) line(x+5*s,y+15+j*3,x+18*s,y+13+j*3);
        }
        rect(x,y+14,1,12);moon(x,y+5,6); sparkle(x+11,y+4,2+b);
        break;
    case STAR:
        for(int j=0;j<3;j++){
            line(x-29+j*4,y+19+4*j,x-8+j*4,y+6+4*j);
            sparkle(x-32+j*4,y+20+j*4,1);
        }
        for(int i=0;i<25;i++){
            static const int width[]={0,1,1,2,2,3,3,4,7,13,13,12,11,10,9,8,7,7,7,7,8,8,8,9,9};
            int h=width[i];
            rect(x+7-h,y+1+i,h*2+1,1);
            if(i>=20) invert(x+7-(i-20)*2,y+1+i,1+4*(i-20),1);
        }
        invert(x+1,y+11,3,5);invert(x+10,y+11,3,5);invert(x+6,y+16,3,2);
        sparkle(x+26,y+7,2+pulse);break;
    case PET:
        line(x-22,y+12,x-4,y);line(x-4,y,x+14,y+12);
        line(x-22,y+14,x-4,y+2);line(x-4,y+2,x+14,y+14);
        rect(x-19,y+12,1,15);rect(x+11,y+12,1,15);rect(x-23,y+27,40,1);
        box(x-10,y+13,12,15,0);heart(x-4,y+6);
        rect(x-8,y+16,2,4);rect(x-3,y+16,2,4);
        box(x-9,y+19,9,7,0);rect(x-7,y+21,1,2);rect(x-3,y+21,1,2);
        bee(x+23,y+8+b*2,b);sparkle(x+19,y+22,2);
        break;
    case GAME:
        box(x-22,y+4,45,19,0);
        for(int s=-1;s<=1;s+=2) box(x+s*16-6,y+20,13,8,1);
        rect(x-17,y+12,11,3);rect(x-13,y+8,3,11);
        disk(x+10,y+16,3,b);disk(x+16,y+10,3,!b);heart(x,y+9);
        rect(x-3,y+19,7,1); sparkle(x-26,y+5,3);sparkle(x+26,y+22,2);
        break;
    case SETTINGS:
        for(int i=0;i<3;i++){
            int a=x+i*16-16,k=y+8+((i*5+(int)(t/240))%14);
            box(a-5,y+1,11,27,0);rect(a,y+4,1,k-y-5);
            rect(a,k+2,1,y+24-k);disk(a,k,3,1);invert(a-1,k-1,3,3);
        }
        break;
    case TAROT:
        for(int s=-1;s<=1;s+=2){
            line(x+s*11,y+7,x+s*20,y+3);line(x+s*20,y+3,x+s*26,y+22);
            line(x+s*26,y+22,x+s*11,y+27);sparkle(x+s*16,y+15,3);
        }
        box(x-10,y,21,29,0);rect(x-7,y+3,2,2);rect(x+6,y+24,2,2);
        moon(x-1,y+14,8);diamond(x+3,y+11,3+b);
        break;
    case CLOCK_APP:
        disk(x,y+15,12,0);disk(x,y+15,10,0);disk(x,y+15,1,1);
        line(x,y+15,x-4,y+11);
        float angle=(t%5000)*0.001256637f;
        line(x,y+15,x+8*sinf(angle),y+15-8*cosf(angle));
        for(int s=-1;s<=1;s+=2){
            box(x+13*s-5,y+b,11,6,1);
            line(x+7*s,y+25,x+11*s,y+28);
            sparkle(x+22*s,y+13,2+b);
        }
        break;
    case FOCUS:
        rect(x-14,y+1,29,3);rect(x-14,y+25,29,3);
        for(int s=-1;s<=1;s+=2){
            line(x+s*11,y+4,x+s*2,y+14);
            line(x+s*2,y+14,x+s*11,y+24);
        }
        rect(x-5,y+7,11,2);rect(x-3,y+9,7,2);
        rect(x,y+12+pulse,1,5);rect(x-6,y+22,13,3);heart(x,y+18);break;
    case DIARY:
        box(x-15,y,31,29,0);rect(x-10,y,1,28);
        for(int j=4;j<28;j+=6)rect(x-18,y+j,6,2);
        heart(x+2,y+8+b);rect(x-5,y+20,15,1);sparkle(x+19,y+6,2);break;
    case WISH:
        disk(x,y+16,11,0);diamond(x,y+15,5+b);rect(x-9,y+26,19,2);
        sparkle(x-15,y+7,3);sparkle(x+9,y+3,2);sparkle(x+15,y+16,2);break;
    case BADGES:
        disk(x,y+10,10,0);diamond(x,y+10,5+b);
        for(int s=-1;s<=1;s+=2){
            line(x+9*s,y+16,x+14*s,y+26);
            line(x+14*s,y+26,x+9*s,y+24);
            line(x+9*s,y+24,x+5*s,y+28);line(x+5*s,y+28,x+s,y+21);
        }break;
    case SLEEP:
        moon(x-4,y+13,13);diamond(x+2,y+8,4);
        label(x+13,y+7-b,"Z");label(x+22,y+2+b,"Z");break;
    default: break;
    }
}
