/*
 * test_validation.c -- nrrdCheck, nrrdSanity (8 tests)
 */
#include <teem/nrrd.h>
#include "test_harness.h"

/* 1 */
static void
test_nrrdSanity_passes(void) {
  ASSERT_EQ(1, nrrdSanity());
}

/* 2 */
static void
test_nrrdCheck_valid(void) {
  Nrrd *n = nrrdNew();
  size_t size = 10;
  nrrdAlloc_nva(n, nrrdTypeFloat, 1, &size);
  ASSERT_EQ(0, nrrdCheck(n));
  nrrdNuke(n);
}

/* 3 */
static void
test_nrrdCheck_null_data(void) {
  Nrrd *n = nrrdNew();
  n->type = nrrdTypeFloat;
  n->dim = 1;
  n->axis[0].size = 10;
  /* data is NULL */
  ASSERT_TRUE(nrrdCheck(n) != 0);
  nrrdNix(n);
}

/* 4 */
static void
test_nrrdCheck_zero_dimension(void) {
  Nrrd *n = nrrdNew();
  size_t size = 10;
  nrrdAlloc_nva(n, nrrdTypeFloat, 1, &size);
  n->dim = 0; /* invalid */
  ASSERT_TRUE(nrrdCheck(n) != 0);
  nrrdNuke(n);
}

/* 5 */
static void
test_nrrdCheck_zero_size(void) {
  Nrrd *n = nrrdNew();
  size_t size = 10;
  nrrdAlloc_nva(n, nrrdTypeFloat, 1, &size);
  n->axis[0].size = 0; /* invalid */
  ASSERT_TRUE(nrrdCheck(n) != 0);
  nrrdNuke(n);
}

/* 6 */
static void
test_nrrdCheck_unknown_type(void) {
  Nrrd *n = nrrdNew();
  size_t size = 10;
  nrrdAlloc_nva(n, nrrdTypeFloat, 1, &size);
  n->type = nrrdTypeUnknown; /* invalid */
  ASSERT_TRUE(nrrdCheck(n) != 0);
  nrrdNuke(n);
}

/* 7 */
static void
test_nrrdCheck_block_without_blocksize(void) {
  Nrrd *n = nrrdNew();
  /* Set up a block nrrd but leave blockSize at 0 */
  n->blockSize = 12;
  size_t size = 5;
  nrrdAlloc_nva(n, nrrdTypeBlock, 1, &size);
  n->blockSize = 0; /* invalid for block type */
  ASSERT_TRUE(nrrdCheck(n) != 0);
  nrrdNuke(n);
}

/* 8 */
static void
test_nrrdCheck_dim_too_large(void) {
  Nrrd *n = nrrdNew();
  size_t size = 10;
  nrrdAlloc_nva(n, nrrdTypeFloat, 1, &size);
  n->dim = NRRD_DIM_MAX + 1; /* exceeds max */
  ASSERT_TRUE(nrrdCheck(n) != 0);
  nrrdNuke(n);
}

int
main(void) {
  printf("test_validation:\n");
  RUN_TEST(test_nrrdSanity_passes);
  RUN_TEST(test_nrrdCheck_valid);
  RUN_TEST(test_nrrdCheck_null_data);
  RUN_TEST(test_nrrdCheck_zero_dimension);
  RUN_TEST(test_nrrdCheck_zero_size);
  RUN_TEST(test_nrrdCheck_unknown_type);
  RUN_TEST(test_nrrdCheck_block_without_blocksize);
  RUN_TEST(test_nrrdCheck_dim_too_large);
  TEST_SUMMARY();
}
