// functions.c — core/cache Function[] registry / реєстр Function[] кешу
// Libraries
// Scripts
#include "architecture/structure/core/cache/functions.h"
#include "core/cache/functions/cache_init/cache_init.h"
#include "core/cache/functions/cache_get/cache_get.h"
#include "core/cache/functions/cache_put/cache_put.h"
#include "core/cache/functions/cache_reset/cache_reset.h"
const Function cache_functions[] = {
    { 451, "cache_init", "init LRU / ініціалізація LRU", "core.cache", (void *)cache_init },
    { 452, "cache_get", "LRU lookup / пошук LRU", "core.cache", (void *)cache_get },
    { 453, "cache_put", "insert + evict / вставка + витіснення", "core.cache", (void *)cache_put },
    { 454, "cache_reset", "drop entries / скидання", "core.cache", (void *)cache_reset }
};
const size_t cache_function_count = sizeof cache_functions / sizeof cache_functions[0];