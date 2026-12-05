// json_parse — minimal JSON parser / мінімальний JSON-парсер
// Libraries
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
// Scripts
#include "platform/net/json/functions/json_parse/json_parse.h"
typedef struct { const char *p; int err; } Parser;
static void ws(Parser *s) { while (*s->p && isspace((unsigned char)*s->p)) s->p++; }
static JsonNode *node(JsonType t) {
    JsonNode *n = calloc(1, sizeof(JsonNode));
    if (n) n->type = t;
    return n;
}
static void utf8(char *d, size_t *i, unsigned cp) {
    if (cp < 0x80) d[(*i)++] = (char)cp;
    else if (cp < 0x800) { d[(*i)++] = (char)(0xC0 | (cp >> 6)); d[(*i)++] = (char)(0x80 | (cp & 63)); }
    else if (cp < 0x10000) { d[(*i)++] = (char)(0xE0 | (cp >> 12)); d[(*i)++] = (char)(0x80 | ((cp >> 6) & 63)); d[(*i)++] = (char)(0x80 | (cp & 63)); }
    else { d[(*i)++] = (char)(0xF0 | (cp >> 18)); d[(*i)++] = (char)(0x80 | ((cp >> 12) & 63)); d[(*i)++] = (char)(0x80 | ((cp >> 6) & 63)); d[(*i)++] = (char)(0x80 | (cp & 63)); }
}
static unsigned hex4(Parser *s) {
    unsigned v = 0;
    for (int i = 0; i < 4; i++) {
        char c = *s->p++;
        v <<= 4;
        if (c >= '0' && c <= '9') v |= (unsigned)(c - '0');
        else if (c >= 'a' && c <= 'f') v |= (unsigned)(c - 'a' + 10);
        else if (c >= 'A' && c <= 'F') v |= (unsigned)(c - 'A' + 10);
        else { s->err = 1; return 0; }
    }
    return v;
}
static char *parse_string_raw(Parser *s) {
    if (*s->p != '"') { s->err = 1; return NULL; }
    s->p++;
    size_t cap = 32, len = 0;
    char *buf = malloc(cap);
    if (!buf) { s->err = 1; return NULL; }
    while (*s->p && *s->p != '"') {
        if (len + 8 >= cap) { cap *= 2; char *nb = realloc(buf, cap); if (!nb) { free(buf); s->err = 1; return NULL; } buf = nb; }
        char c = *s->p++;
        if (c == '\\') {
            char e = *s->p++;
            switch (e) {
                case '"': buf[len++] = '"'; break;
                case '\\': buf[len++] = '\\'; break;
                case '/': buf[len++] = '/'; break;
                case 'b': buf[len++] = '\b'; break;
                case 'f': buf[len++] = '\f'; break;
                case 'n': buf[len++] = '\n'; break;
                case 'r': buf[len++] = '\r'; break;
                case 't': buf[len++] = '\t'; break;
                case 'u': {
                    unsigned cp = hex4(s);
                    if (cp >= 0xD800 && cp <= 0xDBFF && s->p[0] == '\\' && s->p[1] == 'u') {
                        s->p += 2;
                        unsigned lo = hex4(s);
                        cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
                    }
                    utf8(buf, &len, cp);
                    break;
                }
                default: s->err = 1; free(buf); return NULL;
            }
        } else buf[len++] = c;
    }
    if (*s->p != '"') { s->err = 1; free(buf); return NULL; }
    s->p++;
    buf[len] = 0;
    return buf;
}
static JsonNode *parse_value(Parser *s);
static JsonNode *parse_container(Parser *s, JsonType t) {
    JsonNode *n = node(t);
    if (!n) { s->err = 1; return NULL; }
    char close = t == JSON_ARR ? ']' : '}';
    s->p++;
    ws(s);
    JsonNode *tail = NULL;
    if (*s->p == close) { s->p++; return n; }
    for (;;) {
        ws(s);
        JsonNode *item = NULL;
        if (t == JSON_OBJ) {
            char *key = parse_string_raw(s);
            if (!key) { json_free(n); return NULL; }
            ws(s);
            if (*s->p != ':') { free(key); s->err = 1; json_free(n); return NULL; }
            s->p++;
            item = parse_value(s);
            if (!item) { free(key); json_free(n); return NULL; }
            item->key = key;
        } else {
            item = parse_value(s);
            if (!item) { json_free(n); return NULL; }
        }
        if (tail) tail->next = item; else n->child = item;
        tail = item;
        ws(s);
        if (*s->p == ',') { s->p++; continue; }
        if (*s->p == close) { s->p++; return n; }
        s->err = 1;
        json_free(n);
        return NULL;
    }
}
static JsonNode *parse_value(Parser *s) {
    ws(s);
    char c = *s->p;
    if (c == '"') {
        JsonNode *n = node(JSON_STR);
        if (!n) { s->err = 1; return NULL; }
        n->str = parse_string_raw(s);
        if (!n->str) { free(n); return NULL; }
        return n;
    }
    if (c == '{' || c == '[') return parse_container(s, c == '{' ? JSON_OBJ : JSON_ARR);
    if (c == 't' && strncmp(s->p, "true", 4) == 0) { s->p += 4; JsonNode *n = node(JSON_BOOL); if (n) n->boolean = 1; return n; }
    if (c == 'f' && strncmp(s->p, "false", 5) == 0) { s->p += 5; return node(JSON_BOOL); }
    if (c == 'n' && strncmp(s->p, "null", 4) == 0) { s->p += 4; return node(JSON_NULL); }
    if (c == '-' || isdigit((unsigned char)c)) {
        char *end = NULL;
        double v = strtod(s->p, &end);
        if (end == s->p) { s->err = 1; return NULL; }
        s->p = end;
        JsonNode *n = node(JSON_NUM);
        if (n) n->num = v;
        return n;
    }
    s->err = 1;
    return NULL;
}
JsonNode *json_parse(const char *text) {
    if (!text) return NULL;
    Parser s = { text, 0 };
    JsonNode *n = parse_value(&s);
    if (s.err) { json_free(n); return NULL; }
    ws(&s);
    if (*s.p) { json_free(n); return NULL; }
    return n;
}
