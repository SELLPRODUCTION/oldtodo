// ai_reset — reset index and storage / скидання індексу та сховища
// Libraries
// Scripts
#include "core/ai_core/functions/ai_reset/ai_reset.h"
#include "core/filebase/functions/core/fb_reset/fb_reset.h"
#include "core/indexer/functions/idx_reset/idx_reset.h"
#include "core/indexer/functions/idx_scan/idx_scan.h"
#include "core/cache/functions/cache_reset/cache_reset.h"
SellStatus ai_reset(AiCore *ai) {
    if (!ai || !ai->ready) return SDK_ERR_READY;
    SellStatus st = fb_reset(&ai->fb);
    if (st != SDK_OK) return st;
    st = idx_reset(&ai->idx);
    if (st != SDK_OK) return st;
    cache_reset(&ai->cache);
    return idx_scan(&ai->idx, ai->fb.root);
}
