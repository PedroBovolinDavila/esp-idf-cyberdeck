#pragma once
#include <stdbool.h>
#include "nvs.h"
#include "cJSON.h"
#include "navigation.h"

void mailbox_open(nvs_handle_t store,State *s);
void mailbox_poll(State *s);
bool mailbox_owner(const char *code);
bool mailbox_request(const cJSON *body,cJSON *response,bool owner);
