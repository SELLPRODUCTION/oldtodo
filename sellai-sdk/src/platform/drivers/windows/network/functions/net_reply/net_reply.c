// net_reply — send response and close client (winsock) / відповідь і закриття клієнта
// Libraries
#include <winsock2.h>
#include <string.h>
// Scripts
#include "platform/drivers/windows/network/functions/net_reply/net_reply.h"
SellStatus net_reply(int client, const char *resp) {
    if (!resp) return SDK_ERR_INVALID;
    size_t rl = strlen(resp), sent = 0;
    while (sent < rl) {
        int n = send((SOCKET)client, resp + sent, (int)(rl - sent), 0);
        if (n <= 0) break;
        sent += (size_t)n;
    }
    closesocket((SOCKET)client);
    return sent == rl ? SDK_OK : SDK_ERR_NET;
}