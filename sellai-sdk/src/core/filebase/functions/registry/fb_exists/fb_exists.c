// fb_exists — lookup wrapper / обгортка пошуку
// Libraries
// Scripts
#include "core/filebase/functions/registry/fb_exists/fb_exists.h"
#include "core/filebase/functions/registry/fb_find_index/fb_find_index.h"
int fb_exists(const Filebase *fb, const char *key) { return fb_find_index(fb, key) != FB_INDEX_INVALID; }
