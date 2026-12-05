// http_dechunk — walk chunk sizes / обхід розмірів чанків
// Libraries
#include <string.h>
#include <stdlib.h>
// Scripts
#include "platform/net/http/functions/http_dechunk/http_dechunk.h"
SellStatus http_dechunk(const char *body, size_t len, char *out, size_t ocap) {
    if (!body || !out) return SDK_ERR_INVALID;
    size_t pos = 0, o = 0;
    while (pos < len) {
        const char *nl = memchr(body + pos, '\n', len - pos);
        if (!nl) return SDK_ERR_JSON;
        char line[32];
        size_t ln = (size_t)(nl - (body + pos));
        if (ln >= sizeof line) return SDK_ERR_JSON;
        memcpy(line, body + pos, ln);
        line[ln] = 0;
        unsigned long sz = strtoul(line, NULL, 16);
        pos = (size_t)(nl - body) + 1;
        if (sz == 0) break;
        if (pos + sz > len || o + sz >= ocap) return SDK_ERR_FULL;
        memcpy(out + o, body + pos, sz);
        o += sz;
        pos += sz;
        if (pos + 2 <= len && body[pos] == '\r') pos += 2;
        else if (pos + 1 <= len && body[pos] == '\n') pos += 1;
    }
    out[o] = 0;
    return SDK_OK;
}
