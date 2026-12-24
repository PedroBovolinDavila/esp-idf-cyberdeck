#!/bin/sh
# Exercise the device protocol with the real cJSON parser and in-memory NVS.
set -eu
cd "$(dirname "$0")/.."
dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT
mkdir "$dir/freertos"
touch "$dir/freertos/FreeRTOS.h" "$dir/esp_random.h" "$dir/nvs.h" "$dir/freertos/semphr.h"
json=${IDF_PATH:-$HOME/esp/esp-idf}/components/json/cJSON
cc -I"$dir" -Imain/core -Imain/drivers -I"$json" -fsanitize=undefined,bounds -fno-sanitize-recover=all tests/mailbox.c "$json/cJSON.c" -lm -o "$dir/test"
"$dir/test"
