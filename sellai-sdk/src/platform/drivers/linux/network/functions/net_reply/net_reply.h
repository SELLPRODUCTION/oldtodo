#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* net_reply — send response and close client / надіслати відповідь і закрити клієнта */
SellStatus net_reply(int client, const char *resp);