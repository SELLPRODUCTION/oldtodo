# SELL AI C SDK (sellai-sdk) Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Портативна папка `megatodo/sellai-sdk/` — AI-бібліотека чистим C11 у стилі SELLDEV (питання → пошук по коду → Ollama → відповідь із перевіреними джерелами) + демо-хост + доки AID/.

**Architecture:** Шари SELLDEV: constants → core (filebase, indexer, ai_core) → platform (драйвери network per-OS + спільні net/json, net/http) → app (дескриптори) → architecture (реєстр Function[]) → tests (TEST() constructor). Кожна функція = окрема папка .c/.h. Нуль зовнішніх залежностей.

**Tech Stack:** C11, gcc 16.1 MinGW-W64 / clang 12, winsock2 (Windows) / posix sockets (Linux), stdio, dirent; Makefile + build.sh.

**Spec:** `megatodo/docs/superpowers/specs/2026-12-05-sellai-c-sdk-design.md`

## Global Constraints

- Чистий C11; жодних зовнішніх бібліотек; Windows link `-lws2_32`.
- Конвенції SELLDEV: `.h` починається з `#pragma once`; блоки `// Libraries` та `// Scripts`; кожен include у групі; коментарі EN+UA; кожна функція = папка з `.c/.h`.
- Прапорці збірки: `-std=c11 -Wall -Wextra -Werror -Isrc`.
- Ліміти: `FB_MAX_RECORDS=1024`, `FB_HASH_SIZE=256`, `FB_HASH_SEED=5381`, `SDK_MAX_FILES=512`, `SDK_MAX_SYMS=4096`.
- Gate і валідатор — детермінований код, не промпт; жодних тихих fallback; скрізь `SellStatus`.
- Великі структури (Filebase, Indexer, AiCore) виділяти у купі викликом malloc.
- Коміти: лише після прямої команди користувача (кроки «Commit» у плані = запропоновані, не автоматичні).

## File Structure

- `src/constants/{types.h,sdk_constants.h,filebase_constants.h}` — типи, статуси, ліміти.
- `src/core/filebase/state/{file_record.h,filebase.h}` + `functions/{core/{fb_init,fb_is_ready,fb_reset},hash/fb_hash,registry/{fb_register,fb_unregister,fb_exists,fb_find_index},io/{fb_read,fb_write,fb_delete}}`.
- `src/core/indexer/state/indexer.h` + `functions/{idx_init,idx_scan,idx_find,idx_reset}`.
- `src/core/ai_core/state/ai_core.h` + `functions/{ai_init,ai_ask,ai_reset}`.
- `src/platform/{platform.h,platforms.h,platforms.c}` + `drivers/driver.h` + `drivers/{windows,linux}/{drivers.h,network/network.h,network/functions/net_http_post/net_http_post.c/.h}`.
- `src/platform/net/json/{json.h,functions/{json_parse,json_free,json_access,json_escape}}` + `net/http/{http.h,functions/{http_parse_url,http_dechunk}}`.
- `src/app/{app.h,program.h,enviroment.h}` + `core/{app/{app_init,app_start,app_pause,app_stop},program/program_init,enviroment/enviroment_init}`.
- `src/architecture/{function.h,architecture.h}` + `structure/{core/filebase,core/indexer,core/ai_core,platform/net}/functions.c/.h`.
- `src/tests/framework/{test.h,test.c,assert.h}` + `tests/core/{filebase/test_filebase.c,indexer/test_indexer.c,ai_core/test_gate.c}` + `tests/platform/test_json.c` + `runner.c`.
- `compile/{Makefile,build.sh,project.conf}`, `main.c`, `sellai.h`, `AID/*.md`.

---

### Task 1: constants + filebase

**Files:** Create `src/constants/*`, `src/core/filebase/**`, `src/tests/framework/*`, `src/tests/tests/core/filebase/test_filebase.c`, `src/tests/runner.c`.
**Interfaces:** Produces `SellStatus`, `SellID`, `Filebase`, `fb_init/fb_is_ready/fb_reset/fb_hash/fb_register/fb_unregister/fb_exists/fb_find_index/fb_read/fb_write/fb_delete`, `register_test/run_tests/TEST/ASSERT_*`.

- [ ] **Step 1: failing test** — файл `test_filebase.c` (код нижче) + framework; збірка тестів падає (немає fb_*).
- [ ] **Step 2: run** — `bash compile/build.sh test` → FAIL (undefined reference fb_*).
- [ ] **Step 3: implement** — усі файли filebase + constants (код нижче).
- [ ] **Step 4: run** — `bash compile/build.sh test` → PASS 6 тестів.
- [ ] **Step 5: Commit (за командою)** — `git add sellai-sdk && git commit -m "feat(sdk): filebase core"`

```c path=src/constants/types.h
#pragma once
// Libraries
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
// Scripts
/* SellID — universal entity id / універсальний ідентифікатор сутностей */
typedef uint32_t SellID;
/* SellStatus — result code everywhere / код результату скрізь */
typedef enum {
    SDK_OK = 0,
    SDK_ERR_INVALID = 1,
    SDK_ERR_NOMEM = 2,
    SDK_ERR_IO = 3,
    SDK_ERR_NOT_FOUND = 4,
    SDK_ERR_NET = 5,
    SDK_ERR_JSON = 6,
    SDK_ERR_READY = 7,
    SDK_ERR_FULL = 8
} SellStatus;
```

```c path=src/constants/sdk_constants.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* SDK limits / ліміти SDK */
#define SDK_MAX_FILES 512
#define SDK_MAX_SYMS 4096
#define SDK_PATH_SIZE 256
#define SDK_SYM_SIZE 64
#define SDK_TOKEN_SIZE 64
#define SDK_MAX_TOKENS 16
#define SDK_MAX_SOURCES 8
#define SDK_EXCERPT_SIZE 1200
#define SDK_PROMPT_SIZE 24000
#define SDK_BODY_SIZE 32000
#define SDK_RESP_SIZE 65536
#define SDK_ANSWER_SIZE 8192
#define SDK_URL_SIZE 128
#define SDK_MODEL_SIZE 64
```

```c path=src/constants/filebase_constants.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* Filebase contract / контракт Filebase */
#define FB_MAX_RECORDS 1024
#define FB_HASH_SIZE 256
#define FB_KEY_SIZE 64
#define FB_PATH_SIZE 256
#define FB_HASH_SEED 5381
#define FB_INDEX_INVALID (-1)
```

```c path=src/core/filebase/state/file_record.h
#pragma once
// Libraries
// Scripts
#include "constants/filebase_constants.h"
/* FileRecord — key to path binding / прив'язка ключа до шляху */
typedef struct {
    char key[FB_KEY_SIZE];
    char path[FB_PATH_SIZE];
    int used;
    int next_collision;
} FileRecord;
```

```c path=src/core/filebase/state/filebase.h
#pragma once
// Libraries
// Scripts
#include "constants/filebase_constants.h"
#include "core/filebase/state/file_record.h"
/* Filebase — registry + hash table / реєстр + хеш-таблиця. Allocate on heap / виділяти у купі */
typedef struct {
    FileRecord records[FB_MAX_RECORDS];
    int hash_table[FB_HASH_SIZE];
    char root[FB_PATH_SIZE];
    int ready;
    size_t count;
} Filebase;
```

```c path=src/core/filebase/functions/core/fb_init/fb_init.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/filebase/state/filebase.h"
/* fb_init — prepare instance / підготувати екземпляр */
SellStatus fb_init(Filebase *fb, const char *root);
```

```c path=src/core/filebase/functions/core/fb_init/fb_init.c
// fb_init — initialize registry and hash table / ініціалізація реєстру та хеш-таблиці
// Libraries
#include <string.h>
// Scripts
#include "core/filebase/functions/core/fb_init/fb_init.h"
SellStatus fb_init(Filebase *fb, const char *root) {
    if (!fb || !root) return SDK_ERR_INVALID;
    memset(fb, 0, sizeof(*fb));
    for (int i = 0; i < FB_HASH_SIZE; i++) fb->hash_table[i] = FB_INDEX_INVALID;
    for (int i = 0; i < FB_MAX_RECORDS; i++) fb->records[i].next_collision = FB_INDEX_INVALID;
    strncpy(fb->root, root, FB_PATH_SIZE - 1);
    fb->ready = 1;
    return SDK_OK;
}
```

```c path=src/core/filebase/functions/core/fb_is_ready/fb_is_ready.h
#pragma once
// Libraries
// Scripts
#include "core/filebase/state/filebase.h"
/* fb_is_ready — readiness flag / прапорець готовності */
int fb_is_ready(const Filebase *fb);
```

```c path=src/core/filebase/functions/core/fb_is_ready/fb_is_ready.c
// fb_is_ready — check readiness / перевірка готовності
// Libraries
// Scripts
#include "core/filebase/functions/core/fb_is_ready/fb_is_ready.h"
int fb_is_ready(const Filebase *fb) { return fb && fb->ready; }
```

```c path=src/core/filebase/functions/core/fb_reset/fb_reset.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/filebase/state/filebase.h"
/* fb_reset — clear records keeping root / очистити записи, лишити root */
SellStatus fb_reset(Filebase *fb);
```

```c path=src/core/filebase/functions/core/fb_reset/fb_reset.c
// fb_reset — reset state / скидання стану
// Libraries
#include <string.h>
// Scripts
#include "core/filebase/functions/core/fb_reset/fb_reset.h"
SellStatus fb_reset(Filebase *fb) {
    if (!fb) return SDK_ERR_INVALID;
    char root[FB_PATH_SIZE];
    strncpy(root, fb->root, FB_PATH_SIZE - 1);
    root[FB_PATH_SIZE - 1] = 0;
    return fb_init(fb, root);
}
```

```c path=src/core/filebase/functions/hash/fb_hash/fb_hash.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* fb_hash — djb2 hash / хеш djb2 */
uint32_t fb_hash(const char *key);
```

```c path=src/core/filebase/functions/hash/fb_hash/fb_hash.c
// fb_hash — djb2 algorithm / алгоритм djb2
// Libraries
// Scripts
#include "core/filebase/functions/hash/fb_hash/fb_hash.h"
#include "constants/filebase_constants.h"
uint32_t fb_hash(const char *key) {
    uint32_t h = FB_HASH_SEED;
    if (!key) return h;
    while (*key) { h = ((h << 5) + h) + (unsigned char)*key++; }
    return h;
}
```

```c path=src/core/filebase/functions/registry/fb_find_index/fb_find_index.h
#pragma once
// Libraries
// Scripts
#include "core/filebase/state/filebase.h"
/* fb_find_index — record index or -1 / індекс запису або -1 */
int fb_find_index(const Filebase *fb, const char *key);
```

```c path=src/core/filebase/functions/registry/fb_find_index/fb_find_index.c
// fb_find_index — walk collision chain / обхід ланцюжка колізій
// Libraries
#include <string.h>
// Scripts
#include "core/filebase/functions/registry/fb_find_index/fb_find_index.h"
#include "core/filebase/functions/hash/fb_hash/fb_hash.h"
int fb_find_index(const Filebase *fb, const char *key) {
    if (!fb || !key) return FB_INDEX_INVALID;
    int i = fb->hash_table[fb_hash(key) % FB_HASH_SIZE];
    while (i != FB_INDEX_INVALID) {
        if (fb->records[i].used && strcmp(fb->records[i].key, key) == 0) return i;
        i = fb->records[i].next_collision;
    }
    return FB_INDEX_INVALID;
}
```

```c path=src/core/filebase/functions/registry/fb_register/fb_register.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/filebase/state/filebase.h"
/* fb_register — bind key to path (update if exists) / прив'язати ключ до шляху */
SellStatus fb_register(Filebase *fb, const char *key, const char *path);
```

```c path=src/core/filebase/functions/registry/fb_register/fb_register.c
// fb_register — insert or update record / вставка або оновлення запису
// Libraries
#include <string.h>
// Scripts
#include "core/filebase/functions/registry/fb_register/fb_register.h"
#include "core/filebase/functions/registry/fb_find_index/fb_find_index.h"
#include "core/filebase/functions/hash/fb_hash/fb_hash.h"
SellStatus fb_register(Filebase *fb, const char *key, const char *path) {
    if (!fb || !fb->ready || !key || !path || !*key) return SDK_ERR_INVALID;
    if (strlen(key) >= FB_KEY_SIZE || strlen(path) >= FB_PATH_SIZE) return SDK_ERR_FULL;
    int idx = fb_find_index(fb, key);
    if (idx == FB_INDEX_INVALID) {
        if (fb->count >= FB_MAX_RECORDS) return SDK_ERR_FULL;
        for (int i = 0; i < FB_MAX_RECORDS; i++) {
            if (!fb->records[i].used) { idx = i; break; }
        }
        if (idx == FB_INDEX_INVALID) return SDK_ERR_FULL;
        unsigned slot = fb_hash(key) % FB_HASH_SIZE;
        fb->records[idx].next_collision = fb->hash_table[slot];
        fb->hash_table[slot] = idx;
        fb->records[idx].used = 1;
        strncpy(fb->records[idx].key, key, FB_KEY_SIZE - 1);
        fb->count++;
    }
    strncpy(fb->records[idx].path, path, FB_PATH_SIZE - 1);
    fb->records[idx].path[FB_PATH_SIZE - 1] = 0;
    return SDK_OK;
}
```

