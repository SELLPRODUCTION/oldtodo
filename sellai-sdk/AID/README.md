# AID — sellai-sdk Knowledge Base & Handover

Ця папка — повний контекст C-SDK `sellai-sdk`: архітектура, конвенції, збірка, покрокове «як це працює» і поточний стан.
Використовуй як єдине першоджерело, щоб розширювати SDK соло.

| Файл | Опис |
|---|---|
| [ARCHITECTURE.md](./ARCHITECTURE.md) | Шари, модулі, структури даних, потік питання. |
| [CONVENTIONS.md](./CONVENTIONS.md) | Стиль SELLDEV: include-групи, двомовні коментарі, папка-на-функцію, C11. |
| [BUILD_AND_TEST.md](./BUILD_AND_TEST.md) | Точні команди збірки/тестів для Windows і Linux. |
| [HOW_IT_WORKS.md](./HOW_IT_WORKS.md) | Покрокове пояснення кожного модуля + рецепти «додай функцію/драйвер». |
| [STATUS_AND_INVENTORY.md](./STATUS_AND_INVENTORY.md) | Що готово, що заглушка, ліміти, наступні етапи. |

## Швидкий старт
```bash
bash compile/build.sh          # lib + host + tests
./out/sdk-tests.exe            # Windows (Linux: ./out/sdk-tests)
./out/sellai-host.exe <repo> "<питання>"
```
Env: `OLLAMA_URL` (default http://127.0.0.1:11434), `SELLAI_MODEL`.

## Ключові домовленості
1. Чистий C11, нуль зовнішніх бібліотек. Windows: `-lws2_32`.
2. Кожна функція = окрема папка `.c/.h`.
3. `.h`: `#pragma once` + `// Libraries` / `// Scripts`. Коментарі EN+UA.
4. Gate і валідатор посилань — детермінований код, не промпт.
5. Великі структури (Filebase/Indexer/AiCore) — лише у купі (malloc).
6. Коміти — лише за прямою командою користувача.