#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* AiEnviroment — runtime environment descriptor / дескриптор середовища */
typedef struct { SellID id; const char *name; int isRunning; struct AiApp *app; } AiEnviroment;
