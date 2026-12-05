// fb_read — disk read via registered path / читання з диска за зареєстрованим шляхом
// Libraries
#include <stdio.h>
// Scripts
#include "core/filebase/functions/io/fb_read/fb_read.h"
#include "core/filebase/functions/registry/fb_find_index/fb_find_index.h"
SellStatus fb_read(const Filebase *fb, const char *key, char *buf, size_t cap) {
    if (!fb || !key || !buf || cap == 0) return SDK_ERR_INVALID;
    int idx = fb_find_index(fb, key);
    if (idx == FB_INDEX_INVALID) return SDK_ERR_NOT_FOUND;
    FILE *f = fopen(fb->records[idx].path, "rb");
    if (!f) return SDK_ERR_IO;
    size_t n = fread(buf, 1, cap - 1, f);
    fclose(f);
    buf[n] = 0;
    return SDK_OK;
}
