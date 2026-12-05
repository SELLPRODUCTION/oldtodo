// json_escape — escape quotes and control chars / екранування лапок і керуючих символів
// Libraries
#include <stdio.h>
// Scripts
#include "platform/net/json/functions/json_escape/json_escape.h"
SellStatus json_escape(const char *in, char *out, size_t cap) {
    if (!in || !out || cap == 0) return SDK_ERR_INVALID;
    size_t o = 0;
    for (size_t i = 0; in[i]; i++) {
        unsigned char c = (unsigned char)in[i];
        char tmp[8];
        int n = 0;
        if (c == '"' || c == '\\') { tmp[0] = '\\'; tmp[1] = (char)c; n = 2; }
        else if (c == '\n') { tmp[0] = '\\'; tmp[1] = 'n'; n = 2; }
        else if (c == '\r') { tmp[0] = '\\'; tmp[1] = 'r'; n = 2; }
        else if (c == '\t') { tmp[0] = '\\'; tmp[1] = 't'; n = 2; }
        else if (c < 0x20) { n = snprintf(tmp, sizeof tmp, "\\u%04x", c); }
        else { tmp[0] = (char)c; n = 1; }
        if (o + (size_t)n + 1 >= cap) return SDK_ERR_FULL;
        for (int k = 0; k < n; k++) out[o++] = tmp[k];
    }
    out[o] = 0;
    return SDK_OK;
}
