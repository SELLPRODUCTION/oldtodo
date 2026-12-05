// test_indexer.c — indexer unit tests / юніт-тести індексера
// Libraries
#if defined(_WIN32)
#include <direct.h>
#define MKDIR(p) _mkdir(p)
#define RMDIR(p) _rmdir(p)
#else
#include <sys/stat.h>
#define MKDIR(p) mkdir(p, 0777)
#define RMDIR(p) rmdir(p)
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Scripts
#include "tests/framework/assert.h"
#include "core/filebase/state/filebase.h"
#include "core/filebase/functions/core/fb_init/fb_init.h"
#include "core/indexer/state/indexer.h"
#include "core/indexer/functions/idx_init/idx_init.h"
#include "core/indexer/functions/idx_scan/idx_scan.h"
#include "core/indexer/functions/idx_find/idx_find.h"
#include "core/indexer/functions/idx_reset/idx_reset.h"
static void make_fixture(void) {
    remove("sdk_idx_dir/alpha.c");
    remove("sdk_idx_dir/beta.h");
    RMDIR("sdk_idx_dir");
    MKDIR("sdk_idx_dir");
    FILE *f = fopen("sdk_idx_dir/alpha.c", "wb");
    fputs("int alpha_run(void) { return 1; }\n", f);
    fclose(f);
    f = fopen("sdk_idx_dir/beta.h", "wb");
    fputs("void beta_helper(void);\n", f);
    fclose(f);
}
TEST(idx_scan_and_find) {
    make_fixture();
    Filebase *fb = malloc(sizeof(Filebase));
    Indexer *idx = malloc(sizeof(Indexer));
    fb_init(fb, ".");
    ASSERT_EQ(idx_init(idx, fb), SDK_OK);
    ASSERT_EQ(idx_scan(idx, "sdk_idx_dir"), SDK_OK);
    ASSERT_EQ(idx->file_count, (size_t)2);
    const char *hits[4];
    size_t n = idx_find(idx, "alpha_run", hits, 4);
    ASSERT_TRUE(n >= 1);
    ASSERT_STR_EQ(hits[0], "alpha.c");
    n = idx_find(idx, "zzz_nothing", hits, 4);
    ASSERT_EQ(n, (size_t)0);
    ASSERT_EQ(idx_reset(idx), SDK_OK);
    ASSERT_EQ(idx->file_count, (size_t)0);
    free(idx);
    free(fb);
    remove("sdk_idx_dir/alpha.c");
    remove("sdk_idx_dir/beta.h");
    RMDIR("sdk_idx_dir");
}
