#!/bin/sh
set -e

mkdir -p .build/bin
gcc -O3 "src/main.c" -o .build/bin/simplemake
