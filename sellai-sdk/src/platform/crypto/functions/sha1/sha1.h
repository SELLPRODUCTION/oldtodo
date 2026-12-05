#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* sha1 — SHA-1 digest (20 bytes) / SHA-1 дайджест (20 байтів) */
void sha1(const void *data, size_t n, unsigned char out[20]);