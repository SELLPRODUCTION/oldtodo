#pragma once
// Libraries
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
// Scripts
/* SellID — universal entity id / універсальний ідентифікатор сутностей */
typedef uint32_t SellID;
/* SellStatus — result code everywhere / код результату скрізь */
typedef enum {
    SDK_OK = 0,
    SDK_ERR_INVALID = 1,
    SDK_ERR_NOMEM = 2,
    SDK_ERR_IO = 3,
    SDK_ERR_NOT_FOUND = 4,
    SDK_ERR_NET = 5,
    SDK_ERR_JSON = 6,
    SDK_ERR_READY = 7,
    SDK_ERR_FULL = 8
} SellStatus;
