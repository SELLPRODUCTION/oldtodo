// net_http_post — winsock2 HTTP/1.1 client / winsock2 HTTP/1.1 клієнт
// Libraries
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Scripts
#include "platform/drivers/windows/network/functions/net_http_post/net_http_post.h"
#include "platform/net/http/http.h"
#include "constants/sdk_constants.h"
static int wsa_ready = 0;
SellStatus net_http_post(const char *url, const char *body, char *out, size_t cap, int *http_status) {
    if (!url || !body || !out || cap == 0 || !http_status) return SDK_ERR_INVALID;
    *http_status = 0;
    if (!wsa_ready) { WSADATA w; if (WSAStartup(MAKEWORD(2, 2), &w) != 0) return SDK_ERR_NET; wsa_ready = 1; }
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
    SOCKET s = socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
    if (s == INVALID_SOCKET) { freeaddrinfo(ai); return SDK_ERR_NET; }
    DWORD tv = 120000;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (const char *)&tv, sizeof tv);
    setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, (const char *)&tv, sizeof tv);
    if (connect(s, ai->ai_addr, (int)ai->ai_addrlen) != 0) { closesocket(s); freeaddrinfo(ai); return SDK_ERR_NET; }
    freeaddrinfo(ai);
    size_t blen = strlen(body);
    char req[SDK_BODY_SIZE + 1024];
    int rn = snprintf(req, sizeof req,
        "POST %s HTTP/1.1\r\nHost: %s:%d\r\nContent-Type: application/json\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n",
        path, host, port, blen);
    if (rn < 0 || (size_t)rn + blen >= sizeof req) { closesocket(s); return SDK_ERR_FULL; }
    memcpy(req + rn, body, blen);
    size_t total = (size_t)rn + blen;
    size_t sent = 0;
    while (sent < total) {
        int n = send(s, req + sent, (int)(total - sent), 0);
        if (n <= 0) { closesocket(s); return SDK_ERR_NET; }
        sent += (size_t)n;
    }
    size_t rcap = 65536, rlen = 0;
    char *resp = malloc(rcap);
    if (!resp) { closesocket(s); return SDK_ERR_NOMEM; }
    for (;;) {
        if (rlen + 4096 >= rcap) {
            rcap *= 2;
            char *nb = realloc(resp, rcap);
            if (!nb) { free(resp); closesocket(s); return SDK_ERR_NOMEM; }
            resp = nb;
        }
        int n = recv(s, resp + rlen, 4096, 0);
        if (n < 0) { free(resp); closesocket(s); return SDK_ERR_NET; }
        if (n == 0) break;
        rlen += (size_t)n;
    }
    closesocket(s);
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
