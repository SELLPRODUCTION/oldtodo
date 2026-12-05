// graph_reset — clear edge table / очищення таблиці ребер
// Libraries
// Scripts
#include "core/graph/functions/graph_reset/graph_reset.h"
SellStatus graph_reset(Graph *g) {
    if (!g || !g->ready) return SDK_ERR_INVALID;
    g->count = 0;
    return SDK_OK;
}