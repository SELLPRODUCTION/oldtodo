// functions.c — crypto Function[] registry / реєстр Function[] криптографії
// Libraries
// Scripts
#include "architecture/structure/platform/crypto/functions.h"
#include "platform/crypto/crypto.h"
const Function crypto_functions[] = {
    { 471, "sha1", "SHA-1 digest / дайджест SHA-1", "platform.crypto", (void *)sha1 },
    { 472, "hmac_sha1", "HMAC-SHA1 / HMAC-SHA1", "platform.crypto", (void *)hmac_sha1 }
};
const size_t crypto_function_count = sizeof crypto_functions / sizeof crypto_functions[0];