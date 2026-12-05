// functions.c — platform net Function[] registry / реєстр Function[] мережі
// Libraries
// Scripts
#include "architecture/structure/platform/net/functions.h"
#include "platform/net/json/json.h"
#include "platform/net/http/http.h"
#include "platform/net/http/functions/http_chunk_feed/http_chunk_feed.h"
#include "platform/net/http/functions/http_parse_request/http_parse_request.h"
#include "platform/net/http/functions/http_header/http_header.h"
#include "platform/net/net.h"
const Function platform_net_functions[] = {
    { 401, "json_parse", "parse JSON / розбір JSON", "platform.net", (void *)json_parse },
    { 402, "json_free", "free JSON / звільнення", "platform.net", (void *)json_free },
    { 403, "json_escape", "escape string / екранування", "platform.net", (void *)json_escape },
    { 404, "http_parse_url", "parse URL / розбір URL", "platform.net", (void *)http_parse_url },
    { 405, "http_dechunk", "dechunk body / декодування", "platform.net", (void *)http_dechunk },
    { 406, "net_http_post", "HTTP POST driver / драйвер POST", "platform.net", (void *)net_http_post },
    { 407, "net_http_post_stream", "streaming POST driver / стрімінговий POST", "platform.net", (void *)net_http_post_stream },
    { 408, "http_chunk_feed", "incremental chunked decoder / інкрементальний chunked", "platform.net", (void *)http_chunk_feed },
    { 409, "http_parse_request", "parse HTTP request / розбір HTTP-запиту", "platform.net", (void *)http_parse_request },
    { 410, "http_header", "header lookup / пошук заголовка", "platform.net", (void *)http_header },
    { 415, "net_listen", "loopback listen driver / драйвер listen", "platform.net", (void *)net_listen },
    { 416, "net_serve_one", "accept+read driver / драйвер accept+read", "platform.net", (void *)net_serve_one },
    { 417, "net_reply", "reply+close driver / драйвер відповіді", "platform.net", (void *)net_reply }
};
const size_t platform_net_function_count = sizeof platform_net_functions / sizeof platform_net_functions[0];
