#include "view.h"
#include <math.h>

// Each frame is 34 x 44. The drawing origin is the centre of the frame.
static void crown(int x,int y){
    for(int i=-8;i<=8;i+=8){
        line(x+i,y,x+i/2,y+6);
        line(x+i,y,x+i,y+6);
    }
    rect(x-8,y+6,17,2);
}
static void rays(int x,int y,int r){
    for(int i=0;i<12;i++){
        float a=i*0.523599f;
        line(x+(r-3)*cosf(a),y+(r-3)*sinf(a),x+r*cosf(a),y+r*sinf(a));
    }
}
static void pip(int suit,int x,int y){
    switch(suit){
    case 0: rect(x-3,y-3,7,3);rect(x-2,y,5,1);rect(x,y,1,3);rect(x-2,y+3,5,1);break;
    case 1: line(x-2,y+3,x+2,y-3);rect(x-2,y-3,2,3);rect(x+1,y,2,2);break;
    case 2: rect(x,y-3,1,7);rect(x-1,y-2,3,3);rect(x-3,y+1,7,1);break;
    case 3: disk(x,y,3,0);sparkle(x,y,1);break;
    }
}
static void minor(int id,int x,int y){
    int suit=id/14,n=id%14+1;
    if(n>10){
        if(n==11){box(x-7,y-12,15,10,0);rect(x-9,y-4,19,2);heart(x,y-10);}
        if(n==12){disk(x,y-6,8,0);rect(x-7,y-7,15,3);line(x-2,y-14,x+9,y-17);rect(x+7,y-16,3,6);}
        if(n==13){crown(x,y-11);heart(x,y-18);}
        if(n==14){crown(x,y-13);rect(x-9,y-4,19,2);sparkle(x,y-16,2);}
        disk(x,y+8,8,0);pip(suit,x,y+8);
        return;
    }
    if(n==1){rays(x,y,13);disk(x,y,8,0);pip(suit,x,y);return;}
    int rows=n/2;
    for(int i=0;i<rows;i++){
        int v=rows==1?0:-14+28*i/(rows-1);
        pip(suit,x-9,y+v);pip(suit,x+9,y+v);
    }
    if(n%2) pip(suit,x,y);
    else {diamond(x,y-9,2);diamond(x,y+9,2);}
}
static void major(int id,int x,int y){
    switch(id){
    case 0: // A travelling rabbit on a cliff
        mascot(x-2,y-12,0,100);line(x-14,y+11,x+5,y+11);
        line(x+5,y+11,x,y+18);sparkle(x+9,y-13,3);break;
    case 1: // Wand
        line(x-10,y+14,x+5,y-5);line(x-8,y+15,x+6,y-4);
        diamond(x+6,y-8,7);sparkle(x-8,y-9,3);sparkle(x+8,y+8,3);break;
    case 2:
        moon(x,y-7,8);box(x-8,y+4,17,11,0);rect(x,y+4,1,11);
        for(int s=-1;s<=1;s+=2)rect(x+12*s,y-13,2,27);
        break;
    case 3:
        crown(x,y-15);heart(x,y-3);rect(x,y+3,1,13);
        disk(x-4,y+7,3,1);disk(x+4,y+10,3,1);break;
    case 4:
        crown(x,y-14);box(x-8,y-4,17,16,0);rect(x-12,y+4,25,3);
        rect(x-10,y+10,3,6);rect(x+8,y+10,3,6);break;
    case 5:
        for(int s=-1;s<=1;s+=2){
            disk(x+7*s,y-8,4,0);line(x+5*s,y-4,x-9*s,y+11);
            line(x-9*s,y+11,x-5*s,y+14);
        }
        sparkle(x,y-13,3);break;
    case 6:
        disk(x-6,y,6,0);disk(x+6,y,6,0);heart(x,y-13);diamond(x,y+12,4);break;
    case 7:
        box(x-10,y-2,21,11,0);disk(x-7,y+11,4,0);disk(x+7,y+11,4,0);
        rect(x-10,y-14,1,13);line(x-9,y-14,x+6,y-10);line(x-9,y-7,x+6,y-10);break;
    case 8:
        rays(x,y,14);disk(x,y,9,0);rect(x-5,y-3,2,3);rect(x+4,y-3,2,3);
        heart(x,y+1);break;
    case 9:
        disk(x,y-12,4,0);box(x-8,y-8,17,20,0);diamond(x,y+2,6);
        rect(x-10,y+13,21,2);break;
    case 10:
        disk(x,y,12,0);disk(x,y,4,0);
        for(int i=0;i<8;i++)line(x,y,x+12*cosf(i*.785398f),y+12*sinf(i*.785398f));
        break;
    case 11:
        rect(x,y-13,1,26);rect(x-6,y+13,13,2);rect(x-10,y-7,21,1);
        for(int s=-1;s<=1;s+=2){
            int k=x+9*s;line(k,y-7,k-4,y+4);line(k,y-7,k+4,y+4);
            rect(k-4,y+4,9,2);rect(k-2,y+6,5,1);
        }break;
    case 12:
        rect(x-11,y-14,23,2);rect(x,y-13,1,14);line(x,y-10,x+6,y-6);
        line(x+6,y-6,x,y-3);disk(x,y+7,6,0);rays(x,y+7,10);break;
    case 13:
        disk(x,y-3,10,1);invert(x-7,y-5,5,5);invert(x+3,y-5,5,5);
        rect(x-6,y+4,13,6);for(int i=-4;i<=4;i+=4)invert(x+i,y+6,1,4);
        heart(x,y+12);break;
    case 14:
        pip(0,x-7,y-11);pip(0,x+7,y+11);
        for(int i=0;i<5;i++) disk(x-6+i*3,y-6+i*3,1,1);
        sparkle(x+8,y-7,3);sparkle(x-8,y+7,3);break;
    case 15:
        disk(x,y+2,9,0);
        for(int s=-1;s<=1;s+=2){
            line(x+5*s,y-6,x+12*s,y-14);line(x+12*s,y-14,x+9*s,y-1);
            line(x+6*s,y-2,x+2*s,y+1);
        }heart(x,y+3);break;
    case 16:
        box(x-8,y-4,17,20,0);rect(x-10,y-6,21,3);
        line(x+6,y-18,x-3,y-9);rect(x-3,y-9,8,2);line(x+5,y-8,x-2,y+1);
        rect(x-4,y+4,3,4);rect(x+2,y+4,3,4);break;
    case 17: diamond(x,y,11);invert(x-1,y-1,3,3);sparkle(x-9,y-11,3);sparkle(x+9,y+10,3);break;
    case 18: moon(x,y-2,12);diamond(x+5,y-6,5);sparkle(x+9,y+13,3);break;
    case 19: rays(x,y,14);disk(x,y,8,1);invert(x-4,y-2,2,3);invert(x+3,y-2,2,3);invert(x-1,y+3,3,1);break;
    case 20: disk(x,y-10,3,0);line(x-3,y-9,x-10,y+6);line(x+3,y-9,x+10,y+6);
        rect(x-10,y+6,21,2);disk(x,y+10,2,1);break;
    case 21: disk(x,y,12,0);disk(x,y,8,0);line(x-14,y+8,x+14,y-8);
        sparkle(x-9,y-13,3);sparkle(x+9,y+13,3);break;
    }
}
void card_art(int id,int x,int y){
    box(x-17,y-22,34,44,0);
    rect(x-14,y-19,2,2);rect(x+12,y+17,2,2);
    if(id<22) major(id,x,y); else minor(id-22,x,y);
}
