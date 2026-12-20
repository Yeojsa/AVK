# UB без санитайзеров

## Команды

```bash
gcc -std=c17 -O0 caseN.c -o cN_O0 && ./cN_O0
gcc -std=c17 -O2 caseN.c -o cN_O2 && ./cN_O2

g++ -std=c++20 -O1 -g -fsanitize=undefined -fno-sanitize-recover=all -x c++ case2.c -o c2_cpp20 && ./c2_cpp20

gcc -std=c17 -O1 -g -fsanitize=undefined -fno-sanitize-recover=all caseN.c -o cN_ub_O1
UBSAN_OPTIONS=print_stacktrace=1 ./cN_ub_O1
gcc -std=c17 -O2 -g -fsanitize=undefined -fno-sanitize-recover=all caseN.c -o cN_ub_O2
UBSAN_OPTIONS=print_stacktrace=1 ./cN_ub_O2
```

## Таблица результатов

| # | Вид UB | `-O0` | `-O2` | UBSan `-O1`         | UBSan `-O2`           | Свёрнуто в константу / удалено на `-O2`                   |
| :-: | :--- | :--- | :--- |:--------------------|:----------------------|:----------------------------------------------------------|
| 1 | Переполнение `signed int` | `1` | `1` | Пропущено           | Пропущено             | Свёрнуто в константу `1`                                  |
| 2 | Сдвиг отрицательного влево | `-256` | `-256` | Поймано             | Поймано               | Не свёрнуто                                               |
| 3 | Сдвиг на ширину типа  | `0` | `0` | Поймано             | Поймано               | Свёрнуто в константу `0`                                  |
| 4 | Разыменование `NULL`, затем `p == NULL` | `SIGSEGV` | `SIGSEGV` | Поймано             | Поймано               | Удалена проверка `if (p == NULL)`                         |
| 5 | Выход за массив в цикле  | `0` | `1` | Поймано             | Поймано | Удалён весь цикл, свёрнуто в `1`                          |
| 6 | Нарушение strict aliasing  | `10` | `5` | Пропущено           | Пропущено        | Удалено повторное чтение `*x`, возвращается константа `5` |
| 7 | Чтение неинициализированной `int x` | `0` | `0` | Пропущено     | Пропущено      | Чтение стека удалено, свёрнуто в `0`    |

## Выводы UBSan

* case2 : `runtime error: left shift of negative value -1`
* case3 : `runtime error: shift exponent 64 is too large for 64-bit type 'long unsigned int'`
* case4: `runtime error: load of null pointer of type 'int'`
* case5 : `runtime error: index 10 out of bounds for type 'int [10]'`

## Ассемблер

```asm
<f>:                          ; case1
    mov    $0x1, %eax
    ret

<h>:                          ; case3
    xor    %eax, %eax
    ret

<deref_check>:                ; case4
    mov    (%rdi), %eax
    ret

<contains>:                   ; case5
    mov    $0x1, %eax
    ret

<foo>:                        ; case6
    mov    $0xa, %eax
    movl   $0x5, (%rdi)
    mov    %ax, (%rsi)
    mov    $0x5, %eax
    ret

<read_uninit>:                ; case7
    xor    %eax, %eax
    ret
```

## Вывод

1. `x + 1 > x` с `INT_MAX`: переполнение `signed int` - UB, поэтому GCC сворачивает выражение в константу `1` ещё на ранней стадии.
2. `-1 << 8`: в C17 сдвиг отрицательного числа влево - UB. В C++20 представление целых закреплено как дополнительный код и сдвиг отрицательных чисел влево определён, поэтому сборка `g++ -std=c++20 -fsanitize=undefined` отработала без ошибок и вернула `-256`.
3. `1UL << 64`: сдвиг на число бит $\ge$ ширины типа - UB; компилятор выдал предупреждение и на `-O2` свернул функцию в `0`, но на x86-64 аппаратная инструкция `shl` берёт сдвиг по модулю 64. UBSan поймал ошибку на строке 6.
4. `*p` до проверки `p == NULL`: так как разыменование `NULL` - UB, после `*p` компилятор считает, что `p != NULL`, и на `-O2` полностью удаляет ветку `if (p == NULL)`. UBSan поймал разыменование на строке 5 до падения с `SIGSEGV`.
5. `contains(42)` с `i <= 10`: при `i == 10` происходит выход за границы `elements[10]`. На `-O2` GCC показывает, что программа не может дойти до `i == 10`, элемент обязан найтись раньше, удаляет весь цикл и возвращает `1` даже для `42`. UBSan поймал выход за границы на строке 8.
6. Strict aliasing: по правилам C указатели на `int` и `short` не могут указывать на один объект. На `-O2` включается `-fstrict-aliasing`, поэтому `foo` не перечитывает `*x` из памяти после `*y = 10` и возвращает константу `5`. UBSan не проверяет strict aliasing.
7. Неинициализированная переменная `int x`: чтение даёт неопределённое значение. UBSan не отслеживает инициализацию памяти.
