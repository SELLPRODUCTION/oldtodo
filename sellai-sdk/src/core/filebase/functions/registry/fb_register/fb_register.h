#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/filebase/state/filebase.h"
/* fb_register — bind key to path (update if exists) / прив'язати ключ до шляху */
SellStatus fb_register(Filebase *fb, const char *key, const char *path);
