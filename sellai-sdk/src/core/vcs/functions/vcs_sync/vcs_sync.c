// vcs_sync — git pull --ff-only / git pull --ff-only
// Libraries
#include <string.h>
// Scripts
#include "core/vcs/functions/vcs_sync/vcs_sync.h"
#include "core/vcs/functions/vcs_run/vcs_run.h"
static void trim(char *s) {
    size_t n = strlen(s);
    while (n && (s[n - 1] == '\n' || s[n - 1] == '\r')) s[--n] = 0;
}
SellStatus vcs_sync(const char *root, char *out, size_t outsz) {
    const char *args[] = { "pull", "--ff-only", NULL };
    SellStatus st = vcs_run(root, args, out, outsz);
    trim(out);
    return st;
}