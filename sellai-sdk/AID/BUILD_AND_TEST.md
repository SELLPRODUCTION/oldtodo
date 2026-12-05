# sellai-sdk — Збірка і тести

## Windows (gcc MinGW-W64 / clang)
```bash
bash compile/build.sh              # lib + host + tests
bash compile/build.sh CC=clang     # альтернативний компілятор
./out/sdk-tests.exe                # юніт-тести
./out/sellai-host.exe <repo> "<питання>"
```
Лінкується `-lws2_32` (winsock). Драйвер Linux НЕ компілюється на Windows.

## Linux
```bash
bash compile/build.sh
./out/sdk-tests
./out/sellai-host <repo> "<питання>"
```
Posix-сокети; драйвер Windows НЕ компілюється.

## Що робить build.sh
1. `cd` у корінь SDK (портативно, з будь-якого cwd).
2. Створює `out/obj/<tree>` дзеркально до `src/`.
3. `find` збирає список `.c` (без tests і без чужої ОС), передає у make як `SRC`/`TESTSRC`.
4. `make -f compile/Makefile lib host test`.

## Makefile цілі
- `lib` → `out/libsellai.a`
- `host` → `out/sellai-host[.exe]`
- `test` → `out/sdk-tests[.exe]`
- `clean` → `rm -rf out`

Прапорці: `-std=c11 -Wall -Wextra -Werror -Isrc -O2`.

## Інтеграція у свій проєкт
Додай **корінь SDK** (для `sellai.h`) і `src/` (для внутрішніх include) у include-path, лінкуй `out/libsellai.a`:
```bash
gcc -I<sdk> -I<sdk>/src main.c <sdk>/out/libsellai.a -lws2_32 -o app   # Windows
gcc -I<sdk> -I<sdk>/src main.c <sdk>/out/libsellai.a -o app           # Linux
```
Або скомпілюй потрібні `.c` своїм CMake/Make. Парасольковий заголовок: `#include "sellai.h"`.

## Санітайзери (Linux, опційно)
```bash
bash compile/build.sh CFLAGS="-std=c11 -Wall -Wextra -Werror -Isrc -g -fsanitize=address,undefined"
```