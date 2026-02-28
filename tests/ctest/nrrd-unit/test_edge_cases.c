/*
 * test_edge_cases.c -- Limits, errors, boundary conditions (15 tests)
 * Adapted for Teem 2.0.0 CTest infrastructure.
 */
#include <teem/nrrd.h>
#include <float.h>
#include "test_harness.h"
#include "testutil.h"

/* 1 */
static void
test_max_dimension(void) {
  Nrrd *n = nrrdNew();
  size_t sizes[NRRD_DIM_MAX];
  unsigned int i;
  for (i = 0; i < NRRD_DIM_MAX; i++)
    sizes[i] = 2;
  ASSERT_EQ(0, nrrdAlloc_nva(n, nrrdTypeUChar, NRRD_DIM_MAX, sizes));
  ASSERT_EQ(NRRD_DIM_MAX, n->dim);
  nrrdNuke(n);
}

/* 2 */
static void
test_one_element(void) {
  char *path = teemTestTmpPath("test_edge_one.nrrd");
  Nrrd *n = nrrdNew();
  size_t s = 1;
  ASSERT_EQ(0, nrrdAlloc_nva(n, nrrdTypeFloat, 1, &s));
  float *d = (float *)n->data;
  d[0] = 42.0f;

  ASSERT_EQ(0, nrrdSave(path, n, NULL));
  Nrrd *loaded = nrrdNew();
  ASSERT_EQ(0, nrrdLoad(loaded, path, NULL));
  float *ld = (float *)loaded->data;
  ASSERT_DOUBLE_EQ(42.0, ld[0], 1e-6);

  nrrdNuke(n);
  nrrdNuke(loaded);
  remove(path);
  free(path);
}

/* 3 */
static void
test_empty_content_string(void) {
  Nrrd *n = nrrdNew();
  size_t s = 4;
  nrrdAlloc_nva(n, nrrdTypeFloat, 1, &s);
  n->content = airStrdup("");
  ASSERT_STR_EQ("", n->content);
  nrrdNuke(n);
}

/* 4 */
static void
test_long_content_string(void) {
  Nrrd *n = nrrdNew();
  size_t s = 4;
  nrrdAlloc_nva(n, nrrdTypeFloat, 1, &s);
  /* Build a 1000-char string */
  char buf[1001];
  memset(buf, 'A', 1000);
  buf[1000] = '\0';
  n->content = airStrdup(buf);
  ASSERT_EQ(1000, (int)strlen(n->content));
  nrrdNuke(n);
}

/* 5 */
static void
test_label_with_quotes(void) {
  char *path = teemTestTmpPath("test_edge_quote.nrrd");
  Nrrd *n = nrrdNew();
  size_t sizes[2] = {3, 4};
  nrrdAlloc_nva(n, nrrdTypeFloat, 2, sizes);
  nrrdAxisInfoSet_nva(n, nrrdAxisInfoLabel,
                      (const char *[]){"axis \"zero\"", "axis one"});
  ASSERT_NOT_NULL(n->axis[0].label);

  /* roundtrip */
  ASSERT_EQ(0, nrrdSave(path, n, NULL));
  Nrrd *loaded = nrrdNew();
  ASSERT_EQ(0, nrrdLoad(loaded, path, NULL));
  /* The escaped quote should survive */
  ASSERT_NOT_NULL(loaded->axis[0].label);
  ASSERT_TRUE(strstr(loaded->axis[0].label, "axis") != NULL);

  nrrdNuke(n);
  nrrdNuke(loaded);
  remove(path);
  free(path);
}

/* 6 */
static void
test_unicode_passthrough(void) {
  /* NRRD treats strings as byte sequences; UTF-8 should pass through */
  Nrrd *n = nrrdNew();
  n->content = airStrdup("caf\xc3\xa9"); /* "cafe" with e-acute */
  ASSERT_NOT_NULL(n->content);
  ASSERT_TRUE(strlen(n->content) == 5); /* 4 ASCII + 2-byte UTF-8 char */
  nrrdNix(n);
}

/* 7 */
static void
test_save_dev_null(void) {
  Nrrd *n = nrrdNew();
  size_t s = 4;
  nrrdAlloc_nva(n, nrrdTypeFloat, 1, &s);
  /* /dev/null should accept writes without error */
  ASSERT_EQ(0, nrrdSave("/dev/null", n, NULL));
  nrrdNuke(n);
}

/* 8 */
static void
test_load_nonexistent(void) {
  Nrrd *n = nrrdNew();
  ASSERT_TRUE(nrrdLoad(n, "nonexistent_file_xyz.nrrd", NULL) != 0);
  nrrdNix(n);
}

/* 9 */
static void
test_zero_length_axis_fails(void) {
  Nrrd *n = nrrdNew();
  size_t s = 0;
  /* Allocating with size 0 should fail */
  ASSERT_TRUE(nrrdAlloc_nva(n, nrrdTypeFloat, 1, &s) != 0);
  nrrdNix(n);
}

/* 10 */
static void
test_negative_spacing(void) {
  Nrrd *n = nrrdNew();
  size_t s = 10;
  nrrdAlloc_nva(n, nrrdTypeFloat, 1, &s);
  n->axis[0].spacing = -1.5;
  /* negative spacing is allowed */
  ASSERT_DOUBLE_EQ(-1.5, n->axis[0].spacing, 1e-15);
  nrrdNuke(n);
}

