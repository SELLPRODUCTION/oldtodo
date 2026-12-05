#pragma once
// Libraries
#include "constants/types.h"
#include "core/memory/state/memory.h"
/* mem_reset — delete journal file / видалити файл журналу */
SellStatus mem_reset(Memory *m);