# Пункт 4

#### Результаты работы программы (`main.c`)


|      Сборка       | Флаги компиляции | Инструкции в `calc` |     Результат     |     Биты     |
|:-----------------:| :---: | :---: |:-----------------:|:------------:|
|      Без FMA      | `-O2` | `mulss`, `addss` |        `0`        | `0x00000000` |
|       С FMA       | `-O2 -mfma` | `vfmadd132ss` | `-1.42108547e-14` | `0xa8800000` |

### Ассемблер функции `calc`

**Без FMA (`gcc -O2 -S -masm=intel main.c -o main.s`):**
```asm
"calc":
    .seh_endprologue
    mulss   xmm0, xmm1
    addss   xmm0, xmm2
    ret
```

**С FMA (`gcc -O2 -mfma -S -masm=intel main.c -o main_fma.s`):**
```asm
"calc":
    .seh_endprologue
    vfmadd132ss xmm0, xmm2, xmm1
    ret
```


### Вопросы
**Совпадают ли ответы двух сборок?**
  - Нет,так как сборка без FMA даёт `0`, а сборка с FMA значение `-1.42108547e-14`.