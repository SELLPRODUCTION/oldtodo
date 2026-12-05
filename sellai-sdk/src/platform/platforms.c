// platforms.c — supported OS table / таблиця підтримуваних ОС
// Libraries
// Scripts
#include "platform/platforms.h"
const Platform platforms[] = {
    { 1, "linux", "x86_64", NULL },
    { 2, "windows", "x86_64", NULL },
    { 3, "macos", "arm64", NULL },
    { 4, "freebsd", "x86_64", NULL },
    { 5, "android", "arm64", NULL },
    { 6, "ios", "arm64", NULL },
    { 7, "symbian", "arm", NULL }
};
const size_t platform_count = sizeof platforms / sizeof platforms[0];
