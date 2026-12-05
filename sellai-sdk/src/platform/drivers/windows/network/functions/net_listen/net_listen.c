// net_listen / net_serve_one — winsock2 server side / серверна частина winsock2
// Libraries
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Scripts
#include "platform/drivers/windows/network/functions/net_listen/net_listen.h"
#include "platform/net/http/functions/http_header/http_header.h"
#include "constants/sdk_constants.h"
static int wsa_ready_l = 0;
SellStatus net_listen(int port, int *fd) {
    if (!fd || port < 1 || port > 65535) return SDK_ERR_INVALID;
    if (!wsa_ready_l) { WSADATA w; if (WSAStartup(MAKEWORD(2, 2), &w) != 0) return SDK_ERR_NET; wsa_ready_l = 1; }
    SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s == INVALID_SOCKET) return SDK_ERR_NET;
    int yes = 1;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, (const char *)&yes, sizeof yes);
    struct sockaddr_in a;
    memset(&a, 0, sizeof a);
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    a.sin_port = htons((unsigned short)port);
    if (bind(s, (struct sockaddr *)&a, sizeof a) != 0 || listen(s, 8) != 0) { closesocket(s); return SDK_ERR_NET; }
    *fd = (int)s;
    return SDK_OK;
}
SellStatus net_serve_one(int fd, char *req, size_t cap, int *client) {
    if (!req || cap == 0 || !client) return SDK_ERR_INVALID;
    SOCKET c = accept((SOCKET)fd, NULL, NULL);
    if (c == INVALID_SOCKET) return SDK_ERR_NET;
    DWORD tv = 10000;
    setsockopt(c, SOL_SOCKET, SO_RCVTIMEO, (const char *)&tv, sizeof tv);
    size_t len = 0;
    for (;;) {
        req[len] = 0;
        char *he = strstr(req, "\r\n\r\n");
        if (he) {
            const char *cl = http_header(req, "Content-Length");
            size_t need = cl ? (size_t)strtoul(cl, NULL, 10) : 0;
            size_t hlen = (size_t)(he - req) + 4;
            if (len >= hlen + need) break;
        }
        if (len >= cap - 1) break;
        int n = recv(c, req + len, (int)(cap - 1 - len), 0);
        if (n <= 0) break;
        len += (size_t)n;
    }
    req[len] = 0;
    *client = (int)c;
    return SDK_OK;
}