#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* Platform — OS descriptor / дескриптор ОС */
typedef struct { SellID id; const char *os; const char *architecture; void *drivers; } Platform;
