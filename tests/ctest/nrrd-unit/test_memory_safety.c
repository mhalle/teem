/*
 * test_memory_safety.c -- Regression tests for memory safety fixes.
 *
 * Exercises code paths that were previously vulnerable to buffer
 * overflows, missing error handling, or unsafe string operations.
 * Adapted for Teem 2.0.0 CTest infrastructure.
 */

#include "test_harness.h"
#include <teem/air.h>
#include <teem/biff.h>
#include <string.h>

/* ---- biff: long format string (>1025 bytes) via biffAddf ---- */
static void
test_biff_long_format_string(void) {
  char big[2048];
  char *ret;

  /* Build a string that is longer than the old _HACK_STRLEN (1025) */
  memset(big, 'A', sizeof(big) - 1);
  big[sizeof(big) - 1] = '\0';

  biffAddf("test_memsafe", "long: %s", big);
  ret = biffGetDone("test_memsafe");
  ASSERT_NOT_NULL(ret);
  /* The retrieved string should contain our big payload */
  ASSERT_TRUE(strstr(ret, "AAAAAAAAA") != NULL);
  ASSERT_TRUE(strlen(ret) > 1000);
  free(ret);
}

/* ---- air: airSprintVecSize_t with maximum dimensions ---- */
static void
test_air_sprint_vec_long(void) {
  /* NRRD_DIM_MAX is typically 16; exercise the full range */
  size_t vec[16];
  char dst[AIR_STRLEN_LARGE];
  unsigned int ii;

  for (ii = 0; ii < 16; ii++) {
    vec[ii] = (size_t)1 << (ii * 3); /* growing values */
  }
  airSprintVecSize_t(dst, sizeof(dst), vec, 16);
  ASSERT_TRUE(dst[0] == '[');
  ASSERT_TRUE(dst[strlen(dst) - 1] == ']');
  /* Should contain commas separating 16 values (15 commas) */
  {
    unsigned int commas = 0;
    char *p = dst;
    while (*p) {
      if (*p == ',')
        commas++;
      p++;
    }
    ASSERT_UINT_EQ(commas, 15u);
  }
}

/* ---- air: airSinglePrintf special float paths ---- */
static void
test_air_single_printf_edge(void) {
  char buf[AIR_STRLEN_LARGE];
  int ret;

  /* NaN path */
  ret = airSinglePrintf(NULL, buf, sizeof(buf), "%g", AIR_NAN);
  ASSERT_TRUE(ret > 0);
  ASSERT_STR_EQ(buf, "NaN");

  /* +inf path — TeemV2 prints "inf" (not "+inf") */
  ret = airSinglePrintf(NULL, buf, sizeof(buf), "%g", AIR_POS_INF);
  ASSERT_TRUE(ret > 0);
  ASSERT_STR_EQ(buf, "inf");

  /* -inf path */
  ret = airSinglePrintf(NULL, buf, sizeof(buf), "%g", AIR_NEG_INF);
  ASSERT_TRUE(ret > 0);
  ASSERT_STR_EQ(buf, "-inf");

  /* Normal float */
  ret = airSinglePrintf(NULL, buf, sizeof(buf), "%g", 3.14);
  ASSERT_TRUE(ret > 0);
  ASSERT_TRUE(strstr(buf, "3.14") != NULL);

  /* Non-float format (integer via generic path) */
  ret = airSinglePrintf(NULL, buf, sizeof(buf), "%d", 42);
  ASSERT_TRUE(ret > 0);
  ASSERT_STR_EQ(buf, "42");
}

/* ---- air: airPrettySprintSize_t ---- */
static void
test_air_pretty_sprint(void) {
  char buf[AIR_STRLEN_SMALL + 1];
  char *ret;

  ret = airPrettySprintSize_t(buf, 1025);
  ASSERT_NOT_NULL(ret);
  ASSERT_TRUE(strstr(buf, "KB") != NULL);

  ret = airPrettySprintSize_t(buf, 500);
  ASSERT_NOT_NULL(ret);
  ASSERT_TRUE(strstr(buf, "bytes") != NULL);
}

/* ---- air: airStrdup ---- */
static void
test_air_strdup_safety(void) {
  char *dup;

  /* NULL input should return NULL */
  dup = airStrdup(NULL);
  ASSERT_NULL(dup);

  /* Empty string */
  dup = airStrdup("");
  ASSERT_NOT_NULL(dup);
  ASSERT_STR_EQ(dup, "");
  free(dup);

  /* Normal string */
  dup = airStrdup("hello world");
  ASSERT_NOT_NULL(dup);
  ASSERT_STR_EQ(dup, "hello world");
  free(dup);
}

/* ---- biff: multiple messages and retrieval via public API ---- */
static void
test_biff_msg_lifecycle(void) {
  /* biffMsg is private in TeemV2; use the public biffAddf/biffGetDone API */
  biffAddf("lifecycle", "error %d: %s", 1, "first");
  biffAddf("lifecycle", "error %d: %s", 2, "second");
  ASSERT_UINT_EQ(biffCheck("lifecycle"), 2u);

  char *str = biffGetDone("lifecycle");
  ASSERT_NOT_NULL(str);
  ASSERT_TRUE(strstr(str, "first") != NULL);
  ASSERT_TRUE(strstr(str, "second") != NULL);
  free(str);
}

int
main(void) {
  printf("test_memory_safety\n");
  RUN_TEST(test_biff_long_format_string);
  RUN_TEST(test_air_sprint_vec_long);
  RUN_TEST(test_air_single_printf_edge);
  RUN_TEST(test_air_pretty_sprint);
  RUN_TEST(test_air_strdup_safety);
  RUN_TEST(test_biff_msg_lifecycle);
  TEST_SUMMARY();
}
