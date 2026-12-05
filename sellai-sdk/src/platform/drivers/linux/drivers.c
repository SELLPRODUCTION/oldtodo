// drivers.c — Linux driver descriptors / дескриптори драйверів Linux
// Libraries
// Scripts
#include "platform/drivers/linux/drivers.h"
const Driver linux_drivers[] = {
    { 1, "network", "1.0" },
    { 2, "storage", "1.0" },
    { 3, "cli", "1.0" },
    { 4, "process", "1.0" }
};
const size_t linux_driver_count = sizeof linux_drivers / sizeof linux_drivers[0];
