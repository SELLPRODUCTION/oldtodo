// fb_init — initialize registry and hash table / ініціалізація реєстру та хеш-таблиці
// Libraries
#include <string.h>
// Scripts
#include "core/filebase/functions/core/fb_init/fb_init.h"
SellStatus fb_init(Filebase *fb, const char *root) {
    if (!fb || !root) return SDK_ERR_INVALID;
    memset(fb, 0, sizeof(*fb));
    for (int i = 0; i < FB_HASH_SIZE; i++) fb->hash_table[i] = FB_INDEX_INVALID;
    for (int i = 0; i < FB_MAX_RECORDS; i++) fb->records[i].next_collision = FB_INDEX_INVALID;
    strncpy(fb->root, root, FB_PATH_SIZE - 1);
    fb->ready = 1;
    return SDK_OK;
}
