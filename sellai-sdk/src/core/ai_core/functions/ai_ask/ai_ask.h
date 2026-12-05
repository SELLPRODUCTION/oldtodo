#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/ai_core/state/ai_core.h"
/* ai_ask — grounded question pipeline / пайплайн питання з джерелами */
SellStatus ai_ask(AiCore *ai, const char *question, char *out, size_t cap);
