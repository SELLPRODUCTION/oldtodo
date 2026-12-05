#pragma once
// Libraries
#include "constants/types.h"
#include "core/knowledge/state/knowledge.h"
/* kb_find — top notes by query tokens / топ нотаток за токенами запиту */
SellStatus kb_find(const Knowledge *k, const char *query, char *out, size_t outsz);