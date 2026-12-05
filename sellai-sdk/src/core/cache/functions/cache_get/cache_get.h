#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/cache/state/cache.h"
/* cache_get — LRU lookup, refresh on hit / пошук LRU, оновлення при збігу */
SellStatus cache_get(Cache *c, const char *key, char *buf, size_t cap);