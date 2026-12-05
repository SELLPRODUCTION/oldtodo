// kb_find — token-scored note search / пошук нотаток за токенами
// Libraries
#include <stdio.h>
#include <string.h>
#include <ctype.h>
// Scripts
#include "core/knowledge/functions/kb_find/kb_find.h"
#include "platform/net/json/json.h"
#include "constants/sdk_constants.h"
static size_t tokenize(const char *q, char tok[SDK_MAX_TOKENS][SDK_TOKEN_SIZE]) {
    size_t n = 0;
    const char *p = q;
    while (*p && n < SDK_MAX_TOKENS) {
        while (*p && !(isalnum((unsigned char)*p) || *p == '_')) p++;
        const char *s = p;
        while (*p && (isalnum((unsigned char)*p) || *p == '_')) p++;
        size_t l = (size_t)(p - s);
        if (l >= 3 && l < SDK_TOKEN_SIZE) {
            memcpy(tok[n], s, l);
            tok[n][l] = 0;
            n++;
        }
    }
    return n;
}
SellStatus kb_find(const Knowledge *k, const char *query, char *out, size_t outsz) {
    if (!k || !k->ready || !query || !out || outsz == 0) return SDK_ERR_INVALID;
    out[0] = 0;
    char tok[SDK_MAX_TOKENS][SDK_TOKEN_SIZE];
    size_t tn = tokenize(query, tok);
    if (tn == 0) return SDK_ERR_NOT_FOUND;
    FILE *f = fopen(k->path, "rb");
    if (!f) return SDK_ERR_NOT_FOUND;
    static char buf[SDK_VCS_SIZE];
    size_t len = fread(buf, 1, sizeof buf - 1, f);
    fclose(f);
    buf[len] = 0;
    int best_score[3] = { 0, 0, 0 };
    const char *best_line[3] = { NULL, NULL, NULL };
    char *p = buf;
    while (*p) {
        char *nl = strchr(p, '\n');
        if (nl) *nl = 0;
        JsonNode *obj = json_parse(p);
        if (obj) {
            const char *topic = json_str(json_obj_get(obj, "topic"));
            const char *content = json_str(json_obj_get(obj, "content"));
            const char *files = json_str(json_obj_get(obj, "files"));
            int score = 0;
            for (size_t i = 0; i < tn; i++) {
                if (topic && strstr(topic, tok[i])) score += 3;
                if (files && strstr(files, tok[i])) score += 2;
                if (content && strstr(content, tok[i])) score += 1;
            }
            if (score > 0) {
                int slot = -1;
                for (int i = 0; i < 3; i++) if (score > best_score[i]) { slot = i; break; }
                if (slot >= 0) {
                    for (int i = 2; i > slot; i--) { best_score[i] = best_score[i - 1]; best_line[i] = best_line[i - 1]; }
                    best_score[slot] = score;
                    best_line[slot] = p;
                }
            }
            json_free(obj);
        }
        if (!nl) break;
        p = nl + 1;
    }
    size_t used = 0;
    for (int i = 0; i < 3; i++) {
        if (!best_line[i]) continue;
        JsonNode *obj = json_parse(best_line[i]);
        if (!obj) continue;
        const char *topic = json_str(json_obj_get(obj, "topic"));
        const char *content = json_str(json_obj_get(obj, "content"));
        int w = snprintf(out + used, outsz - used, "### %s\n%s\n", topic ? topic : "?", content ? content : "");
        json_free(obj);
        if (w < 0 || (size_t)w >= outsz - used) break;
        used += (size_t)w;
    }
    return used ? SDK_OK : SDK_ERR_NOT_FOUND;
}