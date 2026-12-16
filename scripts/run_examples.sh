#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
make
mkdir -p build
./makespan 3 2 n > build/structured.out
./makespan 4 3 y y 42 > build/seeded.out
printf 'Wrote build/structured.out and build/seeded.out\n'
