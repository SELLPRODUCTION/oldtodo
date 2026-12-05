// fb_find_index — walk collision chain / обхід ланцюжка колізій
// Libraries
#include <string.h>
// Scripts
#include "core/filebase/functions/registry/fb_find_index/fb_find_index.h"
#include "core/filebase/functions/hash/fb_hash/fb_hash.h"
int fb_find_index(const Filebase *fb, const char *key) {
    if (!fb || !key) return FB_INDEX_INVALID;
    int i = fb->hash_table[fb_hash(key) % FB_HASH_SIZE];
    while (i != FB_INDEX_INVALID) {
        if (fb->records[i].used && strcmp(fb->records[i].key, key) == 0) return i;
        i = fb->records[i].next_collision;
    }
    return FB_INDEX_INVALID;
}
