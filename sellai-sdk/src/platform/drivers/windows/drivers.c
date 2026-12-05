// drivers.c — Windows driver descriptors / дескриптори драйверів Windows
// Libraries
// Scripts
#include "platform/drivers/windows/drivers.h"
const Driver windows_drivers[] = {
    { 1, "network", "1.0" },
    { 2, "storage", "1.0" },
    { 3, "process", "1.0" }
};
const size_t windows_driver_count = sizeof windows_drivers / sizeof windows_drivers[0];
