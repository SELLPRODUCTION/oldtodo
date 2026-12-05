// functions.c — server Function[] registry / реєстр Function[] сервера
// Libraries
// Scripts
#include "architecture/structure/core/server/functions.h"
#include "core/server/functions/server_init/server_init.h"
#include "core/server/functions/server_handle/server_handle.h"
#include "core/server/functions/server_serve/server_serve.h"
const Function server_functions[] = {
    { 461, "server_init", "wire webhook server / ініціалізація сервера", "core.server", (void *)server_init },
    { 462, "server_handle", "route request / маршрутизація запиту", "core.server", (void *)server_handle },
    { 463, "server_serve", "accept loop / цикл прийому", "core.server", (void *)server_serve }
};
const size_t server_function_count = sizeof server_functions / sizeof server_functions[0];