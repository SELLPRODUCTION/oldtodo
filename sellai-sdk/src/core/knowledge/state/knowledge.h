#pragma once
// Libraries
#include "constants/sdk_constants.h"
/* Knowledge — NDJSON notes path / шлях NDJSON-нотаток. Heap allocate / виділяти у купі */
typedef struct {
    char path[SDK_PATH_SIZE * 4];
    int ready;
} Knowledge;