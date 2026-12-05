// json_access — tree navigation / навігація деревом
// Libraries
#include <string.h>
// Scripts
#include "platform/net/json/functions/json_access/json_access.h"
JsonNode *json_obj_get(const JsonNode *obj, const char *key) {
    if (!obj || obj->type != JSON_OBJ || !key) return NULL;
    for (JsonNode *c = obj->child; c; c = c->next) if (c->key && strcmp(c->key, key) == 0) return c;
    return NULL;
}
size_t json_arr_size(const JsonNode *arr) {
    if (!arr || arr->type != JSON_ARR) return 0;
    size_t n = 0;
    for (JsonNode *c = arr->child; c; c = c->next) n++;
    return n;
}
JsonNode *json_arr_get(const JsonNode *arr, size_t i) {
    if (!arr || arr->type != JSON_ARR) return NULL;
    size_t k = 0;
    for (JsonNode *c = arr->child; c; c = c->next, k++) if (k == i) return c;
    return NULL;
}
const char *json_str(const JsonNode *n) { return n && n->type == JSON_STR ? n->str : NULL; }
int json_num(const JsonNode *n, double *out) {
    if (!n || n->type != JSON_NUM || !out) return 0;
    *out = n->num;
    return 1;
}
