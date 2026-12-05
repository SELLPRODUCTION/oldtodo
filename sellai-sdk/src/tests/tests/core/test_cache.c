// test_cache.c — LRU cache unit tests / юніт-тести LRU-кешу
// Libraries
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Scripts
#include "tests/framework/assert.h"
#include "core/cache/state/cache.h"
#include "core/cache/functions/cache_init/cache_init.h"
#include "core/cache/functions/cache_get/cache_get.h"
#include "core/cache/functions/cache_put/cache_put.h"
#include "core/cache/functions/cache_reset/cache_reset.h"
TEST(cache_lru_eviction) {
    Cache *c = malloc(sizeof(Cache));
    ASSERT_NOT_NULL(c);
    ASSERT_EQ(cache_init(c), SDK_OK);
    char buf[SDK_EXCERPT_SIZE];
    ASSERT_EQ(cache_get(c, "k0", buf, sizeof buf), SDK_ERR_NOT_FOUND);
    char key[16];
    for (int i = 0; i < SDK_CACHE_SIZE; i++) {
        snprintf(key, sizeof key, "k%d", i);
        ASSERT_EQ(cache_put(c, key, "text"), SDK_OK);
    }
    ASSERT_EQ(cache_get(c, "k0", buf, sizeof buf), SDK_OK);
    ASSERT_EQ(cache_put(c, "k64", "new"), SDK_OK);
    ASSERT_EQ(cache_get(c, "k1", buf, sizeof buf), SDK_ERR_NOT_FOUND);
    ASSERT_EQ(cache_get(c, "k0", buf, sizeof buf), SDK_OK);
    ASSERT_EQ(cache_get(c, "k64", buf, sizeof buf), SDK_OK);
    ASSERT_STR_EQ(buf, "new");
    ASSERT_EQ(cache_put(c, "k0", "updated"), SDK_OK);
    ASSERT_EQ(cache_get(c, "k0", buf, sizeof buf), SDK_OK);
    ASSERT_STR_EQ(buf, "updated");
    ASSERT_EQ(cache_reset(c), SDK_OK);
    ASSERT_EQ(cache_get(c, "k0", buf, sizeof buf), SDK_ERR_NOT_FOUND);
    free(c);
}