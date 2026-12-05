// cache_reset — drop all entries / скидання всіх записів
// Libraries
#include <string.h>
// Scripts
#include "core/cache/functions/cache_reset/cache_reset.h"
SellStatus cache_reset(Cache *c) {
    if (!c) return SDK_ERR_INVALID;
    memset(c, 0, sizeof *c);
    return SDK_OK;
}