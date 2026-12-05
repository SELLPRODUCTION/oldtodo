// cache_put — insert with LRU eviction / вставка з LRU-витісненням
// Libraries
#include <stdio.h>
#include <string.h>
// Scripts
#include "core/cache/functions/cache_put/cache_put.h"
SellStatus cache_put(Cache *c, const char *key, const char *text) {
    if (!c || !key || !text) return SDK_ERR_INVALID;
    if (strlen(key) >= SDK_PATH_SIZE || strlen(text) >= SDK_EXCERPT_SIZE) return SDK_ERR_FULL;
    size_t slot = SDK_CACHE_SIZE, lru = SDK_CACHE_SIZE;
    unsigned oldest = 0xFFFFFFFFu;
    for (size_t i = 0; i < SDK_CACHE_SIZE; i++) {
        if (c->e[i].used && strcmp(c->e[i].key, key) == 0) { slot = i; break; }
        if (!c->e[i].used) { if (slot == SDK_CACHE_SIZE) slot = i; continue; }
        if (c->e[i].tick < oldest) { oldest = c->e[i].tick; lru = i; }
    }
    if (slot == SDK_CACHE_SIZE) slot = lru;
    if (slot == SDK_CACHE_SIZE) return SDK_ERR_FULL;
    snprintf(c->e[slot].key, SDK_PATH_SIZE, "%s", key);
    snprintf(c->e[slot].text, SDK_EXCERPT_SIZE, "%s", text);
    c->e[slot].used = 1;
    c->e[slot].tick = ++c->clock;
    return SDK_OK;
}