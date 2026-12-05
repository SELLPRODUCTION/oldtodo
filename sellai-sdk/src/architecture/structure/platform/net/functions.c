// functions.c — platform net Function[] registry / реєстр Function[] мережі
// Libraries
// Scripts
#include "architecture/structure/platform/net/functions.h"
#include "platform/net/json/json.h"
#include "platform/net/http/http.h"
#include "platform/net/net.h"
const Function platform_net_functions[] = {
    { 401, "json_parse", "parse JSON / розбір JSON", "platform.net", (void *)json_parse },
    { 402, "json_free", "free JSON / звільнення", "platform.net", (void *)json_free },
    { 403, "json_escape", "escape string / екранування", "platform.net", (void *)json_escape },
    { 404, "http_parse_url", "parse URL / розбір URL", "platform.net", (void *)http_parse_url },
    { 405, "http_dechunk", "dechunk body / декодування", "platform.net", (void *)http_dechunk },
    { 406, "net_http_post", "HTTP POST driver / драйвер POST", "platform.net", (void *)net_http_post }
};
const size_t platform_net_function_count = sizeof platform_net_functions / sizeof platform_net_functions[0];
