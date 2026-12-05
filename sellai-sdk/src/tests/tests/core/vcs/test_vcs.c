// test_vcs.c — vcs unit tests on a temp git repo / юніт-тести vcs на тимчасовому git-репо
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
#include "platform/proc/proc.h"
#include "core/vcs/functions/vcs_head/vcs_head.h"
#include "core/vcs/functions/vcs_changes/vcs_changes.h"
#include "core/vcs/functions/vcs_show/vcs_show.h"
#include "core/vcs/functions/vcs_sync/vcs_sync.h"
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
static int run(const char *const *args, size_t n) {
    const char *argv[16];
    for (size_t i = 0; i < n; i++) argv[i] = args[i];
    argv[n] = NULL;
    char out[4096];
    int code = 0;
    if (proc_run(argv, out, sizeof out, &code) != SDK_OK) return -1;
    return code;
}
TEST(vcs_git_awareness) {
    rmrf("sdk_vcs_dir");
    MKDIR("sdk_vcs_dir");
    const char *init[] = { "git", "init", "-q", "sdk_vcs_dir" };
    if (run(init, 4) != 0) {
        printf("[skip] git unavailable\n");
        rmrf("sdk_vcs_dir");
        return;
    }
    const char *email[] = { "git", "-C", "sdk_vcs_dir", "config", "user.email", "sdk@test" };
    const char *name[] = { "git", "-C", "sdk_vcs_dir", "config", "user.name", "sdk" };
    run(email, 6);
    run(name, 6);
    FILE *f = fopen("sdk_vcs_dir/alpha.c", "wb");
    fputs("int vcs_alpha(void) { return 7; }\n", f);
    fclose(f);
    const char *add[] = { "git", "-C", "sdk_vcs_dir", "add", "alpha.c" };
    const char *commit[] = { "git", "-C", "sdk_vcs_dir", "commit", "-q", "-m", "vcs fixture" };
    ASSERT_EQ(run(add, 5), 0);
    ASSERT_EQ(run(commit, 7), 0);
    char out[SDK_VCS_SIZE];
    ASSERT_EQ(vcs_head("sdk_vcs_dir", out, sizeof out), SDK_OK);
    ASSERT_TRUE(strlen(out) >= 7);
    ASSERT_EQ(vcs_changes("sdk_vcs_dir", 5, out, sizeof out), SDK_OK);
    ASSERT_TRUE(strstr(out, "alpha.c") != NULL);
    ASSERT_TRUE(strstr(out, "vcs fixture") != NULL);
    ASSERT_EQ(vcs_show("sdk_vcs_dir", "HEAD", "alpha.c", out, sizeof out), SDK_OK);
    ASSERT_TRUE(strstr(out, "vcs_alpha") != NULL);
    ASSERT_EQ(vcs_show("sdk_vcs_dir", "-x", "alpha.c", out, sizeof out), SDK_ERR_INVALID);
    ASSERT_TRUE(vcs_sync("sdk_vcs_dir", out, sizeof out) != SDK_OK);
    rmrf("sdk_vcs_dir");
}