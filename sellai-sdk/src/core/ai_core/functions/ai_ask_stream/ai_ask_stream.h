#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/ai_core/state/ai_core.h"
/* AiTokenFn — per-token callback / колбек кожного токена */
typedef void (*AiTokenFn)(const char *token, void *ud);
/* ai_ask_stream — grounded ask with NDJSON token streaming / питання зі стрімінгом токенів NDJSON */
SellStatus ai_ask_stream(AiCore *ai, const char *question, AiTokenFn on_token, void *ud, char *out, size_t cap);