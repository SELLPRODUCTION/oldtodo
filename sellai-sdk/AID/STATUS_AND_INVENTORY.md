# sellai-sdk — Стан і інвентаризація (2026-12-05)

## Готово (перевірено gcc -Werror + 18/18 тестів + живий Ollama + живий git)
- constants: types, sdk_constants, filebase_constants.
- core/filebase: init, is_ready, reset, hash, register, unregister, exists, find_index, read, write, delete.
- core/indexer: init, scan, find, reset.
- core/vcs: run, head, changes, show, sync (git CLI через драйвер process, без shell).
- core/memory: init, record, recent, reset (NDJSON-журнал подій).
- core/knowledge: init, add, find, reset (NDJSON-нотатки, токенний скоринг топ-3).
- core/graph: init, build, relations, reset (ребра include/import з індексу).
- core/ai_core: init, ask (gate + валідатор), reset.
- platform/net/json: parse, free, access, escape.
- platform/net/http: parse_url, dechunk.
- platform/proc: proc.h; platform/fs: fs.h (вибір за ОС).
- platform/drivers: windows/network (winsock), linux/network (posix), windows/process (CreateProcess), linux/process (fork/execvp), windows/storage (_mkdir), linux/storage (mkdir); platforms[]; drivers tables.
- app: app_init, program_init, enviroment_init.
- architecture: Function[] реєстри (filebase 11, indexer 4, ai_core 3, vcs 4, platform.net 6, memory 4, knowledge 4, graph 4 = 40).
- tests: framework + 18 тестів (filebase 6, indexer 1, gate 1, json 6, http 2, registry 1, vcs 1, memory/knowledge/graph 1).
- compile: Makefile (-MMD -MP залежності заголовків), build.sh (per-OS filter), project.conf.
- main.c демо-хост (питання + vcs head/sync/changes/show/watch + journal/note/notes/graph); sellai.h парасолька.
- AID: README, ARCHITECTURE, CONVENTIONS, BUILD_AND_TEST, HOW_IT_WORKS, STATUS.

## Заглушки / наступні етапи
- app_start/app_pause/app_stop — повертають SDK_OK без логіки (як SELLDEV).
- LRU-кеш filebase — ще немає (наступний етап).
- NDJSON-стрімінг — ще немає (зараз non-stream).
- Сервер/webhook — ще немає в C (TS-версія окремо).
- Інші платформи (macos/freebsd/android/ios/symbian) — лише дескриптори, без драйверів.

## Ліміти (інваріанти)
FB_MAX_RECORDS=1024, FB_HASH_SIZE=256, FB_HASH_SEED=5381,
SDK_MAX_FILES=512, SDK_MAX_SYMS=4096, SDK_MAX_SOURCES=8,
SDK_EXCERPT_SIZE=1200, SDK_PROMPT_SIZE=24000, SDK_ANSWER_SIZE=8192,
SDK_CMD_SIZE=2048, SDK_VCS_SIZE=16000, SDK_TOPIC_SIZE=128.

## Відомі обмеження
- idx_scan читає перші ~4800 байт файла для символів (excerpt-ліміт).
- Токенізація: alnum + '_', ≥3 символи; короткі слова ігноруються.
- HTTP: лише http:// (без TLS); для зовнішнього LLM через https потрібен TLS-драйвер (наступний етап).
- Валідатор перевіряє розширення .c/.h/.md/.ts; інші типи файлів не валідує.
- vcs_watch — опитування з інтервалом (не миттєво); миттєві події — webhook TS-сервера.
- linux/process перевірений лише синтаксично/оглядом: на цьому ПК немає linux-тулчейну.
- clang з MSVC-таргетом падає на старому ai_ask.c (strncpy deprecated, strtok_r POSIX); clang gnu-target і gcc — чисто.

## Перевірено
- gcc 16.1 MinGW-W64: чиста збірка -Werror, 18/18 тестів ×5 повторів (включно з vcs на тимчасовому git-репо і memory/knowledge/graph на фіктурі).
- clang gnu-target: -Werror -fsyntax-only чисто для нових memory/knowledge/graph/storage файлів.
- Живий репо C:\megatodo: `graph sellai-sdk/.../kb_find.c` → 351 ребро, коректні imports; раніше `changes 3` показав реальні коміти 3c7b415/e3b1d30, `show HEAD "SELL AI/package.json"` повернув вміст.
- Живі проби note/notes/journal у тимчасовому каталозі: нотатка додалась і знайлась за токеном; порожній журнал → status 4 (NOT_FOUND).
- Живий Ollama (qwen3-coder:30b-a3b-q4_K_M): grounded-відповідь про fb_init з реальними джерелами; негативний gate без виклику LLM.
- Виправлено інкрементальну збірку: Makefile тепер генерує .d (-MMD -MP); зміна заголовка перезбирає залежні об'єкти (перевірено touch knowledge.h → 5 перекомпіляцій).