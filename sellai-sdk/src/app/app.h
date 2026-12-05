#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "app/program.h"
#include "app/enviroment.h"
/* AiApp — application descriptor / дескриптор застосунку */
typedef struct AiApp { SellID id; AiProgram *program; AiEnviroment *enviroment; } AiApp;
