#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* http_header — case-insensitive header lookup / пошук заголовка без урахування регістру */
const char *http_header(const char *req, const char *name);