// net_listen / net_serve_one — posix server side / серверна частина posix
// Libraries
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Scripts
#include "platform/drivers/linux/network/functions/net_listen/net_listen.h"
#include "platform/net/http/functions/http_header/http_header.h"
#include "constants/sdk_constants.h"
SellStatus net_listen(int port, int *fd) {
    if (!fd || port < 1 || port > 65535) return SDK_ERR_INVALID;
    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (s < 0) return SDK_ERR_NET;
    int yes = 1;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);
    struct sockaddr_in a;
    memset(&a, 0, sizeof a);
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    a.sin_port = htons((unsigned short)port);
    if (bind(s, (struct sockaddr *)&a, sizeof a) != 0 || listen(s, 8) != 0) { close(s); return SDK_ERR_NET; }
    *fd = s;
    return SDK_OK;
}
SellStatus net_serve_one(int fd, char *req, size_t cap, int *client) {
    if (!req || cap == 0 || !client) return SDK_ERR_INVALID;
    int c = accept(fd, NULL, NULL);
    if (c < 0) return SDK_ERR_NET;
    struct timeval tv = { 10, 0 };
    setsockopt(c, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof tv);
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
        ssize_t n = recv(c, req + len, cap - 1 - len, 0);
        if (n <= 0) break;
        len += (size_t)n;
    }
    req[len] = 0;
    *client = c;
    return SDK_OK;
}