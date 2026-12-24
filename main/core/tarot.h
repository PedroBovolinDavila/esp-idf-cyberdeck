#pragma once
#include <stdint.h>
enum { DECK_SIZE=78 };
typedef enum { CHOOSE, SHUFFLE, PICK, FLIP, READ, ALBUM } Stage;
typedef struct {
    Stage stage;
    int mode, slot, count, cursor, detail;
    uint32_t since, seed;
    uint8_t deck[DECK_SIZE], drawn[3];
} Tarot;
typedef struct { const char *name, *message; } Card;
extern const Card cards[DECK_SIZE];
int tarot_step(Tarot *t,int key,uint32_t now);
