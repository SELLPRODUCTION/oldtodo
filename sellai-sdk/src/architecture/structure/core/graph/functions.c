// functions.c — graph Function[] registry / реєстр Function[] графа
// Libraries
// Scripts
#include "architecture/structure/core/graph/functions.h"
#include "core/graph/functions/graph_init/graph_init.h"
#include "core/graph/functions/graph_build/graph_build.h"
#include "core/graph/functions/graph_relations/graph_relations.h"
#include "core/graph/functions/graph_reset/graph_reset.h"
const Function graph_functions[] = {
    { 441, "graph_init", "bind indexer / прив'язати індексер", "core.graph", (void *)graph_init },
    { 442, "graph_build", "build edges / побудувати ребра", "core.graph", (void *)graph_build },
    { 443, "graph_relations", "imports of file / імпорти файла", "core.graph", (void *)graph_relations },
    { 444, "graph_reset", "drop edges / скинути ребра", "core.graph", (void *)graph_reset }
};
const size_t graph_function_count = sizeof graph_functions / sizeof graph_functions[0];