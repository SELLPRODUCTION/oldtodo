# sellai-sdk — Стан і інвентаризація (2026-12-05)

## Готово (перевірено gcc -Werror + 16/16 тестів + живий Ollama)
- constants: types, sdk_constants, filebase_constants.
- core/filebase: init, is_ready, reset, hash, register, unregister, exists, find_index, read, write, delete.
- core/indexer: init, scan, find, reset.
- core/ai_core: init, ask (gate + валідатор), reset.
- platform/net/json: parse, free, access, escape.
- platform/net/http: parse_url, dechunk.
- platform/drivers: windows/network (winsock), linux/network (posix); platforms[]; drivers tables.
- app: app_init, program_init, enviroment_init.
- architecture: Function[] реєстри (filebase 11, indexer 4, ai_core 3, platform.net 6 = 24).
- tests: framework + 16 тестів (filebase 6, indexer 1, gate 1, json 6, http 2, registry 1).
- compile: Makefile, build.sh (per-OS filter), project.conf.
- main.c демо-хост; sellai.h парасолька.
- AID: README, ARCHITECTURE, CONVENTIONS, BUILD_AND_TEST, HOW_IT_WORKS, STATUS.

## Заглушки / наступні етапи
- app_start/app_pause/app_stop — повертають SDK_OK без логіки (як SELLDEV).
- LRU-кеш filebase — ще немає (наступний етап).
- core/knowledge, core/memory, core/graph — ще немає.
- NDJSON-стрімінг — ще немає (зараз non-stream).
- Сервер/webhook — ще немає в C (TS-версія окремо).
- Інші платформи (macos/freebsd/android/ios/symbian) — лише дескриптори, без драйверів.

## Ліміти (інваріанти)
FB_MAX_RECORDS=1024, FB_HASH_SIZE=256, FB_HASH_SEED=5381,
SDK_MAX_FILES=512, SDK_MAX_SYMS=4096, SDK_MAX_SOURCES=8,
SDK_EXCERPT_SIZE=1200, SDK_PROMPT_SIZE=24000, SDK_ANSWER_SIZE=8192.

## Відомі обмеження
- idx_scan читає перші ~4800 байт файла для символів (excerpt-ліміт).
- Токенізація: alnum + '_', ≥3 символи; короткі слова ігноруються.
- HTTP: лише http:// (без TLS); для зовнішнього LLM через https потрібен TLS-драйвер (наступний етап).
- Валідатор перевіряє розширення .c/.h/.md/.ts; інші типи файлів не валідує.

## Перевірено
- gcc 16.1 MinGW-W64: збірка -Werror чисто, 16/16 тестів.
- Живий Ollama (qwen3-coder:30b-a3b-q4_K_M): grounded-відповідь про fb_init з реальними джерелами; негативний gate без виклику LLM.