#pragma once
// Libraries
// Scripts
#include "platform/drivers/linux/network/network.h"
/* net_http_post — Linux transport / транспорт Linux */
SellStatus net_http_post(const char *url, const char *body, char *out, size_t cap, int *http_status);
