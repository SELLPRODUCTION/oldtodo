// http_chunk_feed — stateful chunked transfer decoder / станний декодер chunked-передачі
// Libraries
#include <string.h>
#include <stdlib.h>
// Scripts
#include "platform/net/http/functions/http_chunk_feed/http_chunk_feed.h"
void http_chunk_feed_init(HttpChunkFeed *f) {
    if (!f) return;
    memset(f, 0, sizeof *f);
}
SellStatus http_chunk_feed(HttpChunkFeed *f, const char *data, size_t n, void (*on_data)(const char *, size_t, void *), void *ud) {
    if (!f || !data || !on_data) return SDK_ERR_INVALID;
    if (f->done) return SDK_OK;
    if (f->len + n > sizeof f->buf) return SDK_ERR_FULL;
    memcpy(f->buf + f->len, data, n);
    f->len += n;
    for (;;) {
        if (!f->in_data) {
            char *nl = memchr(f->buf, '\n', f->len);
            if (!nl) break;
            size_t used = (size_t)(nl - f->buf) + 1;
            char line[32];
            size_t ll = used < sizeof line ? used : sizeof line - 1;
            memcpy(line, f->buf, ll);
            line[ll] = 0;
            char *semi = strchr(line, ';');
            if (semi) *semi = 0;
            unsigned long sz = strtoul(line, NULL, 16);
            memmove(f->buf, f->buf + used, f->len - used);
            f->len -= used;
            if (sz == 0) { f->done = 1; break; }
            f->need = (size_t)sz;
            f->in_data = 1;
        }
        if (f->in_data) {
            if (f->len < f->need + 2) break;
            on_data(f->buf, f->need, ud);
            size_t used = f->need + 2;
            memmove(f->buf, f->buf + used, f->len - used);
            f->len -= used;
            f->in_data = 0;
        }
    }
    return SDK_OK;
}