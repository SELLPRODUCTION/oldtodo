#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#if defined(_WIN32)
#include "platform/drivers/windows/network/network.h"
#else
#include "platform/drivers/linux/network/network.h"
#endif
/* net_http_post — OS-selected transport / транспорт, обраний за ОС */
