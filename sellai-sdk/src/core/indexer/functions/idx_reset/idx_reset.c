// idx_reset — clear counters / обнулення лічильників
// Libraries
// Scripts
#include "core/indexer/functions/idx_reset/idx_reset.h"
SellStatus idx_reset(Indexer *idx) {
    if (!idx) return SDK_ERR_INVALID;
    idx->file_count = 0;
    idx->sym_count = 0;
    return SDK_OK;
}
