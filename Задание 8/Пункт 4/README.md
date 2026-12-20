# MSan, LSan и TSan

## Команды 

```bash
clang -O1 -g -fsanitize=memory -fsanitize-memory-track-origins uninit.c -o uninit_msan
./uninit_msan 1

gcc -O1 -g -fsanitize=address uninit.c -o uninit_asan
./uninit_asan 1

gcc -O1 -g -fsanitize=address leak.c -o leak_asan
ASAN_OPTIONS=detect_leaks=1 ./leak_asan

clang++ -O1 -g -fsanitize=thread -pthread race.cpp -o race_tsan
./race_tsan
```

## Вывод

### 1. MSan 
```text
WARNING: MemorySanitizer: use-of-uninitialized-value
    #0 in main .../04-msan-lsan-tsan/uninit.c:12:9
  Uninitialized value was created by an allocation of 'a' in the stack frame
    #0 in main .../04-msan-lsan-tsan/uninit.c:10:5
SUMMARY: MemorySanitizer: use-of-uninitialized-value .../04-msan-lsan-tsan/uninit.c:12:9 in main
```
Запуск под ASan (`./uninit_asan 1`): `NO ERROR (exit 0)`.

### 2. LSan 
```text
ERROR: LeakSanitizer: detected memory leaks
Direct leak of 10 byte(s) in 1 object(s) allocated from:
    #0 in malloc
    #1 in make_leak .../04-msan-lsan-tsan/leak.c:6
SUMMARY: AddressSanitizer: 10 byte(s) leaked in 1 allocation(s).
```

### 3. TSan 
```text
WARNING: ThreadSanitizer: data race (pid=3197)
  Write of size 1 at 0x5555569ec758 by thread T2:
    #0 in main::$_1::operator()() .../04-msan-lsan-tsan/race.cpp:15:15
  Previous read of size 1 at 0x5555569ec758 by thread T1:
    #0 in main::$_0::operator()() .../04-msan-lsan-tsan/race.cpp:9:17
  Location is global 'ready' of size 1 at 0x5555569ec758
```

## Ответы на вопросы

* Почему ASan не ловит чтение неинициализированной памяти?
  ASan хранит в теневой памяти только статус адресуемости каждого участка, но не отслеживает, была ли выполнена запись в конкретный байт. Элемент `a[1]` лежит внутри законного фрейма массива `a[2]`, поэтому с точки зрения ASan обращение к нему корректно.
* Что именно сообщает MSan?
  MSan отслеживает состояние инициализации на уровне каждого бита и при условном ветвлении по неинициализированному `a[1]` выдаёт `use-of-uninitialized-value` с точной строкой использования, а с флагом `-fsanitize-memory-track-origins` дополнительно указывает место создания неинициализированного буфера.
* Чем LSan отличается от Valgrind `--leak-check=full`?
  LSan работает нативно внутри процесса, практически не замедляет выполнение во время работы программы и сканирует память один раз при завершении процесса, находя недостижимые блоки. Valgrind `--leak-check=full` не требует пересборки, запускает бинарник под динамическим транслятором и делит утечки на 4 подробные категории.
* Какую гонку показывает TSan и почему `volatile` не делает доступ атомарным?
  TSan фиксирует гонку данных на глобальной переменной `ready`: поток `T2` пишет в неё, пока поток `T1` одновременно читает её в цикле без синхронизации. Квалификатор `volatile` лишь запрещает компилятору кэшировать переменную в регистре и удалять/объединять обращения к памяти, но не гарантирует атомарность операций и не вставляет барьеры памяти для синхронизации кэшей между ядрами для межпоточного взаимодействия.
