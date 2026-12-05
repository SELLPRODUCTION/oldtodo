// server_serve — blocking accept loop / блокуючий цикл прийому
// Libraries
#include <stdio.h>
#include <string.h>
// Scripts
#include "core/server/functions/server_serve/server_serve.h"
#include "core/server/functions/server_handle/server_handle.h"
#include "platform/net/net.h"
#include "constants/sdk_constants.h"
SellStatus server_serve(Server *s) {
    if (!s || !s->ready) return SDK_ERR_INVALID;
    int fd = -1;
    SellStatus st = net_listen(s->port, &fd);
    if (st != SDK_OK) return st;
    printf("sellai-c server on 127.0.0.1:%d (webhook secret %s)\n", s->port, s->secret[0] ? "on" : "off");
    fflush(stdout);
    static char req[SDK_RESP_SIZE];
    char resp[4096];
    for (;;) {
        int client = -1;
        if (net_serve_one(fd, req, sizeof req, &client) != SDK_OK) continue;
        server_handle(s, req, resp, sizeof resp);
        net_reply(client, resp);
        printf("%.*s\n", (int)strcspn(req, "\r\n"), req);
        fflush(stdout);
    }
}