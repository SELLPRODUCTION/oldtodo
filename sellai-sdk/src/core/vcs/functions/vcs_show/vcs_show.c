// vcs_show — git show ref:path / git show ref:path
// Libraries
#include <stdio.h>
#include <string.h>
// Scripts
#include "core/vcs/functions/vcs_show/vcs_show.h"
#include "core/vcs/functions/vcs_run/vcs_run.h"
#include "constants/sdk_constants.h"
SellStatus vcs_show(const char *root, const char *ref, const char *path, char *out, size_t outsz) {
    if (!ref || !ref[0] || !path || !path[0]) return SDK_ERR_INVALID;
    // leading dash would become a git option / початковий дефіс став би опцією git
    if (ref[0] == '-' || path[0] == '-' || strchr(ref, ':')) return SDK_ERR_INVALID;
    char spec[SDK_PATH_SIZE * 2];
    snprintf(spec, sizeof spec, "%s:%s", ref, path);
    const char *args[] = { "show", spec, NULL };
    return vcs_run(root, args, out, outsz);
}