```c path=src/core/filebase/functions/registry/fb_unregister/fb_unregister.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/filebase/state/filebase.h"
/* fb_unregister — remove binding / зняти прив'язку */
SellStatus fb_unregister(Filebase *fb, const char *key);
```

```c path=src/core/filebase/functions/registry/fb_unregister/fb_unregister.c
// fb_unregister — unlink from chain / вилучення з ланцюжка
// Libraries
#include <string.h>
// Scripts
#include "core/filebase/functions/registry/fb_unregister/fb_unregister.h"
#include "core/filebase/functions/hash/fb_hash/fb_hash.h"
SellStatus fb_unregister(Filebase *fb, const char *key) {
    if (!fb || !key) return SDK_ERR_INVALID;
    unsigned slot = fb_hash(key) % FB_HASH_SIZE;
    int i = fb->hash_table[slot], prev = FB_INDEX_INVALID;
    while (i != FB_INDEX_INVALID) {
        if (fb->records[i].used && strcmp(fb->records[i].key, key) == 0) {
            if (prev == FB_INDEX_INVALID) fb->hash_table[slot] = fb->records[i].next_collision;
            else fb->records[prev].next_collision = fb->records[i].next_collision;
            memset(&fb->records[i], 0, sizeof(fb->records[i]));
            fb->records[i].next_collision = FB_INDEX_INVALID;
            fb->count--;
            return SDK_OK;
        }
        prev = i;
        i = fb->records[i].next_collision;
    }
    return SDK_ERR_NOT_FOUND;
}
```

```c path=src/core/filebase/functions/registry/fb_exists/fb_exists.h
#pragma once
// Libraries
// Scripts
#include "core/filebase/state/filebase.h"
/* fb_exists — binding presence / наявність прив'язки */
int fb_exists(const Filebase *fb, const char *key);
```

```c path=src/core/filebase/functions/registry/fb_exists/fb_exists.c
// fb_exists — lookup wrapper / обгортка пошуку
// Libraries
// Scripts
#include "core/filebase/functions/registry/fb_exists/fb_exists.h"
#include "core/filebase/functions/registry/fb_find_index/fb_find_index.h"
int fb_exists(const Filebase *fb, const char *key) { return fb_find_index(fb, key) != FB_INDEX_INVALID; }
```

```c path=src/core/filebase/functions/io/fb_read/fb_read.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/filebase/state/filebase.h"
/* fb_read — read bound file into buffer / прочитати прив'язаний файл у буфер */
SellStatus fb_read(const Filebase *fb, const char *key, char *buf, size_t cap);
```

```c path=src/core/filebase/functions/io/fb_read/fb_read.c
// fb_read — disk read via registered path / читання з диска за зареєстрованим шляхом
// Libraries
#include <stdio.h>
// Scripts
#include "core/filebase/functions/io/fb_read/fb_read.h"
#include "core/filebase/functions/registry/fb_find_index/fb_find_index.h"
SellStatus fb_read(const Filebase *fb, const char *key, char *buf, size_t cap) {
    if (!fb || !key || !buf || cap == 0) return SDK_ERR_INVALID;
    int idx = fb_find_index(fb, key);
    if (idx == FB_INDEX_INVALID) return SDK_ERR_NOT_FOUND;
    FILE *f = fopen(fb->records[idx].path, "rb");
    if (!f) return SDK_ERR_IO;
    size_t n = fread(buf, 1, cap - 1, f);
    fclose(f);
    buf[n] = 0;
    return SDK_OK;
}
```

```c path=src/core/filebase/functions/io/fb_write/fb_write.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/filebase/state/filebase.h"
/* fb_write — write buffer to bound path / записати буфер у прив'язаний шлях */
SellStatus fb_write(const Filebase *fb, const char *key, const char *buf, size_t len);
```

```c path=src/core/filebase/functions/io/fb_write/fb_write.c
// fb_write — disk write via registered path / запис на диск за зареєстрованим шляхом
// Libraries
#include <stdio.h>
// Scripts
#include "core/filebase/functions/io/fb_write/fb_write.h"
#include "core/filebase/functions/registry/fb_find_index/fb_find_index.h"
SellStatus fb_write(const Filebase *fb, const char *key, const char *buf, size_t len) {
    if (!fb || !key || !buf) return SDK_ERR_INVALID;
    int idx = fb_find_index(fb, key);
    if (idx == FB_INDEX_INVALID) return SDK_ERR_NOT_FOUND;
    FILE *f = fopen(fb->records[idx].path, "wb");
    if (!f) return SDK_ERR_IO;
    size_t n = fwrite(buf, 1, len, f);
    fclose(f);
    return n == len ? SDK_OK : SDK_ERR_IO;
}
```

```c path=src/core/filebase/functions/io/fb_delete/fb_delete.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/filebase/state/filebase.h"
/* fb_delete — remove file and binding / видалити файл і прив'язку */
SellStatus fb_delete(Filebase *fb, const char *key);
```

```c path=src/core/filebase/functions/io/fb_delete/fb_delete.c
// fb_delete — unlink file then unregister / видалення файлу та зняття прив'язки
// Libraries
#include <stdio.h>
// Scripts
#include "core/filebase/functions/io/fb_delete/fb_delete.h"
#include "core/filebase/functions/registry/fb_find_index/fb_find_index.h"
#include "core/filebase/functions/registry/fb_unregister/fb_unregister.h"
SellStatus fb_delete(Filebase *fb, const char *key) {
    if (!fb || !key) return SDK_ERR_INVALID;
    int idx = fb_find_index(fb, key);
    if (idx == FB_INDEX_INVALID) return SDK_ERR_NOT_FOUND;
    if (remove(fb->records[idx].path) != 0) return SDK_ERR_IO;
    return fb_unregister(fb, key);
}
```

```c path=src/tests/framework/test.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* TestCase — registered unit test / зареєстрований юніт-тест */
typedef void (*test_func)(void);
typedef struct { SellID id; const char *name; test_func func; } TestCase;
/* register_test / run_tests — framework API / API фреймворка */
SellStatus register_test(const char *name, test_func func);
int run_tests(void);
void sdk_test_fail(const char *file, int line, const char *msg);
/* TEST(name) — auto-registration before main / авто-реєстрація до main */
#define TEST(name) \
    void test_##name(void); \
    __attribute__((constructor)) void reg_##name(void) { register_test(#name, test_##name); } \
    void test_##name(void)
```

```c path=src/tests/framework/test.c
// test.c — minimal test framework / мінімальний тестовий фреймворк
// Libraries
#include <stdio.h>
#include <string.h>
#include <time.h>
// Scripts
#include "tests/framework/test.h"
#define MAX_TESTS 512
static TestCase tests[MAX_TESTS];
static size_t test_count = 0;
static int current_failed = 0;
static const char *current_name = "";
SellStatus register_test(const char *name, test_func func) {
    if (test_count >= MAX_TESTS) return SDK_ERR_FULL;
    tests[test_count].id = (SellID)test_count;
    tests[test_count].name = name;
    tests[test_count].func = func;
    test_count++;
    return SDK_OK;
}
void sdk_test_fail(const char *file, int line, const char *msg) {
    current_failed = 1;
    printf("  ASSERT FAIL %s:%d: %s\n", file, line, msg);
}
int run_tests(void) {
    int failed = 0;
    printf("tests: %zu\n", test_count);
    for (size_t i = 0; i < test_count; i++) {
        current_failed = 0;
        current_name = tests[i].name;
        clock_t t0 = clock();
        tests[i].func();
        double ms = (double)(clock() - t0) * 1000.0 / CLOCKS_PER_SEC;
        printf("[%s] %s (%.1f ms)\n", current_failed ? "FAIL" : "PASS", current_name, ms);
        if (current_failed) failed++;
    }
    printf("result: %d failed of %zu\n", failed, test_count);
    return failed;
}
```

```c path=src/tests/framework/assert.h
#pragma once
// Libraries
// Scripts
#include "tests/framework/test.h"
/* Assertion macros / макроси перевірок */
#define ASSERT_TRUE(x) do { if (!(x)) sdk_test_fail(__FILE__, __LINE__, #x " expected true"); } while (0)
#define ASSERT_FALSE(x) do { if ((x)) sdk_test_fail(__FILE__, __LINE__, #x " expected false"); } while (0)
#define ASSERT_EQ(a, b) do { if ((a) != (b)) sdk_test_fail(__FILE__, __LINE__, #a " != " #b); } while (0)
#define ASSERT_STR_EQ(a, b) do { if (strcmp((a), (b)) != 0) sdk_test_fail(__FILE__, __LINE__, #a " != " #b); } while (0)
#define ASSERT_NOT_NULL(x) do { if ((x) == NULL) sdk_test_fail(__FILE__, __LINE__, #x " is null"); } while (0)
#define ASSERT_NULL(x) do { if ((x) != NULL) sdk_test_fail(__FILE__, __LINE__, #x " not null"); } while (0)
```

```c path=src/tests/runner.c
// runner.c — test entry point / точка входу тестів
// Libraries
// Scripts
#include "tests/framework/test.h"
int main(void) { return run_tests(); }
```

```c path=src/tests/tests/core/filebase/test_filebase.c
// test_filebase.c — filebase unit tests / юніт-тести filebase
// Libraries
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Scripts
#include "tests/framework/assert.h"
#include "core/filebase/state/filebase.h"
#include "core/filebase/functions/core/fb_init/fb_init.h"
#include "core/filebase/functions/core/fb_is_ready/fb_is_ready.h"
#include "core/filebase/functions/core/fb_reset/fb_reset.h"
#include "core/filebase/functions/hash/fb_hash/fb_hash.h"
#include "core/filebase/functions/registry/fb_register/fb_register.h"
#include "core/filebase/functions/registry/fb_unregister/fb_unregister.h"
#include "core/filebase/functions/registry/fb_exists/fb_exists.h"
#include "core/filebase/functions/io/fb_read/fb_read.h"
#include "core/filebase/functions/io/fb_write/fb_write.h"
#include "core/filebase/functions/io/fb_delete/fb_delete.h"
TEST(fb_hash_djb2) {
    ASSERT_EQ(fb_hash(""), 5381u);
    ASSERT_EQ(fb_hash("a"), 177670u);
}
TEST(fb_init_ready) {
    Filebase *fb = malloc(sizeof(Filebase));
    ASSERT_NOT_NULL(fb);
    ASSERT_EQ(fb_init(fb, "."), SDK_OK);
    ASSERT_TRUE(fb_is_ready(fb));
    free(fb);
}
TEST(fb_register_find) {
    Filebase *fb = malloc(sizeof(Filebase));
    fb_init(fb, ".");
    ASSERT_EQ(fb_register(fb, "k1", "p1"), SDK_OK);
    ASSERT_TRUE(fb_exists(fb, "k1"));
    ASSERT_EQ(fb_register(fb, "k1", "p2"), SDK_OK);
    ASSERT_EQ(fb->count, (size_t)1);
    ASSERT_EQ(fb_unregister(fb, "k1"), SDK_OK);
    ASSERT_FALSE(fb_exists(fb, "k1"));
    ASSERT_EQ(fb_unregister(fb, "k1"), SDK_ERR_NOT_FOUND);
    free(fb);
}
TEST(fb_collision_chain) {
    Filebase *fb = malloc(sizeof(Filebase));
    fb_init(fb, ".");
    char key[16];
    for (int i = 0; i < 40; i++) { snprintf(key, sizeof key, "key%d", i); ASSERT_EQ(fb_register(fb, key, "p"), SDK_OK); }
    for (int i = 0; i < 40; i++) { snprintf(key, sizeof key, "key%d", i); ASSERT_TRUE(fb_exists(fb, key)); }
    ASSERT_EQ(fb->count, (size_t)40);
    free(fb);
}
TEST(fb_read_write_delete) {
    Filebase *fb = malloc(sizeof(Filebase));
    fb_init(fb, ".");
    const char *path = "sdk_tmp_test.txt";
    ASSERT_EQ(fb_register(fb, "tmp", path), SDK_OK);
    ASSERT_EQ(fb_write(fb, "tmp", "hello", 5), SDK_OK);
    char buf[32];
    ASSERT_EQ(fb_read(fb, "tmp", buf, sizeof buf), SDK_OK);
    ASSERT_STR_EQ(buf, "hello");
    ASSERT_EQ(fb_delete(fb, "tmp"), SDK_OK);
    ASSERT_FALSE(fb_exists(fb, "tmp"));
    free(fb);
}
TEST(fb_reset_keeps_root) {
    Filebase *fb = malloc(sizeof(Filebase));
    fb_init(fb, "rootdir");
    fb_register(fb, "a", "b");
    ASSERT_EQ(fb_reset(fb), SDK_OK);
    ASSERT_STR_EQ(fb->root, "rootdir");
    ASSERT_EQ(fb->count, (size_t)0);
    free(fb);
}
```

