// test_filebase.c — filebase unit tests / юніт-тести filebase
// Libraries
#if defined(_WIN32)
#include <direct.h>
#define MKDIR(p) _mkdir(p)
#else
#include <sys/stat.h>
#define MKDIR(p) mkdir(p, 0777)
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Scripts
#include "tests/framework/assert.h"
#include "core/filebase/state/filebase.h"
#include "core/filebase/functions/core/fb_init/fb_init.h"
#include "core/filebase/functions/core/fb_is_ready/fb_is_ready.h"
#include "core/filebase/functions/core/fb_reset/fb_reset.h"
#include "core/filebase/functions/hash/fb_hash/fb_hash.h"
#include "core/filebase/functions/registry/fb_register/fb_register.h"
#include "core/filebase/functions/registry/fb_unregister/fb_unregister.h"
#include "core/filebase/functions/registry/fb_exists/fb_exists.h"
#include "core/filebase/functions/io/fb_read/fb_read.h"
#include "core/filebase/functions/io/fb_write/fb_write.h"
#include "core/filebase/functions/io/fb_delete/fb_delete.h"
TEST(fb_hash_djb2) {
    ASSERT_EQ(fb_hash(""), 5381u);
    ASSERT_EQ(fb_hash("a"), 177670u);
}
TEST(fb_init_ready) {
    Filebase *fb = malloc(sizeof(Filebase));
    ASSERT_NOT_NULL(fb);
    ASSERT_EQ(fb_init(fb, "."), SDK_OK);
    ASSERT_TRUE(fb_is_ready(fb));
    free(fb);
}
TEST(fb_register_find) {
    Filebase *fb = malloc(sizeof(Filebase));
    fb_init(fb, ".");
    ASSERT_EQ(fb_register(fb, "k1", "p1"), SDK_OK);
    ASSERT_TRUE(fb_exists(fb, "k1"));
    ASSERT_EQ(fb_register(fb, "k1", "p2"), SDK_OK);
    ASSERT_EQ(fb->count, (size_t)1);
    ASSERT_EQ(fb_unregister(fb, "k1"), SDK_OK);
    ASSERT_FALSE(fb_exists(fb, "k1"));
    ASSERT_EQ(fb_unregister(fb, "k1"), SDK_ERR_NOT_FOUND);
    free(fb);
}
TEST(fb_collision_chain) {
    Filebase *fb = malloc(sizeof(Filebase));
    fb_init(fb, ".");
    char key[16];
    for (int i = 0; i < 40; i++) { snprintf(key, sizeof key, "key%d", i); ASSERT_EQ(fb_register(fb, key, "p"), SDK_OK); }
    for (int i = 0; i < 40; i++) { snprintf(key, sizeof key, "key%d", i); ASSERT_TRUE(fb_exists(fb, key)); }
    ASSERT_EQ(fb->count, (size_t)40);
    free(fb);
}
TEST(fb_read_write_delete) {
    Filebase *fb = malloc(sizeof(Filebase));
    fb_init(fb, ".");
    const char *path = "sdk_tmp_test.txt";
    ASSERT_EQ(fb_register(fb, "tmp", path), SDK_OK);
    ASSERT_EQ(fb_write(fb, "tmp", "hello", 5), SDK_OK);
    char buf[32];
    ASSERT_EQ(fb_read(fb, "tmp", buf, sizeof buf), SDK_OK);
    ASSERT_STR_EQ(buf, "hello");
    ASSERT_EQ(fb_delete(fb, "tmp"), SDK_OK);
    ASSERT_FALSE(fb_exists(fb, "tmp"));
    free(fb);
}
TEST(fb_reset_keeps_root) {
    Filebase *fb = malloc(sizeof(Filebase));
    fb_init(fb, "rootdir");
    fb_register(fb, "a", "b");
    ASSERT_EQ(fb_reset(fb), SDK_OK);
    ASSERT_STR_EQ(fb->root, "rootdir");
    ASSERT_EQ(fb->count, (size_t)0);
    free(fb);
}
TEST(fb_long_key) {
    Filebase *fb = malloc(sizeof(Filebase));
    fb_init(fb, ".");
    const char *deep = "sellai-sdk/src/core/server/functions/server_handle/server_handle.c";
    ASSERT_TRUE(strlen(deep) > 64);
    ASSERT_EQ(fb_register(fb, deep, "sdk_tmp_long.txt"), SDK_OK);
    ASSERT_TRUE(fb_exists(fb, deep));
    ASSERT_EQ(fb_write(fb, deep, "longkey", 7), SDK_OK);
    char buf[32];
    ASSERT_EQ(fb_read(fb, deep, buf, sizeof buf), SDK_OK);
    ASSERT_STR_EQ(buf, "longkey");
    char maxkey[FB_KEY_SIZE];
    memset(maxkey, 'x', sizeof maxkey - 1);
    maxkey[sizeof maxkey - 1] = 0;
    ASSERT_EQ(fb_register(fb, maxkey, "p"), SDK_OK);
    ASSERT_TRUE(fb_exists(fb, maxkey));
    char overkey[FB_KEY_SIZE + 1];
    memset(overkey, 'y', sizeof overkey - 1);
    overkey[sizeof overkey - 1] = 0;
    ASSERT_EQ(fb_register(fb, overkey, "p"), SDK_ERR_FULL);
    ASSERT_EQ(fb_delete(fb, deep), SDK_OK);
    free(fb);
}
