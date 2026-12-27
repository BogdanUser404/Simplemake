#!/bin/sh
set -e

./build.sh
sudo install -Dm755 .build/bin/simplemake /usr/local/bin/simplemake
