/*
 * test_encoding.c -- Round-trip encode/decode (15 tests)
 * Adapted for Teem 2.0.0 CTest infrastructure.
 */
#include <teem/nrrd.h>
#include "test_harness.h"
#include "testutil.h"

/*
 * Helper: allocate a 1-D nrrd of given type and size, fill with
 * sequential values, save to fname, load back, and compare.
 * Returns 0 on success.
 */
static int
roundtrip(int type, size_t count, const NrrdEncoding *enc, const char *fname) {
  char *path = teemTestTmpPath(fname);
  Nrrd *src = nrrdNew();
  nrrdAlloc_nva(src, type, 1, &count);
  if (!src->data) {
    free(path);
    return 1;
  }

  /* fill with sequential values */
  size_t i;
  switch (type) {
  case nrrdTypeInt: {
    int *d = (int *)src->data;
    for (i = 0; i < count; i++)
      d[i] = (int)i;
  } break;
  case nrrdTypeFloat: {
    float *d = (float *)src->data;
    for (i = 0; i < count; i++)
      d[i] = (float)i * 0.5f;
  } break;
  case nrrdTypeDouble: {
    double *d = (double *)src->data;
    for (i = 0; i < count; i++)
      d[i] = (double)i * 0.25;
  } break;
  case nrrdTypeUChar: {
    unsigned char *d = (unsigned char *)src->data;
    for (i = 0; i < count; i++)
      d[i] = (unsigned char)(i % 256);
  } break;
  case nrrdTypeShort: {
    short *d = (short *)src->data;
    for (i = 0; i < count; i++)
      d[i] = (short)(i - count / 2);
  } break;
  default:
    break;
  }

  NrrdIoState *nio = nrrdIoStateNew();
  nrrdIoStateEncodingSet(nio, enc);
  if (nrrdSave(path, src, nio)) {
    nrrdIoStateNix(nio);
    nrrdNuke(src);
    free(path);
    return 1;
  }
  nrrdIoStateNix(nio);

  Nrrd *dst = nrrdNew();
  if (nrrdLoad(dst, path, NULL)) {
    nrrdNuke(src);
    nrrdNuke(dst);
    remove(path);
    free(path);
    return 1;
  }

  /* compare */
  int ok = (dst->type == type && dst->axis[0].size == count);
  if (ok) {
    ok = (memcmp(src->data, dst->data, count * nrrdTypeSize[type]) == 0);
  }

  nrrdNuke(src);
  nrrdNuke(dst);
  remove(path);
  free(path);
  return ok ? 0 : 1;
}

/* 1 */
static void
test_raw_int(void) {
  ASSERT_EQ(0, roundtrip(nrrdTypeInt, 64, nrrdEncodingRaw, "test_enc_raw_int.nrrd"));
}

/* 2 */
static void
test_raw_float(void) {
  ASSERT_EQ(0, roundtrip(nrrdTypeFloat, 64, nrrdEncodingRaw, "test_enc_raw_float.nrrd"));
}

/* 3 */
static void
test_raw_double(void) {
  ASSERT_EQ(0,
            roundtrip(nrrdTypeDouble, 64, nrrdEncodingRaw, "test_enc_raw_double.nrrd"));
}

/* 4 */
static void
test_ascii_int(void) {
  ASSERT_EQ(0, roundtrip(nrrdTypeInt, 32, nrrdEncodingAscii, "test_enc_ascii_int.nrrd"));
}

/* 5 */
static void
test_ascii_float(void) {
  ASSERT_EQ(0,
            roundtrip(nrrdTypeFloat, 32, nrrdEncodingAscii, "test_enc_ascii_float.nrrd"));
}

/* 6 */
static void
test_hex_roundtrip(void) {
  ASSERT_EQ(0, roundtrip(nrrdTypeUChar, 64, nrrdEncodingHex, "test_enc_hex.nrrd"));
}

/* 7 */
static void
test_gzip_roundtrip(void) {
  if (!nrrdEncodingGzip->available()) {
    printf("(gzip not available, skipping) ");
    return;
  }
  ASSERT_EQ(0, roundtrip(nrrdTypeFloat, 256, nrrdEncodingGzip, "test_enc_gzip.nrrd"));
}

