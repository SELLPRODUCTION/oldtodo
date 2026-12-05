// fs_mkdir — _mkdir wrapper / обгортка _mkdir
// Libraries
#include <direct.h>
#include <errno.h>
// Scripts
#include "platform/drivers/windows/storage/functions/fs_mkdir/fs_mkdir.h"
SellStatus fs_mkdir(const char *path) {
    if (!path || !path[0]) return SDK_ERR_INVALID;
    if (_mkdir(path) == 0) return SDK_OK;
    return errno == EEXIST ? SDK_OK : SDK_ERR_IO;
}