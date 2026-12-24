#include "mailbox.h"
#include "network.h"
#include "esp_http_server.h"
#include "esp_wifi.h"
#include "esp_netif_sntp.h"
#include "esp_random.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "cJSON.h"
#include <stdatomic.h>
#include <string.h>
#include <time.h>

extern const char page_start[] asm("_binary_panel_html_start");
static atomic_bool setup,online,configured;
static atomic_int latest,points;
static char code[13];
static QueueHandle_t mail,credentials;
static esp_netif_t *station;
static nvs_handle_t store;
typedef struct {
    int sessions, games, wishes;
    uint8_t moods[7];
} Journal;
static Journal saved_journal;
static atomic_int food, joy, energy, sessions;
static httpd_handle_t server;

static void event(void *arg,esp_event_base_t base,int32_t id,void *data){
    if(base==IP_EVENT && id==IP_EVENT_STA_GOT_IP) online=true;
    if(base==WIFI_EVENT && id==WIFI_EVENT_STA_DISCONNECTED) online=false;
}

static esp_err_t home(httpd_req_t *req){
    httpd_resp_set_hdr(req,"Cache-Control","no-store");
    httpd_resp_set_hdr(req,"X-Frame-Options","DENY");
    return httpd_resp_sendstr(req,page_start);
}

static esp_err_t api(httpd_req_t *req){
    char buf[1024]={0},key[16]={0},profile[16]={0};
    httpd_req_get_hdr_value_str(req,"X-Profile",profile,sizeof profile);
    bool owner=!setup && !strcmp(profile,"owner");
    if(httpd_req_get_hdr_value_str(req,"X-Deck",key,sizeof key)!=ESP_OK ||
       (owner?!mailbox_owner(key):strcmp(key,code)!=0))
        return httpd_resp_send_err(req,HTTPD_403_FORBIDDEN,"Codigo incorreto");
    if(req->content_len>=sizeof buf) return httpd_resp_send_err(req,HTTPD_400_BAD_REQUEST,"Tamanho");
    int off=0;
    while(off<req->content_len){
        int n=httpd_req_recv(req,buf+off,req->content_len-off);
        if(n<=0) return ESP_FAIL;
        off+=n;
    }
    cJSON *body=cJSON_Parse(buf);
    const char *ssid=cJSON_GetStringValue(cJSON_GetObjectItem(body,"ssid"));
    const char *pass=cJSON_GetStringValue(cJSON_GetObjectItem(body,"pass"));
    const char *note=cJSON_GetStringValue(cJSON_GetObjectItem(body,"note"));
    const char *result=NULL;
    if(setup && ssid && pass && *ssid && strlen(ssid)<=32 && strlen(pass)>=8 && strlen(pass)<=63){
        wifi_config_t cfg={0};
        memcpy(cfg.sta.ssid,ssid,strlen(ssid));
        memcpy(cfg.sta.password,pass,strlen(pass));
        cfg.sta.threshold.authmode=WIFI_AUTH_WPA2_PSK;
        result="WIFI";
        xQueueOverwrite(credentials,&cfg);
    } else if(owner && note && *note && strlen(note)<=120){
        char letter[121]={0};
        for(int i=0;note[i];i++)
            letter[i]=strchr(" ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!?.,:/-",note[i])?note[i]:' ';
        xQueueOverwrite(mail,letter);
        result="CARTA";
    } else if(!note && !ssid && body) result="OK";
    cJSON *response=cJSON_CreateObject();
    bool ok=result && cJSON_IsObject(body) && response;
    if(ok && !setup) ok=mailbox_request(body,response,owner);
    cJSON_Delete(body);
    if(!ok){
        cJSON_Delete(response);
        return httpd_resp_send_err(req,HTTPD_400_BAD_REQUEST,"Dados invalidos");
    }
    cJSON_AddBoolToObject(response,"setup",setup);
    cJSON_AddStringToObject(response,"status",result);
    if(!setup){
        int id=latest;
        const Card *c=id?&cards[id-1]:NULL;
        cJSON_AddBoolToObject(response,"owner",owner);
        cJSON_AddNumberToObject(response,"food",food);
        cJSON_AddNumberToObject(response,"joy",joy);
        cJSON_AddNumberToObject(response,"energy",energy);
        cJSON_AddNumberToObject(response,"sessions",sessions);
        cJSON_AddNumberToObject(response,"points",points);
        cJSON_AddStringToObject(response,"name",c?c->name:"");
        cJSON_AddStringToObject(response,"text",c?c->message:"");
    }
    char *json=cJSON_PrintUnformatted(response);
    cJSON_Delete(response);
    if(!json) return httpd_resp_send_500(req);
    httpd_resp_set_type(req,"application/json");
    httpd_resp_set_hdr(req,"Cache-Control","no-store");
    esp_err_t status=httpd_resp_sendstr(req,json);
    cJSON_free(json);
    return status;
}

static void start_page(void){
    httpd_config_t cfg=HTTPD_DEFAULT_CONFIG();
    cfg.stack_size=10240;
    cfg.lru_purge_enable=true;
    ESP_ERROR_CHECK(httpd_start(&server,&cfg));
    httpd_uri_t root={.uri="/",.method=HTTP_GET,.handler=home};
    httpd_uri_t post={.uri="/api",.method=HTTP_POST,.handler=api};
    ESP_ERROR_CHECK(httpd_register_uri_handler(server,&root));
    ESP_ERROR_CHECK(httpd_register_uri_handler(server,&post));
}