/* 8 */
static void
test_gzip_levels(void) {
  if (!nrrdEncodingGzip->available()) {
    printf("(gzip not available, skipping) ");
    return;
  }
  char *path_l1 = teemTestTmpPath("test_gz_l1.nrrd");
  char *path_l9 = teemTestTmpPath("test_gz_l9.nrrd");

  /* Just verify level 1 and level 9 both roundtrip */
  Nrrd *n = nrrdNew();
  size_t sz = 128;
  nrrdAlloc_nva(n, nrrdTypeFloat, 1, &sz);
  float *d = (float *)n->data;
  size_t i;
  for (i = 0; i < sz; i++)
    d[i] = (float)i;

  NrrdIoState *nio = nrrdIoStateNew();
  nrrdIoStateEncodingSet(nio, nrrdEncodingGzip);
  nio->zlibLevel = 1;
  ASSERT_EQ(0, nrrdSave(path_l1, n, nio));
  nio->zlibLevel = 9;
  ASSERT_EQ(0, nrrdSave(path_l9, n, nio));

  Nrrd *l1 = nrrdNew();
  ASSERT_EQ(0, nrrdLoad(l1, path_l1, NULL));
  ASSERT_EQ(0, memcmp(n->data, l1->data, sz * sizeof(float)));

  Nrrd *l9 = nrrdNew();
  ASSERT_EQ(0, nrrdLoad(l9, path_l9, NULL));
  ASSERT_EQ(0, memcmp(n->data, l9->data, sz * sizeof(float)));

  nrrdIoStateNix(nio);
  nrrdNuke(n);
  nrrdNuke(l1);
  nrrdNuke(l9);
  remove(path_l1);
  remove(path_l9);
  free(path_l1);
  free(path_l9);
}

/* 9 */
static void
test_bzip2_roundtrip(void) {
  if (!nrrdEncodingBzip2->available()) {
    printf("(bzip2 not available, skipping) ");
    return;
  }
  ASSERT_EQ(0, roundtrip(nrrdTypeFloat, 256, nrrdEncodingBzip2, "test_enc_bz2.nrrd"));
}

/* 10 */
static void
test_raw_big_endian(void) {
  char *path = teemTestTmpPath("test_raw_be.nrrd");
  /* Manually construct a big-endian NRRD file and verify the reader
   * byte-swaps correctly on this (assumed LE) machine. */
  int vals[] = {0x01020304, 0x05060708};
  size_t nvals = 2;
  FILE *fp = fopen(path, "wb");
  ASSERT_NOT_NULL(fp);
  fprintf(fp, "NRRD0004\n");
  fprintf(fp, "type: int32\n");
  fprintf(fp, "dimension: 1\n");
  fprintf(fp, "sizes: 2\n");
  fprintf(fp, "encoding: raw\n");
  fprintf(fp, "endian: big\n");
  fprintf(fp, "\n");
  /* Write big-endian bytes for each value */
  size_t i;
  for (i = 0; i < nvals; i++) {
    unsigned char be[4];
    be[0] = (unsigned char)((vals[i] >> 24) & 0xFF);
    be[1] = (unsigned char)((vals[i] >> 16) & 0xFF);
    be[2] = (unsigned char)((vals[i] >> 8) & 0xFF);
    be[3] = (unsigned char)((vals[i]) & 0xFF);
    fwrite(be, 1, 4, fp);
  }
  fclose(fp);

  Nrrd *loaded = nrrdNew();
  ASSERT_EQ(0, nrrdLoad(loaded, path, NULL));
  int *ld = (int *)loaded->data;
  ASSERT_EQ(vals[0], ld[0]);
  ASSERT_EQ(vals[1], ld[1]);

  nrrdNuke(loaded);
  remove(path);
  free(path);
}

/* 11 */
static void
test_raw_little_endian(void) {
  char *path = teemTestTmpPath("test_raw_le.nrrd");
  Nrrd *n = nrrdNew();
  size_t sz = 16;
  nrrdAlloc_nva(n, nrrdTypeInt, 1, &sz);
  int *d = (int *)n->data;
  size_t i;
  for (i = 0; i < sz; i++)
    d[i] = (int)(i * 11);

  NrrdIoState *nio = nrrdIoStateNew();
  nrrdIoStateEncodingSet(nio, nrrdEncodingRaw);
  nio->endian = airEndianLittle;
  ASSERT_EQ(0, nrrdSave(path, n, nio));

  Nrrd *loaded = nrrdNew();
  ASSERT_EQ(0, nrrdLoad(loaded, path, NULL));
  ASSERT_EQ(0, memcmp(n->data, loaded->data, sz * sizeof(int)));

  nrrdIoStateNix(nio);
  nrrdNuke(n);
  nrrdNuke(loaded);
  remove(path);
  free(path);
}

