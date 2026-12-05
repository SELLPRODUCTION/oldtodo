// functions.c — filebase Function[] registry / реєстр Function[] filebase
// Libraries
// Scripts
#include "architecture/structure/core/filebase/functions.h"
#include "core/filebase/functions/core/fb_init/fb_init.h"
#include "core/filebase/functions/core/fb_is_ready/fb_is_ready.h"
#include "core/filebase/functions/core/fb_reset/fb_reset.h"
#include "core/filebase/functions/hash/fb_hash/fb_hash.h"
#include "core/filebase/functions/registry/fb_register/fb_register.h"
#include "core/filebase/functions/registry/fb_unregister/fb_unregister.h"
#include "core/filebase/functions/registry/fb_exists/fb_exists.h"
#include "core/filebase/functions/registry/fb_find_index/fb_find_index.h"
#include "core/filebase/functions/io/fb_read/fb_read.h"
#include "core/filebase/functions/io/fb_write/fb_write.h"
#include "core/filebase/functions/io/fb_delete/fb_delete.h"
const Function filebase_functions[] = {
    { 101, "fb_init", "init filebase / ініціалізація", "core.filebase", (void *)fb_init },
    { 102, "fb_is_ready", "readiness / готовність", "core.filebase", (void *)fb_is_ready },
    { 103, "fb_reset", "reset / скидання", "core.filebase", (void *)fb_reset },
    { 104, "fb_hash", "djb2 hash / хеш", "core.filebase", (void *)fb_hash },
    { 105, "fb_register", "bind key / прив'язка", "core.filebase", (void *)fb_register },
    { 106, "fb_unregister", "unbind / зняття", "core.filebase", (void *)fb_unregister },
    { 107, "fb_exists", "presence / наявність", "core.filebase", (void *)fb_exists },
    { 108, "fb_find_index", "lookup / пошук", "core.filebase", (void *)fb_find_index },
    { 109, "fb_read", "read file / читання", "core.filebase", (void *)fb_read },
    { 110, "fb_write", "write file / запис", "core.filebase", (void *)fb_write },
    { 111, "fb_delete", "delete file / видалення", "core.filebase", (void *)fb_delete }
};
const size_t filebase_function_count = sizeof filebase_functions / sizeof filebase_functions[0];
