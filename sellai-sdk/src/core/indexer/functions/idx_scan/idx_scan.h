#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/indexer/state/indexer.h"
/* idx_scan — walk tree, register files, extract symbols / обхід дерева, реєстрація файлів, символи */
SellStatus idx_scan(Indexer *idx, const char *root);
