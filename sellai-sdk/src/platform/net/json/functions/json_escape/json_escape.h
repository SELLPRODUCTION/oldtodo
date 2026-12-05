#pragma once
// Libraries
// Scripts
#include "platform/net/json/json.h"
/* json_escape — string to JSON literal content / рядок у вміст JSON-літерала */
SellStatus json_escape(const char *in, char *out, size_t cap);
