#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/server/state/server.h"
/* server_init — wire ai + journal + secret / зв'язування ai, журналу і секрета */
SellStatus server_init(Server *s, AiCore *ai, const char *secret, int port);