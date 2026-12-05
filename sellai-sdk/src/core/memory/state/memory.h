#pragma once
// Libraries
#include "constants/sdk_constants.h"
/* Memory — NDJSON event journal path / шлях NDJSON-журналу подій. Heap allocate / виділяти у купі */
typedef struct {
    char path[SDK_PATH_SIZE * 4];
    int ready;
} Memory;