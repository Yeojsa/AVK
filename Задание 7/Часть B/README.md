# Часть B

## Сборка
- CPU: Intel Core i9-13900HX (`taskset -c 0`, WSL2)
- Компилятор: GCC 15.2.0
- Флаги: `funcs_if.c` - `-O2 -fno-tree-vectorize -fno-if-conversion -fno-if-conversion2`; `funcs_other.c` - `-O2 -fno-tree-vectorize`
- Данные: `N = 10^6` элементов `int32_t`, `seed = 42`, прогрев + медиана 7 запусков.

## Ассемблер 

- Обычный `-O2`: GCC сам заменил `if` на `cmov` в `relu_if`  и `max_if`, но оставил ветку `jg` в `absdiff_if`.
```asm
; absdiff_if 
.L5:
    movl    (%r8,%rax,4), %ecx
    movl    (%r9,%rax,4), %edx
    cmpl    %edx, %ecx
    jg      .L9

; relu_if 
.L13:
    movslq  (%rdi), %rax
    movq    %rax, %rcx
    addq    %rdx, %rax
    testl   %ecx, %ecx
    cmovns  %rax, %rdx

; max_if 
.L20:
    movslq  (%r10,%rdx,4), %rcx
    movslq  (%r11,%rdx,4), %r8
    movq    %rcx, %rdi
    addq    %rax, %rcx
    addq    %r8, %rax
    cmpl    %r8d, %edi
    cmovg   %rcx, %rax
```

- С `-fno-if-conversion*`: во всех трёх `*_if` остались условные переходы (`jg`, `js`).
```asm
; absdiff_if: cmpl %edx, %ecx  ->  jg .L9
; max_if:     cmpl %edx, %ecx  ->  jg .L23

; relu_if
.L13:
    movslq  (%rdi), %rax
    testl   %eax, %eax
    js      .L12
    addq    %rax, %rdx
.L12:
```

- Тернарный оператор: во всех трёх функциях компилятор сгенерировал `cmov`.
```asm
; absdiff_ternary
    subl    %ecx, %r8d
    subl    %esi, %eax
    cmpl    %ecx, %esi
    cmovg   %r8d, %eax

; relu_ternary
    xorl    %ecx, %ecx
    testl   %eax, %eax
    cmovs   %rcx, %rax

; max_ternary
    cmpl    %ecx, %eax
    cmovl   %rcx, %rax
```

- Маска: без ветвлений, через арифметический сдвиг `sarl $31` и битовые операции.
```asm
; absdiff_mask
    sarl    $31, %ecx
    xorl    %ecx, %eax
    subl    %ecx, %eax

; relu_mask
    sarl    $31, %eax
    notl    %eax
    andl    %edx, %eax

; max_mask
    sarl    $31, %ecx
    andl    %esi, %ecx
    subl    %ecx, %eax
```

- Короткое замыкание: `add_branchy` и `add_goto` содержат по две ветки, а `add_branchless` оставляет только проверку `p != NULL`.
```asm
add_branchy:
    testq   %rdi, %rdi
    je      .L34
    testl   %esi, %esi
    jle     .L34
    addl    %esi, (%rdi)
.L34:
    ret

add_branchless:
    testq   %rdi, %rdi
    je      .L44
    movl    %esi, %eax
    sarl    $31, %eax
    notl    %eax
    andl    %esi, %eax
    addl    %eax, (%rdi)
.L44:
    ret
```
## Результаты 

| Функция | Набор | `if` | `ternary` | `mask` |
| :--- | :--- | ---: |----------:| ---: |
| `absdiff` | `random` | 2.793 |     0.403 | 0.353 |
| `absdiff` | `const` | 0.318 |     0.451 | 0.403 |
| `absdiff` | `alt` | 0.323 |     0.439 | 0.353 |
| `relu` | `random` | 2.970 |     0.264 | 0.318 |
| `relu` | `const` | 0.208 |     0.237 | 0.344 |
| `relu` | `alt` | 0.189 |     0.257 | 0.311 |
| `max` | `random` | 2.814 |     0.286 | 0.439 |
| `max` | `const` | 0.276 |     0.323 | 0.395 |
| `max` | `alt` | 0.192 |     0.247 | 0.386 |

![Сравнение реализаций](branches.png)

## Короткое замыкание
- `add_branchy` и `add_goto` дают по две ветки, `je` для `p == NULL` и `jle` для `a <= 0`.
- `add_branchless` убирает проверку `a > 0` через маску, но ветка `je` для `p == NULL` остаётся.
## Вопросы

Почему проверку `p != NULL` нельзя убрать? 
 - Разыменование `NULL` вызывает `SIGSEGV`, а вычислять `*p` до проверки небезопасно.

Почему запись `0` - это всё равно запись?
 - `*p += 0` модифицирует кэш-линию, создаёт лишний трафик записи/инвалидации в многопоточности, гонку данных и падает на read-only памяти.
