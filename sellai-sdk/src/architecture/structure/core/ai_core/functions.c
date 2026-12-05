// functions.c — ai_core Function[] registry / реєстр Function[] ai_core
// Libraries
// Scripts
#include "architecture/structure/core/ai_core/functions.h"
#include "core/ai_core/functions/ai_init/ai_init.h"
#include "core/ai_core/functions/ai_ask/ai_ask.h"
#include "core/ai_core/functions/ai_ask_stream/ai_ask_stream.h"
#include "core/ai_core/functions/ai_reset/ai_reset.h"
const Function ai_core_functions[] = {
    { 301, "ai_init", "init pipeline / ініціалізація", "core.ai_core", (void *)ai_init },
    { 302, "ai_ask", "grounded ask / питання з джерелами", "core.ai_core", (void *)ai_ask },
    { 303, "ai_reset", "rescan / повторний скан", "core.ai_core", (void *)ai_reset },
    { 304, "ai_ask_stream", "streaming ask / стрімінг відповіді", "core.ai_core", (void *)ai_ask_stream }
};
const size_t ai_core_function_count = sizeof ai_core_functions / sizeof ai_core_functions[0];
