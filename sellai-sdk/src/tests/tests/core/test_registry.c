// test_registry.c — architecture registry tests / тести реєстру архітектури
// Libraries
#if defined(_WIN32)
#include <direct.h>
#define MKDIR(p) _mkdir(p)
#else
#include <sys/stat.h>
#define MKDIR(p) mkdir(p, 0777)
#endif
#include <string.h>
// Scripts
#include "tests/framework/assert.h"
#include "architecture/architecture.h"
TEST(registry_has_functions) {
    size_t n = 0;
    const Function *f = sdk_functions(&n);
    ASSERT_TRUE(n >= 24);
    int found_ask = 0;
    for (size_t i = 0; i < n; i++) if (strcmp(f[i].name, "ai_ask") == 0) found_ask = 1;
    ASSERT_TRUE(found_ask);
}
