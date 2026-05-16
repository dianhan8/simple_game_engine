#!/usr/bin/env bash
set -e
cmake -B build -DCMAKE_BUILD_TYPE=Debug -DSDL_PIPEWIRE=OFF
cmake --build build --parallel