---

### Task 2: indexer

**Files:** Create `src/core/indexer/**`, `src/tests/tests/core/indexer/test_indexer.c`.
**Interfaces:** Consumes filebase API. Produces `Indexer`, `idx_init(Indexer*, Filebase*)`, `idx_scan(Indexer*, const char *root)`, `idx_find(const Indexer*, const char *query, const char **out, size_t cap)`, `idx_reset(Indexer*)`.

- [ ] **Step 1: failing test** — test_indexer.c; build fails (idx_* undefined).
- [ ] **Step 2: run** — FAIL.
- [ ] **Step 3: implement** — indexer files.
- [ ] **Step 4: run** — PASS.
- [ ] **Step 5: Commit (за командою).**

```c path=src/core/indexer/state/indexer.h
#pragma once
// Libraries
// Scripts
#include "constants/sdk_constants.h"
#include "core/filebase/state/filebase.h"
/* Symbol — extracted name with owner file / видобуте ім'я з файлом-власником */
typedef struct { char name[SDK_SYM_SIZE]; char file[SDK_PATH_SIZE]; } Symbol;
/* Indexer — file list + symbols / список файлів + символи. Heap allocate / виділяти у купі */
typedef struct {
    Filebase *fb;
    char files[SDK_MAX_FILES][SDK_PATH_SIZE];
    size_t file_count;
    Symbol syms[SDK_MAX_SYMS];
    size_t sym_count;
    int ready;
} Indexer;
```

```c path=src/core/indexer/functions/idx_init/idx_init.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/indexer/state/indexer.h"
/* idx_init — bind to filebase / прив'язати до filebase */
SellStatus idx_init(Indexer *idx, Filebase *fb);
```

```c path=src/core/indexer/functions/idx_init/idx_init.c
// idx_init — zero state / обнулення стану
// Libraries
#include <string.h>
// Scripts
#include "core/indexer/functions/idx_init/idx_init.h"
SellStatus idx_init(Indexer *idx, Filebase *fb) {
    if (!idx || !fb) return SDK_ERR_INVALID;
    memset(idx, 0, sizeof(*idx));
    idx->fb = fb;
    idx->ready = 1;
    return SDK_OK;
}
```

```c path=src/core/indexer/functions/idx_scan/idx_scan.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/indexer/state/indexer.h"
/* idx_scan — walk tree, register files, extract symbols / обхід дерева, реєстрація файлів, символи */
SellStatus idx_scan(Indexer *idx, const char *root);
```

```c path=src/core/indexer/functions/idx_scan/idx_scan.c
// idx_scan — recursive directory walk / рекурсивний обхід каталогів
// Libraries
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <dirent.h>
// Scripts
#include "core/indexer/functions/idx_scan/idx_scan.h"
#include "core/filebase/functions/registry/fb_register/fb_register.h"
static int skip_dir(const char *name) {
    return name[0] == '.' || strcmp(name, "node_modules") == 0 || strcmp(name, "build") == 0 ||
           strcmp(name, "build_root") == 0 || strcmp(name, "dist") == 0 || strcmp(name, "out") == 0;
}
static int wanted_file(const char *name) {
    const char *dot = strrchr(name, '.');
    if (!dot) return 0;
    return strcmp(dot, ".c") == 0 || strcmp(dot, ".h") == 0 || strcmp(dot, ".md") == 0 || strcmp(dot, ".ts") == 0;
}
static int is_keyword(const char *s) {
    static const char *kw[] = {"if", "for", "while", "switch", "return", "sizeof", "else", "do"};
    for (size_t i = 0; i < sizeof kw / sizeof kw[0]; i++) if (strcmp(s, kw[i]) == 0) return 1;
    return 0;
}
static void extract_symbols(Indexer *idx, const char *rel, const char *text) {
    const char *p = text;
    while (*p) {
        const char *line = p;
        const char *nl = strchr(p, '\n');
        size_t len = nl ? (size_t)(nl - p) : strlen(p);
        if (len > 0 && line[0] != '#' && !(line[0] == '/' && line[1] == '/')) {
            for (size_t i = 0; i + 1 < len; i++) {
                if (line[i] == '(' && i > 0 && (isalnum((unsigned char)line[i - 1]) || line[i - 1] == '_')) {
                    size_t end = i;
                    size_t start = end;
                    while (start > 0 && (isalnum((unsigned char)line[start - 1]) || line[start - 1] == '_')) start--;
                    size_t n = end - start;
                    if (n >= 3 && n < SDK_SYM_SIZE && idx->sym_count < SDK_MAX_SYMS) {
                        char name[SDK_SYM_SIZE];
                        memcpy(name, line + start, n);
                        name[n] = 0;
                        if (!is_keyword(name) && (start == 0 || !(isalnum((unsigned char)line[start - 1]) || line[start - 1] == '_' || line[start - 1] == '.' || line[start - 1] == '>'))) {
                            Symbol *s = &idx->syms[idx->sym_count++];
                            strncpy(s->name, name, SDK_SYM_SIZE - 1);
                            strncpy(s->file, rel, SDK_PATH_SIZE - 1);
                        }
                    }
                    break;
                }
            }
        }
        p = nl ? nl + 1 : p + len;
    }
}
static SellStatus walk(Indexer *idx, const char *root, const char *rel) {
    char dirpath[SDK_PATH_SIZE];
    if (rel[0]) snprintf(dirpath, sizeof dirpath, "%s/%s", root, rel);
    else snprintf(dirpath, sizeof dirpath, "%s", root);
    DIR *d = opendir(dirpath);
    if (!d) return SDK_ERR_IO;
    struct dirent *e;
    while ((e = readdir(d)) != NULL) {
        if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0) continue;
        char child[SDK_PATH_SIZE];
        if (rel[0]) snprintf(child, sizeof child, "%s/%s", rel, e->d_name);
        else snprintf(child, sizeof child, "%s", e->d_name);
        char full[SDK_PATH_SIZE * 2];
        snprintf(full, sizeof full, "%s/%s", root, child);
        DIR *sub = opendir(full);
        if (sub) {
            closedir(sub);
            if (!skip_dir(e->d_name)) walk(idx, root, child);
        } else if (wanted_file(e->d_name) && idx->file_count < SDK_MAX_FILES) {
            char text[SDK_EXCERPT_SIZE * 4];
            FILE *f = fopen(full, "rb");
            if (!f) continue;
            size_t n = fread(text, 1, sizeof text - 1, f);
            fclose(f);
            text[n] = 0;
            strncpy(idx->files[idx->file_count], child, SDK_PATH_SIZE - 1);
            idx->file_count++;
            fb_register(idx->fb, child, full);
            extract_symbols(idx, child, text);
        }
    }
    closedir(d);
    return SDK_OK;
}
SellStatus idx_scan(Indexer *idx, const char *root) {
    if (!idx || !idx->ready || !root) return SDK_ERR_INVALID;
    idx->file_count = 0;
    idx->sym_count = 0;
    return walk(idx, root, "");
}
```

```c path=src/core/indexer/functions/idx_find/idx_find.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/indexer/state/indexer.h"
/* idx_find — ranked file paths for query / ранжовані шляхи файлів для запиту */
size_t idx_find(const Indexer *idx, const char *query, const char **out, size_t cap);
```

```c path=src/core/indexer/functions/idx_find/idx_find.c
// idx_find — token coverage scoring / оцінка покриття токенами
// Libraries
#include <string.h>
#include <ctype.h>
// Scripts
#include "core/indexer/functions/idx_find/idx_find.h"
static void lower(char *d, size_t cap, const char *s) {
    size_t i = 0;
    for (; s[i] && i < cap - 1; i++) d[i] = (char)tolower((unsigned char)s[i]);
    d[i] = 0;
}
size_t idx_find(const Indexer *idx, const char *query, const char **out, size_t cap) {
    if (!idx || !query || !out || cap == 0) return 0;
    char tokens[SDK_MAX_TOKENS][SDK_TOKEN_SIZE];
    size_t tn = 0;
    const char *p = query;
    while (*p && tn < SDK_MAX_TOKENS) {
        while (*p && !isalnum((unsigned char)*p)) p++;
        size_t n = 0;
        while (p[n] && isalnum((unsigned char)p[n])) n++;
        if (n >= 3) {
            char raw[SDK_TOKEN_SIZE];
            if (n >= SDK_TOKEN_SIZE) n = SDK_TOKEN_SIZE - 1;
            memcpy(raw, p, n);
            raw[n] = 0;
            lower(tokens[tn], SDK_TOKEN_SIZE, raw);
            tn++;
        }
        p += n;
    }
    if (tn == 0) return 0;
    int score[SDK_MAX_FILES];
    memset(score, 0, sizeof score);
    for (size_t f = 0; f < idx->file_count; f++) {
        char lp[SDK_PATH_SIZE];
        lower(lp, SDK_PATH_SIZE, idx->files[f]);
        for (size_t t = 0; t < tn; t++) if (strstr(lp, tokens[t])) score[f] += 2;
    }
    for (size_t s = 0; s < idx->sym_count; s++) {
        char ln[SDK_SYM_SIZE];
        lower(ln, SDK_SYM_SIZE, idx->syms[s].name);
        for (size_t t = 0; t < tn; t++) {
            if (strstr(ln, tokens[t])) {
                for (size_t f = 0; f < idx->file_count; f++) {
                    if (strcmp(idx->files[f], idx->syms[s].file) == 0) { score[f] += 3; break; }
                }
            }
        }
    }
    size_t n = 0;
    for (size_t pick = 0; pick < cap; pick++) {
        int best = -1;
        for (size_t f = 0; f < idx->file_count; f++) {
            if (score[f] > 0 && (best < 0 || score[f] > score[best])) best = (int)f;
        }
        if (best < 0) break;
        out[n++] = idx->files[best];
        score[best] = 0;
    }
    return n;
}
```

```c path=src/core/indexer/functions/idx_reset/idx_reset.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/indexer/state/indexer.h"
/* idx_reset — drop scan results / скинути результати сканування */
SellStatus idx_reset(Indexer *idx);
```

```c path=src/core/indexer/functions/idx_reset/idx_reset.c
// idx_reset — clear counters / обнулення лічильників
// Libraries
// Scripts
#include "core/indexer/functions/idx_reset/idx_reset.h"
SellStatus idx_reset(Indexer *idx) {
    if (!idx) return SDK_ERR_INVALID;
    idx->file_count = 0;
    idx->sym_count = 0;
    return SDK_OK;
}
```

```c path=src/tests/tests/core/indexer/test_indexer.c
// test_indexer.c — indexer unit tests / юніт-тести індексера
// Libraries
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Scripts
#include "tests/framework/assert.h"
#include "core/filebase/state/filebase.h"
#include "core/filebase/functions/core/fb_init/fb_init.h"
#include "core/indexer/state/indexer.h"
#include "core/indexer/functions/idx_init/idx_init.h"
#include "core/indexer/functions/idx_scan/idx_scan.h"
#include "core/indexer/functions/idx_find/idx_find.h"
#include "core/indexer/functions/idx_reset/idx_reset.h"
static void make_fixture(void) {
    remove("sdk_idx_dir/alpha.c");
    remove("sdk_idx_dir/beta.h");
    remove("sdk_idx_dir");
    system("mkdir sdk_idx_dir 2>nul || mkdir -p sdk_idx_dir");
    FILE *f = fopen("sdk_idx_dir/alpha.c", "wb");
    fputs("int alpha_run(void) { return 1; }\n", f);
    fclose(f);
    f = fopen("sdk_idx_dir/beta.h", "wb");
    fputs("void beta_helper(void);\n", f);
    fclose(f);
}
TEST(idx_scan_and_find) {
    make_fixture();
    Filebase *fb = malloc(sizeof(Filebase));
    Indexer *idx = malloc(sizeof(Indexer));
    fb_init(fb, ".");
    ASSERT_EQ(idx_init(idx, fb), SDK_OK);
    ASSERT_EQ(idx_scan(idx, "sdk_idx_dir"), SDK_OK);
    ASSERT_EQ(idx->file_count, (size_t)2);
    const char *hits[4];
    size_t n = idx_find(idx, "alpha_run", hits, 4);
    ASSERT_TRUE(n >= 1);
    ASSERT_STR_EQ(hits[0], "alpha.c");
    n = idx_find(idx, "zzz_nothing", hits, 4);
    ASSERT_EQ(n, (size_t)0);
    ASSERT_EQ(idx_reset(idx), SDK_OK);
    ASSERT_EQ(idx->file_count, (size_t)0);
    free(idx);
    free(fb);
}
```

