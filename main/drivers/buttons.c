#include "hardware.h"
#include "board.h"
#include "driver/gpio.h"

static const int pins[] = {KEY_LEFT, KEY_RIGHT, KEY_BACK, KEY_OK};
static struct { int raw, stable; uint32_t changed; } keys[4];

void buttons_init(void) {
    gpio_config_t cfg = {.mode = GPIO_MODE_INPUT, .pull_up_en = GPIO_PULLUP_ENABLE};
    for (int i=0; i<4; i++) cfg.pin_bit_mask |= 1ULL << pins[i];
    ESP_ERROR_CHECK(gpio_config(&cfg));
}

Key buttons_poll(uint32_t now) {
    for (int i=0; i<4; i++) {
        int down = !gpio_get_level(pins[i]);
        if (down != keys[i].raw) {
            keys[i].raw = down;
            keys[i].changed = now;
        }
        if (down != keys[i].stable && now - keys[i].changed >= 30) {
            keys[i].stable = down;
            if (down) return (Key)(i+1);
        }
    }
    return NONE;
}
