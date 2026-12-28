#!/bin/sh
set -e

./build.sh
sudo cp .build/bin/simplemake /usr/bin/simplemake
