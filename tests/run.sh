#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
bin=$(mktemp)
trap 'rm -f "$bin"' EXIT
cc -fsanitize=undefined,bounds -fno-sanitize-recover=all -Imain/core -Imain/ui tests/test.c main/core/*.c main/ui/*.c -o "$bin"
"$bin"
