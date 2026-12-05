// graph_build — include/import edges from indexed files / ребра include/import з індексованих файлів
// Libraries
#include <stdio.h>
#include <string.h>
// Scripts
#include "core/graph/functions/graph_build/graph_build.h"
#include "core/filebase/functions/io/fb_read/fb_read.h"
#include "constants/sdk_constants.h"
static void normalize(const char *in, char *out, size_t cap) {
    char comp[SDK_PATH_SIZE][SDK_PATH_SIZE];
    size_t n = 0;
    const char *p = in;
    while (*p && n < SDK_PATH_SIZE) {
        while (*p == '/') p++;
        const char *s = p;
        while (*p && *p != '/') p++;
        size_t l = (size_t)(p - s);
        if (l == 0) continue;
        if (l == 1 && s[0] == '.') continue;
        if (l == 2 && s[0] == '.' && s[1] == '.') { if (n) n--; continue; }
        if (l >= SDK_PATH_SIZE) l = SDK_PATH_SIZE - 1;
        memcpy(comp[n], s, l);
        comp[n][l] = 0;
        n++;
    }
    size_t used = 0;
    out[0] = 0;
    for (size_t i = 0; i < n; i++) {
        int w = snprintf(out + used, cap - used, "%s%s", i ? "/" : "", comp[i]);
        if (w < 0 || (size_t)w >= cap - used) break;
        used += (size_t)w;
    }
}
static int match_file(const Indexer *idx, const char *cand) {
    size_t cl = strlen(cand);
    for (size_t i = 0; i < idx->file_count; i++) {
        const char *f = idx->files[i];
        size_t fl = strlen(f);
        if (strcmp(f, cand) == 0) return (int)i;
        if (fl > cl && f[fl - cl - 1] == '/' && strcmp(f + fl - cl, cand) == 0) return (int)i;
    }
    return -1;
}
static int resolve(const Indexer *idx, const char *file, const char *target) {
    char cand[SDK_PATH_SIZE * 2];
    if (target[0] == '.') {
        char dir[SDK_PATH_SIZE * 2];
        snprintf(dir, sizeof dir, "%s", file);
        char *slash = strrchr(dir, '/');
        if (slash) *slash = 0; else dir[0] = 0;
        char joined[SDK_PATH_SIZE * 3];
        snprintf(joined, sizeof joined, "%s/%s", dir, target);
        normalize(joined, cand, sizeof cand);
    } else {
        normalize(target, cand, sizeof cand);
    }
    return match_file(idx, cand);
}
static void add_edge(Graph *g, const char *from, const char *to) {
    if (g->count >= SDK_MAX_FILES) return;
    for (size_t i = 0; i < g->count; i++)
        if (strcmp(g->from[i], from) == 0 && strcmp(g->to[i], to) == 0) return;
    snprintf(g->from[g->count], SDK_PATH_SIZE, "%s", from);
    snprintf(g->to[g->count], SDK_PATH_SIZE, "%s", to);
    g->count++;
}
SellStatus graph_build(Graph *g) {
    if (!g || !g->ready || !g->idx) return SDK_ERR_INVALID;
    g->count = 0;
    static char text[SDK_EXCERPT_SIZE * 4];
    static const char *pats[] = { "#include \"", "from \"", "from '", "require(\"" };
    for (size_t fi = 0; fi < g->idx->file_count; fi++) {
        const char *file = g->idx->files[fi];
        if (fb_read(g->idx->fb, file, text, sizeof text) != SDK_OK) continue;
        for (size_t pi = 0; pi < sizeof pats / sizeof pats[0]; pi++) {
            const char *p = text;
            while ((p = strstr(p, pats[pi])) != NULL) {
                p += strlen(pats[pi]);
                char q = pats[pi][strlen(pats[pi]) - 1];
                const char *end = strchr(p, q);
                if (!end) break;
                size_t l = (size_t)(end - p);
                if (l > 0 && l < SDK_PATH_SIZE) {
                    char target[SDK_PATH_SIZE];
                    memcpy(target, p, l);
                    target[l] = 0;
                    int ti = resolve(g->idx, file, target);
                    if (ti >= 0 && (size_t)ti != fi) add_edge(g, file, g->idx->files[ti]);
                }
                p = end + 1;
            }
        }
    }
    return SDK_OK;
}