# AoS и SoA

## Команды 

```bash
gcc -O3 -march=native -ffast-math aos_soa.c -o aos_soa
taskset -c 0 ./aos_soa
python3 plot.py

for mode in x_aos x_soa xyz_aos xyz_soa; do
    valgrind --tool=cachegrind --cache-sim=yes --cachegrind-out-file=/dev/null \
        --I1=32768,8,64 --D1=32768,8,64 --LL=2097152,16,64 \
        ./aos_soa single "$mode"
done
```

## Результаты 

| Режим             |  Время, мс   | Байт/полезн. оп. | Эфф. скорость, ГБ/с | `LLd rd misses` | Прочитано (`rd × 64 Б`) |
|:------------------|:------------:| :---: |:-------------------:|:---------------:|:-----------------------:|
| `sum_x_aos`       |    5.247     | 12.0 Б |        22.87        |    1 876 146    |        120.1 МБ         |
| `sum_x_soa`     |    1.473     | 4.0 Б |        27.15        |    626 142      |         40.1 МБ         |
| `sum_xyz_aos`     |    7.099     | 4.0 Б |        16.90        |    1 876 149    |        120.1 МБ         |
| `sum_xyz_soa` |    3.185     | 4.0 Б |        37.6         |    1 876 143    |         120.1 М         |

![График AoS vs SoA](aos_soa.png)

