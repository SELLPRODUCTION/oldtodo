// vcs_run — git argv runner / виконувач git за argv
// Libraries
#include <string.h>
// Scripts
#include "core/vcs/functions/vcs_run/vcs_run.h"
#include "platform/proc/proc.h"
SellStatus vcs_run(const char *root, const char *const *args, char *out, size_t outsz) {
    if (!root || !root[0] || !args || !out || outsz == 0) return SDK_ERR_INVALID;
    const char *argv[16];
    argv[0] = "git";
    argv[1] = "-C";
    argv[2] = root;
    size_t i = 0;
    for (; args[i]; i++) {
        if (i >= 12) return SDK_ERR_INVALID;
        argv[3 + i] = args[i];
    }
    argv[3 + i] = NULL;
    int code = 0;
    SellStatus st = proc_run(argv, out, outsz, &code);
    if (st != SDK_OK) return st;
    return code == 0 ? SDK_OK : SDK_ERR_IO;
}