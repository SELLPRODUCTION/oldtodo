#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* HttpChunkFeed — incremental chunked decoder / інкрементальний декодер chunked */
typedef struct {
    char buf[8192];
    size_t len;
    size_t need;
    int in_data;
    int done;
} HttpChunkFeed;
/* http_chunk_feed_init / http_chunk_feed — feed bytes, emit chunk payloads / подача байтів, видача тіла шматків */
void http_chunk_feed_init(HttpChunkFeed *f);
SellStatus http_chunk_feed(HttpChunkFeed *f, const char *data, size_t n, void (*on_data)(const char *, size_t, void *), void *ud);