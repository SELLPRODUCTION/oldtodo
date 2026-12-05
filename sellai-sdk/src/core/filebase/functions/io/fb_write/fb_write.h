#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/filebase/state/filebase.h"
/* fb_write — write buffer to bound path / записати буфер у прив'язаний шлях */
SellStatus fb_write(const Filebase *fb, const char *key, const char *buf, size_t len);
