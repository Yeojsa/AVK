#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

mkdir -p build
gcc -std=c11 -O3 -march=native -fopenmp -g -Wall -Wextra -Wpedantic \
    src/main.c src/core.c -o build/sgemm -fopenmp -lm

echo "Сборка завершена: build/sgemm"
