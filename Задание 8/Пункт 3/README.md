# ASan

## Команды 

```bash
gcc -O0 -g -fno-omit-frame-pointer -fsanitize=address heap.c -o heap_O0_asan && ./heap_O0_asan
gcc -O1 -g -fno-omit-frame-pointer -fsanitize=address heap.c -o heap_O1_asan && ./heap_O1_asan
gcc -O1 -g -fno-omit-frame-pointer -fsanitize=address stack.c -o stack_asan && ./stack_asan
gcc -O1 -g -fno-omit-frame-pointer -fsanitize=address global.c -o global_asan && ./global_asan
gcc -O1 -g -fno-omit-frame-pointer -fsanitize=address uaf.c -o uaf_asan && ./uaf_asan

clang -O0 -g -fsanitize=address -fsanitize-address-use-after-return=always uar.c -o uar_asan
ASAN_OPTIONS=detect_stack_use_after_return=1 ./uar_asan
```

## Вывод ASan

### 1. `heap-buffer-overflow` 
```text
ERROR: AddressSanitizer: heap-buffer-overflow on address 0x7122c33e0028
WRITE of size 1 at 0x7122c33e0028 thread T0
0x7122c33e0028 is located 8 bytes after 16-byte region [0x7122c33e0010,0x7122c33e0020)
SUMMARY: AddressSanitizer: heap-buffer-overflow .../03-asan/heap.c:5 in main
```

Проверка на `-O1`: программа завершилась с кодом `0` без единой ошибки. При `-O1` оптимизатор GCC видит, что выделенный через `malloc(16)` буфер нигде не читается, а затем сразу освобождается через `free(p)`, поэтому полностью удаляет запись `p[24] = 1` как мёртвый код до того, как сработает инструментация ASan.

### 2. `stack-buffer-overflow` 
```text
ERROR: AddressSanitizer: stack-buffer-overflow on address 0x7b6f7c7f01c4
READ of size 4 at 0x7b6f7c7f01c4 thread T0
    [48, 448) 'local' (line 3) <== Memory access at offset 452 overflows this variable
SUMMARY: AddressSanitizer: stack-buffer-overflow .../03-asan/stack.c:5 in main
```

### 3. `global-buffer-overflow` 
```text
ERROR: AddressSanitizer: global-buffer-overflow on address 0x5eab804b2234
READ of size 4 at 0x5eab804b2234 thread T0
0x5eab804b2234 is located 4 bytes after global variable 'a' defined in 'global.c:1:5' (0x5eab804b20a0) of size 400
SUMMARY: AddressSanitizer: global-buffer-overflow .../03-asan/global.c:5 in main
```

### 4. `heap-use-after-free`
```text
ERROR: AddressSanitizer: heap-use-after-free on address 0x72d1199e0010
READ of size 4 at 0x72d1199e0010 thread T0
0x72d1199e0010 is located 0 bytes inside of 16-byte region [0x72d1199e0010,0x72d1199e0020)
SUMMARY: AddressSanitizer: heap-use-after-free .../03-asan/uaf.c:8 in main
```

### 5. `stack-use-after-return` 
```text
ERROR: AddressSanitizer: stack-use-after-return on address 0x77f6e1100020
READ of size 4 at 0x77f6e1100020 thread T0
Address 0x77f6e1100020 is located in stack of thread T0 at offset 32 in frame
SUMMARY: AddressSanitizer: stack-use-after-return .../03-asan/uar.c:11:20 in main
```

## Выводы

* ASan успешно обнаруживает все пять классов пространственных и временных ошибок памяти за счёт красных зон, карантина освобождённой памяти и фиктивных стековых фреймов.
* Уровень оптимизации влияет на обнаружение: `-O1` способен удалить ошибочную операцию как мёртвый код или встроить функцию, скрыв баг от санитайзера.
