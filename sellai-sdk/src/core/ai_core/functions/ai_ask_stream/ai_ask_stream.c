// ai_ask_stream — gate, prompt, streaming LLM, validator / gate, prompt, стрімінг LLM, валідатор
// Libraries
#include <stdio.h>
#include <string.h>
// Scripts
#include "core/ai_core/functions/ai_ask_stream/ai_ask_stream.h"
#include "core/ai_core/functions/ai_ask/ai_ask.h"
#include "core/indexer/functions/idx_find/idx_find.h"
#include "core/filebase/functions/io/fb_read/fb_read.h"
#include "core/cache/functions/cache_get/cache_get.h"
#include "core/cache/functions/cache_put/cache_put.h"
#include "platform/net/json/json.h"
#include "platform/net/net.h"
typedef struct {
    char line[4096];
    size_t ll;
    char *out;
    size_t cap;
    size_t used;
    AiTokenFn on_token;
    void *ud;
} StreamCtx;
static void emit_line(StreamCtx *c) {
    c->line[c->ll] = 0;
    JsonNode *r = json_parse(c->line);
    if (r) {
        const char *t = json_str(json_obj_get(json_obj_get(r, "message"), "content"));
        if (t && *t && c->used < c->cap - 512) {
            int w = snprintf(c->out + c->used, c->cap - c->used, "%s", t);
            if (w > 0 && (size_t)w < c->cap - c->used) {
                c->used += (size_t)w;
                if (c->on_token) c->on_token(t, c->ud);
            }
        }
        json_free(r);
    }
    c->ll = 0;
}
static void on_chunk(const char *d, size_t n, void *ud) {
    StreamCtx *c = ud;
    for (size_t i = 0; i < n; i++) {
        if (d[i] == '\n') emit_line(c);
        else if (c->ll < sizeof c->line - 1) c->line[c->ll++] = d[i];
        else c->ll = 0;
    }
}
SellStatus ai_ask_stream(AiCore *ai, const char *question, AiTokenFn on_token, void *ud, char *out, size_t cap) {
    if (!ai || !ai->ready || !question || !out || cap == 0) return SDK_ERR_INVALID;
    out[0] = 0;
    const char *hits[SDK_MAX_SOURCES];
    size_t n = idx_find(&ai->idx, question, hits, SDK_MAX_SOURCES);
    if (n == 0) {
        snprintf(out, cap, "Немає джерел у коді для цього питання. Gate: LLM не викликався.");
        return SDK_ERR_NOT_FOUND;
    }
    char prompt[SDK_PROMPT_SIZE];
    size_t po = 0;
    po += (size_t)snprintf(prompt + po, sizeof prompt - po, "Питання: %s\n\nДжерела:\n", question);
    char sources[2048];
    size_t so = 0;
    for (size_t i = 0; i < n; i++) {
        char excerpt[SDK_EXCERPT_SIZE];
        if (cache_get(&ai->cache, hits[i], excerpt, sizeof excerpt) != SDK_OK) {
            if (fb_read(&ai->fb, hits[i], excerpt, sizeof excerpt) != SDK_OK) continue;
            cache_put(&ai->cache, hits[i], excerpt);
        }
        so += (size_t)snprintf(sources + so, sizeof sources - so, "%s%s", i ? ", " : "", hits[i]);
        po += (size_t)snprintf(prompt + po, sizeof prompt - po, "--- %s ---\n%s\n", hits[i], excerpt);
        if (po >= sizeof prompt - 256) break;
    }
    char esc_sys[2048], esc_prompt[SDK_PROMPT_SIZE + 512], esc_model[SDK_MODEL_SIZE * 2];
    if (json_escape("Ти асистент по коду. Відповідай українською, коротко і лише на основі наданих джерел. Не вигадуй файлів чи функцій. Якщо джерел недостатньо — скажи про це.", esc_sys, sizeof esc_sys) != SDK_OK) return SDK_ERR_FULL;
    if (json_escape(prompt, esc_prompt, sizeof esc_prompt) != SDK_OK) return SDK_ERR_FULL;
    if (json_escape(ai->model, esc_model, sizeof esc_model) != SDK_OK) return SDK_ERR_FULL;
    char body[SDK_BODY_SIZE];
    int bn = snprintf(body, sizeof body,
        "{\"model\":\"%s\",\"stream\":true,\"messages\":[{\"role\":\"system\",\"content\":\"%s\"},{\"role\":\"user\",\"content\":\"%s\"}]}",
        esc_model, esc_sys, esc_prompt);
    if (bn < 0 || (size_t)bn >= sizeof body) return SDK_ERR_FULL;
    char url[SDK_URL_SIZE + 32];
    snprintf(url, sizeof url, "%s/api/chat", ai->endpoint);
    char resp[SDK_RESP_SIZE];
    int status = 0;
    StreamCtx ctx;
    memset(&ctx, 0, sizeof ctx);
    ctx.out = out;
    ctx.cap = cap;
    ctx.on_token = on_token;
    ctx.ud = ud;
    SellStatus st = net_http_post_stream(url, body, on_chunk, &ctx, resp, sizeof resp, &status);
    if (st != SDK_OK) { snprintf(out, cap, "Помилка мережі/відповіді (status=%d, st=%d).", status, (int)st); return st; }
    if (status != 200) { snprintf(out, cap, "LLM-сервер повернув HTTP %d.", status); return SDK_ERR_NET; }
    if (ctx.ll) emit_line(&ctx);
    if (ctx.used == 0) { snprintf(out, cap, "Відповідь не містить message.content."); return SDK_ERR_JSON; }
    ai_validate_refs(ai, out, cap);
    size_t cur = strlen(out);
    snprintf(out + cur, cap - cur, "\nДжерела: %s", sources);
    return SDK_OK;
}