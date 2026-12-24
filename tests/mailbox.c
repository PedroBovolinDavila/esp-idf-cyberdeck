#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef int nvs_handle_t;
typedef int SemaphoreHandle_t;
#define configASSERT assert
#define ESP_OK 0
#define xSemaphoreCreateMutex() 1
#define xSemaphoreTake(x,y) 1
#define xSemaphoreGive(x) ((void)0)
#define esp_random() 5
static char db_bytes[2048],pin[13];
static int paired;
static size_t len;
#define nvs_commit(x) 0
#define nvs_set_u8(h,k,v) (paired=v,0)
#define nvs_get_u8(h,k,v) (*v=paired,0)
#define nvs_get_str(h,k,p,l) (*pin?(strcpy(p,pin),0):1)
#define nvs_set_str(h,k,p) (strcpy(pin,p),0)
#define nvs_get_blob(h,k,p,l) (len?(memcpy(p,db_bytes,len),*l=len,0):1)
#define nvs_set_blob(h,k,p,l) (memcpy(db_bytes,p,l),len=l,0)
#include "../main/drivers/mailbox.c"

int main(void){
    State s={0};
    mailbox_open(1,&s);
    assert(*s.owner_pin && !mailbox_owner("invalid"));
    assert(mailbox_owner(s.owner_pin));
    for(int i=1;i<=8;i++){
        s.wish_trigger=1;
        mailbox_poll(&s);
        assert(!*s.owner_pin && s.wish_pending==i);
        char data[160];
        snprintf(data,sizeof data,"{\"wish\":\"Luz ✨ %d\",\"ticket\":%d}",i,i);
        cJSON *body=cJSON_Parse(data),*out=cJSON_CreateObject();
        assert(!mailbox_request(body,out,true));
        assert(mailbox_request(body,out,false));
        assert(!cJSON_GetObjectItem(out,"inbox"));
        assert(!mailbox_request(body,out,false));
        cJSON_Delete(body);cJSON_Delete(out);
        mailbox_poll(&s);
        assert(!s.wish_pending && s.wishes==i);
    }
    memset(&box_state,0,sizeof box_state);
    State restarted={0};mailbox_open(1,&restarted);
    assert(restarted.wishes==8 && !*restarted.owner_pin);
    cJSON *body=cJSON_CreateObject(),*out=cJSON_CreateObject();
    assert(mailbox_request(body,out,true));
    cJSON *list=cJSON_GetObjectItem(out,"inbox");
    assert(cJSON_GetArraySize(list)==6);
    assert(!strcmp(cJSON_GetArrayItem(list,0)->valuestring,"Luz ✨ 8"));
    assert(!strcmp(cJSON_GetArrayItem(list,5)->valuestring,"Luz ✨ 3"));
    cJSON_Delete(body);cJSON_Delete(out);
    puts("OK mailbox");
}
