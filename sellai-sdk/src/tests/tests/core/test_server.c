// test_server.c — webhook handler fixtures / фікстури обробника webhook
// Libraries
#if defined(_WIN32)
#include <direct.h>
#include <io.h>
#include <sys/stat.h>
#define MKDIR(p) _mkdir(p)
#define RMDIR(p) _rmdir(p)
#define UNPROTECT(p) _chmod(p, _S_IWRITE)
#else
#include <sys/stat.h>
#include <unistd.h>
#define MKDIR(p) mkdir(p, 0777)
#define RMDIR(p) rmdir(p)
#define UNPROTECT(p) chmod(p, 0777)
#endif
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Scripts
#include "tests/framework/assert.h"
#include "core/ai_core/state/ai_core.h"
#include "core/ai_core/functions/ai_init/ai_init.h"
#include "core/server/state/server.h"
#include "core/server/functions/server_init/server_init.h"
#include "core/server/functions/server_handle/server_handle.h"
#include "core/memory/functions/mem_recent/mem_recent.h"
#include "platform/crypto/crypto.h"
static void rmrf(const char *p) {
    DIR *d = opendir(p);
    if (d) {
        struct dirent *e;
        while ((e = readdir(d)) != NULL) {
            if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0) continue;
            char c[512];
            snprintf(c, sizeof c, "%s/%s", p, e->d_name);
            DIR *s = opendir(c);
            if (s) { closedir(s); rmrf(c); }
            else { UNPROTECT(c); remove(c); }
        }
        closedir(d);
    }
    RMDIR(p);
}
static const char PAYLOAD[] =
    "{\"ref\":\"refs/heads/master\",\"after\":\"abc1234def\",\"commits\":[{\"id\":\"abc1234\",\"message\":\"fixture commit\"}],\"pusher\":{\"name\":\"tester\"}}";
static void signed_request(const char *secret, char *req, size_t cap) {
    unsigned char mac[20];
    hmac_sha1(secret, strlen(secret), PAYLOAD, strlen(PAYLOAD), mac);
    char hex[41];
    for (int i = 0; i < 20; i++) snprintf(hex + i * 2, 3, "%02x", mac[i]);
    snprintf(req, cap,
        "POST /webhooks/github HTTP/1.1\r\nHost: local\r\nX-Hub-Signature: sha1=%s\r\nContent-Length: %zu\r\n\r\n%s",
        hex, strlen(PAYLOAD), PAYLOAD);
}
TEST(server_webhook_flow) {
    rmrf("sdk_srv_dir");
    MKDIR("sdk_srv_dir");
    FILE *f = fopen("sdk_srv_dir/srv.c", "wb");
    fputs("int srv_fixture(void) { return 7; }\n", f);
    fclose(f);
    AiCore *ai = malloc(sizeof(AiCore));
    Server *s = malloc(sizeof(Server));
    ASSERT_NOT_NULL(ai);
    ASSERT_NOT_NULL(s);
    ASSERT_EQ(ai_init(ai, "sdk_srv_dir", "http://127.0.0.1:11434", "test-model"), SDK_OK);
    ASSERT_EQ(server_init(s, ai, "testsecret", 18788), SDK_OK);
    char req[2048], resp[4096], out[SDK_VCS_SIZE];
    signed_request("testsecret", req, sizeof req);
    ASSERT_EQ(server_handle(s, req, resp, sizeof resp), SDK_OK);
    ASSERT_TRUE(strstr(resp, "200 OK") != NULL);
    ASSERT_TRUE(strstr(resp, "\"ok\":true") != NULL);
    ASSERT_EQ(mem_recent(&s->mem, 5, out, sizeof out), SDK_OK);
    ASSERT_TRUE(strstr(out, "GitHub push") != NULL);
    ASSERT_TRUE(strstr(out, "fixture commit") != NULL);
    signed_request("wrongsecret", req, sizeof req);
    ASSERT_EQ(server_handle(s, req, resp, sizeof resp), SDK_OK);
    ASSERT_TRUE(strstr(resp, "401") != NULL);
    snprintf(req, sizeof req, "GET /health HTTP/1.1\r\nHost: local\r\n\r\n");
    ASSERT_EQ(server_handle(s, req, resp, sizeof resp), SDK_OK);
    ASSERT_TRUE(strstr(resp, "200 OK") != NULL);
    ASSERT_TRUE(strstr(resp, "\"status\":\"ok\"") != NULL);
    snprintf(req, sizeof req, "GET /nope HTTP/1.1\r\nHost: local\r\n\r\n");
    ASSERT_EQ(server_handle(s, req, resp, sizeof resp), SDK_OK);
    ASSERT_TRUE(strstr(resp, "404") != NULL);
    Server *open = malloc(sizeof(Server));
    ASSERT_NOT_NULL(open);
    ASSERT_EQ(server_init(open, ai, NULL, 18789), SDK_OK);
    snprintf(req, sizeof req,
        "POST /webhooks/github HTTP/1.1\r\nHost: local\r\nContent-Length: %zu\r\n\r\n%s",
        strlen(PAYLOAD), PAYLOAD);
    ASSERT_EQ(server_handle(open, req, resp, sizeof resp), SDK_OK);
    ASSERT_TRUE(strstr(resp, "200 OK") != NULL);
    free(open);
    free(s);
    free(ai);
    rmrf("sdk_srv_dir");
}