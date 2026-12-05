// ai_ask — gate, prompt, LLM call, reference validator / gate, prompt, виклик LLM, валідатор посилань
// Libraries
#include <stdio.h>
#include <string.h>
#include <ctype.h>
// Scripts
#include "core/ai_core/functions/ai_ask/ai_ask.h"
#include "core/indexer/functions/idx_find/idx_find.h"
#include "core/filebase/functions/io/fb_read/fb_read.h"
#include "core/filebase/functions/registry/fb_exists/fb_exists.h"
#include "core/cache/functions/cache_get/cache_get.h"
#include "core/cache/functions/cache_put/cache_put.h"
#include "platform/net/json/json.h"
#include "platform/net/net.h"
static const char *SYSTEM_UA =
    "Ти асистент по коду. Відповідай українською, коротко і лише на основі наданих джерел. "
    "Не вигадуй файлів чи функцій. Якщо джерел недостатньо — скажи про це.";
static int has_ext(const char *tok) {
    const char *d = strrchr(tok, '.');
    return d && (strcmp(d, ".c") == 0 || strcmp(d, ".h") == 0 || strcmp(d, ".md") == 0 || strcmp(d, ".ts") == 0);
}
void ai_validate_refs(AiCore *ai, char *out, size_t cap) {
    char blocked[512];
    size_t bl = 0;
    blocked[0] = 0;
    char tmp[SDK_ANSWER_SIZE];
    strncpy(tmp, out, sizeof tmp - 1);
    tmp[sizeof tmp - 1] = 0;
    char *save = NULL;
    for (char *tok = strtok_r(tmp, " \t\n\r\"'`()[]{}:,;", &save); tok; tok = strtok_r(NULL, " \t\n\r\"'`()[]{}:,;", &save)) {
        if (!has_ext(tok)) continue;
        if (fb_exists(&ai->fb, tok)) continue;
        const char *base = strrchr(tok, '/');
        base = base ? base + 1 : tok;
        int known = 0;
        for (size_t f = 0; f < ai->idx.file_count; f++) {
            const char *fb2 = strrchr(ai->idx.files[f], '/');
            fb2 = fb2 ? fb2 + 1 : ai->idx.files[f];
            if (strcmp(fb2, base) == 0) { known = 1; break; }
        }
        if (!known && bl + strlen(tok) + 2 < sizeof blocked) {
            if (bl) blocked[bl++] = ',';
            memcpy(blocked + bl, tok, strlen(tok));
            bl += strlen(tok);
            blocked[bl] = 0;
        }
    }
    if (bl) {
        size_t cur = strlen(out);
        snprintf(out + cur, cap - cur, "\n[непідтверджені посилання: %s]", blocked);
    }
}
SellStatus ai_ask(AiCore *ai, const char *question, char *out, size_t cap) {
    if (!ai || !ai->ready || !question || !out || cap == 0) return SDK_ERR_INVALID;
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
    if (json_escape(SYSTEM_UA, esc_sys, sizeof esc_sys) != SDK_OK) return SDK_ERR_FULL;
    if (json_escape(prompt, esc_prompt, sizeof esc_prompt) != SDK_OK) return SDK_ERR_FULL;
    if (json_escape(ai->model, esc_model, sizeof esc_model) != SDK_OK) return SDK_ERR_FULL;
    char body[SDK_BODY_SIZE];
    int bn = snprintf(body, sizeof body,
        "{\"model\":\"%s\",\"stream\":false,\"messages\":[{\"role\":\"system\",\"content\":\"%s\"},{\"role\":\"user\",\"content\":\"%s\"}]}",
        esc_model, esc_sys, esc_prompt);
    if (bn < 0 || (size_t)bn >= sizeof body) return SDK_ERR_FULL;
    char url[SDK_URL_SIZE + 32];
    snprintf(url, sizeof url, "%s/api/chat", ai->endpoint);
    char resp[SDK_RESP_SIZE];
    int status = 0;
    SellStatus st = net_http_post(url, body, resp, sizeof resp, &status);
    if (st != SDK_OK) { snprintf(out, cap, "Помилка мережі/відповіді (status=%d, st=%d).", status, (int)st); return st; }
    if (status != 200) { snprintf(out, cap, "LLM-сервер повернув HTTP %d.", status); return SDK_ERR_NET; }
    JsonNode *root = json_parse(resp);
    if (!root) { snprintf(out, cap, "Не вдалося розібрати JSON відповіді."); return SDK_ERR_JSON; }
    const char *content = json_str(json_obj_get(json_obj_get(root, "message"), "content"));
    if (!content) { json_free(root); snprintf(out, cap, "Відповідь не містить message.content."); return SDK_ERR_JSON; }
    snprintf(out, cap, "%s", content);
    json_free(root);
    ai_validate_refs(ai, out, cap);
    size_t cur = strlen(out);
    snprintf(out + cur, cap - cur, "\nДжерела: %s", sources);
    return SDK_OK;
}
