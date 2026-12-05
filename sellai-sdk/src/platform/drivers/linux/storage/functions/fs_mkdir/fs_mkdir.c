// fs_mkdir — mkdir wrapper / обгортка mkdir
// Libraries
#include <sys/stat.h>
#include <errno.h>
// Scripts
#include "platform/drivers/linux/storage/functions/fs_mkdir/fs_mkdir.h"
SellStatus fs_mkdir(const char *path) {
    if (!path || !path[0]) return SDK_ERR_INVALID;
    if (mkdir(path, 0777) == 0) return SDK_OK;
    return errno == EEXIST ? SDK_OK : SDK_ERR_IO;
}