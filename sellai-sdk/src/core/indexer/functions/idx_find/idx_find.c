// idx_find — token coverage scoring / оцінка покриття токенами
// Libraries
#include <string.h>
#include <ctype.h>
// Scripts
#include "core/indexer/functions/idx_find/idx_find.h"
static void lower(char *d, size_t cap, const char *s) {
    size_t i = 0;
    for (; s[i] && i < cap - 1; i++) d[i] = (char)tolower((unsigned char)s[i]);
    d[i] = 0;
}
size_t idx_find(const Indexer *idx, const char *query, const char **out, size_t cap) {
    if (!idx || !query || !out || cap == 0) return 0;
    char tokens[SDK_MAX_TOKENS][SDK_TOKEN_SIZE];
    size_t tn = 0;
    const char *p = query;
    while (*p && tn < SDK_MAX_TOKENS) {
        while (*p && !isalnum((unsigned char)*p) && *p != '_') p++;
        size_t n = 0;
        while (p[n] && (isalnum((unsigned char)p[n]) || p[n] == '_')) n++;
        if (n >= 3) {
            char raw[SDK_TOKEN_SIZE];
            if (n >= SDK_TOKEN_SIZE) n = SDK_TOKEN_SIZE - 1;
            memcpy(raw, p, n);
            raw[n] = 0;
            lower(tokens[tn], SDK_TOKEN_SIZE, raw);
            tn++;
        }
        p += n;
    }
    if (tn == 0) return 0;
    int score[SDK_MAX_FILES];
    memset(score, 0, sizeof score);
    for (size_t f = 0; f < idx->file_count; f++) {
        char lp[SDK_PATH_SIZE];
        lower(lp, SDK_PATH_SIZE, idx->files[f]);
        for (size_t t = 0; t < tn; t++) if (strstr(lp, tokens[t])) score[f] += 2;
    }
    for (size_t s = 0; s < idx->sym_count; s++) {
        int hit = 0;
        char ln[SDK_SYM_SIZE];
        lower(ln, SDK_SYM_SIZE, idx->syms[s].name);
        for (size_t t = 0; t < tn; t++) {
            if (strcmp(ln, tokens[t]) == 0) { hit = 6; } else if (strstr(ln, tokens[t])) { hit = 3; } else hit = 0;
                if (hit) {
                for (size_t f = 0; f < idx->file_count; f++) {
                    if (strcmp(idx->files[f], idx->syms[s].file) == 0) { score[f] += hit; break; }
                }
            }
        }
    }
    size_t n = 0;
    for (size_t pick = 0; pick < cap; pick++) {
        int best = -1;
        for (size_t f = 0; f < idx->file_count; f++) {
            if (score[f] > 0 && (best < 0 || score[f] > score[best])) best = (int)f;
        }
        if (best < 0) break;
        out[n++] = idx->files[best];
        score[best] = 0;
    }
    return n;
}
