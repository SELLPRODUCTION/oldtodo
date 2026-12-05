// test.c — minimal test framework / мінімальний тестовий фреймворк
// Libraries
#include <stdio.h>
#include <string.h>
#include <time.h>
// Scripts
#include "tests/framework/test.h"
#define MAX_TESTS 512
static TestCase tests[MAX_TESTS];
static size_t test_count = 0;
static int current_failed = 0;
static const char *current_name = "";
SellStatus register_test(const char *name, test_func func) {
    if (test_count >= MAX_TESTS) return SDK_ERR_FULL;
    tests[test_count].id = (SellID)test_count;
    tests[test_count].name = name;
    tests[test_count].func = func;
    test_count++;
    return SDK_OK;
}
void sdk_test_fail(const char *file, int line, const char *msg) {
    current_failed = 1;
    printf("  ASSERT FAIL %s:%d: %s\n", file, line, msg);
}
int run_tests(void) {
    int failed = 0;
    printf("tests: %zu\n", test_count);
    for (size_t i = 0; i < test_count; i++) {
        current_failed = 0;
        current_name = tests[i].name;
        clock_t t0 = clock();
        tests[i].func();
        double ms = (double)(clock() - t0) * 1000.0 / CLOCKS_PER_SEC;
        printf("[%s] %s (%.1f ms)\n", current_failed ? "FAIL" : "PASS", current_name, ms);
        if (current_failed) failed++;
    }
    printf("result: %d failed of %zu\n", failed, test_count);
    return failed;
}
