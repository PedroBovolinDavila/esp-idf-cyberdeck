#include "view.h"
#include <string.h>
uint8_t frame[1024];

void rect(int x,int y,int w,int h) {
    for(int i=x;i<x+w;i++) for(int j=y;j<y+h;j++)
        if((unsigned)i<128 && (unsigned)j<64)
            frame[i+128*(j/8)] |= 1<<(j%8);
}

// Five columns per glyph, low bit at the top.
static const char alphabet[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ !,.~@#0123456789?:-/";
static const uint8_t font[][5]={
{126,9,9,9,126},{127,73,73,73,54},{62,65,65,65,34},{127,65,65,34,28},
{127,73,73,73,65},{127,9,9,9,1},{62,65,73,73,122},{127,8,8,8,127},
{0,65,127,65,0},{32,64,65,63,1},{127,8,20,34,65},{127,64,64,64,64},
{127,2,12,2,127},{127,4,8,16,127},{62,65,65,65,62},{127,9,9,9,6},
{62,65,81,33,94},{127,9,25,41,70},{38,73,73,73,50},{1,1,127,1,1},
{63,64,64,64,63},{31,32,64,32,31},{127,32,24,32,127},{99,20,8,20,99},
{3,4,120,4,3},{97,81,73,69,67},{0},{0,0,95,0,0},{0,64,48,0,0},{0,96,96,0,0},
{122,21,21,22,121},{58,69,69,70,57},{14,81,113,17,10},
{62,81,73,69,62},{0,66,127,64,0},{98,81,73,73,70},{34,65,73,73,54},{24,20,18,127,16},
{39,69,69,69,57},{60,74,73,73,48},{1,113,9,5,3},{54,73,73,73,54},{6,73,73,41,30},
{2,1,81,9,6},{0,0,54,0,0},{8,8,8,8,8},{32,16,8,4,2}
};
// Single-byte aliases for Ã, Õ and Ç.
void label(int center,int y,const char *text) {
    int x=center-3*(int)strlen(text);
    for(;*text;text++,x+=6){
        const char *p=strchr(alphabet,*text);
        if(!p) continue;
        for(int a=0;a<5;a++) for(int b=0;b<7;b++)
            if(font[p-alphabet][a] & (1<<b)) rect(x+a,y+b,1,1);
    }
}

void invert(int x,int y,int w,int h){
    for(int i=x;i<x+w;i++) for(int j=y;j<y+h;j++)
        if((unsigned)i<128 && (unsigned)j<64)
            frame[i+128*(j/8)] ^= 1<<(j%8);
}

void box(int x,int y,int w,int h,int fill){
    for(int i=0;i<h;i++){
        int edge=i<h-1-i?i:h-1-i;
        int d=edge==0?3:edge==1?1:0;
        if(fill || !edge) rect(x+d,y+i,w-2*d,1);
        else {
            int n=edge==1?2:1;
            rect(x+d,y+i,n,1);
            rect(x+w-d-n,y+i,n,1);
        }
    }
}

void heart(int x,int y){
    rect(x-2,y,2,1); rect(x+1,y,2,1);
    for(int i=0;i<5;i++){
        int r=i?4-i:3;
        rect(x-r,y+i+1,2*r+1,1);
    }
}

void digits(int x,int y,int value,int scale){
    static const unsigned glyph[]={0x7b6f,0x2c97,0x73e7,0x73cf,0x5bc9,
                                   0x79cf,0x79ef,0x7249,0x7bef,0x7bcf};
    for(int i=0;i<2;i++){
        int bits=glyph[i?value%10:value/10];
        for(int b=0;b<15;b++) if(bits & (1<<(14-b)))
            rect(x+(i*4+b%3)*scale,y+(b/3)*scale,scale,scale);
    }
}

#include <stdlib.h>
void line(int x,int y,int u,int v){
    int n=abs(u-x)>abs(v-y)?abs(u-x):abs(v-y);
    rect(x,y,1,1);
    for(int i=1;i<=n;i++) rect(x+(u-x)*i/n,y+(v-y)*i/n,1,1);
}
void disk(int x,int y,int r,int fill){
    for(int a=-r;a<=r;a++) for(int b=-r;b<=r;b++){
        int d=a*a+b*b;
        if(d<=r*r+r && (fill || d>=r*r-r)) rect(x+a,y+b,1,1);
    }
}
void moon(int x,int y,int r){
    for(int a=-r;a<=r;a++) for(int b=-r;b<=r;b++)
        if(a*a+b*b<=r*r && (a-r/2)*(a-r/2)+(b+r/3)*(b+r/3)>r*r-r)
            rect(x+a,y+b,1,1);
}
void diamond(int x,int y,int r){
    for(int i=-r;i<=r;i++){
        int d=r-abs(i);
        int w=d==r?r:d*d/r;
        rect(x-w,y+i,2*w+1,1);
    }
}
void paragraph(const char *str,int y){
    while(*str && y<=57){
        char row[21]={0};
        int n=strlen(str);
        if(n>20){
            n=20;
            while(n && str[n]!=' ') n--;
            if(!n) n=20;
        }
        memcpy(row,str,n);
        label(64,y,row);
        str+=n;
        while(*str==' ') str++;
        y+=9;
    }
}
