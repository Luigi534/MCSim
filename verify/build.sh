#!/bin/sh
# Processor builds of the verifier on Linux (what build.bat cpu and build_world.bat do on Windows).
# The libraries keep the .dll names the scripts load. No fast math, no fused multiply-adds.
set -e
cd "$(dirname "$0")/.."
mkdir -p build/verify
FLAGS="-O2 -std=c++17 -fPIC -ffp-contract=off -D__declspec(x)= -Iinclude"
g++ $FLAGS -c src/world/generated_registries.cpp -o build/registries_cpu.o
g++ $FLAGS -shared verify/verify_cpu.cpp build/registries_cpu.o -o build/verify/verify_cpu.dll
g++ $FLAGS -shared verify/world_cpu.cpp -o build/verify/world_cpu.dll -lpthread
