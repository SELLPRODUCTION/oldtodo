#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* sha1 — SHA-1 digest (20 bytes) / SHA-1 дайджест (20 байтів) */
void sha1(const void *data, size_t n, unsigned char out[20]);
/* hmac_sha1 — HMAC-SHA1 (20 bytes) / HMAC-SHA1 (20 байтів) */
void hmac_sha1(const void *key, size_t keylen, const void *msg, size_t msglen, unsigned char out[20]);