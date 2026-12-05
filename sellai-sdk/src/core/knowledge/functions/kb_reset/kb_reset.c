// kb_reset — remove notes / видалення нотаток
// Libraries
#include <stdio.h>
// Scripts
#include "core/knowledge/functions/kb_reset/kb_reset.h"
SellStatus kb_reset(Knowledge *k) {
    if (!k || !k->ready) return SDK_ERR_INVALID;
    remove(k->path);
    return SDK_OK;
}