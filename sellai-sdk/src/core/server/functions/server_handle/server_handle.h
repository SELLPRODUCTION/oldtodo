#pragma once
// Libraries
// Scripts
#include "constants/types.h"
#include "core/server/state/server.h"
/* server_handle — route one HTTP request / маршрутизація одного HTTP-запиту */
SellStatus server_handle(Server *s, const char *req, char *resp, size_t cap);