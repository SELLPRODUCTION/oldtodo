// cache_init — zero the cache / обнулення кешу
// Libraries
#include <string.h>
// Scripts
#include "core/cache/functions/cache_init/cache_init.h"
SellStatus cache_init(Cache *c) {
    if (!c) return SDK_ERR_INVALID;
    memset(c, 0, sizeof *c);
    return SDK_OK;
}