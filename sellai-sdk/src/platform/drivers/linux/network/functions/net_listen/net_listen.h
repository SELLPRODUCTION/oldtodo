#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* net_listen — bind+listen on 127.0.0.1 / bind+listen на 127.0.0.1 */
SellStatus net_listen(int port, int *fd);
/* net_serve_one — accept + read one request, keep client open / прийняти і прочитати запит, лишити клієнта відкритим */
SellStatus net_serve_one(int fd, char *req, size_t cap, int *client);