/* 12 */
static void
test_endian_swap_verification(void) {
  char *path = teemTestTmpPath("test_endian.nrrd");
  Nrrd *n = nrrdNew();
  size_t sz = 1;
  nrrdAlloc_nva(n, nrrdTypeInt, 1, &sz);
  int *d = (int *)n->data;
  d[0] = 0x01020304;

  ASSERT_EQ(0, nrrdSave(path, n, NULL));

  /* Load back -- should get original value */
  Nrrd *loaded = nrrdNew();
  ASSERT_EQ(0, nrrdLoad(loaded, path, NULL));
  int *ld = (int *)loaded->data;
  ASSERT_EQ(0x01020304, ld[0]);

  nrrdNuke(n);
  nrrdNuke(loaded);
  remove(path);
  free(path);
}

/* 13 */
static void
test_ascii_line_delimited(void) {
  ASSERT_EQ(0,
            roundtrip(nrrdTypeShort, 20, nrrdEncodingAscii, "test_enc_ascii_short.nrrd"));
}

/* 14 */
static void
test_multidim_roundtrip(void) {
  char *path = teemTestTmpPath("test_enc_3d.nrrd");
  Nrrd *n = nrrdNew();
  size_t sizes[3] = {4, 5, 6};
  nrrdAlloc_nva(n, nrrdTypeFloat, 3, sizes);
  float *d = (float *)n->data;
  size_t i, total = 4 * 5 * 6;
  for (i = 0; i < total; i++)
    d[i] = (float)i;

  ASSERT_EQ(0, nrrdSave(path, n, NULL));

  Nrrd *loaded = nrrdNew();
  ASSERT_EQ(0, nrrdLoad(loaded, path, NULL));
  ASSERT_EQ(3, loaded->dim);
  ASSERT_EQ(4, loaded->axis[0].size);
  ASSERT_EQ(5, loaded->axis[1].size);
  ASSERT_EQ(6, loaded->axis[2].size);
  ASSERT_EQ(0, memcmp(n->data, loaded->data, total * sizeof(float)));

  nrrdNuke(n);
  nrrdNuke(loaded);
  remove(path);
  free(path);
}

/* 15 */
static void
test_large_array_roundtrip(void) {
  char *path = teemTestTmpPath("test_enc_large.nrrd");
  size_t sz = 1000000;
  Nrrd *n = nrrdNew();
  nrrdAlloc_nva(n, nrrdTypeFloat, 1, &sz);
  float *d = (float *)n->data;
  size_t i;
  for (i = 0; i < sz; i++)
    d[i] = (float)i;

  ASSERT_EQ(0, nrrdSave(path, n, NULL));

  Nrrd *loaded = nrrdNew();
  ASSERT_EQ(0, nrrdLoad(loaded, path, NULL));
  ASSERT_EQ(0, memcmp(n->data, loaded->data, sz * sizeof(float)));

  nrrdNuke(n);
  nrrdNuke(loaded);
  remove(path);
  free(path);
}

int
main(void) {
  printf("test_encoding:\n");
  RUN_TEST(test_raw_int);
  RUN_TEST(test_raw_float);
  RUN_TEST(test_raw_double);
  RUN_TEST(test_ascii_int);
  RUN_TEST(test_ascii_float);
  RUN_TEST(test_hex_roundtrip);
  RUN_TEST(test_gzip_roundtrip);
  RUN_TEST(test_gzip_levels);
  RUN_TEST(test_bzip2_roundtrip);
  RUN_TEST(test_raw_big_endian);
  RUN_TEST(test_raw_little_endian);
  RUN_TEST(test_endian_swap_verification);
  RUN_TEST(test_ascii_line_delimited);
  RUN_TEST(test_multidim_roundtrip);
  RUN_TEST(test_large_array_roundtrip);
  TEST_SUMMARY();
}
