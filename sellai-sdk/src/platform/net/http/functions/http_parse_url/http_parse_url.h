#pragma once
// Libraries
// Scripts
#include "platform/net/http/http.h"
/* http_parse_url — host/port/path extraction / видобування host/port/path */
SellStatus http_parse_url(const char *url, char *host, size_t hcap, int *port, char *path, size_t pcap);
