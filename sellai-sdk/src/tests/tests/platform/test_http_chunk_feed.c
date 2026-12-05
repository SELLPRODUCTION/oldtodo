// test_http_chunk_feed.c — incremental chunked decoder tests / тести інкрементального chunked
// Libraries
#include <string.h>
// Scripts
#include "tests/framework/assert.h"
#include "platform/net/http/functions/http_chunk_feed/http_chunk_feed.h"
typedef struct { char data[256]; size_t len; } Collect;
static void collect(const char *d, size_t n, void *ud) {
    Collect *c = ud;
    if (c->len + n < sizeof c->data) {
        memcpy(c->data + c->len, d, n);
        c->len += n;
        c->data[c->len] = 0;
    }
}
TEST(http_chunk_feed_fragmented) {
    const char *body = "4\r\nWiki\r\n5\r\npedia\r\n0\r\n\r\n";
    HttpChunkFeed f;
    http_chunk_feed_init(&f);
    Collect c;
    memset(&c, 0, sizeof c);
    for (size_t i = 0; body[i]; i++) {
        ASSERT_EQ(http_chunk_feed(&f, body + i, 1, collect, &c), SDK_OK);
    }
    ASSERT_STR_EQ(c.data, "Wikipedia");
    ASSERT_TRUE(f.done);
    const char *ext = "4;name=value\r\nabcd\r\n0\r\n\r\n";
    http_chunk_feed_init(&f);
    memset(&c, 0, sizeof c);
    ASSERT_EQ(http_chunk_feed(&f, ext, strlen(ext), collect, &c), SDK_OK);
    ASSERT_STR_EQ(c.data, "abcd");
    ASSERT_TRUE(f.done);
}