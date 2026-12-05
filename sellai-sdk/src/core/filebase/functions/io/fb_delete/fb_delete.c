// fb_delete — unlink file then unregister / видалення файлу та зняття прив'язки
// Libraries
#include <stdio.h>
// Scripts
#include "core/filebase/functions/io/fb_delete/fb_delete.h"
#include "core/filebase/functions/registry/fb_find_index/fb_find_index.h"
#include "core/filebase/functions/registry/fb_unregister/fb_unregister.h"
SellStatus fb_delete(Filebase *fb, const char *key) {
    if (!fb || !key) return SDK_ERR_INVALID;
    int idx = fb_find_index(fb, key);
    if (idx == FB_INDEX_INVALID) return SDK_ERR_NOT_FOUND;
    if (remove(fb->records[idx].path) != 0) return SDK_ERR_IO;
    return fb_unregister(fb, key);
}
