#pragma once
// Libraries
#include "constants/types.h"
#include "core/knowledge/state/knowledge.h"
/* kb_add — append note with file refs / дописати нотатку з прив'язкою до файлів */
SellStatus kb_add(Knowledge *k, const char *topic, const char *content, const char *files);