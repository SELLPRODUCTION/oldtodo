#pragma once
// Libraries
#include "constants/types.h"
#include "core/graph/state/graph.h"
/* graph_init — bind indexer / прив'язати індексер */
SellStatus graph_init(Graph *g, const Indexer *idx);