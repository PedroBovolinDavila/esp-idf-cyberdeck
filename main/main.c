#include "network.h"
#include "hardware.h"
#include "view.h"
#include "esp_random.h"
#include "esp_timer.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

static QueueHandle_t events;
static uint32_t millis(void){ return esp_timer_get_time()/1000; }

static void input_task(void *arg){
    for(;;){
        Key key=buttons_poll(millis());
        if(key) xQueueSend(events,&key,0);
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void app_main(void){
    buttons_init();
    oled_init();
    events=xQueueCreate(8,sizeof(Key));
    ESP_ERROR_CHECK(events ? ESP_OK : ESP_ERR_NO_MEM);
    BaseType_t ok=xTaskCreate(input_task,"buttons",3072,NULL,4,NULL);
    ESP_ERROR_CHECK(ok==pdPASS ? ESP_OK : ESP_ERR_NO_MEM);
    State state={.entered=millis(),.greeting=esp_random()};
    network_init(&state);
    state.tarot.seed=esp_random();
    state.entered=millis();
    TickType_t tick=xTaskGetTickCount();
    for(;;){
        Key key=NONE;
        xQueueReceive(events,&key,0);
        uint32_t now=millis();
        Screen previous=state.screen;
        navigate(&state,key,now);
        network_poll(&state,now);
        if(previous!=state.screen) ESP_LOGI("StarOS","Tela %d",state.screen);
        render(&state,now);
        oled_send(frame);
        vTaskDelayUntil(&tick,pdMS_TO_TICKS(33));
    }
}
