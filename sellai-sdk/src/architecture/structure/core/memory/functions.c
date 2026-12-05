// functions.c — memory Function[] registry / реєстр Function[] пам'яті
// Libraries
// Scripts
#include "architecture/structure/core/memory/functions.h"
#include "core/memory/functions/mem_init/mem_init.h"
#include "core/memory/functions/mem_record/mem_record.h"
#include "core/memory/functions/mem_recent/mem_recent.h"
#include "core/memory/functions/mem_reset/mem_reset.h"
const Function memory_functions[] = {
    { 421, "mem_init", "open journal / відкрити журнал", "core.memory", (void *)mem_init },
    { 422, "mem_record", "append event / дописати подію", "core.memory", (void *)mem_record },
    { 423, "mem_recent", "tail events / хвіст подій", "core.memory", (void *)mem_recent },
    { 424, "mem_reset", "drop journal / скинути журнал", "core.memory", (void *)mem_reset }
};
const size_t memory_function_count = sizeof memory_functions / sizeof memory_functions[0];