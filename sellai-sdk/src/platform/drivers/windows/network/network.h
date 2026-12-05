#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* net_http_post — HTTP POST via winsock / HTTP POST через winsock */
SellStatus net_http_post(const char *url, const char *body, char *out, size_t cap, int *http_status);
