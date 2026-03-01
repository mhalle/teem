/*
 * test_keyvalue.c -- Key/value pairs (8 tests)
 */
#include <teem/nrrd.h>
#include "test_harness.h"

/* 1 */
static void
test_add_single(void) {
  Nrrd *n = nrrdNew();
  ASSERT_EQ(0, nrrdKeyValueAdd(n, "hello", "world"));
  ASSERT_EQ(1, nrrdKeyValueSize(n));
  nrrdNix(n);
}

/* 2 */
static void
test_retrieve_by_key(void) {
  Nrrd *n = nrrdNew();
  nrrdKeyValueAdd(n, "color", "red");
  char *val = nrrdKeyValueGet(n, "color");
  ASSERT_NOT_NULL(val);
  ASSERT_STR_EQ("red", val);
  free(val);
  nrrdNix(n);
}

/* 3 */
static void
test_overwrite_key(void) {
  Nrrd *n = nrrdNew();
  nrrdKeyValueAdd(n, "k", "v1");
  nrrdKeyValueAdd(n, "k", "v2");
  char *val = nrrdKeyValueGet(n, "k");
  ASSERT_NOT_NULL(val);
  ASSERT_STR_EQ("v2", val);
  free(val);
  nrrdNix(n);
}

/* 4 */
static void
test_remove_key(void) {
  Nrrd *n = nrrdNew();
  nrrdKeyValueAdd(n, "temp", "42");
  ASSERT_EQ(1, nrrdKeyValueSize(n));
  nrrdKeyValueErase(n, "temp");
  ASSERT_EQ(0, nrrdKeyValueSize(n));
  char *val = nrrdKeyValueGet(n, "temp");
  ASSERT_NULL(val);
  nrrdNix(n);
}

/* 5 */
static void
test_iterate_all(void) {
  Nrrd *n = nrrdNew();
  nrrdKeyValueAdd(n, "a", "1");
  nrrdKeyValueAdd(n, "b", "2");
  nrrdKeyValueAdd(n, "c", "3");
  ASSERT_EQ(3, nrrdKeyValueSize(n));

  unsigned int ii;
  for (ii = 0; ii < nrrdKeyValueSize(n); ii++) {
    char *key = NULL, *val = NULL;
    nrrdKeyValueIndex(n, &key, &val, ii);
    ASSERT_NOT_NULL(key);
    ASSERT_NOT_NULL(val);
    free(key);
    free(val);
  }
  nrrdNix(n);
}

/* 6 */
static void
test_key_special_chars(void) {
  Nrrd *n = nrrdNew();
  nrrdKeyValueAdd(n, "key with spaces", "value");
  char *val = nrrdKeyValueGet(n, "key with spaces");
  ASSERT_NOT_NULL(val);
  ASSERT_STR_EQ("value", val);
  free(val);
  nrrdNix(n);
}

/* 7 */
static void
test_value_with_newlines(void) {
  Nrrd *n = nrrdNew();
  nrrdKeyValueAdd(n, "multi", "line1\nline2");
  char *val = nrrdKeyValueGet(n, "multi");
  ASSERT_NOT_NULL(val);
  ASSERT_STR_EQ("line1\nline2", val);
  free(val);
  nrrdNix(n);
}

/* 8 */
static void
test_empty_value(void) {
  Nrrd *n = nrrdNew();
  nrrdKeyValueAdd(n, "empty", "");
  char *val = nrrdKeyValueGet(n, "empty");
  ASSERT_NOT_NULL(val);
  ASSERT_STR_EQ("", val);
  free(val);
  nrrdNix(n);
}

int
main(void) {
  printf("test_keyvalue:\n");
  RUN_TEST(test_add_single);
  RUN_TEST(test_retrieve_by_key);
  RUN_TEST(test_overwrite_key);
  RUN_TEST(test_remove_key);
  RUN_TEST(test_iterate_all);
  RUN_TEST(test_key_special_chars);
  RUN_TEST(test_value_with_newlines);
  RUN_TEST(test_empty_value);
  TEST_SUMMARY();
}
