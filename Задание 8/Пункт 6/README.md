# 6. Алиасинг

## Команды

```bash
gcc -O2 alias.c -o alias
gcc -O2 -fno-strict-aliasing alias.c -o alias_no_sa
gcc -O2 -fopt-info-vec-all alias.c -c
gcc -O3 -fopt-info-vec-all alias.c -c
gcc -O3 alias.c -o alias_O3

gcc -O2 alias_restrict.c -o alias_restrict
gcc -O2 -fno-strict-aliasing alias_restrict.c -o alias_restrict_no_sa
gcc -O2 -fopt-info-vec-all alias_restrict.c -c

gcc -O2 overlap.c -o overlap_O2
gcc -O2 -DUSE_RESTRICT overlap.c -o overlap_restrict_O2
gcc -O3 overlap.c -o overlap_O3
gcc -O3 -DUSE_RESTRICT overlap.c -o overlap_restrict_O3
```

## Вывод

* `alias.c` на `-O2`:
  ```text
  alias.c:6:26: missed: couldn't vectorize loop
  ```
  На `-O2` GCC отказывается векторизовать цикл из-за возможного пересечения указателей `dst`, `a` и `b` - генерируется только скалярный цикл. Флаг `-fno-strict-aliasing` здесь ничего не меняет, так как все три указателя имеют одинаковый тип `int *` и могут алиаситься даже при включённом strict aliasing.
* `alias.c` на `-O3`:
  ```text
  alias.c:6:26: optimized: loop vectorized using 16 byte vectors
  alias.c:6:26: optimized:  loop versioned for vectorization because of possible aliasing
  ```
* `alias_restrict.c` на `-O2`:
  ```text
  alias_restrict.c:6:26: optimized: loop vectorized using 16 byte vectors
  ```

## Ассемблер

### `alias.c` на `-O3`: runtime-проверка алиасинга 
```asm
    127d: lea    -0x4(%rdi),%rax
    1281: mov    %rax,%rcx
    1284: sub    %rsi,%rcx
    1287: cmp    $0x8,%rcx
    128b: jbe    1320 <add_arrays+0xc0>   
    1291: sub    %r8,%rax
    1294: cmp    $0x8,%rax
    1298: jbe    1320 <add_arrays+0xc0>   
    ...
    12c0: movdqu (%rsi,%rax,1),%xmm0     
    12c5: movdqu (%r8,%rax,1),%xmm2
    12cb: paddd  %xmm2,%xmm0
```

### `alias_restrict.c` на `-O2`: сразу векторный цикл без проверок
```asm
    1280: movdqu (%rsi,%rax,1),%xmm0
    1285: movdqu (%rdx,%rax,1),%xmm1
    128a: paddd  %xmm1,%xmm0
    128e: movups %xmm0,(%rdi,%rax,1)
```

## Пересекающиеся буферы 

Вызов `scale_copy(a + 1, a, 15)` при `a[0] = 1`, остальные элементы `0`:

| Вариант | Вывод массива `a[0..15]` |
| :--- | :--- |
| `-O2` без `restrict` | `1 2 4 8 16 32 64 128 256 512 1024 2048 4096 8192 16384 32768` |
| `-O2` с `restrict` | `1 2 0 0 0 0 0 0 0 0 0 0 0 0 0 0` |
| `-O3` без `restrict` | `1 2 4 8 16 32 64 128 256 512 1024 2048 4096 8192 16384 32768` |
| `-O3` с `restrict` | `1 2 0 0 0 0 0 0 0 0 0 0 0 0 0 0` |

## Вопросы

* Чего боится компилятор: без `restrict` указатели одного типа могут указывать на перекрывающиеся области памяти. В таком случае запись `dst[i]` меняет `a[i + 1]`, который нужен на следующей итерации, и одновременное чтение 4 элементов в `xmm0` нарушает семантику цикла. Поэтому на `-O2` GCC не векторизует цикл вообще, а на `-O3` вынужден вставлять runtime-проверку адресов и хранить две копии цикла.
* Что меняет `restrict`: берёт на себя контракт, что области памяти не пересекаются. Компилятор убирает проверки алиасинга и сразу векторизует цикл уже на `-O2`.
* Почему с `restrict` получился неверный результат: передача `a + 1` и `a` нарушает контракт `restrict`, что вызывает неопределённое поведение. Векторизованная функция читает сразу 4 элемента, умножает их на 2 и записывает со сдвигом на 1, теряя последовательную зависимость. 
