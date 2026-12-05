// functions.c — aggregate SDK registry / агрегований реєстр SDK
// Libraries
#include <string.h>
// Scripts
#include "architecture/architecture.h"
#include "architecture/structure/core/filebase/functions.h"
#include "architecture/structure/core/indexer/functions.h"
#include "architecture/structure/core/ai_core/functions.h"
#include "architecture/structure/core/vcs/functions.h"
#include "architecture/structure/core/memory/functions.h"
#include "architecture/structure/core/knowledge/functions.h"
#include "architecture/structure/core/graph/functions.h"
#include "architecture/structure/core/cache/functions.h"
#include "architecture/structure/core/server/functions.h"
#include "architecture/structure/platform/net/functions.h"
#include "architecture/structure/platform/crypto/functions.h"
static Function all[64];
static size_t all_count = 0;
static void add(const Function *src, size_t n) {
    for (size_t i = 0; i < n && all_count < 64; i++) all[all_count++] = src[i];
}
const Function *sdk_functions(size_t *n) {
    if (all_count == 0) {
        add(filebase_functions, filebase_function_count);
        add(indexer_functions, indexer_function_count);
        add(ai_core_functions, ai_core_function_count);
        add(vcs_functions, vcs_function_count);
        add(memory_functions, memory_function_count);
        add(knowledge_functions, knowledge_function_count);
        add(graph_functions, graph_function_count);
        add(cache_functions, cache_function_count);
        add(server_functions, server_function_count);
        add(platform_net_functions, platform_net_function_count);
        add(crypto_functions, crypto_function_count);
    }
    if (n) *n = all_count;
    return all;
}
