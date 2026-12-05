#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* http_parse_url — split http URL / розбір http URL */
SellStatus http_parse_url(const char *url, char *host, size_t hcap, int *port, char *path, size_t pcap);
/* http_dechunk — decode chunked body / декодування chunked-тіла */
SellStatus http_dechunk(const char *body, size_t len, char *out, size_t ocap);
