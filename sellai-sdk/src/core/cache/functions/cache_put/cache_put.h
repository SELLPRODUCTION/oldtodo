#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/cache/state/cache.h"
/* cache_put — insert, evict least recently used / вставка з витісненням найдавнішого */
SellStatus cache_put(Cache *c, const char *key, const char *text);