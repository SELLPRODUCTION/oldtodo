// kb_add — NDJSON note append / допис нотатки у NDJSON
// Libraries
#include <stdio.h>
// Scripts
#include "core/knowledge/functions/kb_add/kb_add.h"
#include "platform/net/json/json.h"
#include "constants/sdk_constants.h"
SellStatus kb_add(Knowledge *k, const char *topic, const char *content, const char *files) {
    if (!k || !k->ready || !topic || !content) return SDK_ERR_INVALID;
    char et[SDK_TOPIC_SIZE], ec[SDK_ANSWER_SIZE], ef[SDK_PATH_SIZE * 2];
    if (json_escape(topic, et, sizeof et) != SDK_OK) return SDK_ERR_INVALID;
    if (json_escape(content, ec, sizeof ec) != SDK_OK) return SDK_ERR_INVALID;
    if (json_escape(files ? files : "", ef, sizeof ef) != SDK_OK) return SDK_ERR_INVALID;
    FILE *f = fopen(k->path, "ab");
    if (!f) return SDK_ERR_IO;
    fprintf(f, "{\"topic\":\"%s\",\"content\":\"%s\",\"files\":\"%s\"}\n", et, ec, ef);
    fclose(f);
    return SDK_OK;
}