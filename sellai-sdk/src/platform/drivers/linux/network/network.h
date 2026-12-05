#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* net_http_post — HTTP POST via posix sockets / HTTP POST через posix-сокети */
SellStatus net_http_post(const char *url, const char *body, char *out, size_t cap, int *http_status);
/* NetChunkFn — body fragment callback / колбек фрагмента тіла */
typedef void (*NetChunkFn)(const char *data, size_t n, void *ud);
/* net_http_post_stream — streaming POST via posix / стрімінговий POST через posix */
SellStatus net_http_post_stream(const char *url, const char *body, NetChunkFn on_chunk, void *ud, char *out, size_t cap, int *http_status);
/* net_listen — bind+listen on 127.0.0.1 / bind+listen на 127.0.0.1 */
SellStatus net_listen(int port, int *fd);
/* net_serve_one — accept + read one request / прийняти і прочитати один запит */
SellStatus net_serve_one(int fd, char *req, size_t cap, int *client);
/* net_reply — send response and close client / надіслати відповідь і закрити клієнта */
SellStatus net_reply(int client, const char *resp);
