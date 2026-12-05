#pragma once
// Libraries
#include "constants/types.h"
#if defined(_WIN32)
#include "platform/drivers/windows/storage/storage.h"
#else
#include "platform/drivers/linux/storage/storage.h"
#endif
/* fs_mkdir — OS-selected mkdir / mkdir, обраний за ОС */