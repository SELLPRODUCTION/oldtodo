#pragma once
// Libraries
// Scripts
#include "constants/sdk_constants.h"
#include "core/filebase/state/filebase.h"
#include "core/indexer/state/indexer.h"
#include "core/cache/state/cache.h"
/* AiCore — pipeline state / стан пайплайна. Heap allocate / виділяти у купі */
typedef struct {
    Filebase fb;
    Indexer idx;
    Cache cache;
    char endpoint[SDK_URL_SIZE];
    char model[SDK_MODEL_SIZE];
    int ready;
} AiCore;
