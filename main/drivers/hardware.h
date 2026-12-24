#pragma once
#include "navigation.h"
void buttons_init(void);
Key buttons_poll(uint32_t now);
void oled_init(void);
void oled_send(const uint8_t *pixels);
