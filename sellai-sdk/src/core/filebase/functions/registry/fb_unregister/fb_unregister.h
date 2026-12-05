#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/filebase/state/filebase.h"
/* fb_unregister — remove binding / зняти прив'язку */
SellStatus fb_unregister(Filebase *fb, const char *key);
