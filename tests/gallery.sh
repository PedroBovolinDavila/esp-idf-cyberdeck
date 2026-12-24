#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
bin=$(mktemp)
trap 'rm -f "$bin"' EXIT
cc -Imain -Imain/core -Imain/ui tests/gallery.c main/core/*.c main/ui/*.c -lm -o "$bin"
"$bin" | python3 tests/gallery.py
