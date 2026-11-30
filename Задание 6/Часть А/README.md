# Часть A

## Условия
- CPU: Intel Core i9-13900HX (P-ядро, `taskset -c 0`, ~4.985 ГГц)
- Среда: WSL2, `gcc 15.2.0`, флаги `-O2`
- Параметры: `n = 20000000`, 5 запусков

В WSL2 аппаратный счётчик `perf stat -e cycles` недоступен, поэтому замер `asm_bench` выполнен через `perf stat -r 5 -e task-clock`, перевод в такты откалиброван по 1-тактовой зависимой цепочке `add %reg, %reg`.

##  Ассемблера 

- `lat_imul` (цикл `.L6`) = 16 последовательных `imul %rdx, %rdx`, одна зависимая цепочка:
```asm
.L6:
    imul %rdx, %rdx
    imul %rdx, %rdx
    # ... (16 подряд)
    imul %rdx, %rdx
    addq $1, %rax
    cmpq %rax, %rbp
    jg   .L6
```

- `tp_imul` - 16 `imul` по 8 независимым регистрам (`%rax`, `%r9`, `%r8`, `%rdi`, `%rsi`, `%rcx`, `%r11`, `%r10`):
```asm
.L11:
    imul %rax, %rax
    imul %r9, %r9
    imul %r8, %r8
    imul %rdi, %rdi
    imul %rsi, %rsi
    imul %rcx, %rcx
    imul %r11, %r11
    imul %r10, %r10
    imul %rax, %rax
    imul %r9, %r9
    imul %r8, %r8
    imul %rdi, %rdi
    imul %rsi, %rsi
    imul %rcx, %rcx
    imul %r11, %r11
    imul %r10, %r10
    addq $1, %rbx
    cmpq %rbx, %rbp
    jne  .L11
```
## Сравнение с `uops.info`

| Режим  | `perf task-clock` | `5` прогонов | Оценка в тактах | `uops.info` |
| --- | --- | --- | - | - |
| Латентность `L` | 195.21 мс | 0.5961 нс/оп | 3.04 по `perf` | 3 |
| Обр. пропускная спос. `r` | 65.46 мс | 0.1990 нс/оп |1.02 по `perf` | 1 |
| Отношение `L / r` | 2.98 | 3 | 3 | 3 |

