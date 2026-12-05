// test_json.c — JSON parser tests / тести JSON-парсера
// Libraries
#if defined(_WIN32)
#include <direct.h>
#define MKDIR(p) _mkdir(p)
#else
#include <sys/stat.h>
#define MKDIR(p) mkdir(p, 0777)
#endif
#include <string.h>
#include <stdio.h>
// Scripts
#include "tests/framework/assert.h"
#include "platform/net/json/json.h"
#include "platform/net/http/http.h"
TEST(json_parse_object) {
    JsonNode *n = json_parse("{\"model\":\"m\",\"stream\":false,\"message\":{\"content\":\"hi\\nthere\"}}");
    ASSERT_NOT_NULL(n);
    ASSERT_STR_EQ(json_str(json_obj_get(n, "model")), "m");
    JsonNode *msg = json_obj_get(n, "message");
    ASSERT_NOT_NULL(msg);
    ASSERT_STR_EQ(json_str(json_obj_get(msg, "content")), "hi\nthere");
    json_free(n);
}
TEST(json_parse_array_num) {
    JsonNode *n = json_parse("[1, 2.5, -3]");
    ASSERT_NOT_NULL(n);
    ASSERT_EQ(json_arr_size(n), (size_t)3);
    double v = 0;
    ASSERT_TRUE(json_num(json_arr_get(n, 1), &v));
    ASSERT_TRUE(v == 2.5);
    json_free(n);
}
TEST(json_parse_unicode_escape) {
    JsonNode *n = json_parse("{\"t\":\"\\u043f\\u0440\\u0438\\u0432\\u0456\\u0442\"}");
    ASSERT_NOT_NULL(n);
    ASSERT_STR_EQ(json_str(json_obj_get(n, "t")), "привіт");
    json_free(n);
}
TEST(json_parse_invalid) {
    ASSERT_NULL(json_parse("{bad}"));
    ASSERT_NULL(json_parse("[1,]"));
    ASSERT_NULL(json_parse(""));
}
TEST(json_escape_roundtrip) {
    char esc[128];
    ASSERT_EQ(json_escape("a\"b\\c\nd", esc, sizeof esc), SDK_OK);
    ASSERT_STR_EQ(esc, "a\\\"b\\\\c\\nd");
    char body[256];
    snprintf(body, sizeof body, "{\"s\":\"%s\"}", esc);
    JsonNode *n = json_parse(body);
    ASSERT_NOT_NULL(n);
    ASSERT_STR_EQ(json_str(json_obj_get(n, "s")), "a\"b\\c\nd");
    json_free(n);
}
TEST(http_parse_url_parts) {
    char host[64], path[128];
    int port = 0;
    ASSERT_EQ(http_parse_url("http://127.0.0.1:11434/api/chat", host, sizeof host, &port, path, sizeof path), SDK_OK);
    ASSERT_STR_EQ(host, "127.0.0.1");
    ASSERT_EQ(port, 11434);
    ASSERT_STR_EQ(path, "/api/chat");
    ASSERT_EQ(http_parse_url("http://x.y", host, sizeof host, &port, path, sizeof path), SDK_OK);
    ASSERT_EQ(port, 80);
    ASSERT_STR_EQ(path, "/");
}
TEST(http_dechunk_basic) {
    const char *body = "4\r\nWiki\r\n5\r\npedia\r\n0\r\n\r\n";
    char out[64];
    ASSERT_EQ(http_dechunk(body, strlen(body), out, sizeof out), SDK_OK);
    ASSERT_STR_EQ(out, "Wikipedia");
}
