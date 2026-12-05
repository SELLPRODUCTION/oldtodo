// fb_is_ready — check readiness / перевірка готовності
// Libraries
// Scripts
#include "core/filebase/functions/core/fb_is_ready/fb_is_ready.h"
int fb_is_ready(const Filebase *fb) { return fb && fb->ready; }
