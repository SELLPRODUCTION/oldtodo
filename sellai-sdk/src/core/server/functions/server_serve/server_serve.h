#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/server/state/server.h"
/* server_serve — blocking accept loop / блокуючий цикл прийому */
SellStatus server_serve(Server *s);