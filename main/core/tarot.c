#include "navigation.h"

static void shuffle(Tarot *t,uint32_t now){
    t->seed ^= now;
    for(int i=0;i<DECK_SIZE;i++){
        t->seed=t->seed*1664525u+1013904223u;
        int j=((uint64_t)t->seed*(i+1))>>32;
        t->deck[i]=t->deck[j];
        t->deck[j]=i;
    }
    t->slot=1;
    t->count=t->cursor=t->detail=0;
    t->stage=SHUFFLE;
    t->since=now;
}

int tarot_step(Tarot *t,int key,uint32_t now){
    int dir=(key==RIGHT)-(key==LEFT);
    if(key==BACK){
        if(t->stage==CHOOSE) return 1;
        if(t->detail) t->detail=0;
        else t->stage=CHOOSE;
        return 0;
    }
    switch(t->stage){
    case CHOOSE:
        t->mode=(t->mode+dir+3)%3;
        if(key==OK){
            if(t->mode==2){ t->stage=ALBUM; t->cursor=0; }
            else shuffle(t,now);
        }
        break;
    case SHUFFLE:
        if(now-t->since>=1800 || key==OK){t->stage=PICK;t->since=now;}
        break;
    case PICK:
        t->slot=(t->slot+dir+3)%3;
        if(key==OK){
            int index=t->count+t->slot;
            t->drawn[t->count]=t->deck[index];
            t->deck[index]=t->deck[t->count];
            t->cursor=t->count++;
            t->stage=FLIP; t->since=now;
        }
        break;
    case FLIP:
        if(now-t->since>=950 || key==OK){t->stage=READ;t->since=now;}
        break;
    case READ:
        if(dir){t->cursor=(t->cursor+dir+t->count)%t->count;t->detail=0;}
        if(key==OK){
            if(!t->detail) t->detail=1;
            else {
                t->detail=0;
                t->stage=t->count<(t->mode?3:1)?PICK:CHOOSE;
                t->since=now;
            }
        }
        break;
    case ALBUM:
        t->cursor=(t->cursor+dir+DECK_SIZE)%DECK_SIZE;
        if(key==OK) t->detail^=1;
        break;
    }
    return 0;
}
