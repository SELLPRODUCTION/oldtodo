// fb_register — insert or update record / вставка або оновлення запису
// Libraries
#include <string.h>
// Scripts
#include "core/filebase/functions/registry/fb_register/fb_register.h"
#include "core/filebase/functions/registry/fb_find_index/fb_find_index.h"
#include "core/filebase/functions/hash/fb_hash/fb_hash.h"
SellStatus fb_register(Filebase *fb, const char *key, const char *path) {
    if (!fb || !fb->ready || !key || !path || !*key) return SDK_ERR_INVALID;
    if (strlen(key) >= FB_KEY_SIZE || strlen(path) >= FB_PATH_SIZE) return SDK_ERR_FULL;
    int idx = fb_find_index(fb, key);
    if (idx == FB_INDEX_INVALID) {
        if (fb->count >= FB_MAX_RECORDS) return SDK_ERR_FULL;
        for (int i = 0; i < FB_MAX_RECORDS; i++) {
            if (!fb->records[i].used) { idx = i; break; }
        }
        if (idx == FB_INDEX_INVALID) return SDK_ERR_FULL;
        unsigned slot = fb_hash(key) % FB_HASH_SIZE;
        fb->records[idx].next_collision = fb->hash_table[slot];
        fb->hash_table[slot] = idx;
        fb->records[idx].used = 1;
        strncpy(fb->records[idx].key, key, FB_KEY_SIZE - 1);
        fb->count++;
    }
    strncpy(fb->records[idx].path, path, FB_PATH_SIZE - 1);
    fb->records[idx].path[FB_PATH_SIZE - 1] = 0;
    return SDK_OK;
}
