# Часть E

## Сборка
- CPU: Intel Core i9-13900HX (`taskset -c 0`, WSL2)
- Компилятор: GCC 15.2.0
- Флаги: `-O2 -fno-tree-vectorize`, отдельно `-falign-functions=16` и `=64`.
- Данные: `N = 10^6` операций, `seed = 42`, прогрев + медиана 7 запусков. 

## Ассемблер 

- `run_switch` : таблица переходов в `.rodata` и косвенный переход `notrack jmp *%rax`.
```asm
.L24:
    cmpb    $7, (%rdx)
    ja      .L13
    movzbl  (%rdx), %eax
    movslq  (%rcx,%rax,4), %rax
    addq    %rcx, %rax
    notrack jmp *%rax
    .section .rodata
.L15:
    .long   .L22-.L15
    .long   .L21-.L15
    .long   .L20-.L15
    .long   .L19-.L15
    .long   .L18-.L15
    .long   .L17-.L15
    .long   .L16-.L15
    .long   .L14-.L15
```

- `run_fptr`: косвенный вызов функции по таблице указателей `fn_table` через `call *(%r12,%rax,8)`.
```asm
.L29:
    movzbl  (%rbx), %eax
    addq    $1, %rbx
    call    *(%r12,%rax,8)
    movl    %eax, %edi
    cmpq    %rbp, %rbx
    jne     .L29
```

- Прямой вызов: прямой `call op0` против встроенной инструкции `leal 1(%rax,%rax,2), %eax`.
```asm
; run_direct_noinline
.L38:
    call    op0
    addq    $1, %rdx
    movl    %eax, %edi
    cmpq    %rdx, %rsi
    jne     .L38

; run_direct_inline
.L43:
    addq    $1, %rdx
    leal    1(%rax,%rax,2), %eax
    cmpq    %rdx, %rsi
    jne     .L43
```

- Холодный код: `rare_error_handler` и `run_switch.cold` вынесены в секцию `.text.unlikely`.
```asm
    .section .text.unlikely,"ax",@progbits
rare_error_handler:
    endbr64
    movl    %edi, %eax
    xorl    $-559038737, %eax
    ret

    .section .text.unlikely
run_switch.cold:
.L13:
    call    rare_error_handler
    movl    %eax, %edi
    jmp     .L23
```
## Результаты 

| Последовательность | `switch` | `fptr` | `direct_noinline` | `direct_inline` |
|:-------------------| ---: | ---: | ---: | ---: |
| `const`            | 0.379 | 0.963 | 0.382 | 0.384 |
| `cycle`            | 0.403 | 1.260 | — | — |
| `random`           | 6.313 | 6.118 | — | — |

Выравнивание функций (`-falign-functions`):
- `align=16`: `const,fptr = 0.979 нс`, `random,switch = 5.716 нс`, `direct = 0.383–0.385 нс`
- `align=64`: `const,fptr = 0.766 нс`, `random,switch = 5.962 нс`, `direct = 0.383 нс`

## Вопросы
- Где компилятор сделал косвенный вызов, а где цепочку сравнений? В run_fptr сгенерировал косвенный вызов call *, а в run_switch для 8 плотных значений = таблицу переходов с notrack jmp *%rax вместо цепочки сравнений. 
- Как влияет отсутствие инлайна? В run_direct_noinline цикл не замедлился относительно run_direct_inline, так как прямой call/ret скрывается за цепочкой зависимостей по acc, но в общем случае запрет инлайна мешает оптимизациям внутри цикла.
- Ошибка атрибутом cold и objdump -d, где оказался его код? Обработчик rare_error_handler и ветка run_switch.cold вынесены в отдельную холодную секцию .text.unlikely, вдали от горячего цикла.
