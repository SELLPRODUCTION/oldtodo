// graph_relations — imports / importedBy lists / списки імпортів та зворотних імпортів
// Libraries
#include <stdio.h>
#include <string.h>
// Scripts
#include "core/graph/functions/graph_relations/graph_relations.h"
SellStatus graph_relations(const Graph *g, const char *path, char *out, size_t outsz) {
    if (!g || !g->ready || !path || !out || outsz == 0) return SDK_ERR_INVALID;
    out[0] = 0;
    size_t used = 0;
    int w = snprintf(out + used, outsz - used, "imports:");
    if (w < 0 || (size_t)w >= outsz - used) return SDK_ERR_FULL;
    used += (size_t)w;
    int ni = 0;
    for (size_t i = 0; i < g->count; i++) {
        if (strcmp(g->from[i], path) != 0) continue;
        w = snprintf(out + used, outsz - used, " %s", g->to[i]);
        if (w < 0 || (size_t)w >= outsz - used) break;
        used += (size_t)w;
        ni++;
    }
    if (!ni) { used += (size_t)snprintf(out + used, outsz - used, " —"); }
    w = snprintf(out + used, outsz - used, "\nimportedBy:");
    if (w < 0 || (size_t)w >= outsz - used) return SDK_ERR_FULL;
    used += (size_t)w;
    int nb = 0;
    for (size_t i = 0; i < g->count; i++) {
        if (strcmp(g->to[i], path) != 0) continue;
        w = snprintf(out + used, outsz - used, " %s", g->from[i]);
        if (w < 0 || (size_t)w >= outsz - used) break;
        used += (size_t)w;
        nb++;
    }
    if (!nb) { snprintf(out + used, outsz - used, " —"); }
    return (ni || nb) ? SDK_OK : SDK_ERR_NOT_FOUND;
}