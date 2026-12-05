#pragma once
// Libraries
#include "constants/types.h"
#include "core/memory/state/memory.h"
/* mem_init — open journal dir under root / відкрити каталог журналу під root */
SellStatus mem_init(Memory *m, const char *root);