/* 11 */
static void
test_nan_roundtrip(void) {
  char *path = teemTestTmpPath("test_edge_nan.nrrd");
  Nrrd *n = nrrdNew();
  size_t s = 2;
  nrrdAlloc_nva(n, nrrdTypeFloat, 1, &s);
  float *d = (float *)n->data;
  d[0] = (float)AIR_NAN;
  d[1] = 1.0f;

  NrrdIoState *nio = nrrdIoStateNew();
  nrrdIoStateEncodingSet(nio, nrrdEncodingAscii);
  ASSERT_EQ(0, nrrdSave(path, n, nio));

  Nrrd *loaded = nrrdNew();
  ASSERT_EQ(0, nrrdLoad(loaded, path, NULL));
  float *ld = (float *)loaded->data;
  ASSERT_TRUE(airIsNaN(ld[0]));
  ASSERT_DOUBLE_EQ(1.0, ld[1], 1e-6);

  nrrdIoStateNix(nio);
  nrrdNuke(n);
  nrrdNuke(loaded);
  remove(path);
  free(path);
}

/* 12 */
static void
test_inf_roundtrip(void) {
  char *path = teemTestTmpPath("test_edge_inf.nrrd");
  Nrrd *n = nrrdNew();
  size_t s = 2;
  nrrdAlloc_nva(n, nrrdTypeFloat, 1, &s);
  float *d = (float *)n->data;
  d[0] = (float)AIR_POS_INF;
  d[1] = (float)AIR_NEG_INF;

  NrrdIoState *nio = nrrdIoStateNew();
  nrrdIoStateEncodingSet(nio, nrrdEncodingAscii);
  ASSERT_EQ(0, nrrdSave(path, n, nio));

  Nrrd *loaded = nrrdNew();
  ASSERT_EQ(0, nrrdLoad(loaded, path, NULL));
  float *ld = (float *)loaded->data;
  ASSERT_TRUE(airIsInf_d(ld[0]) == 1);
  ASSERT_TRUE(airIsInf_d(ld[1]) == -1);

  nrrdIoStateNix(nio);
  nrrdNuke(n);
  nrrdNuke(loaded);
  remove(path);
  free(path);
}

/* 13 */
static void
test_mixed_nan_inf_finite(void) {
  char *path = teemTestTmpPath("test_edge_mixed.nrrd");
  Nrrd *n = nrrdNew();
  size_t s = 4;
  nrrdAlloc_nva(n, nrrdTypeDouble, 1, &s);
  double *d = (double *)n->data;
  d[0] = AIR_NAN;
  d[1] = AIR_POS_INF;
  d[2] = AIR_NEG_INF;
  d[3] = 3.14159;

  NrrdIoState *nio = nrrdIoStateNew();
  nrrdIoStateEncodingSet(nio, nrrdEncodingAscii);
  ASSERT_EQ(0, nrrdSave(path, n, nio));

  Nrrd *loaded = nrrdNew();
  ASSERT_EQ(0, nrrdLoad(loaded, path, NULL));
  double *ld = (double *)loaded->data;
  ASSERT_TRUE(airIsNaN(ld[0]));
  ASSERT_TRUE(airIsInf_d(ld[1]) == 1);
  ASSERT_TRUE(airIsInf_d(ld[2]) == -1);
  ASSERT_DOUBLE_EQ(3.14159, ld[3], 1e-10);

  nrrdIoStateNix(nio);
  nrrdNuke(n);
  nrrdNuke(loaded);
  remove(path);
  free(path);
}

/* 14 */
static void
test_type_mismatch_convert(void) {
  /* Converting float data to int should work via nrrdConvert */
  Nrrd *n = nrrdNew();
  size_t s = 4;
  nrrdAlloc_nva(n, nrrdTypeFloat, 1, &s);
  float *d = (float *)n->data;
  d[0] = 1.9f;
  d[1] = 2.1f;
  d[2] = -3.7f;
  d[3] = 0.0f;

  Nrrd *dst = nrrdNew();
  ASSERT_EQ(0, nrrdConvert(dst, n, nrrdTypeInt));
  int *id = (int *)dst->data;
  /* Conversion truncates toward zero in reference impl */
  ASSERT_EQ(1, id[0]);
  ASSERT_EQ(2, id[1]);
  ASSERT_TRUE(id[2] == -3 || id[2] == -4); /* impl-dependent rounding */
  ASSERT_EQ(0, id[3]);

  nrrdNuke(n);
  nrrdNuke(dst);
}

/* 15 */
static void
test_encoding_name_lookup(void) {
  /* Verify encoding names are accessible */
  ASSERT_STR_EQ("raw", nrrdEncodingRaw->name);
  ASSERT_STR_EQ("ASCII", nrrdEncodingAscii->name);
  ASSERT_STR_EQ("hex", nrrdEncodingHex->name);
  ASSERT_STR_EQ("gzip", nrrdEncodingGzip->name);
  ASSERT_STR_EQ("bzip2", nrrdEncodingBzip2->name);
}

int
main(void) {
  printf("test_edge_cases:\n");
  RUN_TEST(test_max_dimension);
  RUN_TEST(test_one_element);
  RUN_TEST(test_empty_content_string);
  RUN_TEST(test_long_content_string);
  RUN_TEST(test_label_with_quotes);
  RUN_TEST(test_unicode_passthrough);
  RUN_TEST(test_save_dev_null);
  RUN_TEST(test_load_nonexistent);
  RUN_TEST(test_zero_length_axis_fails);
  RUN_TEST(test_negative_spacing);
  RUN_TEST(test_nan_roundtrip);
  RUN_TEST(test_inf_roundtrip);
  RUN_TEST(test_mixed_nan_inf_finite);
  RUN_TEST(test_type_mismatch_convert);
  RUN_TEST(test_encoding_name_lookup);
  TEST_SUMMARY();
}
