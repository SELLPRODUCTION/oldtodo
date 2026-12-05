# sellai-sdk — Як це працює (покроково, щоб писати соло)

Читай зверху вниз: кожен модуль = що робить, чому, і як додати своє.

## 1. constants — фундамент
`types.h`: `SellID` (uint32_t) і `SellStatus` (enum кодів). Будь-яка функція повертає статус або getter-значення; помилок «тихо» не буває.
`sdk_constants.h` / `filebase_constants.h`: усі ліміти в одному місці. Хочеш більший індекс — міняєш `SDK_MAX_FILES`, а не розкидані числа.

## 2. filebase — сховище «ключ → файл»
Навіщо: AI має читати реальні файли, а не вигадувати. filebase дає перевірену прив'язку ключа (відносний шлях) до абсолютного шляху.
- `fb_init` — обнуляє реєстр, ставить `hash_table[*] = -1`, `ready=1`.
- `fb_hash` — djb2 (`h = h*33 + c`), детермінований.
- `fb_register` — кладе запис у вільний слот, вішає на ланцюжок колізій `hash_table[slot]`.
- `fb_find_index` — іде ланцюжком, порівнює key.
- `fb_read/fb_write/fb_delete` — stdio по зареєстрованому шляху.
Чому ланцюжки, а не відкрита адресація: простота і стабільність індексів при видаленні.

## 3. indexer — що є в коді
- `idx_scan` — рекурсивний обхід (`opendir/readdir`), пропускає `.git`, `node_modules`, `build*`, `dist`, `out`; бере `.c/.h/.md/.ts`.
  Кожен файл: реєструє у filebase + витягує символи (ідентифікатор перед `(`, не keyword).
- `idx_find` — токени запиту (alnum + `_`, ≥3 символи). Рахує score: шлях містить токен +2; символ містить +3; символ == токен +6. Повертає топ-файли.
Чому символи: питання «що робить fb_init» має знайти саме fb_init.c, а не все з «init».

## 4. platform/net — JSON і HTTP без бібліотек
- `json_parse` — рекурсивний спуск: об'єкти/масиви/рядки/числа/bool/null; `\uXXXX` → UTF-8 (включно з surrogate pairs).
- `json_escape` — кодує рядок для тіла запиту (лапки, `\n`, control → `\u00xx`).
- `http_parse_url` — host/port/path з `http://...`.
- `http_dechunk` — декодує `Transfer-Encoding: chunked`.
- `net_http_post` (per-OS) — сокет, send запиту, recv до close, розбір заголовків, статус. Windows: winsock2; Linux: posix.
Чому власний JSON: нуль залежностей = папку можна кинути будь-де.

## 5. ai_core — мозок
`ai_init` — fb_init + idx_init + idx_scan(repo).
`ai_ask` — див. потік у ARCHITECTURE.md. Ключове: **gate до мережі** і **валідатор після**. Це система, не промпт: навіть якщо модель щось вигадає, валідатор помітить неіснуючий файл.
`ai_reset` — повторний скан (після змін у коді).

## 5b. core/vcs — очі в GitHub
Навіщо: SDK має бачити не лише локальні файли, а й те, що відбувається в репозиторії.
- `vcs_run` — єдина точка виклику git: argv `git -C root ...`, NULL-термінований список аргументів (без лічильника — неможливо передати зайвий індекс).
- `proc_run` (per-OS) — виконує argv БЕЗ shell і захоплює stdout+stderr у буфер; лапкування аргументів захищає від ін'єкції.
- `vcs_head` — короткий HEAD; `vcs_changes(n)` — журнал комітів зі зміненими файлами; `vcs_show(ref,path)` — вміст файлу саме на ref; `vcs_sync` — pull --ff-only.
Хост: `sellai-host <repo> changes 5`, `... show HEAD src/x.c`, `... watch 5` (друкує зміну HEAD + останній коміт).
Чому git CLI, а не власний HTTPS: нуль залежностей і TLS не потрібен; миттєвість подій дає webhook (TS-сервер або власний C-сервер, див. 5e), C-watch — автономний режим без мережі.

## 5c. core/memory + core/knowledge + core/graph — пам'ять, знання, зв'язки
Навіщо: AI має пам'ятати події, накопичувати знання і розуміти, який файл від якого залежить — так само, як це робить TS-сервер.
- `memory` — журнал подій `<root>/.sellai-c/memory.ndjson`: `mem_record(type, summary)` дописує рядок JSON з часом; `mem_recent(n)` читає хвіст. Кожен запис екранується `json_escape`, тож лапки/переноси не ламають формат.
- `knowledge` — нотатки `knowledge.ndjson`: `kb_add(topic, content, files)`; `kb_find(query)` розбиває запит на токени (alnum+'_', ≥3) і рахує збіги: topic+3, files+2, content+1; повертає топ-3 як `### topic` + текст.
- `graph` — `graph_build` сканує файли індексу на `#include "`, `from "`, `from '`, `require("`, нормалізує `./`/`../` і будує ребра from→to (ліміт 512, дедуплікація); `graph_relations(path)` показує imports/importedBy.
- Каталог створює драйвер storage `fs_mkdir` (EEXIST — не помилка). Стан Memory/Knowledge/Graph — у купі, як і Indexer.
Хост: `sellai-host <root> journal 10`, `... note "тема" "текст нотатки"`, `... notes "запит"`, `... graph src/x.c`.
Чому NDJSON, а не база: один файл = один рядок події/нотатки; легко дописувати, легко читати хвіст, нуль залежностей; сумісно з журналом TS-сервера за форматом.

