# Valgrind

## Команды 

```bash
gcc -O0 -g ../03-asan/heap.c -o heap
gcc -O0 -g ../03-asan/uaf.c -o uaf
gcc -O0 -g ../04-msan-lsan-tsan/leak.c -o leak
gcc -O0 -g ../04-msan-lsan-tsan/uninit.c -o uninit
g++ -O1 -g -pthread ../04-msan-lsan-tsan/race.cpp -o race
gcc -O1 -g ../03-asan/stack.c -o stack
gcc -O1 -g ../03-asan/global.c -o global

valgrind --leak-check=full ./heap
valgrind --leak-check=full ./uaf
valgrind --leak-check=full ./leak
valgrind ./uninit 1
valgrind --tool=helgrind ./race
valgrind ./stack
valgrind ./global
valgrind ../03-asan/heap_O0_asan
```

## Вывод Valgrind

| Тест | Инструмент | Ключевой вывод | Поймано? |
| :--- | :--- | :--- | :---: |
| `heap` | Memcheck | `Invalid write of size 1 ... 8 bytes after a block of size 16 alloc'd` | Да |
| `uaf` | Memcheck | `Invalid read of size 4 ... 0 bytes inside a block of size 16 free'd` | Да |
| `leak` | Memcheck | `definitely lost: 10 bytes in 1 blocks` | Да |
| `uninit 1` | Memcheck | `Conditional jump or move depends on uninitialised value(s)` | Да |
| `race` | Helgrind | `Possible data race during write/read of size 1` (4 ошибки) | Да |
| `stack` | Memcheck | `Syscall param exit_group(status) contains uninitialised byte(s)` | Нет |
| `global` | Memcheck | `ERROR SUMMARY: 0 errors from 0 contexts` | Нет |

## С динамической библиотекой

```bash
gcc -shared -fPIC -O0 -g lib.c -o libfoo.so
gcc -O0 -g -fsanitize=address main.c -L. -lfoo -Wl,-rpath,$PWD -o main_asan_only
./main_asan_only

gcc -shared -fPIC -O0 -g -fsanitize=address lib.c -o libfoo.so
gcc -O0 -g -fsanitize=address main.c -L. -lfoo -Wl,-rpath,$PWD -o main_both_asan
./main_both_asan

gcc -shared -fPIC -O0 -g lib.c -o libfoo.so
gcc -O0 -g main.c -L. -lfoo -Wl,-rpath,$PWD -o main_plain
valgrind ./main_plain
```

## Замеры

* Железо: 13th Gen Intel Core i9-13900HX 
* Компилятор и задача: GCC 15.2.0, `-O2`, суммирование массива `int32_t` из `10^8` элементов, медиана из 5 прогонов.

| Режим запуска | Флаги | Медиана, мс | Замедление |
| :--- | :--- | :---: | :---: |
| Обычная сборка | `-O2` | 30.95 | 1.00× |
| ASan | `-O2 -fsanitize=address` | 56.05 | 1.81× |
| UBSan | `-O2 -fsanitize=undefined` | 86.01 | 2.78× |
| Valgrind (Memcheck) | `-O2` (под `valgrind`) | 322.22 | 10.41× |

## Ответы на вопросы

1. Какие ошибки Valgrind Memcheck поймал, а ASan - нет, и наоборот?
   Valgrind Memcheck поймал чтение неинициализированной памяти, которое ASan не видит. Но ASan точно поймал выходы за границы стекового и глобального массивов, которые Valgrind пропустил.
2. Почему Valgrind не видит выход за границы стековой и глобальной переменной?
   Valgrind работает с готовым бинарником и перехватывает только системные вызовы и аллокаторы кучи. Он не знает границ отдельных локальных переменных внутри единого фрейма стека и глобальных переменных внутри секций `.data`/`.bss`. Чтобы их проверять, компилятор должен на этапе сборки расставить между переменными красные зоны, что и делает ASan.
3. Что происходит при запуске Valgrind на программе с ASan?
   Запуск аварийно завершается на старте с сообщением `ASan runtime does not come first in initial library list`. Valgrind подгружает свою библиотеку перехвата первой, что конфликтует с требованием ASan загружать `libasan` раньше остальных библиотек.
4. Почему ошибка в библиотеке без ASan осталась незамеченной?
   `malloc(16)` перехватывается рантаймом ASan и окружается redzones, сами инструкции чтения/записи внутри `libfoo.so`, собранной без `-fsanitize=address`, не инструментированы проверками теневой памяти. После пересборки `libfoo.so` с ASan ошибка сразу обнаружилась. Valgrind поймал её без пересборки библиотеки, так как инструментирует любой исполняемый машинный код динамически во время запуска.

## Сравнение инструментов

| Инструмент | Что поймал | Что пропустил | Замедление |
| :--- | :--- | :--- | :---: |
| ASan  | Heap/stack/global OOB, UAF, UAR, утечки | Uninit, data race, неинструментированные `.so` | 1.81× |
| UBSan | Сдвиги, `NULL`, OOB массива с известным размером | Strict aliasing, uninit, OOB кучи, утечки | 2.78× |
| MSan | Чтение неинициализированной памяти | OOB, UAF, утечки, data race | — |
| TSan | Гонки данных | Ошибки памяти, утечки | — |
| Valgrind  | Heap OOB, UAF, утечки, uninit, `.so` без пересборки, data race | Stack OOB, global OOB | 10.41× |
