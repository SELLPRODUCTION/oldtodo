#pragma once
// Libraries
#include "constants/types.h"
#include "core/memory/state/memory.h"
/* mem_recent — last n event lines / останні n рядків подій */
SellStatus mem_recent(const Memory *m, int n, char *out, size_t outsz);