---

### Task 3: JSON + HTTP helpers

**Files:** Create `src/platform/net/json/**`, `src/platform/net/http/**`, `src/tests/tests/platform/test_json.c`.
**Interfaces:** Produces `JsonNode`, `json_parse/json_free/json_obj_get/json_arr_size/json_arr_get/json_str/json_num/json_escape`, `http_parse_url(url, host, hcap, port*, path, pcap)`, `http_dechunk(body, len, out, ocap)`.

- [ ] **Step 1: failing test** — test_json.c; FAIL.
- [ ] **Step 2: run** — FAIL.
- [ ] **Step 3: implement** — json + http helpers.
- [ ] **Step 4: run** — PASS.
- [ ] **Step 5: Commit (за командою).**

```c path=src/platform/net/json/json.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* JsonType — node kinds / види вузлів */
typedef enum { JSON_NULL, JSON_BOOL, JSON_NUM, JSON_STR, JSON_ARR, JSON_OBJ } JsonType;
/* JsonNode — parse tree / дерево розбору */
typedef struct JsonNode {
    JsonType type;
    char *key;
    char *str;
    double num;
    int boolean;
    struct JsonNode *child;
    struct JsonNode *next;
} JsonNode;
/* json_parse / json_free — parse and release / розбір і звільнення */
JsonNode *json_parse(const char *text);
void json_free(JsonNode *n);
/* accessors / доступ */
JsonNode *json_obj_get(const JsonNode *obj, const char *key);
size_t json_arr_size(const JsonNode *arr);
JsonNode *json_arr_get(const JsonNode *arr, size_t i);
const char *json_str(const JsonNode *n);
int json_num(const JsonNode *n, double *out);
/* json_escape — encode string for JSON body / кодування рядка для JSON-тіла */
SellStatus json_escape(const char *in, char *out, size_t cap);
```

```c path=src/platform/net/json/functions/json_parse/json_parse.h
#pragma once
// Libraries
// Scripts
#include "platform/net/json/json.h"
/* json_parse — recursive descent parser / рекурсивний парсер */
JsonNode *json_parse(const char *text);
```

```c path=src/platform/net/json/functions/json_parse/json_parse.c
// json_parse — minimal JSON parser / мінімальний JSON-парсер
// Libraries
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
// Scripts
#include "platform/net/json/functions/json_parse/json_parse.h"
typedef struct { const char *p; int err; } Parser;
static void ws(Parser *s) { while (*s->p && isspace((unsigned char)*s->p)) s->p++; }
static JsonNode *node(JsonType t) {
    JsonNode *n = calloc(1, sizeof(JsonNode));
    if (n) n->type = t;
    return n;
}
static void utf8(char *d, size_t *i, unsigned cp) {
    if (cp < 0x80) d[(*i)++] = (char)cp;
    else if (cp < 0x800) { d[(*i)++] = (char)(0xC0 | (cp >> 6)); d[(*i)++] = (char)(0x80 | (cp & 63)); }
    else if (cp < 0x10000) { d[(*i)++] = (char)(0xE0 | (cp >> 12)); d[(*i)++] = (char)(0x80 | ((cp >> 6) & 63)); d[(*i)++] = (char)(0x80 | (cp & 63)); }
    else { d[(*i)++] = (char)(0xF0 | (cp >> 18)); d[(*i)++] = (char)(0x80 | ((cp >> 12) & 63)); d[(*i)++] = (char)(0x80 | ((cp >> 6) & 63)); d[(*i)++] = (char)(0x80 | (cp & 63)); }
}
static unsigned hex4(Parser *s) {
    unsigned v = 0;
    for (int i = 0; i < 4; i++) {
        char c = *s->p++;
        v <<= 4;
        if (c >= '0' && c <= '9') v |= (unsigned)(c - '0');
        else if (c >= 'a' && c <= 'f') v |= (unsigned)(c - 'a' + 10);
        else if (c >= 'A' && c <= 'F') v |= (unsigned)(c - 'A' + 10);
        else { s->err = 1; return 0; }
    }
    return v;
}
static char *parse_string_raw(Parser *s) {
    if (*s->p != '"') { s->err = 1; return NULL; }
    s->p++;
    size_t cap = 32, len = 0;
    char *buf = malloc(cap);
    if (!buf) { s->err = 1; return NULL; }
    while (*s->p && *s->p != '"') {
        if (len + 8 >= cap) { cap *= 2; char *nb = realloc(buf, cap); if (!nb) { free(buf); s->err = 1; return NULL; } buf = nb; }
        char c = *s->p++;
        if (c == '\\') {
            char e = *s->p++;
            switch (e) {
                case '"': buf[len++] = '"'; break;
                case '\\': buf[len++] = '\\'; break;
                case '/': buf[len++] = '/'; break;
                case 'b': buf[len++] = '\b'; break;
                case 'f': buf[len++] = '\f'; break;
                case 'n': buf[len++] = '\n'; break;
                case 'r': buf[len++] = '\r'; break;
                case 't': buf[len++] = '\t'; break;
                case 'u': {
                    unsigned cp = hex4(s);
                    if (cp >= 0xD800 && cp <= 0xDBFF && s->p[0] == '\\' && s->p[1] == 'u') {
                        s->p += 2;
                        unsigned lo = hex4(s);
                        cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
                    }
                    utf8(buf, &len, cp);
                    break;
                }
                default: s->err = 1; free(buf); return NULL;
            }
        } else buf[len++] = c;
    }
    if (*s->p != '"') { s->err = 1; free(buf); return NULL; }
    s->p++;
    buf[len] = 0;
    return buf;
}
static JsonNode *parse_value(Parser *s);
static JsonNode *parse_container(Parser *s, JsonType t) {
    JsonNode *n = node(t);
    if (!n) { s->err = 1; return NULL; }
    char open = t == JSON_ARR ? '[' : '{';
    char close = t == JSON_ARR ? ']' : '}';
    s->p++;
    ws(s);
    JsonNode *tail = NULL;
    if (*s->p == close) { s->p++; return n; }
    for (;;) {
        ws(s);
        JsonNode *item = NULL;
        if (t == JSON_OBJ) {
            char *key = parse_string_raw(s);
            if (!key) { json_free(n); return NULL; }
            ws(s);
            if (*s->p != ':') { free(key); s->err = 1; json_free(n); return NULL; }
            s->p++;
            item = parse_value(s);
            if (!item) { free(key); json_free(n); return NULL; }
            item->key = key;
        } else {
            item = parse_value(s);
            if (!item) { json_free(n); return NULL; }
        }
        if (tail) tail->next = item; else n->child = item;
        tail = item;
        ws(s);
        if (*s->p == ',') { s->p++; continue; }
        if (*s->p == close) { s->p++; return n; }
        s->err = 1;
        json_free(n);
        return NULL;
    }
    (void)open;
}
static JsonNode *parse_value(Parser *s) {
    ws(s);
    char c = *s->p;
    if (c == '"') {
        JsonNode *n = node(JSON_STR);
        if (!n) { s->err = 1; return NULL; }
        n->str = parse_string_raw(s);
        if (!n->str) { free(n); return NULL; }
        return n;
    }
    if (c == '{' || c == '[') return parse_container(s, c == '{' ? JSON_OBJ : JSON_ARR);
    if (c == 't' && strncmp(s->p, "true", 4) == 0) { s->p += 4; JsonNode *n = node(JSON_BOOL); if (n) n->boolean = 1; return n; }
    if (c == 'f' && strncmp(s->p, "false", 5) == 0) { s->p += 5; return node(JSON_BOOL); }
    if (c == 'n' && strncmp(s->p, "null", 4) == 0) { s->p += 4; return node(JSON_NULL); }
    if (c == '-' || isdigit((unsigned char)c)) {
        char *end = NULL;
        double v = strtod(s->p, &end);
        if (end == s->p) { s->err = 1; return NULL; }
        s->p = end;
        JsonNode *n = node(JSON_NUM);
        if (n) n->num = v;
        return n;
    }
    s->err = 1;
    return NULL;
}
JsonNode *json_parse(const char *text) {
    if (!text) return NULL;
    Parser s = { text, 0 };
    JsonNode *n = parse_value(&s);
    if (s.err) { json_free(n); return NULL; }
    ws(&s);
    if (*s.p) { json_free(n); return NULL; }
    return n;
}
```

```c path=src/platform/net/json/functions/json_free/json_free.h
#pragma once
// Libraries
// Scripts
#include "platform/net/json/json.h"
/* json_free — release tree / звільнення дерева */
void json_free(JsonNode *n);
```

```c path=src/platform/net/json/functions/json_free/json_free.c
// json_free — recursive release / рекурсивне звільнення
// Libraries
#include <stdlib.h>
// Scripts
#include "platform/net/json/functions/json_free/json_free.h"
void json_free(JsonNode *n) {
    while (n) {
        JsonNode *next = n->next;
        json_free(n->child);
        free(n->key);
        free(n->str);
        free(n);
        n = next;
    }
}
```

```c path=src/platform/net/json/functions/json_access/json_access.h
#pragma once
// Libraries
// Scripts
#include "platform/net/json/json.h"
/* accessors / функції доступу */
JsonNode *json_obj_get(const JsonNode *obj, const char *key);
size_t json_arr_size(const JsonNode *arr);
JsonNode *json_arr_get(const JsonNode *arr, size_t i);
const char *json_str(const JsonNode *n);
int json_num(const JsonNode *n, double *out);
```

```c path=src/platform/net/json/functions/json_access/json_access.c
// json_access — tree navigation / навігація деревом
// Libraries
#include <string.h>
// Scripts
#include "platform/net/json/functions/json_access/json_access.h"
JsonNode *json_obj_get(const JsonNode *obj, const char *key) {
    if (!obj || obj->type != JSON_OBJ || !key) return NULL;
    for (JsonNode *c = obj->child; c; c = c->next) if (c->key && strcmp(c->key, key) == 0) return c;
    return NULL;
}
size_t json_arr_size(const JsonNode *arr) {
    if (!arr || arr->type != JSON_ARR) return 0;
    size_t n = 0;
    for (JsonNode *c = arr->child; c; c = c->next) n++;
    return n;
}
JsonNode *json_arr_get(const JsonNode *arr, size_t i) {
    if (!arr || arr->type != JSON_ARR) return NULL;
    size_t k = 0;
    for (JsonNode *c = arr->child; c; c = c->next, k++) if (k == i) return c;
    return NULL;
}
const char *json_str(const JsonNode *n) { return n && n->type == JSON_STR ? n->str : NULL; }
int json_num(const JsonNode *n, double *out) {
    if (!n || n->type != JSON_NUM || !out) return 0;
    *out = n->num;
    return 1;
}
```

```c path=src/platform/net/json/functions/json_escape/json_escape.h
#pragma once
// Libraries
// Scripts
#include "platform/net/json/json.h"
/* json_escape — string to JSON literal content / рядок у вміст JSON-літерала */
SellStatus json_escape(const char *in, char *out, size_t cap);
```

```c path=src/platform/net/json/functions/json_escape/json_escape.c
// json_escape — escape quotes and control chars / екранування лапок і керуючих символів
// Libraries
#include <stdio.h>
// Scripts
#include "platform/net/json/functions/json_escape/json_escape.h"
SellStatus json_escape(const char *in, char *out, size_t cap) {
    if (!in || !out || cap == 0) return SDK_ERR_INVALID;
    size_t o = 0;
    for (size_t i = 0; in[i]; i++) {
        unsigned char c = (unsigned char)in[i];
        char tmp[8];
        int n = 0;
        if (c == '"' || c == '\\') { tmp[0] = '\\'; tmp[1] = (char)c; n = 2; }
        else if (c == '\n') { tmp[0] = '\\'; tmp[1] = 'n'; n = 2; }
        else if (c == '\r') { tmp[0] = '\\'; tmp[1] = 'r'; n = 2; }
        else if (c == '\t') { tmp[0] = '\\'; tmp[1] = 't'; n = 2; }
        else if (c < 0x20) { n = snprintf(tmp, sizeof tmp, "\\u%04x", c); }
        else { tmp[0] = (char)c; n = 1; }
        if (o + (size_t)n + 1 >= cap) return SDK_ERR_FULL;
        for (int k = 0; k < n; k++) out[o++] = tmp[k];
    }
    out[o] = 0;
    return SDK_OK;
}
```

