// mem_reset — remove journal / видалення журналу
// Libraries
#include <stdio.h>
// Scripts
#include "core/memory/functions/mem_reset/mem_reset.h"
SellStatus mem_reset(Memory *m) {
    if (!m || !m->ready) return SDK_ERR_INVALID;
    remove(m->path);
    return SDK_OK;
}