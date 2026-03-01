/*
 * test_iostate.c -- NrrdIoState management (8 tests)
 */
#include <teem/nrrd.h>
#include "test_harness.h"

/* 1 */
static void
test_nio_new_defaults(void) {
  NrrdIoState *nio = nrrdIoStateNew();
  ASSERT_NOT_NULL(nio);
  /* default encoding is NULL (unset) until specified */
  ASSERT_EQ(0, nio->lineSkip);
  ASSERT_EQ(0, nio->byteSkip);
  ASSERT_EQ(0, nio->detachedHeader);
  nrrdIoStateNix(nio);
}

/* 2 */
static void
test_nio_set_encoding(void) {
  NrrdIoState *nio = nrrdIoStateNew();
  ASSERT_EQ(0, nrrdIoStateEncodingSet(nio, nrrdEncodingRaw));
  ASSERT_TRUE(nio->encoding == nrrdEncodingRaw);
  nrrdIoStateNix(nio);
}

/* 3 */
static void
test_nio_set_format(void) {
  NrrdIoState *nio = nrrdIoStateNew();
  ASSERT_EQ(0, nrrdIoStateFormatSet(nio, nrrdFormatNRRD));
  ASSERT_TRUE(nio->format == nrrdFormatNRRD);
  nrrdIoStateNix(nio);
}

/* 4 */
static void
test_nio_set_endian(void) {
  NrrdIoState *nio = nrrdIoStateNew();
  nio->endian = airEndianLittle;
  ASSERT_EQ(airEndianLittle, nio->endian);
  nio->endian = airEndianBig;
  ASSERT_EQ(airEndianBig, nio->endian);
  nrrdIoStateNix(nio);
}

/* 5 */
static void
test_nio_keepNrrdDataFileOpen(void) {
  NrrdIoState *nio = nrrdIoStateNew();
  ASSERT_EQ(0, nio->keepNrrdDataFileOpen);
  nio->keepNrrdDataFileOpen = 1;
  ASSERT_EQ(1, nio->keepNrrdDataFileOpen);
  nrrdIoStateNix(nio);
}

/* 6 */
static void
test_nio_charsPerLine_valsPerLine(void) {
  NrrdIoState *nio = nrrdIoStateNew();
  /* Defaults set by nrrdDefaultWriteCharsPerLine / nrrdDefaultWriteValsPerLine */
  ASSERT_TRUE(nio->charsPerLine > 0);
  ASSERT_TRUE(nio->valsPerLine > 0);
  nio->charsPerLine = 80;
  nio->valsPerLine = 10;
  ASSERT_EQ(80, nio->charsPerLine);
  ASSERT_EQ(10, nio->valsPerLine);
  nrrdIoStateNix(nio);
}

/* 7 */
static void
test_nio_bareText(void) {
  NrrdIoState *nio = nrrdIoStateNew();
  nio->bareText = AIR_TRUE;
  ASSERT_TRUE(nio->bareText);
  nio->bareText = AIR_FALSE;
  ASSERT_FALSE(nio->bareText);
  nrrdIoStateNix(nio);
}

/* 8 */
static void
test_nio_skipData(void) {
  NrrdIoState *nio = nrrdIoStateNew();
  nio->skipData = AIR_TRUE;
  ASSERT_TRUE(nio->skipData);
  nio->skipData = AIR_FALSE;
  ASSERT_FALSE(nio->skipData);
  nrrdIoStateNix(nio);
}

int
main(void) {
  printf("test_iostate:\n");
  RUN_TEST(test_nio_new_defaults);
  RUN_TEST(test_nio_set_encoding);
  RUN_TEST(test_nio_set_format);
  RUN_TEST(test_nio_set_endian);
  RUN_TEST(test_nio_keepNrrdDataFileOpen);
  RUN_TEST(test_nio_charsPerLine_valsPerLine);
  RUN_TEST(test_nio_bareText);
  RUN_TEST(test_nio_skipData);
  TEST_SUMMARY();
}
