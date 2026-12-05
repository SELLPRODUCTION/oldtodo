#pragma once
// Libraries
#include "constants/types.h"
/* vcs_changes — last n commits with changed files / останні n комітів зі зміненими файлами */
SellStatus vcs_changes(const char *root, int n, char *out, size_t outsz);