## 5d. core/cache + стрімінг відповідей
Навіщо: не читати ті самі файли з диска щоразу і показувати відповідь у міру генерації, а не чекати цілу.
- `cache` — LRU на 64 уривки: `cache_put` витісняє найдавніший за tick, `cache_get` оновлює tick при збігу. `ai_ask` пробує кеш перед `fb_read`; `ai_reset` скидає кеш (файли могли змінитись).
- `http_chunk_feed` — станний декодер chunked: годуй йому байті шматками будь-якого розміру, він сам збирає рядки розмірів і видає тіло через колбек. Спільний для всіх ОС, тестується без мережі.
- `net_http_post_stream` (per-OS драйвер) — як net_http_post, але фрагменти тіла йдуть у колбек одразу з recv; chunked пропускає через http_chunk_feed.
- `ai_ask_stream` — gate і валідатор ті самі, що в ai_ask; тіло запиту зі `stream:true`; NDJSON-рядки Ollama парсяться по мірі надходження, кожен `message.content` → колбек токена + повний буфер.
Хост: `sellai-host <repo> stream "питання"` — токени друкуються в міру генерації.
Чому колбек, а не потік у stdout: SDK — бібліотека; хост сам вирішує, куди дівати токени (консоль, SSE, WebSocket).

## 5e. core/server + platform/crypto — власний webhook-сервер
Навіщо: щоб C SDK сам бачив події GitHub без TS-посередника — автономний режим одним бінарником.
- `sha1` / `hmac_sha1` — чистий C за FIPS 180-1 / RFC 2104. GitHub підписує тіло webhook як `X-Hub-Signature: sha1=<HMAC-SHA1(secret, body)>`; сервер перевіряє це побайтовим XOR-порівнянням (без раннього виходу).
- `http_parse_request` — метод/шлях/тіло з сирого запиту; `http_header` — case-insensitive пошук заголовка (значення закінчується на `\r\n`, тому копіюй через `strcspn`).
- `server_handle` — чиста функція без сокетів: health / webhook / 404. Push-подія → запис у журнал (`mem_record`) → `ai_reset` (переіндексація) → 200 з новою кількістю файлів. Поганий підпис → 401. Тестується фікстурами без мережі.
- `server_serve` — цикл accept: `net_listen` (лише 127.0.0.1), `net_serve_one` (читає запит до кінця за Content-Length, таймаут 10 с), `net_reply` (відповідь + close). Розділення read/reply дає обробнику сформувати відповідь перед відправкою.
Хост: `SELLAI_GITHUB_SECRET=<секрет> sellai-host <repo> serve 8788`.
Чому HMAC власний, а не OpenSSL: нуль залежностей — папку можна кинути будь-де; SHA1 тут — вимога протоколу GitHub, не вибір безпеки.

## 6. app + architecture — дескриптори і реєстр
`app` — AiApp/AiProgram/AiEnviroment як у SELLDEV; init виділяє у купі; start/pause/stop — заглушки (наступний етап).
`architecture` — масиви `Function[]` по підсистемах + `sdk_functions()` агрегує. Це «паспорт»: SDK сам перелічує свої функції (id, name, category, pointer). Додав функцію — додав рядок у реєстр.

## 7. tests — TEST() макрос
`__attribute__((constructor))` реєструє тест до main(). `run_tests()` ганяє всі, рахує fail. Assert-макроси друкують файл:рядок.

---

## Рецепт: додай свою функцію за 5 кроків
1. Створи папку `src/core/<module>/functions/<group>/<my_fn>/`.
2. `<my_fn>.h`: `#pragma once`, `// Libraries`, `// Scripts`, прототип з `SellStatus`.
3. `<my_fn>.c`: модуль-коментар EN/UA, include свого .h, реалізація.
4. Додай рядок у `src/architecture/structure/core/<module>/functions.c` (id, name, desc, category, pointer).
5. Додай `TEST(my_fn_...)` у відповідний test-файл; `bash compile/build.sh` → тести.

## Рецепт: додай драйвер платформи
1. `src/platform/drivers/<os>/network/functions/net_http_post/net_http_post.{c,h}` — реалізуй сигнатуру `net_http_post(url, body, out, cap, &status)`.
2. `src/platform/drivers/<os>/drivers.h/.c` — дескриптори.
3. `compile/build.sh` уже фільтрує чужу ОС; для нової ОС додай гілку `OTHER`.
4. `platform/net/net.h` обирає заголовок за `#if defined(_WIN32)` — додай свою гілку.

## Рецепт: підключи SDK у свій C-проєкт
`#include "sellai.h"`, `AiCore *ai = malloc(sizeof(AiCore)); ai_init(ai, repo, url, model); ai_ask(ai, q, out, sizeof out);`
Include-шляхи: корінь SDK + `src/`. Лінкуй `out/libsellai.a` (Windows: + `-lws2_32`).