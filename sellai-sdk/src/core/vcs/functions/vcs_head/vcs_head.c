// vcs_head — short HEAD commit / короткий коміт HEAD
// Libraries
#include <string.h>
// Scripts
#include "core/vcs/functions/vcs_head/vcs_head.h"
#include "core/vcs/functions/vcs_run/vcs_run.h"
static void trim(char *s) {
    size_t n = strlen(s);
    while (n && (s[n - 1] == '\n' || s[n - 1] == '\r')) s[--n] = 0;
}
SellStatus vcs_head(const char *root, char *out, size_t outsz) {
    const char *args[] = { "rev-parse", "--short", "HEAD", NULL };
    SellStatus st = vcs_run(root, args, out, outsz);
    if (st != SDK_OK) return st;
    trim(out);
    return out[0] ? SDK_OK : SDK_ERR_NOT_FOUND;
}