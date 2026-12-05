// http_header — case-insensitive header lookup / пошук заголовка без регістру
// Libraries
#include <string.h>
#include <ctype.h>
// Scripts
#include "platform/net/http/functions/http_header/http_header.h"
static int eq_nocase(const char *a, const char *b, size_t n) {
    for (size_t i = 0; i < n; i++) {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) return 0;
    }
    return 1;
}
const char *http_header(const char *req, const char *name) {
    if (!req || !name) return NULL;
    const char *end = strstr(req, "\r\n\r\n");
    if (!end) return NULL;
    size_t nl = strlen(name);
    const char *line = strchr(req, '\n');
    if (!line) return NULL;
    line++;
    while (line < end) {
        const char *eol = strstr(line, "\r\n");
        if (!eol || eol > end) break;
        if ((size_t)(eol - line) > nl && line[nl] == ':' && eq_nocase(line, name, nl)) {
            const char *v = line + nl + 1;
            while (v < eol && (*v == ' ' || *v == '\t')) v++;
            return v;
        }
        line = eol + 2;
    }
    return NULL;
}