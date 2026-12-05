#pragma once
// Libraries
#include "constants/types.h"
/* vcs_run — git -C root <args... NULL> without shell / git -C root <args... NULL> без shell */
SellStatus vcs_run(const char *root, const char *const *args, char *out, size_t outsz);