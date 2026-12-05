#pragma once
// Libraries
// Scripts
#include "platform/net/json/json.h"
/* accessors / функції доступу */
JsonNode *json_obj_get(const JsonNode *obj, const char *key);
size_t json_arr_size(const JsonNode *arr);
JsonNode *json_arr_get(const JsonNode *arr, size_t i);
const char *json_str(const JsonNode *n);
int json_num(const JsonNode *n, double *out);
