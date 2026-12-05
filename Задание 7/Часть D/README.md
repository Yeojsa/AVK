# Часть D

## Сборка
- CPU: Intel Core i9-13900HX (`taskset -c 0`, WSL2)
- Компилятор: GCC 15.2.0
- Флаги: `search_branchy.c` - `-O2 -fno-tree-vectorize -fno-if-conversion -fno-if-conversion2`, `search_other.c` - `-O2 -fno-tree-vectorize`
- Данные: `10^6` случайных запросов, `N = 2^10 .. 2^24`, `seed = 42`, прогрев + медиана 5 запусков.

## Ассемблер 

- `lb_branchy`: условный переход `jl .L7` внутри цикла.
```asm
.L4:
    movq    %rsi, %rax
    subq    %rdx, %rax
    shrq    %rax
    addq    %rdx, %rax
    cmpl    %ecx, (%rdi,%rax,4)
    jl      .L7
    movq    %rax, %rsi
.L3:
    cmpq    %rsi, %rdx
    jb      .L4
    movq    %rdx, %rax
    ret
.L7:
    leaq    1(%rax), %rdx
    jmp     .L3
```

- `lb_branchless`: без ветки в теле цикла `cmovl %rcx, %rdx` и финальная поправка через `setl %al`.
```asm
.L5:
    movq    %rsi, %rax
    shrq    %rax
    leaq    (%rax,%rdx), %rcx
    cmpl    %r8d, (%rdi,%rcx,4)
    cmovl   %rcx, %rdx
    subq    %rax, %rsi
    cmpq    $1, %rsi
    ja      .L5
    leaq    (%rdi,%rdx,4), %rdi
.L3:
    xorl    %eax, %eax
    cmpl    %r8d, (%rdi)
    setl    %al
    addq    %rdx, %rax
```

- `lb_prefetch`: две инструкции `prefetcht2` с проверками границ + `cmovl %rax, %rsi`.
```asm
.L18:
    movq    %rcx, %rax
    shrq    %rax
    subq    %rax, %rcx
    addq    %rsi, %rax
    movq    %rcx, %rdx
    shrq    %rdx
    leaq    (%rdx,%rsi), %r9
    addq    %rax, %rdx
    cmpq    %r8, %r9
    jnb     .L15
    prefetcht2  (%rdi,%r9,4)
.L15:
    cmpq    %r8, %rdx
    jnb     .L16
    prefetcht2  (%rdi,%rdx,4)
.L16:
    cmpl    %r10d, (%rdi,%rax,4)
    cmovl   %rax, %rsi
    cmpq    $1, %rcx
    ja      .L18
```
## Результаты 

| Размер `N`            |  Итераций | Промахов в `branchy`  | `branchy` | `branchless` | `prefetch` |
|:----------------------|----------:| ---: | ---: | ---: | ---: |
| $2^{10}$              |        10 | ~5 | 38.89 | 5.95 | 8.52 |
| $2^{14}$              |        14 | ~7 | 54.20 | 10.75 | 16.18 |
| $2^{18}$              |        18 | ~9 | 85.75 | 23.85 | 38.95 |
| $2^{20}$              |        20 | ~10 | 122.44 | 44.70 | 68.68 |
| $2^{23}$              |        23 | ~11.5 | 235.03 | 160.45 | 187.76 |
| $2^{24}$  |        24 | ~12 | 394.69 | 290.19 | 290.69 |

![График бинарного поиска](binary-search.png)

## Вопросы
- Где выигрывает `branchless`? На размерах, помещающихся в L1/L2/L3, он быстрее в 2–6.5 раза, т.к. убирает ~$\frac{1}{2}\log_2 N$ непредсказуемых ветвлений.
- Помогает ли `__builtin_prefetch`? По графику - нет, так как на всех размерах до $2^{23}$ он медленнее `branchless` на 17–63%, и лишь на $2^{24}$ выходит вровень.
- Как меняется число итераций и число промахов при росте массива? Число итераций растёт линейно от $\log_2 N$, а число промахов предсказания в `branchy` - пропорционально `~0.5 * log2(N)` на запрос.
