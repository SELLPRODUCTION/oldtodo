#pragma once
// Libraries
// Scripts
#include "constants/sdk_constants.h"
/* CacheEntry — one cached excerpt / один кешований уривок */
typedef struct {
    char key[SDK_PATH_SIZE];
    char text[SDK_EXCERPT_SIZE];
    unsigned tick;
    int used;
} CacheEntry;
/* Cache — LRU over excerpts / LRU над уривками. Heap allocate / виділяти у купі */
typedef struct {
    CacheEntry e[SDK_CACHE_SIZE];
    unsigned clock;
} Cache;