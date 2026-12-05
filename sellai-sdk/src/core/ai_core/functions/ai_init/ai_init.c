// ai_init — wire modules together / зв'язування модулів
// Libraries
#include <string.h>
// Scripts
#include "core/ai_core/functions/ai_init/ai_init.h"
#include "core/filebase/functions/core/fb_init/fb_init.h"
#include "core/indexer/functions/idx_init/idx_init.h"
#include "core/indexer/functions/idx_scan/idx_scan.h"
#include "core/cache/functions/cache_init/cache_init.h"
SellStatus ai_init(AiCore *ai, const char *repo, const char *endpoint, const char *model) {
    if (!ai || !repo || !endpoint || !model) return SDK_ERR_INVALID;
    memset(ai, 0, sizeof(*ai));
    SellStatus st = fb_init(&ai->fb, repo);
    if (st != SDK_OK) return st;
    st = idx_init(&ai->idx, &ai->fb);
    if (st != SDK_OK) return st;
    strncpy(ai->endpoint, endpoint, SDK_URL_SIZE - 1);
    strncpy(ai->model, model, SDK_MODEL_SIZE - 1);
    st = idx_scan(&ai->idx, repo);
    if (st != SDK_OK) return st;
    cache_init(&ai->cache);
    ai->ready = 1;
    return SDK_OK;
}
