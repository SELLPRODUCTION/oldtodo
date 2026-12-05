// server_init — wire ai + journal + secret / зв'язування ai, журналу і секрета
// Libraries
#include <stdio.h>
#include <string.h>
// Scripts
#include "core/server/functions/server_init/server_init.h"
#include "core/memory/functions/mem_init/mem_init.h"
SellStatus server_init(Server *s, AiCore *ai, const char *secret, int port) {
    if (!s || !ai || !ai->ready || port < 1 || port > 65535) return SDK_ERR_INVALID;
    memset(s, 0, sizeof *s);
    SellStatus st = mem_init(&s->mem, ai->fb.root);
    if (st != SDK_OK) return st;
    s->ai = ai;
    if (secret) snprintf(s->secret, sizeof s->secret, "%s", secret);
    s->port = port;
    s->ready = 1;
    return SDK_OK;
}