```c path=src/platform/net/http/http.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* http_parse_url — split http URL / розбір http URL */
SellStatus http_parse_url(const char *url, char *host, size_t hcap, int *port, char *path, size_t pcap);
/* http_dechunk — decode chunked body / декодування chunked-тіла */
SellStatus http_dechunk(const char *body, size_t len, char *out, size_t ocap);
```

```c path=src/platform/net/http/functions/http_parse_url/http_parse_url.h
#pragma once
// Libraries
// Scripts
#include "platform/net/http/http.h"
/* http_parse_url — host/port/path extraction / видобування host/port/path */
SellStatus http_parse_url(const char *url, char *host, size_t hcap, int *port, char *path, size_t pcap);
```

```c path=src/platform/net/http/functions/http_parse_url/http_parse_url.c
// http_parse_url — parse http://host[:port]/path / розбір http://host[:port]/path
// Libraries
#include <string.h>
#include <stdlib.h>
// Scripts
#include "platform/net/http/functions/http_parse_url/http_parse_url.h"
SellStatus http_parse_url(const char *url, char *host, size_t hcap, int *port, char *path, size_t pcap) {
    if (!url || !host || !port || !path) return SDK_ERR_INVALID;
    if (strncmp(url, "http://", 7) != 0) return SDK_ERR_INVALID;
    const char *h = url + 7;
    const char *slash = strchr(h, '/');
    const char *colon = strchr(h, ':');
    if (colon && (!slash || colon < slash)) {
        size_t n = (size_t)(colon - h);
        if (n >= hcap) return SDK_ERR_FULL;
        memcpy(host, h, n);
        host[n] = 0;
        *port = atoi(colon + 1);
    } else {
        size_t n = slash ? (size_t)(slash - h) : strlen(h);
        if (n >= hcap) return SDK_ERR_FULL;
        memcpy(host, h, n);
        host[n] = 0;
        *port = 80;
    }
    const char *p = slash ? slash : "/";
    if (strlen(p) >= pcap) return SDK_ERR_FULL;
    strcpy(path, p);
    return SDK_OK;
}
```

```c path=src/platform/net/http/functions/http_dechunk/http_dechunk.h
#pragma once
// Libraries
// Scripts
#include "platform/net/http/http.h"
/* http_dechunk — chunked transfer decoding / декодування chunked */
SellStatus http_dechunk(const char *body, size_t len, char *out, size_t ocap);
```

```c path=src/platform/net/http/functions/http_dechunk/http_dechunk.c
// http_dechunk — walk chunk sizes / обхід розмірів чанків
// Libraries
#include <string.h>
#include <stdlib.h>
// Scripts
#include "platform/net/http/functions/http_dechunk/http_dechunk.h"
SellStatus http_dechunk(const char *body, size_t len, char *out, size_t ocap) {
    if (!body || !out) return SDK_ERR_INVALID;
    size_t pos = 0, o = 0;
    while (pos < len) {
        const char *nl = memchr(body + pos, '\n', len - pos);
        if (!nl) return SDK_ERR_JSON;
        char line[32];
        size_t ln = (size_t)(nl - (body + pos));
        if (ln >= sizeof line) return SDK_ERR_JSON;
        memcpy(line, body + pos, ln);
        line[ln] = 0;
        unsigned long sz = strtoul(line, NULL, 16);
        pos = (size_t)(nl - body) + 1;
        if (sz == 0) break;
        if (pos + sz > len || o + sz >= ocap) return SDK_ERR_FULL;
        memcpy(out + o, body + pos, sz);
        o += sz;
        pos += sz;
        if (pos + 2 <= len && body[pos] == '\r') pos += 2;
        else if (pos + 1 <= len && body[pos] == '\n') pos += 1;
    }
    out[o] = 0;
    return SDK_OK;
}
```

```c path=src/tests/tests/platform/test_json.c
// test_json.c — JSON parser tests / тести JSON-парсера
// Libraries
#include <string.h>
// Scripts
#include "tests/framework/assert.h"
#include "platform/net/json/json.h"
#include "platform/net/http/http.h"
TEST(json_parse_object) {
    JsonNode *n = json_parse("{\"model\":\"m\",\"stream\":false,\"message\":{\"content\":\"hi\\nthere\"}}");
    ASSERT_NOT_NULL(n);
    ASSERT_STR_EQ(json_str(json_obj_get(n, "model")), "m");
    JsonNode *msg = json_obj_get(n, "message");
    ASSERT_NOT_NULL(msg);
    ASSERT_STR_EQ(json_str(json_obj_get(msg, "content")), "hi\nthere");
    json_free(n);
}
TEST(json_parse_array_num) {
    JsonNode *n = json_parse("[1, 2.5, -3]");
    ASSERT_NOT_NULL(n);
    ASSERT_EQ(json_arr_size(n), (size_t)3);
    double v = 0;
    ASSERT_TRUE(json_num(json_arr_get(n, 1), &v));
    ASSERT_TRUE(v == 2.5);
    json_free(n);
}
TEST(json_parse_unicode_escape) {
    JsonNode *n = json_parse("{\"t\":\"\\u043f\\u0440\\u0438\\u0432\\u0456\\u0442\"}");
    ASSERT_NOT_NULL(n);
    ASSERT_STR_EQ(json_str(json_obj_get(n, "t")), "привіт");
    json_free(n);
}
TEST(json_parse_invalid) {
    ASSERT_NULL(json_parse("{bad}"));
    ASSERT_NULL(json_parse("[1,]"));
    ASSERT_NULL(json_parse(""));
}
TEST(json_escape_roundtrip) {
    char esc[128];
    ASSERT_EQ(json_escape("a\"b\\c\nd", esc, sizeof esc), SDK_OK);
    ASSERT_STR_EQ(esc, "a\\\"b\\\\c\\nd");
    char body[256];
    snprintf(body, sizeof body, "{\"s\":\"%s\"}", esc);
    JsonNode *n = json_parse(body);
    ASSERT_NOT_NULL(n);
    ASSERT_STR_EQ(json_str(json_obj_get(n, "s")), "a\"b\\c\nd");
    json_free(n);
}
TEST(http_parse_url_parts) {
    char host[64], path[128];
    int port = 0;
    ASSERT_EQ(http_parse_url("http://127.0.0.1:11434/api/chat", host, sizeof host, &port, path, sizeof path), SDK_OK);
    ASSERT_STR_EQ(host, "127.0.0.1");
    ASSERT_EQ(port, 11434);
    ASSERT_STR_EQ(path, "/api/chat");
    ASSERT_EQ(http_parse_url("http://x.y", host, sizeof host, &port, path, sizeof path), SDK_OK);
    ASSERT_EQ(port, 80);
    ASSERT_STR_EQ(path, "/");
}
TEST(http_dechunk_basic) {
    const char *body = "4\r\nWiki\r\n5\r\npedia\r\n0\r\n\r\n";
    char out[64];
    ASSERT_EQ(http_dechunk(body, strlen(body), out, sizeof out), SDK_OK);
    ASSERT_STR_EQ(out, "Wikipedia");
}
```

---

### Task 4: platform drivers (network per-OS)

**Files:** Create `src/platform/{platform.h,platforms.h,platforms.c}`, `src/platform/drivers/driver.h`, `src/platform/drivers/{windows,linux}/drivers.h`, `.../network/network.h`, `.../network/functions/net_http_post/net_http_post.{c,h}`.
**Interfaces:** Consumes http helpers. Produces `net_http_post(const char *url, const char *body, char *out, size_t cap, int *http_status)`, `Driver`, `Platform`, `platforms[]`, `platform_count`.

- [ ] **Step 1: implement drivers** (мережевий тест — інтеграційний, крок 4).
- [ ] **Step 2: build lib** — `bash compile/build.sh lib` → OK.
- [ ] **Step 3: integration probe** — демо-хост ще немає; тимчасовий probe через Task 7 host; тут лише збірка.
- [ ] **Step 4: Commit (за командою).**

```c path=src/platform/drivers/driver.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* Driver — base descriptor / базовий дескриптор драйвера */
typedef struct { SellID id; const char *name; const char *version; } Driver;
```

```c path=src/platform/platform.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* Platform — OS descriptor / дескриптор ОС */
typedef struct { SellID id; const char *os; const char *architecture; void *drivers; } Platform;
```

```c path=src/platform/platforms.h
#pragma once
// Libraries
// Scripts
#include "platform/platform.h"
/* platforms table / таблиця платформ */
extern const Platform platforms[];
extern const size_t platform_count;
```

```c path=src/platform/platforms.c
// platforms.c — supported OS table / таблиця підтримуваних ОС
// Libraries
// Scripts
#include "platform/platforms.h"
const Platform platforms[] = {
    { 1, "linux", "x86_64", NULL },
    { 2, "windows", "x86_64", NULL },
    { 3, "macos", "arm64", NULL },
    { 4, "freebsd", "x86_64", NULL },
    { 5, "android", "arm64", NULL },
    { 6, "ios", "arm64", NULL },
    { 7, "symbian", "arm", NULL }
};
const size_t platform_count = sizeof platforms / sizeof platforms[0];
```

```c path=src/platform/drivers/windows/network/network.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* net_http_post — HTTP POST via winsock / HTTP POST через winsock */
SellStatus net_http_post(const char *url, const char *body, char *out, size_t cap, int *http_status);
```

```c path=src/platform/drivers/windows/network/functions/net_http_post/net_http_post.h
#pragma once
// Libraries
// Scripts
#include "platform/drivers/windows/network/network.h"
/* net_http_post — Windows transport / транспорт Windows */
SellStatus net_http_post(const char *url, const char *body, char *out, size_t cap, int *http_status);
```

```c path=src/platform/drivers/windows/network/functions/net_http_post/net_http_post.c
// net_http_post — winsock2 HTTP/1.1 client / winsock2 HTTP/1.1 клієнт
// Libraries
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Scripts
#include "platform/drivers/windows/network/functions/net_http_post/net_http_post.h"
#include "platform/net/http/http.h"
static int wsa_ready = 0;
SellStatus net_http_post(const char *url, const char *body, char *out, size_t cap, int *http_status) {
    if (!url || !body || !out || cap == 0 || !http_status) return SDK_ERR_INVALID;
    *http_status = 0;
    if (!wsa_ready) { WSADATA w; if (WSAStartup(MAKEWORD(2, 2), &w) != 0) return SDK_ERR_NET; wsa_ready = 1; }
    char host[128], path[512];
    int port = 80;
    if (http_parse_url(url, host, sizeof host, &port, path, sizeof path) != SDK_OK) return SDK_ERR_INVALID;
    struct addrinfo hints, *ai = NULL;
    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    char portstr[16];
    snprintf(portstr, sizeof portstr, "%d", port);
    if (getaddrinfo(host, portstr, &hints, &ai) != 0) return SDK_ERR_NET;
    SOCKET s = socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
    if (s == INVALID_SOCKET) { freeaddrinfo(ai); return SDK_ERR_NET; }
    DWORD tv = 120000;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (const char *)&tv, sizeof tv);
    setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, (const char *)&tv, sizeof tv);
    if (connect(s, ai->ai_addr, (int)ai->ai_addrlen) != 0) { closesocket(s); freeaddrinfo(ai); return SDK_ERR_NET; }
    freeaddrinfo(ai);
    size_t blen = strlen(body);
    char req[SDK_BODY_SIZE + 1024];
    int rn = snprintf(req, sizeof req,
        "POST %s HTTP/1.1\r\nHost: %s:%d\r\nContent-Type: application/json\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n",
        path, host, port, blen);
    if (rn < 0 || (size_t)rn + blen >= sizeof req) { closesocket(s); return SDK_ERR_FULL; }
    memcpy(req + rn, body, blen);
    size_t total = (size_t)rn + blen;
    size_t sent = 0;
    while (sent < total) {
        int n = send(s, req + sent, (int)(total - sent), 0);
        if (n <= 0) { closesocket(s); return SDK_ERR_NET; }
        sent += (size_t)n;
    }
    size_t rcap = 65536, rlen = 0;
    char *resp = malloc(rcap);
    if (!resp) { closesocket(s); return SDK_ERR_NOMEM; }
    for (;;) {
        if (rlen + 4096 >= rcap) {
            rcap *= 2;
            char *nb = realloc(resp, rcap);
            if (!nb) { free(resp); closesocket(s); return SDK_ERR_NOMEM; }
            resp = nb;
        }
        int n = recv(s, resp + rlen, 4096, 0);
        if (n < 0) { free(resp); closesocket(s); return SDK_ERR_NET; }
        if (n == 0) break;
        rlen += (size_t)n;
    }
    closesocket(s);
    resp[rlen] = 0;
    char *hdr_end = strstr(resp, "\r\n\r\n");
    if (!hdr_end) { free(resp); return SDK_ERR_NET; }
    *http_status = atoi(resp + 9);
    size_t hlen = (size_t)(hdr_end - resp) + 4;
    char *bodyp = resp + hlen;
    size_t blenr = rlen - hlen;
    SellStatus st = SDK_OK;
    if (strstr(resp, "Transfer-Encoding: chunked") || strstr(resp, "transfer-encoding: chunked")) {
        st = http_dechunk(bodyp, blenr, out, cap);
    } else {
        if (blenr >= cap) st = SDK_ERR_FULL;
        else { memcpy(out, bodyp, blenr); out[blenr] = 0; }
    }
    free(resp);
    return st;
}
```

