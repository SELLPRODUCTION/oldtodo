// http_parse_url — parse http://host[:port]/path / розбір http://host[:port]/path
// Libraries
#include <string.h>
#include <stdlib.h>
// Scripts
#include "platform/net/http/functions/http_parse_url/http_parse_url.h"
SellStatus http_parse_url(const char *url, char *host, size_t hcap, int *port, char *path, size_t pcap) {
    if (!url || !host || !port || !path) return SDK_ERR_INVALID;
    if (strncmp(url, "http://", 7) != 0) return SDK_ERR_INVALID;
    const char *h = url + 7;
    const char *slash = strchr(h, '/');
    const char *colon = strchr(h, ':');
    if (colon && (!slash || colon < slash)) {
        size_t n = (size_t)(colon - h);
        if (n >= hcap) return SDK_ERR_FULL;
        memcpy(host, h, n);
        host[n] = 0;
        *port = atoi(colon + 1);
    } else {
        size_t n = slash ? (size_t)(slash - h) : strlen(h);
        if (n >= hcap) return SDK_ERR_FULL;
        memcpy(host, h, n);
        host[n] = 0;
        *port = 80;
    }
    const char *p = slash ? slash : "/";
    if (strlen(p) >= pcap) return SDK_ERR_FULL;
    strcpy(path, p);
    return SDK_OK;
}
