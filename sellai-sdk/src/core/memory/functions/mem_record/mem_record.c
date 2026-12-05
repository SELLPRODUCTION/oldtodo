// mem_record — NDJSON append / допис у NDJSON
// Libraries
#include <stdio.h>
#include <time.h>
// Scripts
#include "core/memory/functions/mem_record/mem_record.h"
#include "platform/net/json/json.h"
#include "constants/sdk_constants.h"
SellStatus mem_record(Memory *m, const char *type, const char *summary) {
    if (!m || !m->ready || !type || !summary) return SDK_ERR_INVALID;
    char et[SDK_TOKEN_SIZE], es[SDK_ANSWER_SIZE];
    if (json_escape(type, et, sizeof et) != SDK_OK) return SDK_ERR_INVALID;
    if (json_escape(summary, es, sizeof es) != SDK_OK) return SDK_ERR_INVALID;
    FILE *f = fopen(m->path, "ab");
    if (!f) return SDK_ERR_IO;
    fprintf(f, "{\"t\":%lld,\"type\":\"%s\",\"summary\":\"%s\"}\n", (long long)time(NULL) * 1000, et, es);
    fclose(f);
    return SDK_OK;
}