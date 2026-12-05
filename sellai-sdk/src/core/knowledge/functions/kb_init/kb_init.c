// kb_init — notes dir + path / каталог нотаток + шлях
// Libraries
#include <stdio.h>
// Scripts
#include "core/knowledge/functions/kb_init/kb_init.h"
#include "platform/fs/fs.h"
SellStatus kb_init(Knowledge *k, const char *root) {
    if (!k || !root || !root[0]) return SDK_ERR_INVALID;
    char dir[SDK_PATH_SIZE * 3];
    snprintf(dir, sizeof dir, "%s/.sellai-c", root);
    SellStatus st = fs_mkdir(dir);
    if (st != SDK_OK) return st;
    snprintf(k->path, sizeof k->path, "%s/knowledge.ndjson", dir);
    k->ready = 1;
    return SDK_OK;
}