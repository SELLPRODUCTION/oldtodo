#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* hmac_sha1 — HMAC-SHA1 (20 bytes) / HMAC-SHA1 (20 байтів) */
void hmac_sha1(const void *key, size_t keylen, const void *msg, size_t msglen, unsigned char out[20]);