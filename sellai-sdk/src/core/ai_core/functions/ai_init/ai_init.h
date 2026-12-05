#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/ai_core/state/ai_core.h"
/* ai_init — init storage, index, scan repo / ініціалізація сховища, індексу, скан репо */
SellStatus ai_init(AiCore *ai, const char *repo, const char *endpoint, const char *model);
