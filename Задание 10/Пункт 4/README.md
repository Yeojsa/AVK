# 4TLB и огромные страницы

## Команды

```bash
gcc -O2 tlb_huge.c -o tlb_huge
taskset -c 0 ./tlb_huge | tee tlb_huge.csv
cat /sys/kernel/mm/transparent_hugepage/enabled
grep AnonHugePages /proc/meminfo
python3 plot.py
```

## Результаты 

| Режим | `AnonHugePages` в процессе | Латентность, нс | Ускорение |
| :--- | :---: | :---: |:---------:|
| `4KB`  | `0 kB` | 128.917 |   1.00×   |
| `2MB`  | `1048576 kB` | 113.015 |  1.14×  |

* Статус THP: `always [madvise] never` .
* После `munmap` в `/proc/meminfo` снова `AnonHugePages: 0 kB`.

![График влияния THP](tlb.png)

## Вывод

Переход с 4-КиБ страниц на 2-МиБ огромные страницы сокращает число записей TLB, необходимых для покрытия 1 ГиБ, в 512 раз. Это уменьшает частоту обходов таблиц страниц и вложенной трансляции EPT, снижая латентность случайного обхода с `128.92` до `113.02 нс`.
