# Архітектура SELLDEV / AI SDK — нотатки

## Що це і для кого
Дві діаграми для пояснення партнеру (Костянтин) у Discord:
1. `selldev-layers.png` — як влаштований SELLDEV зараз (поточний стан).
2. `ai-sdk-proposal.png` — як AI SDK лягає в той самий шаблон (цільова пропозиція, не реалізовано).

## Джерела доказів
- **high**: `kostyantinkaschko/finaltemplate` (приватний репозиторій = SELLDEV, build-артефакти `SELLDEV.dir`), `AID/ARCHITECTURE.md` (шари 0–6, структури, ліміти), дерево `src/` (407 шляхів). Локальні копії: `.sellai-data/selldev-ARCHITECTURE.md`, `.sellai-data/selldev-README.md`.
- **medium**: відповідність блоків core/platform/compile/app з Discord-чату — підтверджена деревом `src/`.
- **proposal (не доказ)**: уся друга діаграма — проєктне рішення, яке ще належить затвердити. Вузли Ollama і хост — зовнішні, існують.

## Як читати
- Діаграма 1: знизу вгору — L0 константи → L1 filebase → L2 platform → L3 app → L4 runtime; L5 architecture описує все, L6 tests тестує L1. compile/ збирає все. Заглушки позначені явно (app lifecycle — 9 файлів; інші платформи — лише дескриптори в заголовках).
- Діаграма 2: SDK = бібліотека C11 без зовнішніх залежностей; core/ містить 5 модулів (ai_core, indexer, knowledge, memory, graph) за шаблоном filebase (кожна функція = папка .c/.h); platform/ — драйвери network/http і storage; app/ — дескриптори й lifecycle; architecture/ — реєстр Function[]; tests/ — TEST() макрос. LLM поки зовнішній (Ollama), пізніше — власна модель у C.

## Регенерація
```bash
cd "C:/Users/User/Desktop/megatodo/SELL AI/.sellai-data/render"
node render.mjs   # @hpcc-js/wasm-graphviz → SVG, headless Chrome → PNG
```

## Обмеження
- SELLDEV локально відсутній; докази знято з GitHub API 2026-12-05.
- Друга діаграма — пропозиція; імена модулів/функцій можуть змінитися після обговорення з партнером.