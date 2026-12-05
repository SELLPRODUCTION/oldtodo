#pragma once
// Libraries
#include "constants/types.h"
#include "core/graph/state/graph.h"
/* graph_relations — imports and importedBy for path / імпорти та хто імпортує path */
SellStatus graph_relations(const Graph *g, const char *path, char *out, size_t outsz);