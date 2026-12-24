#pragma once
#include "navigation.h"
extern uint8_t frame[1024];
void rect(int x,int y,int w,int h);
void label(int center,int y,const char *text);
void sparkle(int x,int y,int radius);
void mascot(int x,int y,int cat,uint32_t t);
void icon(App app,int x,int y,uint32_t t);
void boot_view(uint32_t t);
void welcome_view(unsigned greeting,uint32_t t);
void menu_view(const State *s,uint32_t now);
void preview_view(App app,uint32_t t);
void render(const State *s,uint32_t now);
void box(int x,int y,int w,int h,int fill);
void invert(int x,int y,int w,int h);
void heart(int x,int y);
void watch_view(const State *s,uint32_t now);
void digits(int x,int y,int value,int scale);
void sky(uint32_t t);
void line(int x,int y,int u,int v);
void disk(int x,int y,int r,int fill);
void moon(int x,int y,int r);
void diamond(int x,int y,int r);
void card_art(int id,int x,int y);
void tarot_view(const State *s,uint32_t now);
void other_view(const State *s,uint32_t now);
void paragraph(const char *str,int y);
void house_view(const State *s,uint32_t now);
void extras_view(const State *s,uint32_t now);
