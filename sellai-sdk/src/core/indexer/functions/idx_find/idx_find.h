#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/indexer/state/indexer.h"
/* idx_find — ranked file paths for query / ранжовані шляхи файлів для запиту */
size_t idx_find(const Indexer *idx, const char *query, const char **out, size_t cap);
