#pragma once
// Libraries
#include "constants/types.h"
#include "core/memory/state/memory.h"
/* mem_record — append event line / дописати рядок події */
SellStatus mem_record(Memory *m, const char *type, const char *summary);