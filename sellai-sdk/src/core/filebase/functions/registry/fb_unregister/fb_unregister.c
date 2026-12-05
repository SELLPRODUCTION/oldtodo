// fb_unregister — unlink from chain / вилучення з ланцюжка
// Libraries
#include <string.h>
// Scripts
#include "core/filebase/functions/registry/fb_unregister/fb_unregister.h"
#include "core/filebase/functions/hash/fb_hash/fb_hash.h"
SellStatus fb_unregister(Filebase *fb, const char *key) {
    if (!fb || !key) return SDK_ERR_INVALID;
    unsigned slot = fb_hash(key) % FB_HASH_SIZE;
    int i = fb->hash_table[slot], prev = FB_INDEX_INVALID;
    while (i != FB_INDEX_INVALID) {
        if (fb->records[i].used && strcmp(fb->records[i].key, key) == 0) {
            if (prev == FB_INDEX_INVALID) fb->hash_table[slot] = fb->records[i].next_collision;
            else fb->records[prev].next_collision = fb->records[i].next_collision;
            memset(&fb->records[i], 0, sizeof(fb->records[i]));
            fb->records[i].next_collision = FB_INDEX_INVALID;
            fb->count--;
            return SDK_OK;
        }
        prev = i;
        i = fb->records[i].next_collision;
    }
    return SDK_ERR_NOT_FOUND;
}
