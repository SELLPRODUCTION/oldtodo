// http_parse_request — request line + body pointer / рядок запиту + вказівник тіла
// Libraries
#include <string.h>
// Scripts
#include "platform/net/http/functions/http_parse_request/http_parse_request.h"
SellStatus http_parse_request(const char *req, char *method, size_t mcap, char *path, size_t pcap, const char **body) {
    if (!req || !method || !path || !body || mcap == 0 || pcap == 0) return SDK_ERR_INVALID;
    const char *sp1 = strchr(req, ' ');
    if (!sp1) return SDK_ERR_INVALID;
    const char *sp2 = strchr(sp1 + 1, ' ');
    if (!sp2) return SDK_ERR_INVALID;
    size_t ml = (size_t)(sp1 - req), pl = (size_t)(sp2 - sp1 - 1);
    if (ml == 0 || ml >= mcap || pl == 0 || pl >= pcap) return SDK_ERR_FULL;
    memcpy(method, req, ml);
    method[ml] = 0;
    memcpy(path, sp1 + 1, pl);
    path[pl] = 0;
    const char *hdr_end = strstr(req, "\r\n\r\n");
    *body = hdr_end ? hdr_end + 4 : NULL;
    return SDK_OK;
}