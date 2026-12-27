#!/usr/bin/env bash
set -euo pipefail

if [ "$#" -ne 4 ]; then
    echo "Использование: $0 N A.bin B.bin C.bin" >&2
    exit 1
fi

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BIN="$SCRIPT_DIR/build/sgemm"

if [ ! -x "$BIN" ]; then
    echo "Ошибка: исполняемый файл $BIN не найден. Сначала выполните ./build.sh" >&2
    exit 1
fi

if [ -z "${OMP_NUM_THREADS:-}" ]; then
    NCPU="$(nproc 2>/dev/null || echo 1)"
    if [ "$NCPU" -gt 12 ]; then
        export OMP_NUM_THREADS=12
    fi
fi

exec "$BIN" "$1" "$2" "$3" "$4"
