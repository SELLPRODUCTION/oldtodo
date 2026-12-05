#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* JsonType — node kinds / види вузлів */
typedef enum { JSON_NULL, JSON_BOOL, JSON_NUM, JSON_STR, JSON_ARR, JSON_OBJ } JsonType;
/* JsonNode — parse tree / дерево розбору */
typedef struct JsonNode {
    JsonType type;
    char *key;
    char *str;
    double num;
    int boolean;
    struct JsonNode *child;
    struct JsonNode *next;
} JsonNode;
/* json_parse / json_free — parse and release / розбір і звільнення */
JsonNode *json_parse(const char *text);
void json_free(JsonNode *n);
/* accessors / доступ */
JsonNode *json_obj_get(const JsonNode *obj, const char *key);
size_t json_arr_size(const JsonNode *arr);
JsonNode *json_arr_get(const JsonNode *arr, size_t i);
const char *json_str(const JsonNode *n);
int json_num(const JsonNode *n, double *out);
/* json_escape — encode string for JSON body / кодування рядка для JSON-тіла */
SellStatus json_escape(const char *in, char *out, size_t cap);
