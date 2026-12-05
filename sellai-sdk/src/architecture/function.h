#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* Function — universal function descriptor / універсальний опис функції */
typedef struct {
    SellID id;
    const char *name;
    const char *description;
    const char *category;
    void *pointer;
} Function;
