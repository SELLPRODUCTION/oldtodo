// cache_get — LRU lookup / пошук у LRU
// Libraries
#include <string.h>
// Scripts
#include "core/cache/functions/cache_get/cache_get.h"
SellStatus cache_get(Cache *c, const char *key, char *buf, size_t cap) {
    if (!c || !key || !buf || cap == 0) return SDK_ERR_INVALID;
    for (size_t i = 0; i < SDK_CACHE_SIZE; i++) {
        if (!c->e[i].used || strcmp(c->e[i].key, key) != 0) continue;
        c->e[i].tick = ++c->clock;
        size_t l = strlen(c->e[i].text);
        if (l >= cap) return SDK_ERR_FULL;
        memcpy(buf, c->e[i].text, l + 1);
        return SDK_OK;
    }
    return SDK_ERR_NOT_FOUND;
}