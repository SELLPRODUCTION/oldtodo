// program_init — allocate metadata / виділення метаданих
// Libraries
#include <stdlib.h>
// Scripts
#include "app/core/program/program_init/program_init.h"
AiProgram *program_init(SellID id, const char *name, const char *version) {
    AiProgram *p = calloc(1, sizeof(AiProgram));
    if (!p) return NULL;
    p->id = id;
    p->name = name;
    p->version = version;
    return p;
}
