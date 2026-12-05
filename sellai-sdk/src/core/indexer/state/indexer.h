#pragma once
// Libraries
// Scripts
#include "constants/sdk_constants.h"
#include "core/filebase/state/filebase.h"
/* Symbol — extracted name with owner file / видобуте ім'я з файлом-власником */
typedef struct { char name[SDK_SYM_SIZE]; char file[SDK_PATH_SIZE]; } Symbol;
/* Indexer — file list + symbols / список файлів + символи. Heap allocate / виділяти у купі */
typedef struct {
    Filebase *fb;
    char files[SDK_MAX_FILES][SDK_PATH_SIZE];
    size_t file_count;
    Symbol syms[SDK_MAX_SYMS];
    size_t sym_count;
    int ready;
} Indexer;
