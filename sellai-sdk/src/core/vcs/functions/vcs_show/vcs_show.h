#pragma once
// Libraries
#include "constants/types.h"
/* vcs_show — file content at ref / вміст файлу на ref */
SellStatus vcs_show(const char *root, const char *ref, const char *path, char *out, size_t outsz);