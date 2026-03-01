/*
 * test_types.c -- Type properties and conversion (7 tests)
 */
#include <teem/nrrd.h>
#include "test_harness.h"

/* 1 */
static void
test_nrrdTypeSize(void) {
  ASSERT_EQ(1, nrrdTypeSize[nrrdTypeChar]);
  ASSERT_EQ(1, nrrdTypeSize[nrrdTypeUChar]);
  ASSERT_EQ(2, nrrdTypeSize[nrrdTypeShort]);
  ASSERT_EQ(2, nrrdTypeSize[nrrdTypeUShort]);
  ASSERT_EQ(4, nrrdTypeSize[nrrdTypeInt]);
  ASSERT_EQ(4, nrrdTypeSize[nrrdTypeUInt]);
  ASSERT_EQ(8, nrrdTypeSize[nrrdTypeLLong]);
  ASSERT_EQ(8, nrrdTypeSize[nrrdTypeULLong]);
  ASSERT_EQ(4, nrrdTypeSize[nrrdTypeFloat]);
  ASSERT_EQ(8, nrrdTypeSize[nrrdTypeDouble]);
  ASSERT_EQ(0, nrrdTypeSize[nrrdTypeBlock]); /* block has dynamic size */
}

/* 2 */
static void
test_nrrdTypeIsIntegral(void) {
  ASSERT_TRUE(nrrdTypeIsIntegral[nrrdTypeChar]);
  ASSERT_TRUE(nrrdTypeIsIntegral[nrrdTypeUChar]);
  ASSERT_TRUE(nrrdTypeIsIntegral[nrrdTypeShort]);
  ASSERT_TRUE(nrrdTypeIsIntegral[nrrdTypeInt]);
  ASSERT_TRUE(nrrdTypeIsIntegral[nrrdTypeLLong]);
  ASSERT_FALSE(nrrdTypeIsIntegral[nrrdTypeFloat]);
  ASSERT_FALSE(nrrdTypeIsIntegral[nrrdTypeDouble]);
}

/* 3 */
static void
test_nrrdTypeIsUnsigned(void) {
  ASSERT_FALSE(nrrdTypeIsUnsigned[nrrdTypeChar]);
  ASSERT_TRUE(nrrdTypeIsUnsigned[nrrdTypeUChar]);
  ASSERT_FALSE(nrrdTypeIsUnsigned[nrrdTypeShort]);
  ASSERT_TRUE(nrrdTypeIsUnsigned[nrrdTypeUShort]);
  ASSERT_FALSE(nrrdTypeIsUnsigned[nrrdTypeInt]);
  ASSERT_TRUE(nrrdTypeIsUnsigned[nrrdTypeUInt]);
  ASSERT_FALSE(nrrdTypeIsUnsigned[nrrdTypeLLong]);
  ASSERT_TRUE(nrrdTypeIsUnsigned[nrrdTypeULLong]);
}

/* 4 */
static void
test_nrrdTypeMinMax(void) {
  /* nrrdTypeMin/Max are doubles; check a few well-known values */
  ASSERT_DOUBLE_EQ(-128.0, nrrdTypeMin[nrrdTypeChar], 0.5);
  ASSERT_DOUBLE_EQ(127.0, nrrdTypeMax[nrrdTypeChar], 0.5);
  ASSERT_DOUBLE_EQ(0.0, nrrdTypeMin[nrrdTypeUChar], 0.5);
  ASSERT_DOUBLE_EQ(255.0, nrrdTypeMax[nrrdTypeUChar], 0.5);
  ASSERT_DOUBLE_EQ(0.0, nrrdTypeMin[nrrdTypeUShort], 0.5);
  ASSERT_DOUBLE_EQ(65535.0, nrrdTypeMax[nrrdTypeUShort], 0.5);
}

/* 5 */
static void
test_nrrdTypeConvert(void) {
  Nrrd *src = nrrdNew();
  size_t size = 4;
  nrrdAlloc_nva(src, nrrdTypeFloat, 1, &size);
  float *f = (float *)src->data;
  f[0] = 0.0f;
  f[1] = 1.0f;
  f[2] = 127.5f;
  f[3] = 255.0f;

  Nrrd *dst = nrrdNew();
  ASSERT_EQ(0, nrrdConvert(dst, src, nrrdTypeUChar));
  unsigned char *u = (unsigned char *)dst->data;
  ASSERT_EQ(0, u[0]);
  ASSERT_EQ(1, u[1]);
  /* 127.5 rounds to 127 or 128 depending on impl */
  ASSERT_TRUE(u[2] == 127 || u[2] == 128);
  ASSERT_EQ(255, u[3]);

  nrrdNuke(src);
  nrrdNuke(dst);
}

/* 6 */
static void
test_elementSize_typeSize_consistency(void) {
  Nrrd *n = nrrdNew();
  size_t size = 10;

  nrrdAlloc_nva(n, nrrdTypeFloat, 1, &size);
  ASSERT_EQ(nrrdTypeSize[nrrdTypeFloat], nrrdElementSize(n));

  nrrdEmpty(n);
  nrrdAlloc_nva(n, nrrdTypeDouble, 1, &size);
  ASSERT_EQ(nrrdTypeSize[nrrdTypeDouble], nrrdElementSize(n));

  nrrdNuke(n);
}

/* 7 */
static void
test_block_type_size(void) {
  Nrrd *n = nrrdNew();
  n->blockSize = 24;
  size_t size = 5;
  nrrdAlloc_nva(n, nrrdTypeBlock, 1, &size);
  ASSERT_EQ(24, nrrdElementSize(n));
  nrrdNuke(n);
}

int
main(void) {
  printf("test_types:\n");
  RUN_TEST(test_nrrdTypeSize);
  RUN_TEST(test_nrrdTypeIsIntegral);
  RUN_TEST(test_nrrdTypeIsUnsigned);
  RUN_TEST(test_nrrdTypeMinMax);
  RUN_TEST(test_nrrdTypeConvert);
  RUN_TEST(test_elementSize_typeSize_consistency);
  RUN_TEST(test_block_type_size);
  TEST_SUMMARY();
}
