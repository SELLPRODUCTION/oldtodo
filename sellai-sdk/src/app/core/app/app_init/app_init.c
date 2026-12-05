// app_init — allocate and link / виділення та зв'язування
// Libraries
#include <stdlib.h>
// Scripts
#include "app/core/app/app_init/app_init.h"
AiApp *app_init(SellID id, AiProgram *program, AiEnviroment *enviroment) {
    AiApp *a = calloc(1, sizeof(AiApp));
    if (!a) return NULL;
    a->id = id;
    a->program = program;
    a->enviroment = enviroment;
    if (enviroment) enviroment->app = a;
    return a;
}
