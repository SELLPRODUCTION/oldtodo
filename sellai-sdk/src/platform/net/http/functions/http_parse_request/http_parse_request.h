#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* http_parse_request — split request line, find body / розбір рядка запиту, пошук тіла */
SellStatus http_parse_request(const char *req, char *method, size_t mcap, char *path, size_t pcap, const char **body);