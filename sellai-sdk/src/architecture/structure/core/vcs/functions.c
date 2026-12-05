// functions.c — vcs Function[] registry / реєстр Function[] vcs
// Libraries
// Scripts
#include "architecture/structure/core/vcs/functions.h"
#include "core/vcs/functions/vcs_head/vcs_head.h"
#include "core/vcs/functions/vcs_changes/vcs_changes.h"
#include "core/vcs/functions/vcs_show/vcs_show.h"
#include "core/vcs/functions/vcs_sync/vcs_sync.h"
const Function vcs_functions[] = {
    { 401, "vcs_head", "short HEAD / короткий HEAD", "core.vcs", (void *)vcs_head },
    { 402, "vcs_changes", "commit log / журнал комітів", "core.vcs", (void *)vcs_changes },
    { 403, "vcs_show", "file at ref / файл на ref", "core.vcs", (void *)vcs_show },
    { 404, "vcs_sync", "ff pull / ff оновлення", "core.vcs", (void *)vcs_sync }
};
const size_t vcs_function_count = sizeof vcs_functions / sizeof vcs_functions[0];