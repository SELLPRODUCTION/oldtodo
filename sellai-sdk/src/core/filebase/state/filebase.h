#pragma once
// Libraries
// Scripts
#include "constants/filebase_constants.h"
#include "core/filebase/state/file_record.h"
/* Filebase — registry + hash table / реєстр + хеш-таблиця. Allocate on heap / виділяти у купі */
typedef struct {
    FileRecord records[FB_MAX_RECORDS];
    int hash_table[FB_HASH_SIZE];
    char root[FB_PATH_SIZE];
    int ready;
    size_t count;
} Filebase;
