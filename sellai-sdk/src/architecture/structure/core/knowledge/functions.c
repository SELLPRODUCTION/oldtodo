// functions.c — knowledge Function[] registry / реєстр Function[] знань
// Libraries
// Scripts
#include "architecture/structure/core/knowledge/functions.h"
#include "core/knowledge/functions/kb_init/kb_init.h"
#include "core/knowledge/functions/kb_add/kb_add.h"
#include "core/knowledge/functions/kb_find/kb_find.h"
#include "core/knowledge/functions/kb_reset/kb_reset.h"
const Function knowledge_functions[] = {
    { 431, "kb_init", "open notes / відкрити нотатки", "core.knowledge", (void *)kb_init },
    { 432, "kb_add", "add note / додати нотатку", "core.knowledge", (void *)kb_add },
    { 433, "kb_find", "search notes / пошук нотаток", "core.knowledge", (void *)kb_find },
    { 434, "kb_reset", "drop notes / скинути нотатки", "core.knowledge", (void *)kb_reset }
};
const size_t knowledge_function_count = sizeof knowledge_functions / sizeof knowledge_functions[0];