static void mode(State *s,int pair){
    if(server){httpd_stop(server);server=NULL;}
    esp_wifi_stop();
    online=false;
    setup=pair;
    s->setup=pair;
    for(int j=0;j<12;j++) code[j]='0'+esp_random()%10;
    strcpy(s->pin,code);
    if(pair){
        wifi_config_t ap={.ap={.ssid="STAR-SETUP",.authmode=WIFI_AUTH_WPA2_PSK,.max_connection=1,.channel=6}};
        strcpy((char*)ap.ap.password,code);
        ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_AP));
        ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP,&ap));
    }else ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_start());
    if(!pair && configured) esp_wifi_connect();
}

void network_init(State *s){
    if(nvs_flash_init()!=ESP_OK || nvs_open("star",NVS_READWRITE,&store)!=ESP_OK){
        ESP_LOGW("Deck","NVS indisponivel");return;
    }
    size_t n=sizeof s->letter;
    nvs_get_str(store,"letter",s->letter,&n);
    n=sizeof saved_journal;
    if(nvs_get_blob(store,"journal",&saved_journal,&n)==ESP_OK){
        s->sessions=saved_journal.sessions;s->games=saved_journal.games;
        s->wishes=saved_journal.wishes;
        memcpy(s->moods,saved_journal.moods,7);
    }
    int32_t val=0;
    if(nvs_get_i32(store,"decor",&val)==ESP_OK) s->decor=val;
    if(nvs_get_i32(store,"last",&val)==ESP_OK && val>0 && val<=78) latest=s->latest=val;
    if(nvs_get_i32(store,"points",&val)==ESP_OK) points=s->reward=val;
    mail=xQueueCreate(1,sizeof s->letter);
    credentials=xQueueCreate(1,sizeof(wifi_config_t));
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    station=esp_netif_create_default_wifi_sta();
    esp_netif_create_default_wifi_ap();
    wifi_init_config_t init=WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&init));
    ESP_ERROR_CHECK(esp_wifi_set_storage(WIFI_STORAGE_RAM));
    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT,ESP_EVENT_ANY_ID,event,NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT,IP_EVENT_STA_GOT_IP,event,NULL));
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    wifi_config_t saved={0};
    n=sizeof saved;
    if(nvs_get_blob(store,"wifi",&saved,&n)==ESP_OK && n==sizeof saved)
        configured=esp_wifi_set_config(WIFI_IF_STA,&saved)==ESP_OK;
    setenv("TZ","BRT3",1);tzset();
    esp_sntp_config_t clock_cfg=ESP_NETIF_SNTP_DEFAULT_CONFIG("pool.ntp.org");
    clock_cfg.start=false;
    clock_cfg.renew_servers_after_new_IP=false;
    ESP_ERROR_CHECK(esp_netif_sntp_init(&clock_cfg));
    mode(s,0);
    mailbox_open(store,s);
    start_page();
}
void network_poll(State *s,uint32_t now){
    static uint32_t opened,retry,check;
    static int synced;
    static int last_decor=-1;
    if(!station) return;
    mailbox_poll(s);
    wifi_config_t cfg;
    if(xQueueReceive(credentials,&cfg,0)){
        configured=false;
        mode(s,0);start_page();
        if(esp_wifi_set_config(WIFI_IF_STA,&cfg)==ESP_OK){
            configured=true;
            nvs_set_blob(store,"wifi",&cfg,sizeof cfg);
            nvs_commit(store);esp_wifi_connect();
        }
    } else if(s->request || (setup && now-opened>180000)){
        opened=now;
        mode(s,!setup);start_page();
    }
    s->request=0;
    if(!online && !setup && configured && now-retry>12000){
        retry=now;esp_wifi_connect();
    }
    if(online && !s->connected){
        esp_netif_ip_info_t ip;
        if(esp_netif_get_ip_info(station,&ip)==ESP_OK)
            snprintf(s->ip,sizeof s->ip,IPSTR,IP2STR(&ip.ip));
        esp_netif_sntp_start();
    }
    s->connected=online;
    if(now-check>=1000){
        check=now;
        time_t current=time(NULL);
        if(current>1700000000 && !s->editing){
            struct tm local;
            localtime_r(&current,&local);
            s->seconds=local.tm_hour*3600+local.tm_min*60+local.tm_sec;
            s->fraction=0;s->last_tick=now;
            s->valid=s->synced=1;
            if(!synced) ESP_LOGI("Deck","Hora de Brasilia sincronizada");
            synced=1;
        }
    }
    if(xQueueReceive(mail,s->letter,0)){
        nvs_set_str(store,"letter",s->letter);nvs_commit(store);s->page=0;
    }
    food=s->food; joy=s->joy;energy=s->energy;sessions=s->sessions;
    if(saved_journal.sessions!=s->sessions || saved_journal.games!=s->games ||
       saved_journal.wishes!=s->wishes || memcmp(saved_journal.moods,s->moods,7)){
        saved_journal.sessions=s->sessions;saved_journal.games=s->games;
        saved_journal.wishes=s->wishes;memcpy(saved_journal.moods,s->moods,7);
        nvs_set_blob(store,"journal",&saved_journal,sizeof saved_journal);
        nvs_commit(store);
    }
    if(last_decor!=s->decor){
        if(last_decor>=0){nvs_set_i32(store,"decor",s->decor);nvs_commit(store);}
        last_decor=s->decor;
    }
    if(s->latest!=latest || s->reward!=points){
        latest=s->latest;points=s->reward;
        nvs_set_i32(store,"last",s->latest);nvs_set_i32(store,"points",s->reward);nvs_commit(store);
    }
}
