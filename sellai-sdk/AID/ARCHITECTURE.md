# sellai-sdk — Архітектура

Портативна AI-бібліотека чистим C11 у стилі SELLDEV. Одна папка, яку кидаєш у будь-який проєкт.
Шари (нижчі → вищі):

```
L0 constants/      SellID, SellStatus, ліміти
L1 core/filebase/  сховище ключ→файл: реєстр + djb2-хеш + io
L1 core/indexer/   обхід дерева, символи, ранжований пошук
L1 core/vcs/       GitHub через git CLI: head, changes, show, sync
L1 core/memory/    NDJSON-журнал подій: record, recent
L1 core/knowledge/ NDJSON-нотатки: add, find (токенний скоринг)
L1 core/graph/     ребра include/import між файлами індексу
L1 core/cache/     LRU-кеш уривків файлів (64 записи)
L1 core/server/    HTTP-сервер: health + GitHub-webhook з HMAC-SHA1
L2 platform/       драйвери network, process і storage (per-OS) + спільні net/json, net/http, crypto (sha1/hmac), proc, fs
L3 core/ai_core/   пайплайн: gate → prompt → LLM → валідатор
L4 app/            дескриптори AiApp/AiProgram/AiEnviroment + lifecycle
L5 architecture/   реєстр Function[] — SDK сам знає свої функції
L6 tests/          TEST() constructor-фреймворк + юніт-тести
```

## Потік питання (ai_ask)
1. `idx_find(question)` — токени (alnum + `_`, довжина ≥3) рахують покриття по шляхах (+2) і символах (+3, точний збіг +6).
2. **Gate:** 0 джерел → `SDK_ERR_NOT_FOUND`, текст «Gate: LLM не викликався». Мережа НЕ чіпається.
3. `fb_read` кожного джерела → excerpt (ліміт `SDK_EXCERPT_SIZE`) у prompt.
4. `json_escape` → тіло `{"model","stream":false,"messages":[system,user]}`.
5. `net_http_post(endpoint + "/api/chat")` — HTTP/1.1, Content-Length або chunked.
6. `json_parse` → `message.content`.
7. **Валідатор:** path-подібні токени відповіді (`.c/.h/.md/.ts`) мають існувати в індексі; інакше додається рядок `[непідтверджені посилання: ...]`.
8. Дописується `Джерела: ...` (перевірені шляхи).

## Потік GitHub (core/vcs)
1. `vcs_run(root, argsNULL, out, cap)` збирає argv `git -C <root> <args...>` і кличе `proc_run`.
2. `proc_run` — per-OS драйвер БЕЗ shell: Windows CreateProcessA + pipe, Linux fork/execvp + pipe. Аргументи лапуються за правилами MSVCRT, тож ін'єкція команд неможлива.
3. `vcs_head` = rev-parse --short HEAD; `vcs_changes` = log -n N --name-status; `vcs_show` = show ref:path (ref/path з дефіса на початку відхиляються); `vcs_sync` = pull --ff-only.
4. Код виходу git ≠ 0 → `SDK_ERR_IO`; порожній вивід head/changes → `SDK_ERR_NOT_FOUND`.
5. Хост-команди: `head|sync|changes [n]|show <ref> <path>|watch [sec] [ticks]`; watch порівнює HEAD і друкує зміну + останній коміт.

