// functions.c — indexer Function[] registry / реєстр Function[] індексера
// Libraries
// Scripts
#include "architecture/structure/core/indexer/functions.h"
#include "core/indexer/functions/idx_init/idx_init.h"
#include "core/indexer/functions/idx_scan/idx_scan.h"
#include "core/indexer/functions/idx_find/idx_find.h"
#include "core/indexer/functions/idx_reset/idx_reset.h"
const Function indexer_functions[] = {
    { 201, "idx_init", "init indexer / ініціалізація", "core.indexer", (void *)idx_init },
    { 202, "idx_scan", "scan tree / скан дерева", "core.indexer", (void *)idx_scan },
    { 203, "idx_find", "ranked search / ранжований пошук", "core.indexer", (void *)idx_find },
    { 204, "idx_reset", "reset / скидання", "core.indexer", (void *)idx_reset }
};
const size_t indexer_function_count = sizeof indexer_functions / sizeof indexer_functions[0];
