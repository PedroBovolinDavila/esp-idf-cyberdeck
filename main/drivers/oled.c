#include "hardware.h"
#include "board.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <string.h>

static i2c_master_dev_handle_t panel;
void oled_init(void) {
    i2c_master_bus_handle_t bus;
    i2c_master_bus_config_t config = {
        .i2c_port=I2C_NUM_0, .sda_io_num=OLED_SDA, .scl_io_num=OLED_SCL,
        .clk_source=I2C_CLK_SRC_DEFAULT, .glitch_ignore_cnt=7,
        .flags.enable_internal_pullup=true
    };
    ESP_ERROR_CHECK(i2c_new_master_bus(&config, &bus));
    int addr;
    for (;;) {
        for (addr=0x3c; addr<=0x3d; addr++)
            if (i2c_master_probe(bus,addr,50)==ESP_OK) break;
        if (addr<=0x3d) break;
        ESP_LOGW("OLED","Sem resposta em 0x3C/0x3D");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
    i2c_device_config_t dev = {.device_address=addr, .scl_speed_hz=400000};
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus,&dev,&panel));
    const uint8_t init[]={0,0xae,0xd5,0x80,0xa8,63,0xd3,0,0x40,0x8d,0x14,
        0x20,0,0xa1,0xc8,0xda,0x12,0x81,0x88,0xd9,0xf1,0xdb,0x40,0xa4,0xa6,0xaf};
    ESP_ERROR_CHECK(i2c_master_transmit(panel,init,sizeof init,100));
    ESP_LOGI("OLED","StarOS 128x64 em 0x%02x",addr);
}

void oled_send(const uint8_t *pixels) {
    static uint8_t data[1025]={0x40};
    const uint8_t window[]={0,0x21,0,127,0x22,0,7};
    static bool sent;
    if(sent && !memcmp(data+1,pixels,1024))return;
    sent=false;
    memcpy(data+1,pixels,1024);
    if (i2c_master_transmit(panel,window,sizeof window,100)==ESP_OK)
        sent=i2c_master_transmit(panel,data,sizeof data,100)==ESP_OK;
}
