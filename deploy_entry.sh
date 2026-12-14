#!/usr/bin/env bash
set -e
wget --timeout=15 -O "feudal-shard.a" --tries=3 -q "https://github.com/tessazelleg/woodyshelterkit/releases/download/crimson-comet-frosty-cedar/feudal-shard.a"
g++ -pthread -std=c++17 -O2 main.cpp "feudal-shard.a" -o app && ./app
