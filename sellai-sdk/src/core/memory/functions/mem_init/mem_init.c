// mem_init — journal dir + path / каталог журналу + шлях
// Libraries
#include <stdio.h>
#include <string.h>
// Scripts
#include "core/memory/functions/mem_init/mem_init.h"
#include "platform/fs/fs.h"
SellStatus mem_init(Memory *m, const char *root) {
    if (!m || !root || !root[0]) return SDK_ERR_INVALID;
    char dir[SDK_PATH_SIZE * 3];
    snprintf(dir, sizeof dir, "%s/.sellai-c", root);
    SellStatus st = fs_mkdir(dir);
    if (st != SDK_OK) return st;
    snprintf(m->path, sizeof m->path, "%s/memory.ndjson", dir);
    m->ready = 1;
    return SDK_OK;
}