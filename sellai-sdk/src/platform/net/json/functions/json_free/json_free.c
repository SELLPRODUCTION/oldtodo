// json_free — recursive release / рекурсивне звільнення
// Libraries
#include <stdlib.h>
// Scripts
#include "platform/net/json/functions/json_free/json_free.h"
void json_free(JsonNode *n) {
    while (n) {
        JsonNode *next = n->next;
        json_free(n->child);
        free(n->key);
        free(n->str);
        free(n);
        n = next;
    }
}
