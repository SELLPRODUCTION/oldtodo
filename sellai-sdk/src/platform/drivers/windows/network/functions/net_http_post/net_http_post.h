#pragma once
// Libraries
// Scripts
#include "platform/drivers/windows/network/network.h"
/* net_http_post — Windows transport / транспорт Windows */
SellStatus net_http_post(const char *url, const char *body, char *out, size_t cap, int *http_status);