```c path=src/platform/drivers/windows/drivers.h
#pragma once
// Libraries
// Scripts
#include "platform/drivers/driver.h"
/* windows drivers table / таблиця драйверів Windows */
extern const Driver windows_drivers[];
extern const size_t windows_driver_count;
```

```c path=src/platform/drivers/linux/network/network.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* net_http_post — HTTP POST via posix sockets / HTTP POST через posix-сокети */
SellStatus net_http_post(const char *url, const char *body, char *out, size_t cap, int *http_status);
```

```c path=src/platform/drivers/linux/network/functions/net_http_post/net_http_post.h
#pragma once
// Libraries
// Scripts
#include "platform/drivers/linux/network/network.h"
/* net_http_post — Linux transport / транспорт Linux */
SellStatus net_http_post(const char *url, const char *body, char *out, size_t cap, int *http_status);
```

```c path=src/platform/drivers/linux/network/functions/net_http_post/net_http_post.c
// net_http_post — posix HTTP/1.1 client / posix HTTP/1.1 клієнт
// Libraries
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Scripts
#include "platform/drivers/linux/network/functions/net_http_post/net_http_post.h"
#include "platform/net/http/http.h"
SellStatus net_http_post(const char *url, const char *body, char *out, size_t cap, int *http_status) {
    if (!url || !body || !out || cap == 0 || !http_status) return SDK_ERR_INVALID;
    *http_status = 0;
    char host[128], path[512];
    int port = 80;
    if (http_parse_url(url, host, sizeof host, &port, path, sizeof path) != SDK_OK) return SDK_ERR_INVALID;
    struct addrinfo hints, *ai = NULL;
    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    char portstr[16];
    snprintf(portstr, sizeof portstr, "%d", port);
    if (getaddrinfo(host, portstr, &hints, &ai) != 0) return SDK_ERR_NET;
    int s = socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
    if (s < 0) { freeaddrinfo(ai); return SDK_ERR_NET; }
    struct timeval tv = { 120, 0 };
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof tv);
    setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof tv);
    if (connect(s, ai->ai_addr, ai->ai_addrlen) != 0) { close(s); freeaddrinfo(ai); return SDK_ERR_NET; }
    freeaddrinfo(ai);
    size_t blen = strlen(body);
    char *req = malloc(blen + 1024);
    if (!req) { close(s); return SDK_ERR_NOMEM; }
    int rn = snprintf(req, blen + 1024,
        "POST %s HTTP/1.1\r\nHost: %s:%d\r\nContent-Type: application/json\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n",
        path, host, port, blen);
    memcpy(req + rn, body, blen);
    size_t total = (size_t)rn + blen, sent = 0;
    while (sent < total) {
        ssize_t n = send(s, req + sent, total - sent, 0);
        if (n <= 0) { free(req); close(s); return SDK_ERR_NET; }
        sent += (size_t)n;
    }
    free(req);
    size_t rcap = 65536, rlen = 0;
    char *resp = malloc(rcap);
    if (!resp) { close(s); return SDK_ERR_NOMEM; }
    for (;;) {
        if (rlen + 4096 >= rcap) {
            rcap *= 2;
            char *nb = realloc(resp, rcap);
            if (!nb) { free(resp); close(s); return SDK_ERR_NOMEM; }
            resp = nb;
        }
        ssize_t n = recv(s, resp + rlen, 4096, 0);
        if (n < 0) { free(resp); close(s); return SDK_ERR_NET; }
        if (n == 0) break;
        rlen += (size_t)n;
    }
    close(s);
    resp[rlen] = 0;
    char *hdr_end = strstr(resp, "\r\n\r\n");
    if (!hdr_end) { free(resp); return SDK_ERR_NET; }
    *http_status = atoi(resp + 9);
    size_t hlen = (size_t)(hdr_end - resp) + 4;
    char *bodyp = resp + hlen;
    size_t blenr = rlen - hlen;
    SellStatus st = SDK_OK;
    if (strstr(resp, "Transfer-Encoding: chunked") || strstr(resp, "transfer-encoding: chunked")) {
        st = http_dechunk(bodyp, blenr, out, cap);
    } else {
        if (blenr >= cap) st = SDK_ERR_FULL;
        else { memcpy(out, bodyp, blenr); out[blenr] = 0; }
    }
    free(resp);
    return st;
}
```

```c path=src/platform/drivers/linux/drivers.h
#pragma once
// Libraries
// Scripts
#include "platform/drivers/driver.h"
/* linux drivers table / таблиця драйверів Linux */
extern const Driver linux_drivers[];
extern const size_t linux_driver_count;
```

---

### Task 5: ai_core (gate + prompt + validate)

**Files:** Create `src/core/ai_core/**`, `src/tests/tests/core/ai_core/test_gate.c`.
**Interfaces:** Consumes indexer, filebase, json, net_http_post (OS-selected via `platform/net/net.h` umbrella). Produces `AiCore`, `ai_init(AiCore*, repo, endpoint, model)`, `ai_ask(AiCore*, question, out, cap)`, `ai_reset(AiCore*)`.

- [ ] **Step 1: failing test** — test_gate.c (empty repo → NOT_FOUND without network); FAIL.
- [ ] **Step 2: run** — FAIL.
- [ ] **Step 3: implement** — ai_core + net umbrella.
- [ ] **Step 4: run** — PASS.
- [ ] **Step 5: Commit (за командою).**

```c path=src/platform/net/net.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#if defined(_WIN32)
#include "platform/drivers/windows/network/network.h"
#else
#include "platform/drivers/linux/network/network.h"
#endif
/* net_http_post — OS-selected transport / транспорт, обраний за ОС */
```

```c path=src/core/ai_core/state/ai_core.h
#pragma once
// Libraries
// Scripts
#include "constants/sdk_constants.h"
#include "core/filebase/state/filebase.h"
#include "core/indexer/state/indexer.h"
/* AiCore — pipeline state / стан пайплайна. Heap allocate / виділяти у купі */
typedef struct {
    Filebase fb;
    Indexer idx;
    char endpoint[SDK_URL_SIZE];
    char model[SDK_MODEL_SIZE];
    int ready;
} AiCore;
```

```c path=src/core/ai_core/functions/ai_init/ai_init.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/ai_core/state/ai_core.h"
/* ai_init — init storage, index, scan repo / ініціалізація сховища, індексу, скан репо */
SellStatus ai_init(AiCore *ai, const char *repo, const char *endpoint, const char *model);
```

```c path=src/core/ai_core/functions/ai_init/ai_init.c
// ai_init — wire modules together / зв'язування модулів
// Libraries
#include <string.h>
// Scripts
#include "core/ai_core/functions/ai_init/ai_init.h"
#include "core/filebase/functions/core/fb_init/fb_init.h"
#include "core/indexer/functions/idx_init/idx_init.h"
#include "core/indexer/functions/idx_scan/idx_scan.h"
SellStatus ai_init(AiCore *ai, const char *repo, const char *endpoint, const char *model) {
    if (!ai || !repo || !endpoint || !model) return SDK_ERR_INVALID;
    memset(ai, 0, sizeof(*ai));
    SellStatus st = fb_init(&ai->fb, repo);
    if (st != SDK_OK) return st;
    st = idx_init(&ai->idx, &ai->fb);
    if (st != SDK_OK) return st;
    strncpy(ai->endpoint, endpoint, SDK_URL_SIZE - 1);
    strncpy(ai->model, model, SDK_MODEL_SIZE - 1);
    st = idx_scan(&ai->idx, repo);
    if (st != SDK_OK) return st;
    ai->ready = 1;
    return SDK_OK;
}
```

```c path=src/core/ai_core/functions/ai_ask/ai_ask.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/ai_core/state/ai_core.h"
/* ai_ask — grounded question pipeline / пайплайн питання з джерелами */
SellStatus ai_ask(AiCore *ai, const char *question, char *out, size_t cap);
```

