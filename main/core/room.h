#pragma once
#include "navigation.h"
typedef enum { REST, HOP, SNACK, SNUGGLE, NAP, PLAY, STRETCH, SAD } Pose;
typedef struct { int x,y; Pose pose; } Resident;
typedef struct {
    Resident bunny,puppy;
    int night, ball, affection;
    uint32_t clock;
} Scene;
Scene room_scene(const State *s,uint32_t now);
