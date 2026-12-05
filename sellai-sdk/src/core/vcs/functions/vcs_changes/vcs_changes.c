// vcs_changes — commit log with name-status / журнал комітів зі name-status
// Libraries
#include <stdio.h>
#include <string.h>
// Scripts
#include "core/vcs/functions/vcs_changes/vcs_changes.h"
#include "core/vcs/functions/vcs_run/vcs_run.h"
static void trim(char *s) {
    size_t n = strlen(s);
    while (n && (s[n - 1] == '\n' || s[n - 1] == '\r')) s[--n] = 0;
}
SellStatus vcs_changes(const char *root, int n, char *out, size_t outsz) {
    if (n < 1) n = 1;
    if (n > 50) n = 50;
    char nb[8];
    snprintf(nb, sizeof nb, "%d", n);
    const char *args[] = { "log", "-n", nb, "--name-status", "--pretty=format:%h %ad %s", "--date=short", NULL };
    SellStatus st = vcs_run(root, args, out, outsz);
    if (st != SDK_OK) return st;
    trim(out);
    return out[0] ? SDK_OK : SDK_ERR_NOT_FOUND;
}