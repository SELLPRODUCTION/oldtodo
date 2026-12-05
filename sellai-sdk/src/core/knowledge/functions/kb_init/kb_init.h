#pragma once
// Libraries
#include "constants/types.h"
#include "core/knowledge/state/knowledge.h"
/* kb_init — open notes dir under root / відкрити каталог нотаток під root */
SellStatus kb_init(Knowledge *k, const char *root);