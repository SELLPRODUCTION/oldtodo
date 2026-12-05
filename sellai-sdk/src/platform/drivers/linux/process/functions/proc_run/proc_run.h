#pragma once
// Libraries
#include "constants/types.h"
/* proc_run — run argv without shell, capture stdout+stderr / виконати argv без shell, захопити stdout+stderr */
SellStatus proc_run(const char *const argv[], char *out, size_t outsz, int *exitcode);