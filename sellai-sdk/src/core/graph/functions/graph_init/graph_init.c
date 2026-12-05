// graph_init — bind indexer / прив'язка індексера
// Libraries
// Scripts
#include "core/graph/functions/graph_init/graph_init.h"
SellStatus graph_init(Graph *g, const Indexer *idx) {
    if (!g || !idx || !idx->ready) return SDK_ERR_INVALID;
    g->idx = idx;
    g->count = 0;
    g->ready = 1;
    return SDK_OK;
}