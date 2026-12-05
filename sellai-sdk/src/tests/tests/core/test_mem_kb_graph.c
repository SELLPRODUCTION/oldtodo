// test_mem_kb_graph.c — memory/knowledge/graph unit tests / юніт-тести пам'яті, знань, графа
// Libraries
#if defined(_WIN32)
#include <direct.h>
#include <io.h>
#include <sys/stat.h>
#define MKDIR(p) _mkdir(p)
#define RMDIR(p) _rmdir(p)
#define UNPROTECT(p) _chmod(p, _S_IWRITE)
#else
#include <sys/stat.h>
#include <unistd.h>
#define MKDIR(p) mkdir(p, 0777)
#define RMDIR(p) rmdir(p)
#define UNPROTECT(p) chmod(p, 0777)
#endif
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Scripts
#include "tests/framework/assert.h"
#include "constants/sdk_constants.h"
#include "core/filebase/state/filebase.h"
#include "core/filebase/functions/core/fb_init/fb_init.h"
#include "core/indexer/state/indexer.h"
#include "core/indexer/functions/idx_init/idx_init.h"
#include "core/indexer/functions/idx_scan/idx_scan.h"
#include "core/memory/functions/mem_init/mem_init.h"
#include "core/memory/functions/mem_record/mem_record.h"
#include "core/memory/functions/mem_recent/mem_recent.h"
#include "core/memory/functions/mem_reset/mem_reset.h"
#include "core/knowledge/functions/kb_init/kb_init.h"
#include "core/knowledge/functions/kb_add/kb_add.h"
#include "core/knowledge/functions/kb_find/kb_find.h"
#include "core/knowledge/functions/kb_reset/kb_reset.h"
#include "core/graph/state/graph.h"
#include "core/graph/functions/graph_init/graph_init.h"
#include "core/graph/functions/graph_build/graph_build.h"
#include "core/graph/functions/graph_relations/graph_relations.h"
#include "core/graph/functions/graph_reset/graph_reset.h"
static void rmrf(const char *p) {
    DIR *d = opendir(p);
    if (d) {
        struct dirent *e;
        while ((e = readdir(d)) != NULL) {
            if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0) continue;
            char c[512];
            snprintf(c, sizeof c, "%s/%s", p, e->d_name);
            DIR *s = opendir(c);
            if (s) { closedir(s); rmrf(c); }
            else { UNPROTECT(c); remove(c); }
        }
        closedir(d);
    }
    RMDIR(p);
}
TEST(memory_knowledge_graph) {
    rmrf("sdk_mkg_dir");
    MKDIR("sdk_mkg_dir");
    FILE *f = fopen("sdk_mkg_dir/a.c", "wb");
    fputs("#include \"b.h\"\nint mkg_alpha(void) { return 1; }\n", f);
    fclose(f);
    f = fopen("sdk_mkg_dir/b.h", "wb");
    fputs("void mkg_beta(void);\n", f);
    fclose(f);
    char out[SDK_VCS_SIZE];
    Memory *m = malloc(sizeof(Memory));
    Knowledge *k = malloc(sizeof(Knowledge));
    Filebase *fb = malloc(sizeof(Filebase));
    Indexer *idx = malloc(sizeof(Indexer));
    Graph *g = malloc(sizeof(Graph));
    ASSERT_EQ(mem_init(m, "sdk_mkg_dir"), SDK_OK);
    ASSERT_EQ(mem_record(m, "scan", "fixture scan event"), SDK_OK);
    ASSERT_EQ(mem_recent(m, 5, out, sizeof out), SDK_OK);
    ASSERT_TRUE(strstr(out, "fixture scan event") != NULL);
    ASSERT_EQ(kb_init(k, "sdk_mkg_dir"), SDK_OK);
    ASSERT_EQ(kb_add(k, "alpha topic", "mkg_alpha lives in a.c", "a.c"), SDK_OK);
    ASSERT_EQ(kb_find(k, "mkg_alpha", out, sizeof out), SDK_OK);
    ASSERT_TRUE(strstr(out, "alpha topic") != NULL);
    ASSERT_EQ(kb_find(k, "zzz_nothing", out, sizeof out), SDK_ERR_NOT_FOUND);
    fb_init(fb, ".");
    ASSERT_EQ(idx_init(idx, fb), SDK_OK);
    ASSERT_EQ(idx_scan(idx, "sdk_mkg_dir"), SDK_OK);
    ASSERT_EQ(graph_init(g, idx), SDK_OK);
    ASSERT_EQ(graph_build(g), SDK_OK);
    ASSERT_TRUE(g->count >= 1);
    ASSERT_EQ(graph_relations(g, "a.c", out, sizeof out), SDK_OK);
    ASSERT_TRUE(strstr(out, "b.h") != NULL);
    ASSERT_EQ(graph_reset(g), SDK_OK);
    ASSERT_EQ(g->count, (size_t)0);
    ASSERT_EQ(mem_reset(m), SDK_OK);
    ASSERT_EQ(kb_reset(k), SDK_OK);
    free(g);
    free(idx);
    free(fb);
    free(k);
    free(m);
    rmrf("sdk_mkg_dir");
}