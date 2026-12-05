// mem_recent — tail of journal / хвіст журналу
// Libraries
#include <stdio.h>
#include <string.h>
// Scripts
#include "core/memory/functions/mem_recent/mem_recent.h"
#include "constants/sdk_constants.h"
SellStatus mem_recent(const Memory *m, int n, char *out, size_t outsz) {
    if (!m || !m->ready || !out || outsz == 0 || n < 1) return SDK_ERR_INVALID;
    out[0] = 0;
    FILE *f = fopen(m->path, "rb");
    if (!f) return SDK_ERR_NOT_FOUND;
    static char buf[SDK_VCS_SIZE];
    size_t len = fread(buf, 1, sizeof buf - 1, f);
    fclose(f);
    buf[len] = 0;
    const char *lines[512];
    size_t count = 0;
    char *p = buf;
    while (*p && count < 512) {
        lines[count++] = p;
        char *nl = strchr(p, '\n');
        if (!nl) break;
        *nl = 0;
        p = nl + 1;
    }
    size_t start = count > (size_t)n ? count - (size_t)n : 0;
    size_t used = 0;
    for (size_t i = start; i < count; i++) {
        size_t l = strlen(lines[i]);
        if (used + l + 2 >= outsz) break;
        memcpy(out + used, lines[i], l);
        used += l;
        out[used++] = '\n';
    }
    out[used] = 0;
    return used ? SDK_OK : SDK_ERR_NOT_FOUND;
}