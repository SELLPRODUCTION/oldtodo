# sellai-sdk — Стан і інвентаризація (2026-12-05)

## Готово (перевірено gcc -Werror + 24/24 тестів + живий Ollama + живий git + живий C-сервер)
- constants: types, sdk_constants, filebase_constants.
- core/filebase: init, is_ready, reset, hash, register, unregister, exists, find_index, read, write, delete.
- core/indexer: init, scan, find, reset.
- core/vcs: run, head, changes, show, sync (git CLI через драйвер process, без shell).
- core/memory: init, record, recent, reset (NDJSON-журнал подій).
- core/knowledge: init, add, find, reset (NDJSON-нотатки, токенний скоринг топ-3).
- core/graph: init, build, relations, reset (ребра include/import з індексу).
- core/cache: init, get, put, reset (LRU 64 уривки; інтегрований в ai_ask/ai_reset).
- core/server: init, handle, serve (HTTP-сервер на 127.0.0.1; GET /health; POST /webhooks/github з HMAC-SHA1 верифікацією X-Hub-Signature, запис push у журнал, ai_reset-переіндексація).
- core/ai_core: init, ask (gate + валідатор), ask_stream (NDJSON-стрімінг токенів), reset.
- platform/crypto: sha1 (FIPS 180-1), hmac_sha1 (RFC 2104) — чистий C, без залежностей.
- platform/net/json: parse, free, access, escape.
- platform/net/http: parse_url, dechunk, chunk_feed, parse_request, header (case-insensitive пошук).
- platform/proc: proc.h; platform/fs: fs.h (вибір за ОС).
- platform/drivers: windows/network (winsock: post, post_stream, listen, serve_one, reply), linux/network (posix-дзеркало), windows/process (CreateProcess), linux/process (fork/execvp), windows/storage (_mkdir), linux/storage (mkdir); platforms[]; drivers tables.
- app: app_init, program_init, enviroment_init.
- architecture: Function[] реєстри (filebase 11, indexer 4, ai_core 4, vcs 4, platform.net 13, memory 4, knowledge 4, graph 4, cache 4, server 3, crypto 2 = 57).
- tests: framework + 24 тести (filebase 7, indexer 1, gate 1, json 6, http 2, chunk_feed 1, crypto 2, registry 1, vcs 1, memory/knowledge/graph 1, cache 1, server 1).
- compile: Makefile (-MMD -MP залежності заголовків), build.sh (per-OS filter), project.conf.
- main.c демо-хост (питання + stream + serve [port] + vcs head/sync/changes/show/watch + journal/note/notes/graph); sellai.h парасолька.
- AID: README, ARCHITECTURE, CONVENTIONS, BUILD_AND_TEST, HOW_IT_WORKS, STATUS.

## Заглушки / наступні етапи
- app_start/app_pause/app_stop — повертають SDK_OK без логіки (як SELLDEV).
- TLS-драйвер — ще немає (http:// лише).
- C-сервер слухає лише 127.0.0.1; зовнішній доступ — через наявний ngrok/TS-шлюз (майбутній етап міграції).
- Інші платформи (macos/freebsd/android/ios/symbian) — лише дескриптори, без драйверів.

## Ліміти (інваріанти)
FB_MAX_RECORDS=1024, FB_HASH_SIZE=256, FB_KEY_SIZE=256, FB_PATH_SIZE=256, FB_HASH_SEED=5381,
SDK_MAX_FILES=512, SDK_MAX_SYMS=4096, SDK_MAX_SOURCES=8,
SDK_EXCERPT_SIZE=1200, SDK_PROMPT_SIZE=24000, SDK_ANSWER_SIZE=8192,
SDK_CMD_SIZE=2048, SDK_VCS_SIZE=16000, SDK_TOPIC_SIZE=128, SDK_CACHE_SIZE=64,
SDK_BODY_SIZE=32000, SDK_RESP_SIZE=65536.

## Відомі обмеження
- idx_scan читає перші ~4800 байт файла для символів (excerpt-ліміт).
- Токенізація: alnum + '_', ≥3 символи; короткі слова ігноруються.
- HTTP: лише http:// (без TLS); для зовнішнього LLM через https потрібен TLS-драйвер (наступний етап).
- Валідатор перевіряє розширення .c/.h/.md/.ts; інші типи файлів не валідує.
- vcs_watch — опитування з інтервалом (не миттєво); миттєві події — webhook (TS або C-сервер).
- C-сервер обробляє запити послідовно (один accept за раз), таймаут recv 10 с; це навмисно для локального single-user режиму.
- linux-драйвери перевірені лише оглядом/синтаксично: на цьому ПК немає linux-тулчейну.
- clang з MSVC-таргетом падає на старому ai_ask.c (strncpy deprecated, strtok_r POSIX); clang gnu-target і gcc — чисто.

## Виправлені баги цього етапу
- hmac_sha1: буфер 64+msglen був замалий для зовнішнього проходу (84 байти) при msglen<20 → heap corruption (0xC0000374, недетерміновані падіння тестів). Тепер 64+max(msglen,20).
- FB_KEY_SIZE 64→256: ключі-шляхи ≥64 символів відхилялись fb_register, idx_scan ігнорував статус → файли з довгими шляхами мовчки випадали з графа/уривків (429→512 ребер після фіксу). Регресійний тест fb_long_key.
- net_serve_one спочатку надсилав відповідь до її формування обробником → розділено на net_serve_one (accept+read) і net_reply (send+close).

## Перевірено
- gcc 16.1 MinGW-W64: чиста збірка -Werror, 24/24 тестів ×5 стабільно (SHA1/HMAC вектори FIPS+RFC 2202, server fixture flow, кеш LRU, chunked по 1 байту, vcs, memory/knowledge/graph, long key).
- clang gnu-target: -Werror -fsyntax-only чисто для всіх не-linux джерел включно з crypto/server/драйверами; linux-драйвери локально не компілюються (немає posix-заголовків).
- Живий C-сервер (detached, 127.0.0.1:8788, фікстурне репо): health 200; підписаний push → 200 + запис у журнал; повторний push після додавання файла → files 2→3 (переіндексація працює); поганий підпис 401; відсутній підпис 401; невідомий шлях 404. Сервер зупинено після тесту.
- Живий Ollama: grounded "How does server_handle verify the webhook signature" → точна UA-відповідь про sig_ok/HMAC-SHA1 з джерелами; stream "What does net_reply do" → токени в міру генерації; негативний gate (qqqw blorptastic) → status 4 без LLM.
- Живий репо C:\megatodo: graph 512 ребер; vcs head=420fcd8, changes/show на реальних комітах; note/notes roundtrip; journal порожній до першої push-події (коректний NOT_FOUND).
- Портативність: чиста копія в /tmp, збірка з іншого cwd, 24/24; зовнішній хост лінкується проти sellai.h + libsellai.a → 57 функцій, server/crypto присутні.
- HMAC-SHA1 звірено з незалежним Node crypto (вектори 1, 2, 6, 7 RFC 2202).