#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/filebase/state/filebase.h"
/* fb_read — read bound file into buffer / прочитати прив'язаний файл у буфер */
SellStatus fb_read(const Filebase *fb, const char *key, char *buf, size_t cap);
