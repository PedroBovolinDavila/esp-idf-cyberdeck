#include "room.h"

// Foot positions on the rug. Separate lanes keep both characters visible.
static Resident walk(int side,uint32_t t){
    static const int stops[][2]={{11,47},{21,50},{16,54},{10,49},{19,47},{12,53}};
    int i=t/2600%6,j=(i+1)%6;
    int phase=t%2600, p=phase>1200?1200:phase;
    int dx=stops[i][0]+(stops[j][0]-stops[i][0])*p/1200;
    int y=stops[i][1]+(stops[j][1]-stops[i][1])*p/1200;
    if(phase<1200){
        int u=phase%400;
        y-=u*(400-u)/13000;
    }
    Pose pose=phase<1200?HOP:phase>1900 && i%2?STRETCH:REST;
    return (Resident){64+side*dx,y,pose};
}

Scene room_scene(const State *s,uint32_t now){
    uint32_t t=now-s->entered, age=now-s->reaction_at;
    int action=age<3200?s->reaction:0;
    Scene scene={.clock=t,.night=!s->valid || s->seconds<21600 || s->seconds>=64800};
    scene.bunny=walk(-1,t);
    scene.puppy=walk(1,t+4700);
    if(s->asleep){
        scene.bunny=(Resident){54,49,NAP};
        scene.puppy=(Resident){72,50,NAP};
    }else if(action==1){
        scene.bunny=(Resident){51,50,SNACK};scene.puppy=(Resident){77,50,SNACK};
    }else if(action==2 || (!action && t%27000>23500)){
        scene.bunny=(Resident){55,50,SNUGGLE};scene.puppy=(Resident){73,50,SNUGGLE};
        scene.affection=1;
    }else if(action==4 || (!action && t%27000>16000 && t%27000<20100)){
        int u=t%1200; if(u>600)u=1200-u;
        scene.bunny=(Resident){45,50-(u<100?2:0),PLAY};
        scene.puppy=(Resident){83,50-(u>500?2:0),PLAY};
        scene.ball=53+u*22/600;
    }else if(s->food<15 || s->joy<15 || s->energy<15){
        scene.bunny.pose=scene.puppy.pose=SAD;
    }
    return scene;
}