```c path=src/core/ai_core/functions/ai_ask/ai_ask.c
// ai_ask — gate, prompt, LLM call, reference validator / gate, prompt, виклик LLM, валідатор посилань
// Libraries
#include <stdio.h>
#include <string.h>
#include <ctype.h>
// Scripts
#include "core/ai_core/functions/ai_ask/ai_ask.h"
#include "core/indexer/functions/idx_find/idx_find.h"
#include "core/filebase/functions/io/fb_read/fb_read.h"
#include "core/filebase/functions/registry/fb_exists/fb_exists.h"
#include "platform/net/json/json.h"
#include "platform/net/net.h"
static const char *SYSTEM_UA =
    "Ти асистент по коду. Відповідай українською, коротко і лише на основі наданих джерел. "
    "Не вигадуй файлів чи функцій. Якщо джерел недостатньо — скажи про це.";
static int has_ext(const char *tok) {
    const char *d = strrchr(tok, '.');
    return d && (strcmp(d, ".c") == 0 || strcmp(d, ".h") == 0 || strcmp(d, ".md") == 0 || strcmp(d, ".ts") == 0);
}
static void validate_refs(AiCore *ai, char *out, size_t cap) {
    char blocked[512];
    size_t bl = 0;
    blocked[0] = 0;
    char tmp[SDK_ANSWER_SIZE];
    strncpy(tmp, out, sizeof tmp - 1);
    tmp[sizeof tmp - 1] = 0;
    char *save = NULL;
    for (char *tok = strtok_r(tmp, " \t\n\r\"'`()[]{}:,;", &save); tok; tok = strtok_r(NULL, " \t\n\r\"'`()[]{}:,;", &save)) {
        if (!has_ext(tok)) continue;
        if (fb_exists(&ai->fb, tok)) continue;
        const char *base = strrchr(tok, '/');
        base = base ? base + 1 : tok;
        int known = 0;
        for (size_t f = 0; f < ai->idx.file_count; f++) {
            const char *fb2 = strrchr(ai->idx.files[f], '/');
            fb2 = fb2 ? fb2 + 1 : ai->idx.files[f];
            if (strcmp(fb2, base) == 0) { known = 1; break; }
        }
        if (!known && bl + strlen(tok) + 2 < sizeof blocked) {
            if (bl) blocked[bl++] = ',';
            memcpy(blocked + bl, tok, strlen(tok));
            bl += strlen(tok);
            blocked[bl] = 0;
        }
    }
    if (bl) {
        size_t cur = strlen(out);
        snprintf(out + cur, cap - cur, "\n[непідтверджені посилання: %s]", blocked);
    }
}
SellStatus ai_ask(AiCore *ai, const char *question, char *out, size_t cap) {
    if (!ai || !ai->ready || !question || !out || cap == 0) return SDK_ERR_INVALID;
    const char *hits[SDK_MAX_SOURCES];
    size_t n = idx_find(&ai->idx, question, hits, SDK_MAX_SOURCES);
    if (n == 0) {
        snprintf(out, cap, "Немає джерел у коді для цього питання. Gate: LLM не викликався.");
        return SDK_ERR_NOT_FOUND;
    }
    char prompt[SDK_PROMPT_SIZE];
    size_t po = 0;
    po += (size_t)snprintf(prompt + po, sizeof prompt - po, "Питання: %s\n\nДжерела:\n", question);
    char sources[2048];
    size_t so = 0;
    for (size_t i = 0; i < n; i++) {
        char excerpt[SDK_EXCERPT_SIZE];
        if (fb_read(&ai->fb, hits[i], excerpt, sizeof excerpt) != SDK_OK) continue;
        so += (size_t)snprintf(sources + so, sizeof sources - so, "%s%s", i ? ", " : "", hits[i]);
        po += (size_t)snprintf(prompt + po, sizeof prompt - po, "--- %s ---\n%s\n", hits[i], excerpt);
        if (po >= sizeof prompt - 256) break;
    }
    char esc_sys[2048], esc_prompt[SDK_PROMPT_SIZE + 512], esc_model[SDK_MODEL_SIZE * 2];
    if (json_escape(SYSTEM_UA, esc_sys, sizeof esc_sys) != SDK_OK) return SDK_ERR_FULL;
    if (json_escape(prompt, esc_prompt, sizeof esc_prompt) != SDK_OK) return SDK_ERR_FULL;
    if (json_escape(ai->model, esc_model, sizeof esc_model) != SDK_OK) return SDK_ERR_FULL;
    char body[SDK_BODY_SIZE];
    int bn = snprintf(body, sizeof body,
        "{\"model\":\"%s\",\"stream\":false,\"messages\":[{\"role\":\"system\",\"content\":\"%s\"},{\"role\":\"user\",\"content\":\"%s\"}]}",
        esc_model, esc_sys, esc_prompt);
    if (bn < 0 || (size_t)bn >= sizeof body) return SDK_ERR_FULL;
    char url[SDK_URL_SIZE + 32];
    snprintf(url, sizeof url, "%s/api/chat", ai->endpoint);
    char resp[SDK_RESP_SIZE];
    int status = 0;
    SellStatus st = net_http_post(url, body, resp, sizeof resp, &status);
    if (st != SDK_OK) { snprintf(out, cap, "Помилка мережі/відповіді (status=%d, st=%d).", status, (int)st); return st; }
    if (status != 200) { snprintf(out, cap, "LLM-сервер повернув HTTP %d.", status); return SDK_ERR_NET; }
    JsonNode *root = json_parse(resp);
    if (!root) { snprintf(out, cap, "Не вдалося розібрати JSON відповіді."); return SDK_ERR_JSON; }
    const char *content = json_str(json_obj_get(json_obj_get(root, "message"), "content"));
    if (!content) { json_free(root); snprintf(out, cap, "Відповідь не містить message.content."); return SDK_ERR_JSON; }
    snprintf(out, cap, "%s", content);
    json_free(root);
    validate_refs(ai, out, cap);
    size_t cur = strlen(out);
    snprintf(out + cur, cap - cur, "\nДжерела: %s", sources);
    return SDK_OK;
}
```

```c path=src/core/ai_core/functions/ai_reset/ai_reset.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/ai_core/state/ai_core.h"
/* ai_reset — rescan repo / повторне сканування репо */
SellStatus ai_reset(AiCore *ai);
```

```c path=src/core/ai_core/functions/ai_reset/ai_reset.c
// ai_reset — reset index and storage / скидання індексу та сховища
// Libraries
// Scripts
#include "core/ai_core/functions/ai_reset/ai_reset.h"
#include "core/filebase/functions/core/fb_reset/fb_reset.h"
#include "core/indexer/functions/idx_reset/idx_reset.h"
#include "core/indexer/functions/idx_scan/idx_scan.h"
SellStatus ai_reset(AiCore *ai) {
    if (!ai || !ai->ready) return SDK_ERR_READY;
    SellStatus st = fb_reset(&ai->fb);
    if (st != SDK_OK) return st;
    st = idx_reset(&ai->idx);
    if (st != SDK_OK) return st;
    return idx_scan(&ai->idx, ai->fb.root);
}
```

```c path=src/tests/tests/core/ai_core/test_gate.c
// test_gate.c — deterministic not-found gate / детермінований gate «немає джерел»
// Libraries
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Scripts
#include "tests/framework/assert.h"
#include "core/ai_core/state/ai_core.h"
#include "core/ai_core/functions/ai_init/ai_init.h"
#include "core/ai_core/functions/ai_ask/ai_ask.h"
TEST(gate_blocks_without_sources) {
    system("mkdir sdk_empty_dir 2>nul || mkdir -p sdk_empty_dir");
    AiCore *ai = malloc(sizeof(AiCore));
    ASSERT_NOT_NULL(ai);
    ASSERT_EQ(ai_init(ai, "sdk_empty_dir", "http://127.0.0.1:1", "test-model"), SDK_OK);
    char out[SDK_ANSWER_SIZE];
    SellStatus st = ai_ask(ai, "what does nonexistent_module do?", out, sizeof out);
    ASSERT_EQ(st, SDK_ERR_NOT_FOUND);
    ASSERT_TRUE(strstr(out, "Gate") != NULL);
    free(ai);
}
```

---

### Task 6: app + architecture registry

**Files:** Create `src/app/**`, `src/architecture/**`, driver tables .c, `src/tests/tests/core/test_registry.c`.
**Interfaces:** Produces `AiApp/AiProgram/AiEnviroment`, `app_init/program_init/enviroment_init/app_start/app_pause/app_stop`, `Function`, `sdk_functions(size_t *n)`.

- [ ] **Step 1: failing test** — test_registry.c; FAIL.
- [ ] **Step 2: run** — FAIL.
- [ ] **Step 3: implement** — app + architecture + driver tables.
- [ ] **Step 4: run** — PASS.
- [ ] **Step 5: Commit (за командою).**

```c path=src/app/program.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* AiProgram — program metadata / метадані програми */
typedef struct { SellID id; const char *name; const char *version; } AiProgram;
```

```c path=src/app/enviroment.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "app/app.h"
/* AiEnviroment — runtime environment descriptor / дескриптор середовища */
typedef struct { SellID id; const char *name; int isRunning; struct AiApp *app; } AiEnviroment;
```

```c path=src/app/app.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "app/program.h"
#include "app/enviroment.h"
/* AiApp — application descriptor / дескриптор застосунку */
typedef struct AiApp { SellID id; AiProgram *program; AiEnviroment *enviroment; } AiApp;
```

```c path=src/app/core/program/program_init/program_init.h
#pragma once
// Libraries
// Scripts
#include "app/program.h"
/* program_init — heap constructor / конструктор у купі */
AiProgram *program_init(SellID id, const char *name, const char *version);
```

```c path=src/app/core/program/program_init/program_init.c
// program_init — allocate metadata / виділення метаданих
// Libraries
#include <stdlib.h>
// Scripts
#include "app/core/program/program_init/program_init.h"
AiProgram *program_init(SellID id, const char *name, const char *version) {
    AiProgram *p = calloc(1, sizeof(AiProgram));
    if (!p) return NULL;
    p->id = id;
    p->name = name;
    p->version = version;
    return p;
}
```

```c path=src/app/core/enviroment/enviroment_init/enviroment_init.h
#pragma once
// Libraries
// Scripts
#include "app/enviroment.h"
/* enviroment_init — heap constructor / конструктор у купі */
AiEnviroment *enviroment_init(SellID id, const char *name, AiApp *app);
```

```c path=src/app/core/enviroment/enviroment_init/enviroment_init.c
// enviroment_init — allocate environment / виділення середовища
// Libraries
#include <stdlib.h>
// Scripts
#include "app/core/enviroment/enviroment_init/enviroment_init.h"
AiEnviroment *enviroment_init(SellID id, const char *name, AiApp *app) {
    AiEnviroment *e = calloc(1, sizeof(AiEnviroment));
    if (!e) return NULL;
    e->id = id;
    e->name = name;
    e->app = app;
    return e;
}
```

```c path=src/app/core/app/app_init/app_init.h
#pragma once
// Libraries
// Scripts
#include "app/app.h"
/* app_init — heap constructor linking components / конструктор у купі зі зв'язками */
AiApp *app_init(SellID id, AiProgram *program, AiEnviroment *enviroment);
```

```c path=src/app/core/app/app_init/app_init.c
// app_init — allocate and link / виділення та зв'язування
// Libraries
#include <stdlib.h>
// Scripts
#include "app/core/app/app_init/app_init.h"
AiApp *app_init(SellID id, AiProgram *program, AiEnviroment *enviroment) {
    AiApp *a = calloc(1, sizeof(AiApp));
    if (!a) return NULL;
    a->id = id;
    a->program = program;
    a->enviroment = enviroment;
    if (enviroment) enviroment->app = a;
    return a;
}
```

```c path=src/app/core/app/app_start/app_start.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "app/app.h"
/* app_start — lifecycle stub (next stage) / заглушка життєвого циклу (наступний етап) */
SellStatus app_start(AiApp *app);
```

```c path=src/app/core/app/app_start/app_start.c
// app_start — STUB: reserved for lifecycle / ЗАГЛУШКА: зарезервовано для життєвого циклу
// Libraries
// Scripts
#include "app/core/app/app_start/app_start.h"
SellStatus app_start(AiApp *app) {
    if (!app) return SDK_ERR_INVALID;
    return SDK_OK;
}
```

```c path=src/app/core/app/app_pause/app_pause.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "app/app.h"
/* app_pause — lifecycle stub / заглушка життєвого циклу */
SellStatus app_pause(AiApp *app);
```

```c path=src/app/core/app/app_pause/app_pause.c
// app_pause — STUB / ЗАГЛУШКА
// Libraries
// Scripts
#include "app/core/app/app_pause/app_pause.h"
SellStatus app_pause(AiApp *app) {
    if (!app) return SDK_ERR_INVALID;
    return SDK_OK;
}
```

```c path=src/app/core/app/app_stop/app_stop.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "app/app.h"
/* app_stop — lifecycle stub / заглушка життєвого циклу */
SellStatus app_stop(AiApp *app);
```

```c path=src/app/core/app/app_stop/app_stop.c
// app_stop — STUB / ЗАГЛУШКА
// Libraries
// Scripts
#include "app/core/app/app_stop/app_stop.h"
SellStatus app_stop(AiApp *app) {
    if (!app) return SDK_ERR_INVALID;
    return SDK_OK;
}
```

```c path=src/architecture/function.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* Function — universal function descriptor / універсальний опис функції */
typedef struct {
    SellID id;
    const char *name;
    const char *description;
    const char *category;
    void *pointer;
} Function;
```

```c path=src/architecture/architecture.h
#pragma once
// Libraries
// Scripts
#include "architecture/function.h"
/* sdk_functions — aggregate registry / агрегований реєстр */
const Function *sdk_functions(size_t *n);
```

```c path=src/architecture/structure/core/filebase/functions.h
#pragma once
// Libraries
// Scripts
#include "architecture/function.h"
/* filebase registry / реєстр filebase */
extern const Function filebase_functions[];
extern const size_t filebase_function_count;
```

```c path=src/architecture/structure/core/filebase/functions.c
// functions.c — filebase Function[] registry / реєстр Function[] filebase
// Libraries
// Scripts
#include "architecture/structure/core/filebase/functions.h"
#include "core/filebase/functions/core/fb_init/fb_init.h"
#include "core/filebase/functions/core/fb_is_ready/fb_is_ready.h"
#include "core/filebase/functions/core/fb_reset/fb_reset.h"
#include "core/filebase/functions/hash/fb_hash/fb_hash.h"
#include "core/filebase/functions/registry/fb_register/fb_register.h"
#include "core/filebase/functions/registry/fb_unregister/fb_unregister.h"
#include "core/filebase/functions/registry/fb_exists/fb_exists.h"
#include "core/filebase/functions/registry/fb_find_index/fb_find_index.h"
#include "core/filebase/functions/io/fb_read/fb_read.h"
#include "core/filebase/functions/io/fb_write/fb_write.h"
#include "core/filebase/functions/io/fb_delete/fb_delete.h"
const Function filebase_functions[] = {
    { 101, "fb_init", "init filebase / ініціалізація", "core.filebase", (void *)fb_init },
    { 102, "fb_is_ready", "readiness / готовність", "core.filebase", (void *)fb_is_ready },
    { 103, "fb_reset", "reset / скидання", "core.filebase", (void *)fb_reset },
    { 104, "fb_hash", "djb2 hash / хеш", "core.filebase", (void *)fb_hash },
    { 105, "fb_register", "bind key / прив'язка", "core.filebase", (void *)fb_register },
    { 106, "fb_unregister", "unbind / зняття", "core.filebase", (void *)fb_unregister },
    { 107, "fb_exists", "presence / наявність", "core.filebase", (void *)fb_exists },
    { 108, "fb_find_index", "lookup / пошук", "core.filebase", (void *)fb_find_index },
    { 109, "fb_read", "read file / читання", "core.filebase", (void *)fb_read },
    { 110, "fb_write", "write file / запис", "core.filebase", (void *)fb_write },
    { 111, "fb_delete", "delete file / видалення", "core.filebase", (void *)fb_delete }
};
const size_t filebase_function_count = sizeof filebase_functions / sizeof filebase_functions[0];
```

```c path=src/architecture/structure/core/indexer/functions.h
#pragma once
// Libraries
// Scripts
#include "architecture/function.h"
/* indexer registry / реєстр індексера */
extern const Function indexer_functions[];
extern const size_t indexer_function_count;
```

```c path=src/architecture/structure/core/indexer/functions.c
// functions.c — indexer Function[] registry / реєстр Function[] індексера
// Libraries
// Scripts
#include "architecture/structure/core/indexer/functions.h"
#include "core/indexer/functions/idx_init/idx_init.h"
#include "core/indexer/functions/idx_scan/idx_scan.h"
#include "core/indexer/functions/idx_find/idx_find.h"
#include "core/indexer/functions/idx_reset/idx_reset.h"
const Function indexer_functions[] = {
    { 201, "idx_init", "init indexer / ініціалізація", "core.indexer", (void *)idx_init },
    { 202, "idx_scan", "scan tree / скан дерева", "core.indexer", (void *)idx_scan },
    { 203, "idx_find", "ranked search / ранжований пошук", "core.indexer", (void *)idx_find },
    { 204, "idx_reset", "reset / скидання", "core.indexer", (void *)idx_reset }
};
const size_t indexer_function_count = sizeof indexer_functions / sizeof indexer_functions[0];
```

```c path=src/architecture/structure/core/ai_core/functions.h
#pragma once
// Libraries
// Scripts
#include "architecture/function.h"
/* ai_core registry / реєстр ai_core */
extern const Function ai_core_functions[];
extern const size_t ai_core_function_count;
```

```c path=src/architecture/structure/core/ai_core/functions.c
// functions.c — ai_core Function[] registry / реєстр Function[] ai_core
// Libraries
// Scripts
#include "architecture/structure/core/ai_core/functions.h"
#include "core/ai_core/functions/ai_init/ai_init.h"
#include "core/ai_core/functions/ai_ask/ai_ask.h"
#include "core/ai_core/functions/ai_reset/ai_reset.h"
const Function ai_core_functions[] = {
    { 301, "ai_init", "init pipeline / ініціалізація", "core.ai_core", (void *)ai_init },
    { 302, "ai_ask", "grounded ask / питання з джерелами", "core.ai_core", (void *)ai_ask },
    { 303, "ai_reset", "rescan / повторний скан", "core.ai_core", (void *)ai_reset }
};
const size_t ai_core_function_count = sizeof ai_core_functions / sizeof ai_core_functions[0];
```

```c path=src/architecture/structure/platform/net/functions.h
#pragma once
// Libraries
// Scripts
#include "architecture/function.h"
/* platform net registry / реєстр мережі платформи */
extern const Function platform_net_functions[];
extern const size_t platform_net_function_count;
```

```c path=src/architecture/structure/platform/net/functions.c
// functions.c — platform net Function[] registry / реєстр Function[] мережі
// Libraries
// Scripts
#include "architecture/structure/platform/net/functions.h"
#include "platform/net/json/json.h"
#include "platform/net/http/http.h"
#include "platform/net/net.h"
const Function platform_net_functions[] = {
    { 401, "json_parse", "parse JSON / розбір JSON", "platform.net", (void *)json_parse },
    { 402, "json_free", "free JSON / звільнення", "platform.net", (void *)json_free },
    { 403, "json_escape", "escape string / екранування", "platform.net", (void *)json_escape },
    { 404, "http_parse_url", "parse URL / розбір URL", "platform.net", (void *)http_parse_url },
    { 405, "http_dechunk", "dechunk body / декодування", "platform.net", (void *)http_dechunk },
    { 406, "net_http_post", "HTTP POST driver / драйвер POST", "platform.net", (void *)net_http_post }
};
const size_t platform_net_function_count = sizeof platform_net_functions / sizeof platform_net_functions[0];
```

```c path=src/architecture/structure/functions.c
// functions.c — aggregate SDK registry / агрегований реєстр SDK
// Libraries
#include <string.h>
// Scripts
#include "architecture/architecture.h"
#include "architecture/structure/core/filebase/functions.h"
#include "architecture/structure/core/indexer/functions.h"
#include "architecture/structure/core/ai_core/functions.h"
#include "architecture/structure/platform/net/functions.h"
static Function all[64];
static size_t all_count = 0;
static void add(const Function *src, size_t n) {
    for (size_t i = 0; i < n && all_count < 64; i++) all[all_count++] = src[i];
}
const Function *sdk_functions(size_t *n) {
    if (all_count == 0) {
        add(filebase_functions, filebase_function_count);
        add(indexer_functions, indexer_function_count);
        add(ai_core_functions, ai_core_function_count);
        add(platform_net_functions, platform_net_function_count);
    }
    if (n) *n = all_count;
    return all;
}
```

```c path=src/platform/drivers/windows/drivers.c
// drivers.c — Windows driver descriptors / дескриптори драйверів Windows
// Libraries
// Scripts
#include "platform/drivers/windows/drivers.h"
const Driver windows_drivers[] = {
    { 1, "network", "1.0" },
    { 2, "storage", "1.0" }
};
const size_t windows_driver_count = sizeof windows_drivers / sizeof windows_drivers[0];
```

```c path=src/platform/drivers/linux/drivers.c
// drivers.c — Linux driver descriptors / дескриптори драйверів Linux
// Libraries
// Scripts
#include "platform/drivers/linux/drivers.h"
const Driver linux_drivers[] = {
    { 1, "network", "1.0" },
    { 2, "storage", "1.0" },
    { 3, "cli", "1.0" }
};
const size_t linux_driver_count = sizeof linux_drivers / sizeof linux_drivers[0];
```

```c path=src/tests/tests/core/test_registry.c
// test_registry.c — architecture registry tests / тести реєстру архітектури
// Libraries
#include <string.h>
// Scripts
#include "tests/framework/assert.h"
#include "architecture/architecture.h"
TEST(registry_has_functions) {
    size_t n = 0;
    const Function *f = sdk_functions(&n);
    ASSERT_TRUE(n >= 24);
    int found_ask = 0;
    for (size_t i = 0; i < n; i++) if (strcmp(f[i].name, "ai_ask") == 0) found_ask = 1;
    ASSERT_TRUE(found_ask);
}
```

---

### Task 7: compile + host + umbrella

**Files:** Create `compile/{Makefile,build.sh,project.conf}`, `main.c`, `sellai.h`.
**Interfaces:** Consumes all modules. Produces `libsellai.a`, `sellai-host` binary, `make test`.

- [ ] **Step 1: implement** — build files + host.
- [ ] **Step 2: build** — `bash compile/build.sh` → lib + host + tests OK.
- [ ] **Step 3: run tests** — `./out/sdk-tests` → 0 failed.
- [ ] **Step 4: live probe** — `./out/sellai-host "C:/Users/User/Desktop/megatodo" "що робить fb_init?"` → grounded answer; negative: `"що робить zzz_nonexistent?"` → gate message.
- [ ] **Step 5: Commit (за командою).**

```make path=compile/Makefile
CC ?= gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -Isrc -O2
ROOT := $(abspath $(dir $(lastword $(MAKEFILE_LIST)))/..)
SRC := $(shell find $(ROOT)/src -name '*.c' ! -path '*/tests/*')
OBJ := $(patsubst $(ROOT)/%.c,$(ROOT)/out/obj/%.o,$(SRC))
TESTSRC := $(shell find $(ROOT)/src/tests -name '*.c')
ifeq ($(OS),Windows_NT)
LDLIBS = -lws2_32
else
LDLIBS =
endif
lib: $(ROOT)/out/libsellai.a
$(ROOT)/out/libsellai.a: $(OBJ)
	@mkdir -p $(ROOT)/out
	ar rcs $@ $(OBJ)
