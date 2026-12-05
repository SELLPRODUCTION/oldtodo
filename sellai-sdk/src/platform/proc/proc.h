#pragma once
// Libraries
#include "constants/types.h"
#if defined(_WIN32)
#include "platform/drivers/windows/process/process.h"
#else
#include "platform/drivers/linux/process/process.h"
#endif
/* proc_run — OS-selected process transport / транспорт процесів, обраний за ОС */