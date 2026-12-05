#pragma once
// Libraries
#include "constants/sdk_constants.h"
#include "core/indexer/state/indexer.h"
/* Graph — include/import edges / ребра include/import. Heap allocate / виділяти у купі */
typedef struct {
    const Indexer *idx;
    char from[SDK_MAX_FILES][SDK_PATH_SIZE];
    char to[SDK_MAX_FILES][SDK_PATH_SIZE];
    size_t count;
    int ready;
} Graph;