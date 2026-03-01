/*
 * test_lifecycle.c -- Nrrd object create / copy / destroy (12 tests)
 */
#include <teem/nrrd.h>
#include "test_harness.h"

/* 1 */
static void
test_nrrdNew_returns_non_null(void) {
  Nrrd *n = nrrdNew();
  ASSERT_NOT_NULL(n);
  nrrdNix(n);
}

/* 2 */
static void
test_nrrdNix_frees_without_crash(void) {
  Nrrd *n = nrrdNew();
  ASSERT_NOT_NULL(n);
  nrrdNix(n); /* should not crash */
  ASSERT_TRUE(1);
}

/* 3 */
static void
test_nrrdNuke_frees_data(void) {
  Nrrd *n = nrrdNew();
  size_t size = 10;
  ASSERT_EQ(0, nrrdAlloc_nva(n, nrrdTypeFloat, 1, &size));
  ASSERT_NOT_NULL(n->data);
  nrrdNuke(n); /* frees both data and struct */
  ASSERT_TRUE(1);
}

/* 4 */
static void
test_nrrdEmpty_clears_data(void) {
  Nrrd *n = nrrdNew();
  size_t size = 10;
  nrrdAlloc_nva(n, nrrdTypeFloat, 1, &size);
  ASSERT_NOT_NULL(n->data);
  nrrdEmpty(n);
  ASSERT_NULL(n->data);
  ASSERT_EQ(0, n->dim);
  nrrdNix(n);
}

/* 5 */
static void
test_nrrdCopy_deep_copies(void) {
  Nrrd *src = nrrdNew();
  size_t size = 16;
  nrrdAlloc_nva(src, nrrdTypeInt, 1, &size);
  int *data = (int *)src->data;
  for (int i = 0; i < 16; i++)
    data[i] = i * 3;

  Nrrd *dst = nrrdNew();
  ASSERT_EQ(0, nrrdCopy(dst, src));
  ASSERT_NOT_NULL(dst->data);
  ASSERT_TRUE(dst->data != src->data); /* distinct buffer */

  int *ddata = (int *)dst->data;
  for (int i = 0; i < 16; i++) {
    ASSERT_EQ(i * 3, ddata[i]);
  }
  nrrdNuke(src);
  nrrdNuke(dst);
}

/* 6 */
static void
test_copy_independence(void) {
  Nrrd *src = nrrdNew();
  size_t size = 4;
  nrrdAlloc_nva(src, nrrdTypeDouble, 1, &size);
  double *sd = (double *)src->data;
  sd[0] = 1.0;
  sd[1] = 2.0;
  sd[2] = 3.0;
  sd[3] = 4.0;

  Nrrd *dst = nrrdNew();
  nrrdCopy(dst, src);

  /* modify copy */
  double *dd = (double *)dst->data;
  dd[0] = 99.0;

  /* original unchanged */
  ASSERT_DOUBLE_EQ(1.0, sd[0], 1e-15);
  nrrdNuke(src);
  nrrdNuke(dst);
}

/* 7 */
static void
test_nrrdWrap_basic(void) {
  float buf[6] = {1, 2, 3, 4, 5, 6};
  Nrrd *n = nrrdNew();
  size_t sizes[2] = {3, 2};
  ASSERT_EQ(0, nrrdWrap_nva(n, buf, nrrdTypeFloat, 2, sizes));
  ASSERT_TRUE(n->data == buf);
  ASSERT_EQ(2, n->dim);
  ASSERT_EQ(3, n->axis[0].size);
  ASSERT_EQ(2, n->axis[1].size);
  nrrdNix(n); /* nrrdNix does NOT free the wrapped data */
}

/* 8 */
static void
test_double_nrrdNuke_safety(void) {
  /*
   * nrrdNuke frees both data and struct.  We cannot call it twice
   * on the same pointer.  But we CAN nrrdNuke then create fresh.
   */
  Nrrd *n = nrrdNew();
  size_t s = 4;
  nrrdAlloc_nva(n, nrrdTypeFloat, 1, &s);
  nrrdNuke(n);
  /* allocate a fresh nrrd -- no crash */
  n = nrrdNew();
  ASSERT_NOT_NULL(n);
  nrrdNix(n);
}

/* 9 */
static void
test_nrrdNew_defaults(void) {
  Nrrd *n = nrrdNew();
  ASSERT_EQ(nrrdTypeUnknown, n->type);
  ASSERT_EQ(0, n->dim);
  ASSERT_NULL(n->data);
  ASSERT_EQ(0, n->blockSize);
  ASSERT_EQ(nrrdSpaceUnknown, n->space);
  ASSERT_EQ(0, n->spaceDim);
  nrrdNix(n);
}

/* 10 */
static void
test_nrrdAlloc_int(void) {
  Nrrd *n = nrrdNew();
  size_t s = 100;
  ASSERT_EQ(0, nrrdAlloc_nva(n, nrrdTypeInt, 1, &s));
  ASSERT_EQ(nrrdTypeInt, n->type);
  ASSERT_EQ(100, n->axis[0].size);
  ASSERT_NOT_NULL(n->data);
  nrrdNuke(n);
}

/* 11 */
static void
test_nrrdAlloc_double(void) {
  Nrrd *n = nrrdNew();
  size_t sizes[3] = {4, 5, 6};
  ASSERT_EQ(0, nrrdAlloc_nva(n, nrrdTypeDouble, 3, sizes));
  ASSERT_EQ(nrrdTypeDouble, n->type);
  ASSERT_EQ(3, n->dim);
  ASSERT_EQ(4, n->axis[0].size);
  ASSERT_EQ(5, n->axis[1].size);
  ASSERT_EQ(6, n->axis[2].size);
  nrrdNuke(n);
}

/* 12 */
static void
test_nrrdAlloc_block(void) {
  Nrrd *n = nrrdNew();
  n->blockSize = 12;
  size_t s = 10;
  ASSERT_EQ(0, nrrdAlloc_nva(n, nrrdTypeBlock, 1, &s));
  ASSERT_EQ(nrrdTypeBlock, n->type);
  ASSERT_EQ(12, n->blockSize);
  nrrdNuke(n);
}

int
main(void) {
  printf("test_lifecycle:\n");
  RUN_TEST(test_nrrdNew_returns_non_null);
  RUN_TEST(test_nrrdNix_frees_without_crash);
  RUN_TEST(test_nrrdNuke_frees_data);
  RUN_TEST(test_nrrdEmpty_clears_data);
  RUN_TEST(test_nrrdCopy_deep_copies);
  RUN_TEST(test_copy_independence);
  RUN_TEST(test_nrrdWrap_basic);
  RUN_TEST(test_double_nrrdNuke_safety);
  RUN_TEST(test_nrrdNew_defaults);
  RUN_TEST(test_nrrdAlloc_int);
  RUN_TEST(test_nrrdAlloc_double);
  RUN_TEST(test_nrrdAlloc_block);
  TEST_SUMMARY();
}
