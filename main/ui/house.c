#include "view.h"
#include "room_art.h"
#include <stdio.h>
static void meter(int y,int value){
    box(78,y,38,7,0);rect(80,y+2,value*34/100,3);
}
void house_view(const State *s,uint32_t now){
    Scene scene=room_scene(s,now);
    int sick=s->food<15 || s->joy<15 || s->energy<15;
    const char *actions[]={"ALIMENTAR","CARINHO",s->asleep?"ACORDAR":"DORMIR",
        "BRINCAR",s->decor?"ENFEITES":"DECORAR -3","CUIDADOS"};
    if(s->action==5){
        label(34,20,"COMIDA");meter(20,s->food);
        label(34,31,"ALEGRIA");meter(31,s->joy);
        label(34,42,"ENERGIA");meter(42,s->energy);
        label(64,55,sick?"PRECISO DE COLO":"ESTAMOS BEM!");
    }else{
        room_background(&scene,s->decor);
        room_friends(&scene);
    }
    char stars[10];
    snprintf(stars,sizeof stars,"%d",s->reward%1000);
    diamond(9,7,4);label(24,4,stars);
    label(76,4,s->notice==2?"SEM ESTRELAS":actions[s->action]);
    for(int i=0;i<4;i++){
        rect(39+i,7-i,1,1);rect(39+i,7+i,1,1);
        rect(114-i,7-i,1,1);rect(114-i,7+i,1,1);
    }
}
