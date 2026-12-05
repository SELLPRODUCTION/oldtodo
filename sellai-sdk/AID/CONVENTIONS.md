# sellai-sdk — Конвенції (стиль SELLDEV)

1. **Мова:** чистий C11. Без C++, OOP, сторонніх бібліотек.
2. **Папка-на-функцію:** `src/<layer>/<module>/functions/<group>/<fn_name>/<fn_name>.c` + `.h`.
3. **Заголовки (.h):** перший рядок `#pragma once`; далі блок `// Libraries` (системні include), блок `// Scripts` (локальні include). Кожен include у групі, без голих include.
4. **Реалізації (.c):** перший рядок — модуль-коментар `// <fn> — EN / UA`; далі `// Libraries`, `// Scripts`. Без `#pragma once`.
5. **Двомовність:** коментарі та описи EN + UA.
6. **Статуси:** функції повертають `SellStatus` (або вказівник/число для getter). Жодних тихих fallback.
7. **Пам'ять:** великі структури виділяє викликач у купі (`malloc(sizeof(Filebase))` тощо). Функції не malloc-ять стан модуля.
8. **Буфери:** обмежені копи (`memcpy` + явний `\0`, або `snprintf` з перевіркою), щоб `-Werror=format-truncation/stringop-truncation` проходив.
9. **Тести:** макрос `TEST(name)` (constructor-реєстрація до main), assert-макроси з `assert.h`.
10. **Git:** коміти лише за прямою командою користувача.