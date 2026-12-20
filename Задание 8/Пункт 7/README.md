# Контракты

## Команды

```bash
g++ -std=c++23 -O2 assume.cpp -o assume && ./assume
objdump -d -C --disassemble="half_plain(int)" assume
objdump -d -C --disassemble="half_assume(int)" assume

gcc -O1 -g -fsanitize=alignment -fno-sanitize-recover=all aligned.c -o aligned_gcc
UBSAN_OPTIONS=print_stacktrace=1 ./aligned_gcc

clang -O1 -g -fsanitize=alignment -fno-sanitize-recover=all aligned.c -o aligned_clang
UBSAN_OPTIONS=print_stacktrace=1 ./aligned_clang

gcc -O2 unreachable.c -o unreachable && ./unreachable
objdump -d --disassemble=map_safe unreachable
objdump -d --disassemble=map_unreach unreachable
```

## 1. `[[assume(x >= 0)]]` 

### Вывод программы
```text
half_plain(-1)  = 0
half_assume(-1) = -1
```

### Сравнение ассемблера 
```asm
<half_plain(int)>:
    mov    %edi, %eax
    shr    $0x1f, %eax    
    add    %edi, %eax
    sar    $1, %eax
    ret

<half_assume(int)>:
    mov    %edi, %eax
    sar    $1, %eax      
    ret
```

* Что пообещали: аргумент `x` всегда неотрицателен.
* Почему нарушение - UB: компилятор имеет право полагаться на истинность предположения без проверок. Для `x >= 0` деление на 2 эквивалентно сдвигу `sar $1`, но для `-1` арифметический сдвиг даёт `-1` вместо математически верного `0`. Результат при ложном контракте не гарантирован.

---

## 2. `__builtin_assume_aligned(p, 32)` 

### Вывод 
* GCC - после выноса чтения в отдельную `noinline` функцию `load_ints`:
  ```text
  aligned.c:6:13: runtime error: load of misaligned address 0x7ffe7f0d38c1 for type 'const int', which requires 4 byte alignment
      #0 in load_ints .../07-contracts/aligned.c:6
      #1 in read_aligned .../07-contracts/aligned.c:12
  ```
* Clang - проверяет сам контракт `assume_aligned`:
  ```text
  aligned.c:11:58: runtime error: assumption of 32 byte alignment for pointer of type 'const void *' failed
  0x7ffcc384c4a1: note: address is 1 aligned, misalignment offset is 1 bytes
  ```

* Что пообещали: указатель `p` выровнен по границе 32 байт.
* Почему нарушение - UB: компилятор вправе сгенерировать инструкции, требующие строгого выравнивания. На невыровненном адресе `buf + 1` такие инструкции вызовут аппаратное исключение, а UBSan фиксирует нарушение контракта и выравнивания типа `int`.

---

## 3. `__builtin_unreachable()` в `switch`

### Вывод программы
```text
map_safe(10)    = -1
map_unreach(10) = -4100
```

### Ассемблер
```asm
<map_safe>:
    cmp    $0x4, %edi               
    ja     11d0 <map_safe+0x20>     
    mov    %edi, %edi
    lea    0xe6e(%rip), %rax       
    mov    (%rax,%rdi,4), %eax
    ret

<map_unreach>:                      
    mov    %edi, %edi
    lea    0xe43(%rip), %rax        
    mov    (%rax,%rdi,4), %eax      
    ret
```

* Что пообещали: ветка `default` недостижима, то есть `x` всегда находится в диапазоне `0..4`.
* Почему нарушение - UB: компилятор удалил проверку `cmp $0x4, %edi; ja ...` и код возврата `-1`. При вызове `map_unreach(10)` функция безусловно прочитала 4 байта за пределами таблицы констант `CSWTCH.4`.

---

## Отличие контрактов от `assert`

`assert`  проверка во время выполнения, если условие нарушено, программа гарантированно прерывается с диагностическим сообщением. Контракты не добавляют проверок они передают оптимизатору аксиому, позволяя удалять ветки, проверки и коррекции. При нарушении контракта возникает UB, которое приводит к тихому искажению результатов или аварийному падению.
