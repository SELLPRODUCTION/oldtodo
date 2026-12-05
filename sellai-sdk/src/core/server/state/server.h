#pragma once
// Libraries
// Scripts
#include "constants/sdk_constants.h"
#include "core/ai_core/state/ai_core.h"
#include "core/memory/state/memory.h"
/* Server — webhook server state / стан webhook-сервера. Heap allocate / виділяти у купі */
typedef struct {
    AiCore *ai;
    Memory mem;
    char secret[128];
    int port;
    int ready;
} Server;