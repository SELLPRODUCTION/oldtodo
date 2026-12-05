// enviroment_init — allocate environment / виділення середовища
// Libraries
#include <stdlib.h>
// Scripts
#include "app/core/enviroment/enviroment_init/enviroment_init.h"
AiEnviroment *enviroment_init(SellID id, const char *name, struct AiApp *app) {
    AiEnviroment *e = calloc(1, sizeof(AiEnviroment));
    if (!e) return NULL;
    e->id = id;
    e->name = name;
    e->app = app;
    return e;
}
