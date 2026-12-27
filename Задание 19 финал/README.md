# Задание 19

Умножения квадратных матриц `float32` на языке C с использованием AVX2+FMA, упаковки панелей, кэш-блочности и многопоточности OpenMP.

## Структура проекта

* `src/core.h`, `src/core.c` - реализация ядра `sgemm`.
* `src/main.c` - чтение/запись бинарных матриц по внешнему контракту и режим `--bench` для замеров.
* `build.sh` - сборка исполняемого файла `build/sgemm`.
* `run.sh` - обёртка запуска по контракту `./run.sh N A.bin B.bin C.bin`.
* `scripts/check.py` - проверка корректности относительно эталона в `float64`, проверка обязательных размеров.
* `scripts/bench.py` - многократные замеры времени и GFLOPS с сохранением сырых CSV в `results/`.
* `scripts/mem_bw.c` - вспомогательный замер пропускной способности ОЗУ для модели Roofline.
* `scripts/plot.py` - генерация графиков из CSV-файлов `results/`.
* `results/` - сохранённый код промежуточных версий, сырые таблицы замеров и графики.
* `REPORT.md` -  отчёт по архитектуре, корректности, измерениям и модели Roofline.

## Зависимости

*   WSL2 
* `gcc` с поддержкой C11 и OpenMP 
* Для скриптов проверки и графиков: `python3`, `numpy`, `matplotlib`, `taskset`

## Сборка

    ./build.sh

Команда компилирует `build/sgemm` с флагами:

    gcc -std=c11 -O3 -march=native -fopenmp -g -Wall -Wextra -Wpedantic src/main.c src/core.c -o build/sgemm -fopenmp -lm

## Запуск по контракту

    ./run.sh N A.bin B.bin C.bin

* `N` - положительное целое.
* `A.bin`, `B.bin` - входные файлы: ровно $N^2$ значений `float32`; файлы не изменяются.
* `C.bin` - выходной файл: полностью перезаписывается результатом $C = A \cdot B$ в том же формате.
* При успехе возвращается код `0`.
* По умолчанию `run.sh` ограничивает `OMP_NUM_THREADS=12` на системах с числом логических CPU больше 12. Число потоков можно переопределить вручную:

    OMP_NUM_THREADS=8 ./run.sh 1000 A.bin B.bin C.bin

## Проверка корректности и воспроизведение замеров

    python3 scripts/check.py
    python3 scripts/bench.py --tag final_check --sizes 257 1000 1023 1025 1920 --runs 10 --threads 12
    python3 scripts/plot.py
