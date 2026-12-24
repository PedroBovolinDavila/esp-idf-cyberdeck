#include "view.h"
#include "room_art.h"
#include <stdlib.h>
#include <string.h>

static void ink(int x,int y,int w,int h,int on){
    for(int j=y;j<y+h;j++) for(int i=x;i<x+w;i++){
        if((unsigned)i>=128 || (unsigned)j>=64) continue;
        uint8_t *p=&frame[128*(j>>3)+i];
        if(on)*p|=1<<(j&7);else *p&=~(1<<(j&7));
    }
}
static void tile(int x,int y,int w,int h,int fill){
    for(int j=-h;j<=h;j++){
        int extent=w*(h-abs(j))/h;
        ink(x-extent,y+j,2*extent+1,1,fill);
    }
    line(x-w,y,x,y-h);line(x,y-h,x+w,y);
    line(x-w,y,x,y+h);line(x,y+h,x+w,y);
}
static void bed(void){
    // Headboard, quilt, pillow and turned wooden legs.
    for(int i=0;i<19;i++)ink(9+i,35-i/3,1,11,0);
    line(9,35,27,29);line(9,36,27,30);
    rect(9,33,2,14);rect(26,28,2,12);
    for(int j=-16;j<=16;j++) ink(25+j,46-abs(j)*6/16,1,6,0);
    line(9,46,25,52);line(25,52,41,46);
    tile(25,42,16,6,0);
    rect(9,46,2,4);rect(24,51,2,4);rect(40,46,2,4);
    line(18,45,32,39);
    line(23,47,37,41);
    line(15,41,25,37);line(15,40,24,36);line(24,36,27,38);
    rect(25,42,2,1);rect(31,44,2,1);
}
static void bookcase(void){
    for(int i=0;i<21;i++)ink(95+i,30+i/3,1,15,0);
    for(int j=0;j<3;j++)line(95,30+j*7,115,37+j*7);
    rect(95,30,1,15);rect(115,37,1,15);
    for(int i=0;i<6;i++)rect(98+i*2,32+i*2/3,1,4+i%2);
    line(110,36,113,41);
    box(98,40,6,5,0);rect(106,43,6,1);rect(106,45,6,1);
    // Pot and leaves.
    rect(104,30,6,3);rect(106,26,1,5);
    line(106,29,102,26);line(106,28,110,25);
    rect(102,26,2,2);rect(109,25,2,2);
}
static void static_room(int night,int decor){
    for(int side=-1;side<=1;side+=2){
        int edge=64+60*side;
        line(64,14,edge,32);line(edge,32,edge,46);
        line(edge,46,64,63);line(edge,44,64,61);
        line(edge,44,64,28);
    }
    rect(64,14,1,15);
    tile(64,49,27,10,0);tile(64,49,22,8,0);
    // Sloped window and curtains on the left wall.
    for(int i=0;i<=21;i++){
        int y=26-i/3;
        rect(27+i,y,1,1);rect(27+i,y+12,1,2);
        if(i==0 || i==21 || i==10)rect(27+i,y,1,13);
        if(i<3 || i>18)rect(27+i,y,1,6);
    }
    if(night){moon(42,26,4);sparkle(33,30,1);}
    else {disk(42,26,3,1);rect(31,32,5,1);}
    // Pendants across the right wall.
    for(int i=0;i<3;i++){
        int x=73+9*i,y=18+i*3;
        rect(x,y,1,3);
        if(decor==1)heart(x,y+3);
        else if(decor==3)moon(x,y+6,3);
        else sparkle(x,y+5,decor?3:1);
    }
    bed();bookcase();
}
void room_background(const Scene *scene,int decor){
    static uint8_t cache[1024];
    static int previous=-1;
    int key=decor*2+scene->night;
    if(key!=previous){
        memset(frame,0,sizeof cache);static_room(scene->night,decor);
        memcpy(cache,frame,sizeof cache);previous=key;
    } else memcpy(frame,cache,sizeof cache);
    int p=scene->clock/330;
    sparkle(54,24,1+p%2);sparkle(118,23,1+(p+1)%3);
    sparkle(13,23,1+(p+2)%3);
    // Reading light beside the pillows.
    rect(20,26,1,6);rect(17,31,7,1);
    for(int i=0;i<5;i++)rect(18-i/2,21+i,5+2*(i/2),1);
    if(p%4)rect(19,26,3,1);
}

// Character masks have a one-pixel dark outline against the furniture.
static void face(int x,int y,int dog,int blink,int sad,int t){
    ink(x-9,y-6,19,13,0);
    box(x-7,y-5,15,11,1);
    if(dog){
        for(int side=-1;side<=1;side+=2){
            int ear=x+side*8;
            box(ear-2,y-4,5,8+(t/250)%2,1);
            ink(ear-1,y-3,2,5,0);
        }
        // Star hairpin on a dark patch.
        ink(x+1,y-6,7,5,0);sparkle(x+4,y-5,2);
    }else{
        for(int side=-1;side<=1;side+=2){
            int ear=x+side*4;
            int high=(t/480)%3==1 && side<0?5:8;
            ink(ear-3,y-5-high,7,high,0);
            box(ear-2,y-5-high,5,high+3,1);
            ink(ear,y-3-high,1,high-2,0);
        }
    }
    for(int sign=-1;sign<=1;sign+=2){
        int eye=x+sign*3;
        ink(eye-1,y-1,blink?3:2,blink?1:3,0);
        if(!blink)rect(eye-1,y-1,1,1);
        ink(x+sign*5,y+2,1,1,0);
    }
    ink(x-1,y+2,3,1,0);
    ink(x,y+(sad?1:3),1,1,0);
}
static void friend_sprite(Resident a,int dog,int t){
    int x=a.x,y=a.y;
    int nap=a.pose==NAP,step=t/130%2;
    int bounce=a.pose==SNACK?step:(t/600)%2;
    int h=nap?4:a.pose==STRETCH?10:8;
    ink(x-7,y-9,15,10,0);
    box(x-5,y-8,11,9,1);
    if(dog){
        int wag=t/140%2;
        line(x+4,y-1,x+9,y-4-wag*2);rect(x+8,y-5-wag*2,3,2);
    }else disk(x-6,y-3,2,1);
    face(x,y-h-bounce,dog,nap || a.pose==SAD || t%2900>2730,a.pose==SAD,t);
    if(nap)return;
    ink(x-5,y-2,11,1,0);
    ink(x,y-1,1,2,0);
    if(a.pose==HOP)ink(x+(step?-5:1),y,5,1,0);
    if(a.pose==SNACK){ink(x-4,y-5,9,6,0);heart(x,y-5);}
    if(a.pose==SAD)label(x+9,y-18,"!");
}
void room_friends(const Scene *s){
    int t=s->clock%60000;
    friend_sprite(s->bunny,0,t);
    friend_sprite(s->puppy,1,t+730);
    if(s->affection)heart(64,30-t/160%6);
    if(s->ball){
        int z=s->ball-64;
        disk(s->ball,39+z*z/14,3,1);
        ink(s->ball,38+z*z/14,1,3,0);
    }
    if(s->bunny.pose==NAP){
        ink(44,48,40,7,0);box(44,48,40,7,0);
        for(int j=0;j<5;j++)sparkle(49+j*7,51,1);
        label(56,22-t/400%3,"Z");label(76,28-t/500%3,"Z");
    }
}
