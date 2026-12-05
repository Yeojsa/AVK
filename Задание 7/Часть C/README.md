# Часть C

## Сборка
- CPU: Intel Core i9-13900HX (`taskset -c 0`, WSL2)
- Компилятор: GCC 15.2.0
- Флаги: `funcs_if.c` - `-O2 -fno-tree-vectorize -fno-if-conversion -fno-if-conversion2`; `funcs_other.c` - `-O2 -fno-tree-vectorize`
- Данные: `N = 10^6`, `seed = 42`, прогрев + медиана 7 запусков.


## Ассемблер 

### 1. Проверка ASCII `'a'..'z'`
- `count_lower_cmp`: ветка `ja .L3`.
```asm
.L4:
    movzbl  (%rdi), %eax
    subl    $97, %eax
    cmpb    $25, %al
    ja      .L3
    addq    $1, %rdx
.L3:
    addq    $1, %rdi
    cmpq    %rsi, %rdi
    jne     .L4
```

- `count_lower_cmp_o2`: без ветки, через `setbe %al`.
```asm
.L7:
    movzbl  (%rdi), %eax
    subl    $97, %eax
    cmpb    $25, %al
    setbe   %al
    addq    $1, %rdi
    movzbl  %al, %eax
    addq    %rax, %rdx
    cmpq    %rdi, %rsi
    jne     .L7
```

- `count_lower_lut`: табличный поиск по `lower_lut[c]`.
```asm
.L12:
    movzbl  (%rdi), %edx
    addq    $1, %rdi
    movzbl  (%rcx,%rdx), %edx
    addq    %rdx, %rax
    cmpq    %rdi, %rsi
    jne     .L12
```

### 2. Разделение данных (`buy`/`sell`)
- `process_orders_if`: умножение `imulq` и ветвление `testl` + `je .L15`.
```asm
.L12:
    movslq  8(%rdi), %rcx
    movslq  4(%rdi), %rax
    imulq   %rcx, %rax
    movl    (%rdi), %ecx
    testl   %ecx, %ecx
    je      .L15
    addq    $12, %rdi
    subq    %rax, %rdx
    cmpq    %rdi, %rsi
    jne     .L12
```

- `process_orders_split`: ветка `je .L32` при разбиении и два однородных цикла без ветвлений.
```asm
; разбиение 
.L19:
    movl    (%rax), %r8d
    testl   %r8d, %r8d
    je      .L32
    ...

; цикл buys 
.L21:
    movslq  (%rax), %rsi
    movslq  4(%rax), %r8
    addq    $12, %rax
    imulq   %r8, %rsi
    addq    %rsi, %rdx
    cmpq    %rax, %r9
    jne     .L21

; цикл sells 
.L22:
    movslq  (%rax), %rcx
    movslq  4(%rax), %rsi
    addq    $12, %rax
    imulq   %rsi, %rcx
    subq    %rcx, %rdx
    cmpq    %rax, %rdi
    jne     .L22
```

### 3. Булевы флаги 
- `cond_inc_if` vs `cond_inc_arith`: ветка `je .L18` заменяется на `setne %al`.
```asm
; cond_inc_if
.L19:
    movl    (%rdi,%rax,4), %edx
    cmpb    $0, (%r8,%rax)
    je      .L18
    addl    $1, %edx
.L18:
    movslq  %edx, %rdx
    addq    $1, %rax
    addq    %rdx, %rcx
    cmpq    %rax, %rsi
    jne     .L19

; cond_inc_arith
.L35:
    xorl    %eax, %eax
    cmpb    $0, (%r8,%rdx)
    setne   %al
    addl    (%rdi,%rdx,4), %eax
    addq    $1, %rdx
    cltq
    addq    %rax, %rcx
    cmpq    %rdx, %rsi
    jne     .L35
```

- `cond_zero_if`, `cond_zero_arith` и `cond_zero_cmov`: умножение `a[i] * !flag[i]` компилятор заменил на `cmove`, а в тернарном `flag[i] ? 0 : a[i]` оставил ветку `jne .L45`.
```asm
; cond_zero_if
.L25:
    cmpb    $0, (%rsi,%rax)
    jne     .L24
    movslq  (%r8,%rax,4), %rdi
    addq    %rdi, %rcx
.L24:
    addq    $1, %rax
    cmpq    %rax, %rdx
    jne     .L25

; cond_zero_arith 
.L40:
    cmpb    $0, (%r8,%rax)
    movl    %r9d, %edx
    cmove   (%rdi,%rax,4), %edx
    addq    $1, %rax
    movslq  %edx, %rdx
    addq    %rdx, %rcx
    cmpq    %rax, %rsi
    jne     .L40

; cond_zero_cmov 
.L46:
    cmpb    $0, (%rsi,%rax)
    jne     .L45
    movslq  (%r8,%rax,4), %rdi
    addq    %rdi, %rcx
.L45:
    addq    $1, %rax
    cmpq    %rax, %rdx
    jne     .L46
```

## Результаты

| Задача                              | Ассемблер цикла | Время, нс/эл |
|:------------------------------------| :--- | ---: |
| `ascii_cmp_branchy`                 | `ja .L3`  | 2.239 |
| `ascii_cmp_branchless`              | `setbe %al` | 0.324 |
| `ascii_lut_256`                     | чтение `lower_lut[c]` | 0.205 |
| `orders_single_if`                  | `je .L8` + `imulq` | 2.926 |
| `orders_split_2pass`                | ветка при разбиении + 2 чистых цикла | 3.463 |
| `flag_inc_if`                       | `je .L18` | 2.961 |
| `flag_inc_arith`                    | `setne %al` | 0.416 |
| `flag_zero_if`                      | `jne .L24` | 2.976 |
| `flag_zero_arith`                   | `cmove`  | 0.435 |
| `flag_zero_cmov`                    | `jne .L45`  | 2.979 |

## Вопросы
1. Таблица вместо сравнений: таблица быстрее, пока горячая и лежит в L1. Проигрывает, если вытеснена из L1 или мешает векторизации простых диапазонов.
2. Разделение данных: на лёгкой операции проигрывает из-за ветки в самом разбиении, лишнего прохода и копирования 12 МБ. Окупается, только если данные обрабатываются многократно или операция в ветке тяжёлая.
3. Булевы флаги: арифметика даёт ускорение в 7 раз, умножение на `0/1` GCC сам заменил на `cmove`, а тернарный `flag[i] ? 0 : a[i]` оставил с веткой `jne`.
