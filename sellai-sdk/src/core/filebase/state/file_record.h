#pragma once
// Libraries
// Scripts
#include "constants/filebase_constants.h"
/* FileRecord — key to path binding / прив'язка ключа до шляху */
typedef struct {
    char key[FB_KEY_SIZE];
    char path[FB_PATH_SIZE];
    int used;
    int next_collision;
} FileRecord;
