// net_http_post_stream — winsock2 streaming POST / winsock2 стрімінговий POST
// Libraries
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Scripts
#include "platform/drivers/windows/network/functions/net_http_post_stream/net_http_post_stream.h"
#include "platform/net/http/http.h"
#include "platform/net/http/functions/http_chunk_feed/http_chunk_feed.h"
#include "constants/sdk_constants.h"
static int wsa_ready_s = 0;
static void emit(char *out, size_t cap, size_t *total, const char *data, size_t n, int chunked, HttpChunkFeed *feed, NetChunkFn fn, void *ud) {
    size_t room = *total < cap - 1 ? cap - 1 - *total : 0;
    size_t cp = n < room ? n : room;
    memcpy(out + *total, data, cp);
    *total += cp;
    out[*total] = 0;
    if (chunked) http_chunk_feed(feed, data, n, fn, ud);
    else fn(data, n, ud);
}
SellStatus net_http_post_stream(const char *url, const char *body, NetChunkFn on_chunk, void *ud, char *out, size_t cap, int *http_status) {
    if (!url || !body || !on_chunk || !out || cap == 0 || !http_status) return SDK_ERR_INVALID;
    *http_status = 0;
    out[0] = 0;
    if (!wsa_ready_s) { WSADATA w; if (WSAStartup(MAKEWORD(2, 2), &w) != 0) return SDK_ERR_NET; wsa_ready_s = 1; }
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
    size_t total_req = (size_t)rn + blen, sent = 0;
    while (sent < total_req) {
        int n = send(s, req + sent, (int)(total_req - sent), 0);
        if (n <= 0) { closesocket(s); return SDK_ERR_NET; }
        sent += (size_t)n;
    }
    char hdr[8192];
    size_t hl = 0;
    char *hdr_end = NULL;
    while (hl < sizeof hdr - 1) {
        int n = recv(s, hdr + hl, (int)(sizeof hdr - 1 - hl), 0);
        if (n <= 0) break;
        hl += (size_t)n;
        hdr[hl] = 0;
        hdr_end = strstr(hdr, "\r\n\r\n");
        if (hdr_end) break;
    }
    if (!hdr_end) { closesocket(s); return SDK_ERR_NET; }
    *http_status = atoi(hdr + 9);
    int chunked = strstr(hdr, "Transfer-Encoding: chunked") != NULL || strstr(hdr, "transfer-encoding: chunked") != NULL;
    HttpChunkFeed feed;
    http_chunk_feed_init(&feed);
    size_t total = 0;
    size_t hlen = (size_t)(hdr_end - hdr) + 4;
    if (hl > hlen) emit(out, cap, &total, hdr + hlen, hl - hlen, chunked, &feed, on_chunk, ud);
    char tmp[4096];
    for (;;) {
        int n = recv(s, tmp, sizeof tmp, 0);
        if (n < 0) { closesocket(s); return SDK_ERR_NET; }
        if (n == 0) break;
        emit(out, cap, &total, tmp, (size_t)n, chunked, &feed, on_chunk, ud);
        if (chunked && feed.done) break;
    }
    closesocket(s);
    return SDK_OK;
}