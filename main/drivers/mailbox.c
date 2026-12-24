#include "mailbox.h"
#include "esp_random.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include <string.h>
#include <stdatomic.h>

// Store one snapshot per change. The HTTP thread and render loop share it.
enum { KEEP=6, MAX_BYTES=240 };
typedef struct {
    int total, pending, size;
    char inbox[KEEP][MAX_BYTES+1];
} Mailbox;
static Mailbox box_state;
static SemaphoreHandle_t lock;
static nvs_handle_t db;
static char owner_code[13];
static atomic_bool claimed;

static bool save(const Mailbox *next){
    if(nvs_set_blob(db,"wishbox",next,sizeof *next)!=ESP_OK || nvs_commit(db)!=ESP_OK)
        return false;
    box_state=*next;
    return true;
}

void mailbox_open(nvs_handle_t store,State *s){
    db=store;
    lock=xSemaphoreCreateMutex();
    configASSERT(lock);
    size_t n=sizeof box_state;
    if(nvs_get_blob(db,"wishbox",&box_state,&n)!=ESP_OK || n!=sizeof box_state ||
       box_state.size<0 || box_state.size>KEEP)
        box_state=(Mailbox){.total=s->wishes};
    n=sizeof owner_code;
    if(nvs_get_str(db,"ownerpin",owner_code,&n)!=ESP_OK || n!=sizeof owner_code){
        for(int i=0;i<12;i++) owner_code[i]='0'+esp_random()%10;
        if(nvs_set_str(db,"ownerpin",owner_code)!=ESP_OK || nvs_commit(db)!=ESP_OK)
            owner_code[0]=0;
    }
    uint8_t seen=0;
    claimed=nvs_get_u8(db,"paired",&seen)==ESP_OK && seen;
    if(!claimed) strcpy(s->owner_pin,owner_code);
    s->wish_pending=box_state.pending;
    s->wishes=box_state.total;
}

bool mailbox_owner(const char *code){
    if(!owner_code[0] || strcmp(code,owner_code)!=0) return false;
    if(!claimed){
        if(nvs_set_u8(db,"paired",1)!=ESP_OK || nvs_commit(db)!=ESP_OK) return false;
        claimed=true;
    }
    return true;
}

void mailbox_poll(State *s){
    if(claimed){s->owner_pin[0]=0;s->owner_tab=0;}
    if(!xSemaphoreTake(lock,0)) return;
    if(s->wish_trigger && !box_state.pending){
        Mailbox next=box_state;
        next.pending=next.total+1;
        save(&next);
    }
    s->wish_trigger=0;
    s->wish_pending=box_state.pending;
    s->wishes=box_state.total;
    xSemaphoreGive(lock);
}

static bool accept_wish(const cJSON *body,const char *text){
    const cJSON *ticket=cJSON_GetObjectItem(body,"ticket");
    if(!box_state.pending || !cJSON_IsNumber(ticket) ||
       ticket->valuedouble!=box_state.pending || !text || !*text ||
       strlen(text)>MAX_BYTES || strspn(text," \n\t\r")==strlen(text)) return false;
    Mailbox next=box_state;
    memmove(next.inbox+1,next.inbox,(KEEP-1)*sizeof next.inbox[0]);
    memset(next.inbox[0],0,sizeof next.inbox[0]);
    strcpy(next.inbox[0],text);
    if(next.size<KEEP) next.size++;
    next.total++;
    next.pending=0;
    return save(&next);
}

bool mailbox_request(const cJSON *body,cJSON *response,bool owner){
    if(!xSemaphoreTake(lock,pdMS_TO_TICKS(500)))return false;
    const cJSON *wish=cJSON_GetObjectItem(body,"wish");
    bool ok=!wish || (!owner && accept_wish(body,cJSON_GetStringValue(wish)));
    if(ok){
        cJSON_AddNumberToObject(response,"ticket",owner?0:box_state.pending);
        cJSON_AddNumberToObject(response,"wishes",box_state.total);
        if(owner){
            cJSON *inbox=cJSON_AddArrayToObject(response,"inbox");
            for(int i=0;i<box_state.size;i++)
                cJSON_AddItemToArray(inbox,cJSON_CreateString(box_state.inbox[i]));
        }
    }
    xSemaphoreGive(lock);
    return ok;
}
