// net_http_post — posix HTTP/1.1 client / posix HTTP/1.1 клієнт
// Libraries
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Scripts
#include "platform/drivers/linux/network/functions/net_http_post/net_http_post.h"
#include "platform/net/http/http.h"
#include "constants/sdk_constants.h"
SellStatus net_http_post(const char *url, const char *body, char *out, size_t cap, int *http_status) {
    if (!url || !body || !out || cap == 0 || !http_status) return SDK_ERR_INVALID;
    *http_status = 0;
    char host[128], path[512];
    int port = 80;
    if (http_parse_url(url, host, sizeof host, &port, path, sizeof path) != SDK_OK) return SDK_ERR_INVALID;
    struct addrinfo hints, *ai = NULL;
    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    char portstr[16];
    snprintf(portstr, sizeof portstr, "%d", port);
    if (getaddrinfo(host, portstr, &hints, &ai) != 0) return SDK_ERR_NET;
    int s = socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
    if (s < 0) { freeaddrinfo(ai); return SDK_ERR_NET; }
    struct timeval tv = { 120, 0 };
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof tv);
    setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof tv);
    if (connect(s, ai->ai_addr, ai->ai_addrlen) != 0) { close(s); freeaddrinfo(ai); return SDK_ERR_NET; }
    freeaddrinfo(ai);
    size_t blen = strlen(body);
    char *req = malloc(blen + 1024);
    if (!req) { close(s); return SDK_ERR_NOMEM; }
    int rn = snprintf(req, blen + 1024,
        "POST %s HTTP/1.1\r\nHost: %s:%d\r\nContent-Type: application/json\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n",
        path, host, port, blen);
    memcpy(req + rn, body, blen);
    size_t total = (size_t)rn + blen, sent = 0;
    while (sent < total) {
        ssize_t n = send(s, req + sent, total - sent, 0);
        if (n <= 0) { free(req); close(s); return SDK_ERR_NET; }
        sent += (size_t)n;
    }
    free(req);
    size_t rcap = 65536, rlen = 0;
    char *resp = malloc(rcap);
    if (!resp) { close(s); return SDK_ERR_NOMEM; }
    for (;;) {
        if (rlen + 4096 >= rcap) {
            rcap *= 2;
            char *nb = realloc(resp, rcap);
            if (!nb) { free(resp); close(s); return SDK_ERR_NOMEM; }
            resp = nb;
        }
        ssize_t n = recv(s, resp + rlen, 4096, 0);
        if (n < 0) { free(resp); close(s); return SDK_ERR_NET; }
        if (n == 0) break;
        rlen += (size_t)n;
    }
    close(s);
    resp[rlen] = 0;
    char *hdr_end = strstr(resp, "\r\n\r\n");
    if (!hdr_end) { free(resp); return SDK_ERR_NET; }
    *http_status = atoi(resp + 9);
    size_t hlen = (size_t)(hdr_end - resp) + 4;
    char *bodyp = resp + hlen;
    size_t blenr = rlen - hlen;
    SellStatus st = SDK_OK;
    if (strstr(resp, "Transfer-Encoding: chunked") || strstr(resp, "transfer-encoding: chunked")) {
        st = http_dechunk(bodyp, blenr, out, cap);
    } else {
        if (blenr >= cap) st = SDK_ERR_FULL;
        else { memcpy(out, bodyp, blenr); out[blenr] = 0; }
    }
    free(resp);
    return st;
}
