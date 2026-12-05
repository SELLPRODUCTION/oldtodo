#pragma once
// Libraries
#include "constants/types.h"
/* vcs_sync — fast-forward pull / швидке оновлення pull */
SellStatus vcs_sync(const char *root, char *out, size_t outsz);