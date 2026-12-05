// test_gate.c — deterministic not-found gate / детермінований gate «немає джерел»
// Libraries
#if defined(_WIN32)
#include <direct.h>
#define MKDIR(p) _mkdir(p)
#define RMDIR(p) _rmdir(p)
#else
#include <sys/stat.h>
#define MKDIR(p) mkdir(p, 0777)
#define RMDIR(p) rmdir(p)
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Scripts
#include "tests/framework/assert.h"
#include "core/ai_core/state/ai_core.h"
#include "core/ai_core/functions/ai_init/ai_init.h"
#include "core/ai_core/functions/ai_ask/ai_ask.h"
TEST(gate_blocks_without_sources) {
    MKDIR("sdk_empty_dir");
    AiCore *ai = malloc(sizeof(AiCore));
    ASSERT_NOT_NULL(ai);
    ASSERT_EQ(ai_init(ai, "sdk_empty_dir", "http://127.0.0.1:1", "test-model"), SDK_OK);
    char out[SDK_ANSWER_SIZE];
    SellStatus st = ai_ask(ai, "what does nonexistent_module do?", out, sizeof out);
    ASSERT_EQ(st, SDK_ERR_NOT_FOUND);
    ASSERT_TRUE(strstr(out, "Gate") != NULL);
    free(ai);
    RMDIR("sdk_empty_dir");
}
