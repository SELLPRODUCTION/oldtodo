#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/indexer/state/indexer.h"
/* idx_init — bind to filebase / прив'язати до filebase */
SellStatus idx_init(Indexer *idx, Filebase *fb);
