// fb_write — disk write via registered path / запис на диск за зареєстрованим шляхом
// Libraries
#include <stdio.h>
// Scripts
#include "core/filebase/functions/io/fb_write/fb_write.h"
#include "core/filebase/functions/registry/fb_find_index/fb_find_index.h"
SellStatus fb_write(const Filebase *fb, const char *key, const char *buf, size_t len) {
    if (!fb || !key || !buf) return SDK_ERR_INVALID;
    int idx = fb_find_index(fb, key);
    if (idx == FB_INDEX_INVALID) return SDK_ERR_NOT_FOUND;
    FILE *f = fopen(fb->records[idx].path, "wb");
    if (!f) return SDK_ERR_IO;
    size_t n = fwrite(buf, 1, len, f);
    fclose(f);
    return n == len ? SDK_OK : SDK_ERR_IO;
}
