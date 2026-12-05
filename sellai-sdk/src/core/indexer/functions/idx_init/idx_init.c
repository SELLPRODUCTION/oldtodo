// idx_init — zero state / обнулення стану
// Libraries
#include <string.h>
// Scripts
#include "core/indexer/functions/idx_init/idx_init.h"
SellStatus idx_init(Indexer *idx, Filebase *fb) {
    if (!idx || !fb) return SDK_ERR_INVALID;
    memset(idx, 0, sizeof(*idx));
    idx->fb = fb;
    idx->ready = 1;
    return SDK_OK;
}
