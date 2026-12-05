#pragma once
// Libraries
#include <string.h>
// Scripts
#include "tests/framework/test.h"
/* Assertion macros / макроси перевірок */
#define ASSERT_TRUE(x) do { if (!(x)) sdk_test_fail(__FILE__, __LINE__, #x " expected true"); } while (0)
#define ASSERT_FALSE(x) do { if ((x)) sdk_test_fail(__FILE__, __LINE__, #x " expected false"); } while (0)
#define ASSERT_EQ(a, b) do { if ((a) != (b)) sdk_test_fail(__FILE__, __LINE__, #a " != " #b); } while (0)
#define ASSERT_STR_EQ(a, b) do { if (strcmp((a), (b)) != 0) sdk_test_fail(__FILE__, __LINE__, #a " != " #b); } while (0)
#define ASSERT_NOT_NULL(x) do { if ((x) == NULL) sdk_test_fail(__FILE__, __LINE__, #x " is null"); } while (0)
#define ASSERT_NULL(x) do { if ((x) != NULL) sdk_test_fail(__FILE__, __LINE__, #x " not null"); } while (0)
