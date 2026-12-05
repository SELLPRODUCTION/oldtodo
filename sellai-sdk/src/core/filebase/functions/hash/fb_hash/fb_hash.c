// fb_hash — djb2 algorithm / алгоритм djb2
// Libraries
// Scripts
#include "core/filebase/functions/hash/fb_hash/fb_hash.h"
#include "constants/filebase_constants.h"
uint32_t fb_hash(const char *key) {
    uint32_t h = FB_HASH_SEED;
    if (!key) return h;
    while (*key) { h = ((h << 5) + h) + (unsigned char)*key++; }
    return h;
}
