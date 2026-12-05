// hmac_sha1 — RFC 2104 HMAC over SHA-1 / HMAC над SHA-1 за RFC 2104
// Libraries
#include <stdlib.h>
#include <string.h>
// Scripts
#include "platform/crypto/functions/hmac_sha1/hmac_sha1.h"
#include "platform/crypto/functions/sha1/sha1.h"
void hmac_sha1(const void *key, size_t keylen, const void *msg, size_t msglen, unsigned char out[20]) {
    unsigned char k[64];
    memset(k, 0, sizeof k);
    if (keylen > 64) sha1(key, keylen, k);
    else memcpy(k, key, keylen);
    unsigned char pad[64];
    for (int i = 0; i < 64; i++) pad[i] = (unsigned char)(k[i] ^ 0x36);
    unsigned char inner[20];
    /* outer pass needs 84 bytes even for short messages / зовнішній прохід потребує 84 байти навіть для коротких повідомлень */
    size_t need = msglen < 20 ? 20 : msglen;
    unsigned char *buf = malloc(64 + need);
    if (!buf) { memset(out, 0, 20); return; }
    memcpy(buf, pad, 64);
    memcpy(buf + 64, msg, msglen);
    sha1(buf, 64 + msglen, inner);
    for (int i = 0; i < 64; i++) pad[i] = (unsigned char)(k[i] ^ 0x5c);
    memcpy(buf, pad, 64);
    memcpy(buf + 64, inner, 20);
    sha1(buf, 84, out);
    free(buf);
}