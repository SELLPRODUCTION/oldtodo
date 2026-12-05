#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* NetChunkFn — body fragment callback / колбек фрагмента тіла */
typedef void (*NetChunkFn)(const char *data, size_t n, void *ud);
/* net_http_post_stream — HTTP POST with fragment callback / HTTP POST з колбеком фрагментів */
SellStatus net_http_post_stream(const char *url, const char *body, NetChunkFn on_chunk, void *ud, char *out, size_t cap, int *http_status);