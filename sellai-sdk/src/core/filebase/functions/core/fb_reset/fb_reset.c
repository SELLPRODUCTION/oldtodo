// fb_reset — reset state / скидання стану
// Libraries
#include <string.h>
// Scripts
#include "core/filebase/functions/core/fb_reset/fb_reset.h"
#include "core/filebase/functions/core/fb_init/fb_init.h"
SellStatus fb_reset(Filebase *fb) {
    if (!fb) return SDK_ERR_INVALID;
    char root[FB_PATH_SIZE];
    strncpy(root, fb->root, FB_PATH_SIZE - 1);
    root[FB_PATH_SIZE - 1] = 0;
    return fb_init(fb, root);
}
