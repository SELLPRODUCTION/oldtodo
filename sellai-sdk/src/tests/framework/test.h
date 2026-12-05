#pragma once
// Libraries
// Scripts
#include "constants/types.h"
/* TestCase — registered unit test / зареєстрований юніт-тест */
typedef void (*test_func)(void);
typedef struct { SellID id; const char *name; test_func func; } TestCase;
/* register_test / run_tests — framework API / API фреймворка */
SellStatus register_test(const char *name, test_func func);
int run_tests(void);
void sdk_test_fail(const char *file, int line, const char *msg);
/* TEST(name) — auto-registration before main / авто-реєстрація до main */
#define TEST(name) \
    void test_##name(void); \
    __attribute__((constructor)) void reg_##name(void) { register_test(#name, test_##name); } \
    void test_##name(void)
