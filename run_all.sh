#!/bin/bash

set -e

cmake -S . -B build
cmake --build build

./build/rc_simulation

python3 scripts/plots.py