## Пам'ять, знання, граф
1. `mem_init/kb_init` створюють `<root>/.sellai-c/` через драйвер storage (`fs_mkdir`: `_mkdir` / `mkdir`, EEXIST → OK).
2. `mem_record(type, summary)` дописує рядок `{"t":ms,"type":...,"summary":...}` у `memory.ndjson` (json_escape проти ін'єкцій у JSON).
3. `mem_recent(n)` повертає хвіст журналу (до 512 рядків у буфері `SDK_VCS_SIZE`).
4. `kb_add(topic, content, files)` дописує нотатку в `knowledge.ndjson`; `kb_find(query)` токенізує запит (alnum+'_', ≥3), рахує topic+3 / files+2 / content+1, повертає топ-3 у форматі `### topic\ncontent`.
5. `graph_build` читає файли індексу і шукає `#include "`, `from "`, `from '`, `require("`; цілі нормалізуються (`./`, `../`) і зіставляються з файлами індексу (точний збіг або суфікс за `/`); ребра дедуплікуються (ліміт `SDK_MAX_FILES`).
6. `graph_relations(path)` друкує `imports:` і `importedBy:` списки.
7. Хост-команди: `journal [n]`, `note <topic> <text...>`, `notes <query>`, `graph <path>`.

## Стрімінг і кеш
1. `ai_ask` бере уривки через `cache_get`; промах → `fb_read` + `cache_put`. `ai_reset` скидає кеш разом з індексом.
2. LRU: кожен get/put підвищує `tick`; витіснення — запис з найменшим tick (вільний слот — пріоритетний).
3. `ai_ask_stream` — той самий gate/prompt/валідатор, але тіло зі `stream:true` і `net_http_post_stream`.
4. Драйвер `net_http_post_stream` (per-OS) читає заголовки, далі віддає фрагменти тіла колбеку; chunked-тіло декодує спільний станний `http_chunk_feed` (буфер 8192, розмір шматка hex, трейлери ігноруються).
5. `ai_ask_stream` накопичує NDJSON-рядки, парсить `message.content` кожного і кличе `AiTokenFn` per-token; повний текст + валідатор + джерела — як у ai_ask.
6. Хост-команда: `stream <question...>` — токени друкуються в міру надходження.

## HTTP-сервер і webhook (core/server + platform/crypto)
1. `server_init(s, ai, secret, port)` прив'язує AiCore, ініціалізує журнал (`mem_init(ai->fb.root)`) і копіює секрет (може бути NULL — тоді підпис не перевіряється).
2. `server_handle(s, req, resp, cap)` — чиста маршрутизація без сокетів (тестується фікстурами):
   - `GET /health` → 200 `{"status":"ok","files":N}`;
   - `POST /webhooks/github` → `http_header(req, "X-Hub-Signature")` → `sig_ok`: HMAC-SHA1(secret, body) у hex проти `sha1=<40hex>` (побайтове XOR-порівняння); поганий/відсутній підпис → 401;
   - далі `json_parse` payload → ref/after/commits[0].message → `mem_record("push", summary)` → `ai_reset` (переіндексація) → 200 `{"ok":true,"event":"push","files":N}`;
   - невідомий шлях → 404; непарсний запит → 400.
3. `server_serve(s)` — цикл: `net_listen(port)` (лише 127.0.0.1) → `net_serve_one` (accept + читання до `\r\n\r\n` + Content-Length, таймаут recv 10 с) → `server_handle` → `net_reply` (send + close).
4. `sha1` — FIPS 180-1 (блоки 64 байти, padding до 56/128, big-endian довжина); `hmac_sha1` — RFC 2104 (key>64 → sha1(key), ipad 0x36 / opad 0x5c; буфер зовнішнього проходу завжди ≥84 байти).
5. Хост-команда: `serve [port]` (за замовчуванням 8788; секрет з env `SELLAI_GITHUB_SECRET`).

## Структури
- `Filebase`: `records[1024]` (key,path,used,next_collision), `hash_table[256]`, root, ready, count. Колізії — ланцюжки.
- `Indexer`: `files[512][256]`, `syms[4096]` (name+file), прив'язаний Filebase.
- `AiCore`: Filebase + Indexer + Cache + endpoint + model + ready.
- `Server`: AiCore* + Memory + secret[128] + port + ready. Виділяти у купі.
- `Function`: id, name, description, category, pointer.
- `JsonNode`: type, key, str, num, boolean, child, next.
- `Memory` / `Knowledge`: шлях NDJSON-файлу + ready. Виділяти у купі.
- `Graph`: прив'язаний Indexer + `from/to[512][256]` + count + ready. Виділяти у купі (~256 КБ).
- `Cache`: `e[64]` (key, text, tick, used) + clock. Вбудований в AiCore.
- `HttpChunkFeed`: buf[8192], len, need, in_data, done — стан інкрементального chunked.

## Платформи
`platforms[]`: linux, windows, macos, freebsd, android, ios, symbian (дескриптори).
Реальні драйвери network: Windows (winsock2) і Linux (posix) — post, post_stream, listen, serve_one, reply; process: Windows (CreateProcess) і Linux (fork/execvp); storage: Windows (_mkdir) і Linux (mkdir). Збірка фільтрує чужу ОС (`compile/build.sh`); Makefile відстежує залежності заголовків (-MMD -MP), тож зміна struct-лімітів перезбирає всі залежні об'єкти.