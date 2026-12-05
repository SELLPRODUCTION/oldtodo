# SELL AI C SDK (sellai-sdk) — дизайн

Дата: 2026-12-05. Стан: затверджено користувачем у чаті («в цілому мені все подобається», «створи ти»).
Мова: чистий C11, нуль зовнішніх залежностей. Стиль: шаблон SELLDEV (kostyantinkaschko/finaltemplate, AID/CONVENTIONS.md).

## Мета
Одна портативна папка `megatodo/sellai-sdk/`, яку можна кинути в будь-який репозиторій і користуватися:
бібліотека AI (питання → пошук по коду → Ollama → відповідь із перевіреними джерелами) + демо-хост + доки,
щоб користувач пізніше міг розширювати систему соло.

## Структура
- `src/constants/` — SellID (uint32_t), SellStatus enum, ліміти (SDK_MAX_FILES, FB_* тощо).
- `src/core/filebase/` — сховище ключ→файл: state + functions/{core,hash,registry,io}. LRU-кеш — наступний етап.
- `src/core/indexer/` — обхід каталогів, символи з .c/.h/.md, покриття запиту; реєструє файли у filebase.
- `src/core/ai_core/` — ai_init/ai_ask/ai_reset: детермінований gate → prompt із джерелами → HTTP → JSON → валідатор посилань.
- `src/platform/` — Platform/Driver дескриптори, таблиця ОС; `drivers/{windows,linux}/network/` — HTTP/1.1 клієнт (winsock2 / posix); `net/json/` — мінімальний JSON парсер+ескейп.
- `src/app/` — AiApp/AiProgram/AiEnviroment + init; app_start/pause/stop — заглушки (як SELLDEV).
- `src/architecture/` — Function{id,name,description,category,pointer}; реєстри Function[] по підсистемах.
- `src/tests/` — framework (TEST() constructor-макрос, assert-макроси) + юніт-тести filebase/indexer/gate/json.
- `compile/` — Makefile (gcc/clang, -std=c11 -Wall -Wextra -Werror), build.sh (linux/windows), project.conf.
- `main.c` — демо-хост CLI: repo path + питання; env OLLAMA_URL/SELLAI_MODEL.
- `sellai.h` — парасольковий заголовок.
- `AID/` — README, ARCHITECTURE, CONVENTIONS, BUILD_AND_TEST, HOW_IT_WORKS (покрокове UA-пояснення + рецепти «додай функцію/драйвер»), STATUS_AND_INVENTORY.

## Конвенції (SELLDEV)
#pragma once у .h; блоки `// Libraries` / `// Scripts`; коментарі EN+UA; C11 без зовнішніх бібліотек;
кожна функція = окрема папка з .c/.h; жодних include без групи.

## Потік даних
question → idx_find (токени по шляхах/символах) → gate: 0 джерел = SDK_ERR_NOT_FOUND без мережі →
fb_read джерел → prompt (system UA + excerpts, ліміт символів) → net_http_post Ollama /api/chat (non-stream) →
json_parse → валідатор: path-подібні токени відповіді мають існувати в індексі (інакше blocked-список) →
answer + sources + SellStatus.

## Помилки
SellStatus скрізь; жодних тихих fallback; мережеві/JSON-помилки повертаються явно.

## Портативність
Папка самодостатня: build.sh збирає libsellai.a з будь-якого cwd; хост може додати src/ у свій include і
компілювати сирці своїм CMake/Make. Windows: ws2_32; Linux: posix. Санітайзери — опція на Linux.

## Перевірка
gcc + clang збірка -Werror; юніт-тести; демо-хост: реальне питання до Ollama про megatodo + негативний gate.

## Наступні етапи (не MVP)
knowledge/memory/graph, LRU-кеш, NDJSON-стрімінг, сервер/webhook, C-модель замість Ollama.