// net_reply — send response and close client (posix) / відповідь і закриття клієнта
// Libraries
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>
// Scripts
#include "platform/drivers/linux/network/functions/net_reply/net_reply.h"
SellStatus net_reply(int client, const char *resp) {
    if (!resp) return SDK_ERR_INVALID;
    size_t rl = strlen(resp), sent = 0;
    while (sent < rl) {
        ssize_t n = send(client, resp + sent, rl - sent, 0);
        if (n <= 0) break;
        sent += (size_t)n;
    }
    close(client);
    return sent == rl ? SDK_OK : SDK_ERR_NET;
}