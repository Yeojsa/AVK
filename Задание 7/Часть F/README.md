# Часть F

## Сборка
- CPU: Intel Core i9-13900HX (`taskset -c 0`, WSL2)
- Компилятор: GCC 15.2.0
- Сборки: `pgo_base` - `-O2 -fno-tree-vectorize`, `pgo_biased` - профиль собран на `biased`: `P=2`, 95% `case 0`, `pgo_random` - профиль собран на `random`: `P=50`, равномерно `0..7`. 
- Данные: `N = 10^6`, `seed = 42`, прогрев + медиана 7 запусков. 

## Изменения в ассемблере 

- Раскладка: в `pgo_base.s` весь код лежит в обычной `.text`, а в `pgo_biased.s` и `pgo_random.s` функции разбиты на горячую и холодную секции.
```asm
    .section .text.hot,"ax",@progbits
filter_sum:
    ...
    .section .text.unlikely
filter_sum.cold:
.L45:
    xorl    %eax, %eax
    ret

    .section .text.unlikely
dispatch.cold:
.L66:
    movl    $1, %ecx
    jmp     .L52
```

- `filter_sum`: в `pgo_base.s` цикл скалярный с одиночным `cmovl %rax, %rdx` на критическом пути. В `pgo_biased.s` и `pgo_random.s` флаг `-fprofile-use`  повторно включил векторизацию цикла. В скалярном хвосте профиль также изменил раскладку ветки: в `pgo_biased.s` редкое сложение вынесено из основного пути, а в `pgo_random.s` оставлено внутри цикла.
```asm
.L6:
    movslq  (%rdi), %rax
    movq    %rax, %rcx
    addq    %rdx, %rax
    cmpl    %esi, %ecx
    cmovl   %rax, %rdx
    addq    $4, %rdi
    cmpq    %r8, %rdi
    jne     .L6

.L39:
    movdqu  (%rax), %xmm0
    movdqa  %xmm7, %xmm1
    addq    $16, %rax
    pcmpgtd %xmm0, %xmm1
    ...
    pand    %xmm6, %xmm3
    pand    %xmm1, %xmm0
    paddq   %xmm3, %xmm2
    paddq   %xmm0, %xmm2
    cmpq    %rax, %rdx
    jne     .L39

; pgo_biased.s                    ; pgo_random.s
.L43:                             .L39:
    movslq  (%rdi,%rdx,4), %rcx       movslq  (%rdi,%rdx,4), %rcx
    cmpl    %ecx, %r8d                cmpl    %ecx, %r8d
    jg      .L42                      jle     .L40
.L44:                                 addq    %rcx, %rax
    addq    $1, %rdx              .L40:
    cmpq    %rsi, %rdx                addq    $1, %rdx
    jb      .L43                      cmpq    %rsi, %rdx
    ret                               jb      .L39
.L42:                                 ret
    addq    %rcx, %rax
    jmp     .L44
```

- `dispatch`: во всех сборках осталась таблица переходов, но в `pgo_base.s` ветка `case 0` завершалась безусловным прыжком `jmp .L20` к общему инкременту цикла. При `-fprofile-use` GCC перенёс `case 0` в начало блока после таблицы и продублировал шаг цикла прямо внутрь ветки, убрав лишний переход.
```asm
; pgo_base.s 
.L19:
    leal    1(%rdx,%rdx,2), %edx
    jmp     .L20

; pgo_biased.s 
.L62:
    addq    $1, %rax
    leal    1(%rcx,%rcx,2), %ecx
    cmpq    %rax, %rdi
    jne     .L63
.L52:
    movl    %ecx, %eax
    ret
```
## Результаты 

| Сборка | `biased`: `filter_sum` | `biased`: `dispatch` | `random`: `filter_sum` | `random`: `dispatch` |
| :--- | ---: | ---: | ---: | ---: |
| `pgo_base` | 0.4005 | 1.0167 | 0.4097 | 6.1022 |
| `pgo_biased` | 0.1834 | 0.8500 | 0.2051 | 5.5098 |
| `pgo_random` | 0.1905 | 0.8501 | 0.1977 | 5.4919 |

