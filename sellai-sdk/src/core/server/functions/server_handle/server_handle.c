// server_handle — health + GitHub webhook with HMAC / health + GitHub-webhook з HMAC
// Libraries
#include <stdio.h>
#include <string.h>
// Scripts
#include "core/server/functions/server_handle/server_handle.h"
#include "core/ai_core/functions/ai_reset/ai_reset.h"
#include "core/memory/functions/mem_record/mem_record.h"
#include "platform/net/http/functions/http_parse_request/http_parse_request.h"
#include "platform/net/http/functions/http_header/http_header.h"
#include "platform/net/json/json.h"
#include "platform/crypto/crypto.h"
static void respond(char *resp, size_t cap, int code, const char *status, const char *json) {
    snprintf(resp, cap,
        "HTTP/1.1 %d %s\r\nContent-Type: application/json\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n%s",
        code, status, strlen(json), json);
}
static int sig_ok(const char *secret, const char *body, const char *header) {
    if (!header) return 0;
    if (strncmp(header, "sha1=", 5) != 0) return 0;
    unsigned char mac[20];
    hmac_sha1(secret, strlen(secret), body, strlen(body), mac);
    char hex[41];
    for (int i = 0; i < 20; i++) snprintf(hex + i * 2, 3, "%02x", mac[i]);
    const char *want = header + 5;
    if (strlen(want) < 40) return 0;
    unsigned diff = 0;
    for (int i = 0; i < 40; i++) diff |= (unsigned)(hex[i] ^ want[i]);
    return diff == 0;
}
SellStatus server_handle(Server *s, const char *req, char *resp, size_t cap) {
    if (!s || !s->ready || !req || !resp || cap == 0) return SDK_ERR_INVALID;
    char method[8], path[512];
    const char *body = NULL;
    if (http_parse_request(req, method, sizeof method, path, sizeof path, &body) != SDK_OK) {
        respond(resp, cap, 400, "Bad Request", "{\"error\":\"bad request\"}");
        return SDK_OK;
    }
    if (strcmp(method, "GET") == 0 && strcmp(path, "/health") == 0) {
        char json[128];
        snprintf(json, sizeof json, "{\"status\":\"ok\",\"files\":%zu}", s->ai->idx.file_count);
        respond(resp, cap, 200, "OK", json);
        return SDK_OK;
    }
    if (strcmp(method, "POST") == 0 && strcmp(path, "/webhooks/github") == 0) {
        if (!body || !body[0]) { respond(resp, cap, 400, "Bad Request", "{\"error\":\"empty body\"}"); return SDK_OK; }
        if (s->secret[0]) {
            const char *sig = http_header(req, "X-Hub-Signature");
            char sigval[128];
            if (!sig) { respond(resp, cap, 401, "Unauthorized", "{\"error\":\"missing signature\"}"); return SDK_OK; }
            size_t sl = strcspn(sig, "\r\n");
            if (sl >= sizeof sigval) sl = sizeof sigval - 1;
            memcpy(sigval, sig, sl);
            sigval[sl] = 0;
            if (!sig_ok(s->secret, body, sigval)) {
                respond(resp, cap, 401, "Unauthorized", "{\"error\":\"bad signature\"}");
                return SDK_OK;
            }
        }
        JsonNode *root = json_parse(body);
        if (!root) { respond(resp, cap, 400, "Bad Request", "{\"error\":\"bad json\"}"); return SDK_OK; }
        const char *ref = json_str(json_obj_get(root, "ref"));
        const char *after = json_str(json_obj_get(root, "after"));
        JsonNode *commits = json_obj_get(root, "commits");
        size_t nc = commits ? json_arr_size(commits) : 0;
        const char *msg = NULL;
        if (nc) msg = json_str(json_obj_get(json_arr_get(commits, 0), "message"));
        char summary[SDK_ANSWER_SIZE];
        snprintf(summary, sizeof summary, "GitHub push %s %.7s commits=%zu%s%s",
            ref ? ref : "?", after ? after : "?", nc, msg ? " " : "", msg ? msg : "");
        json_free(root);
        mem_record(&s->mem, "push", summary);
        ai_reset(s->ai);
        char json[160];
        snprintf(json, sizeof json, "{\"ok\":true,\"event\":\"push\",\"files\":%zu}", s->ai->idx.file_count);
        respond(resp, cap, 200, "OK", json);
        return SDK_OK;
    }
    respond(resp, cap, 404, "Not Found", "{\"error\":\"not found\"}");
    return SDK_OK;
}