$(ROOT)/out/obj/%.o: $(ROOT)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@
host: $(ROOT)/out/sellai-host$(if $(filter Windows_NT,$(OS)),.exe,)
$(ROOT)/out/sellai-host$(if $(filter Windows_NT,$(OS)),.exe,): $(ROOT)/main.c $(ROOT)/out/libsellai.a
	$(CC) $(CFLAGS) $(ROOT)/main.c $(ROOT)/out/libsellai.a $(LDLIBS) -o $@
test: $(ROOT)/out/sdk-tests$(if $(filter Windows_NT,$(OS)),.exe,)
$(ROOT)/out/sdk-tests$(if $(filter Windows_NT,$(OS)),.exe,): $(TESTSRC) $(ROOT)/out/libsellai.a
	$(CC) $(CFLAGS) $(TESTSRC) $(ROOT)/out/libsellai.a $(LDLIBS) -o $@
clean:
	rm -rf $(ROOT)/out
.PHONY: lib host test clean
```

```bash path=compile/build.sh
#!/usr/bin/env bash
# build.sh — portable entry / портативна точка входу
set -e
cd "$(dirname "$0")/.."
make -f compile/Makefile lib host test
echo "build ok: out/"
```

```conf path=compile/project.conf
# project.conf — SDK build metadata / метадані збірки
name=sellai-sdk
std=c11
deps=none
windows_libs=ws2_32
```

```c path=sellai.h
#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "constants/sdk_constants.h"
#include "core/filebase/state/filebase.h"
#include "core/indexer/state/indexer.h"
#include "core/ai_core/state/ai_core.h"
#include "core/ai_core/functions/ai_init/ai_init.h"
#include "core/ai_core/functions/ai_ask/ai_ask.h"
#include "core/ai_core/functions/ai_reset/ai_reset.h"
#include "app/app.h"
#include "architecture/architecture.h"
/* sellai.h — umbrella header for hosts / парасольковий заголовок для хостів */
```

```c path=main.c
// main.c — demo host CLI / демо-хост CLI
// Libraries
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Scripts
#include "sellai.h"
#include "app/core/app/app_init/app_init.h"
#include "app/core/program/program_init/program_init.h"
#include "app/core/enviroment/enviroment_init/enviroment_init.h"
int main(int argc, char **argv) {
    if (argc < 3) {
        printf("usage: sellai-host <repo-path> <question...>\n");
        printf("env: OLLAMA_URL (default http://127.0.0.1:11434), SELLAI_MODEL\n");
        return 1;
    }
    const char *repo = argv[1];
    char question[2048];
    question[0] = 0;
    for (int i = 2; i < argc; i++) {
        if (i > 2) strncat(question, " ", sizeof question - strlen(question) - 1);
        strncat(question, argv[i], sizeof question - strlen(question) - 1);
    }
    const char *url = getenv("OLLAMA_URL");
    if (!url || !*url) url = "http://127.0.0.1:11434";
    const char *model = getenv("SELLAI_MODEL");
    if (!model || !*model) model = "qwen3-coder:30b-a3b-q4_K_M";
    AiProgram *prog = program_init(1, "sellai-host", "0.1.0");
    AiApp *app = app_init(1, prog, NULL);
    AiEnviroment *env = enviroment_init(1, "cli", app);
    (void)env;
    AiCore *ai = malloc(sizeof(AiCore));
    if (!ai) { printf("nomem\n"); return 2; }
    SellStatus st = ai_init(ai, repo, url, model);
    if (st != SDK_OK) { printf("ai_init failed: %d (repo: %s)\n", (int)st, repo); free(ai); return 2; }
    printf("index: %zu files, %zu symbols; model: %s\n", ai->idx.file_count, ai->idx.sym_count, model);
    char out[SDK_ANSWER_SIZE];
    st = ai_ask(ai, question, out, sizeof out);
    printf("--- status %d ---\n%s\n", (int)st, out);
    size_t n = 0;
    sdk_functions(&n);
    printf("registry: %zu functions\n", n);
    free(ai);
    free(app);
    free(prog);
    free(env);
    return st == SDK_OK ? 0 : (st == SDK_ERR_NOT_FOUND ? 3 : 4);
}
```

---

### Task 8: AID docs + final verification

**Files:** Create `AID/{README.md,ARCHITECTURE.md,CONVENTIONS.md,BUILD_AND_TEST.md,HOW_IT_WORKS.md,STATUS_AND_INVENTORY.md}`.
**Interfaces:** none (docs).

- [ ] **Step 1: write docs** — UA пояснення кожного модуля + рецепти «додай функцію за 5 кроків», «додай драйвер».
- [ ] **Step 2: final verify** — gcc build + clang build (`CC=clang bash compile/build.sh`), tests 0 failed, live probe grounded + gate.
- [ ] **Step 3: report** — чесний звіт: що перевірено, що ні; коміт лише за командою.