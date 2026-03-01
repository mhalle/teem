/*
 * test_ieee754.c -- IEEE 754 floating-point verification (24 tests)
 *
 * Exercises teem's air FP API: classification, generation, parts
 * decomposition, detection macros, string I/O, and NRRD roundtrips
 * of special values (NaN, Inf, denorms, negative zero).
 *
 * Adapted for Teem 2.0.0: uses airFPGen_f/airFPPartsToVal_f directly
 * (memcpy fix makes them correct on ARM64), airFP_NAN replaces
 * airFP_QNAN/SNAN.
 */
#include <teem/nrrd.h>
#include <float.h>
#include <string.h>
#include "test_harness.h"
#include "testutil.h"

/* Helper: save a float nrrd with given encoding, reload, return loaded Nrrd.
   Caller must nrrdNuke both n and *loadedP, and remove fname. */
static int
_save_load_float(Nrrd *n, Nrrd **loadedP, const char *fname, const NrrdEncoding *enc) {
  NrrdIoState *nio = nrrdIoStateNew();
  int ret;
  nrrdIoStateEncodingSet(nio, enc);
  ret = nrrdSave(fname, n, nio);
  nrrdIoStateNix(nio);
  if (ret)
    return ret;
  *loadedP = nrrdNew();
  return nrrdLoad(*loadedP, fname, NULL);
}

/* ================================================================
 * Group 1: Platform Sanity (1)
 * ================================================================ */

/* 1 */
static void
test_airSanity_passes(void) {
  int insane = airSanity();
  if (insane != airInsane_not) {
    fprintf(stderr, "    airSanity: %s\n", airInsaneErr(insane));
  }
  ASSERT_EQ(airInsane_not, insane);
}

/* ================================================================
 * Group 2: Gen/Class Roundtrip (3)
 * ================================================================ */

/* TeemV2: 9 non-Unknown FP classes (no separate SNAN/QNAN) */
static const int allClasses[] = {
    airFP_NAN,        airFP_POS_INF,    airFP_NEG_INF,  airFP_POS_NORM,
    airFP_NEG_NORM,   airFP_POS_DENORM, airFP_NEG_DENORM, airFP_POS_ZERO,
    airFP_NEG_ZERO};
static const int numClasses = 9;

/* 2 */
static void
test_gen_class_roundtrip_float(void) {
  int i;
  for (i = 0; i < numClasses; i++) {
    int cls = allClasses[i];
    float val = airFPGen_f(cls);
    int got = airFPClass_f(val);
    ASSERT_EQ(cls, got);
  }
}

/* 3 */
static void
test_gen_class_roundtrip_double(void) {
  int i;
  for (i = 0; i < numClasses; i++) {
    int cls = allClasses[i];
    double val = airFPGen_d(cls);
    int got = airFPClass_d(val);
    ASSERT_EQ(cls, got);
  }
}

/* 4 */
static void
test_float_to_double_class_preservation(void) {
  int i;
  for (i = 0; i < numClasses; i++) {
    int cls = allClasses[i];
    float fv = airFPGen_f(cls);
    double dv = (double)fv;
    int got = airFPClass_d(dv);
    /* Denorms may become zero or normal when cast; accept that */
    if ((cls == airFP_POS_DENORM || cls == airFP_NEG_DENORM) &&
        (got == airFP_POS_ZERO || got == airFP_NEG_ZERO || got == airFP_POS_NORM ||
         got == airFP_NEG_NORM))
      continue;
    ASSERT_EQ(cls, got);
  }
}

/* ================================================================
 * Group 3: Parts Decompose/Reconstruct (4)
 * ================================================================ */

/* 5 */
static void
test_parts_roundtrip_float_normal(void) {
  float vals[] = {1.0f, -1.0f, FLT_MAX, FLT_MIN, 3.14159f};
  int i;
  for (i = 0; i < 5; i++) {
    unsigned int sign, expo, mant;
    float orig = vals[i];
    float rebuilt;
    airFPValToParts_f(&sign, &expo, &mant, orig);
    rebuilt = airFPPartsToVal_f(sign, expo, mant);
    ASSERT_TRUE(memcmp(&orig, &rebuilt, sizeof(float)) == 0);
  }
}

/* 6 */
static void
test_parts_roundtrip_float_special(void) {
  int specials[] = {airFP_POS_INF,  airFP_NEG_INF,    airFP_NAN,       airFP_POS_ZERO,
                    airFP_NEG_ZERO, airFP_POS_DENORM, airFP_NEG_DENORM};
  int i;
  for (i = 0; i < 7; i++) {
    unsigned int sign, expo, mant;
    float orig = airFPGen_f(specials[i]);
    float rebuilt;
    airFPValToParts_f(&sign, &expo, &mant, orig);
    rebuilt = airFPPartsToVal_f(sign, expo, mant);
    ASSERT_TRUE(memcmp(&orig, &rebuilt, sizeof(float)) == 0);
  }
}

/* 7 */
static void
test_parts_roundtrip_double_normal(void) {
  double vals[] = {1.0, -1.0, DBL_MAX, DBL_MIN, 3.14159265358979};
  int i;
  for (i = 0; i < 5; i++) {
    unsigned int sign, expo, mant0, mant1;
    double orig = vals[i];
    double rebuilt;
    airFPValToParts_d(&sign, &expo, &mant0, &mant1, orig);
    rebuilt = airFPPartsToVal_d(sign, expo, mant0, mant1);
    ASSERT_TRUE(memcmp(&orig, &rebuilt, sizeof(double)) == 0);
  }
}

/* 8 */
static void
test_parts_roundtrip_double_special(void) {
  int specials[] = {airFP_POS_INF,  airFP_NEG_INF,    airFP_NAN,       airFP_POS_ZERO,
                    airFP_NEG_ZERO, airFP_POS_DENORM, airFP_NEG_DENORM};
  int i;
  for (i = 0; i < 7; i++) {
    unsigned int sign, expo, mant0, mant1;
    double orig = airFPGen_d(specials[i]);
    double rebuilt;
    airFPValToParts_d(&sign, &expo, &mant0, &mant1, orig);
    rebuilt = airFPPartsToVal_d(sign, expo, mant0, mant1);
    ASSERT_TRUE(memcmp(&orig, &rebuilt, sizeof(double)) == 0);
  }
}

/* ================================================================
 * Group 4: Detection Functions & Macros (4)
 * ================================================================ */

/* 9 */
static void
test_airIsNaN(void) {
  int i;
  for (i = 0; i < numClasses; i++) {
    int cls = allClasses[i];
    double val = airFPGen_d(cls);
    int result = airIsNaN(val);
    if (cls == airFP_NAN) {
      ASSERT_TRUE(result);
    } else {
      ASSERT_FALSE(result);
    }
  }
}

/* 10 */
static void
test_airIsInf(void) {
  ASSERT_EQ(1, airIsInf_f(airFPGen_f(airFP_POS_INF)));
  ASSERT_EQ(-1, airIsInf_f(airFPGen_f(airFP_NEG_INF)));
  ASSERT_EQ(0, airIsInf_f(1.0f));
  ASSERT_EQ(0, airIsInf_f(airFPGen_f(airFP_NAN)));
  ASSERT_EQ(0, airIsInf_f(0.0f));
  ASSERT_EQ(1, airIsInf_d(airFPGen_d(airFP_POS_INF)));
  ASSERT_EQ(-1, airIsInf_d(airFPGen_d(airFP_NEG_INF)));
  ASSERT_EQ(0, airIsInf_d(1.0));
  ASSERT_EQ(0, airIsInf_d(airFPGen_d(airFP_NAN)));
  ASSERT_EQ(0, airIsInf_d(0.0));
}

/* 11 */
static void
test_airExists(void) {
  int finiteClasses[] = {airFP_POS_NORM,   airFP_NEG_NORM, airFP_POS_DENORM,
                         airFP_NEG_DENORM, airFP_POS_ZERO, airFP_NEG_ZERO};
  int nonexistClasses[] = {airFP_NAN, airFP_POS_INF, airFP_NEG_INF};
  int i;
  for (i = 0; i < 6; i++) {
    double val = airFPGen_d(finiteClasses[i]);
    ASSERT_TRUE(airExists(val));
  }
  for (i = 0; i < 3; i++) {
    double val = airFPGen_d(nonexistClasses[i]);
    ASSERT_FALSE(airExists(val));
  }
}

/* 12 */
static void
test_AIR_EXISTS_macro(void) {
  int i;
  for (i = 0; i < numClasses; i++) {
    int cls = allClasses[i];
    double val = airFPGen_d(cls);
    ASSERT_EQ(!!AIR_EXISTS(val), !!airExists(val));
  }
}

/* ================================================================
 * Group 5: Named Constants (2)
 * ================================================================ */

/* 13 */
static void
test_AIR_NAN_constant(void) {
  ASSERT_EQ(airFP_NAN, airFPClass_f(AIR_NAN));
  {
    float nan_val = AIR_NAN;
    ASSERT_EQ(airFP_NAN, airFPClass_f(nan_val));
  }
}

/* 14 */
static void
test_AIR_INF_constants(void) {
  ASSERT_EQ(airFP_POS_INF, airFPClass_f(AIR_POS_INF));
  ASSERT_EQ(airFP_NEG_INF, airFPClass_f(AIR_NEG_INF));
  ASSERT_EQ(1, airIsInf_f(AIR_POS_INF));
  ASSERT_EQ(-1, airIsInf_f(AIR_NEG_INF));
  ASSERT_FALSE(airExists(AIR_POS_INF));
  ASSERT_FALSE(airExists(AIR_NEG_INF));
}

/* ================================================================
 * Group 6: String I/O (3)
 * ================================================================ */

/* 15 */
static void
test_airSinglePrintf_special_values(void) {
  char buf[128];
  airSinglePrintf(NULL, buf, sizeof(buf), "%g", (double)AIR_NAN);
  ASSERT_STR_EQ("NaN", buf);
  airSinglePrintf(NULL, buf, sizeof(buf), "%g", (double)AIR_POS_INF);
  ASSERT_STR_EQ("inf", buf);
  airSinglePrintf(NULL, buf, sizeof(buf), "%g", (double)AIR_NEG_INF);
  ASSERT_STR_EQ("-inf", buf);
  /* Note: TeemV2 prints "inf" (not "+inf") for positive infinity */
}

/* 16 */
static void
test_airSingleSscanf_special_strings(void) {
  float fv;
  ASSERT_EQ(1, airSingleSscanf("nan", "%f", &fv));
  ASSERT_TRUE(airIsNaN(fv));
  ASSERT_EQ(1, airSingleSscanf("NaN", "%f", &fv));
  ASSERT_TRUE(airIsNaN(fv));
  ASSERT_EQ(1, airSingleSscanf("inf", "%f", &fv));
  ASSERT_EQ(1, airIsInf_f(fv));
  ASSERT_EQ(1, airSingleSscanf("+inf", "%f", &fv));
  ASSERT_EQ(1, airIsInf_f(fv));
  ASSERT_EQ(1, airSingleSscanf("-inf", "%f", &fv));
  ASSERT_EQ(-1, airIsInf_f(fv));
}

/* 17 */
static void
test_printf_sscanf_roundtrip(void) {
  int specials[] = {airFP_NAN, airFP_POS_INF, airFP_NEG_INF};
  int i;
  for (i = 0; i < 3; i++) {
    char buf[128];
    float orig = airFPGen_f(specials[i]);
    float parsed;
    airSinglePrintf(NULL, buf, sizeof(buf), "%g", (double)orig);
    ASSERT_EQ(1, airSingleSscanf(buf, "%f", &parsed));
    ASSERT_EQ(specials[i], airFPClass_f(parsed));
  }
}

/* ================================================================
 * Group 7: NRRD I/O with Special Values (5)
 * ================================================================ */

/* 18 */
static void
test_nrrd_all_special_float_ascii(void) {
  Nrrd *n = nrrdNew();
  Nrrd *loaded = NULL;
  size_t s = 7;
  float *d, *ld;
  char *fname = teemTestTmpPath("test754_ascii.nrrd");
  nrrdAlloc_nva(n, nrrdTypeFloat, 1, &s);
  d = (float *)n->data;
  d[0] = AIR_NAN;
  d[1] = AIR_POS_INF;
  d[2] = AIR_NEG_INF;
  d[3] = 0.0f;
  d[4] = -0.0f;
  d[5] = airFPGen_f(airFP_POS_DENORM);
  d[6] = 3.14f;

  ASSERT_EQ(0, _save_load_float(n, &loaded, fname, nrrdEncodingAscii));
  ld = (float *)loaded->data;
  ASSERT_TRUE(airIsNaN(ld[0]));
  ASSERT_EQ(1, airIsInf_f(ld[1]));
  ASSERT_EQ(-1, airIsInf_f(ld[2]));
  ASSERT_DOUBLE_EQ(0.0, ld[3], 0.0);
  ASSERT_DOUBLE_EQ(0.0, ld[4], 0.0);
  ASSERT_TRUE(airExists(ld[5]));
  ASSERT_DOUBLE_EQ(3.14f, ld[6], 1e-5);

  nrrdNuke(n);
  nrrdNuke(loaded);
  remove(fname);
  free(fname);
}

/* 19 */
static void
test_nrrd_special_float_raw(void) {
  Nrrd *n = nrrdNew();
  Nrrd *loaded = NULL;
  size_t s = 5;
  float *d, *ld;
  char *fname = teemTestTmpPath("test754_raw.nrrd");
  nrrdAlloc_nva(n, nrrdTypeFloat, 1, &s);
  d = (float *)n->data;
  d[0] = AIR_NAN;
  d[1] = AIR_POS_INF;
  d[2] = AIR_NEG_INF;
  d[3] = 0.0f;
  d[4] = -0.0f;

  ASSERT_EQ(0, _save_load_float(n, &loaded, fname, nrrdEncodingRaw));
  ld = (float *)loaded->data;
  ASSERT_TRUE(memcmp(&d[0], &ld[0], sizeof(float)) == 0);
  ASSERT_TRUE(memcmp(&d[1], &ld[1], sizeof(float)) == 0);
  ASSERT_TRUE(memcmp(&d[2], &ld[2], sizeof(float)) == 0);
  ASSERT_TRUE(memcmp(&d[3], &ld[3], sizeof(float)) == 0);
  ASSERT_TRUE(memcmp(&d[4], &ld[4], sizeof(float)) == 0);

  nrrdNuke(n);
  nrrdNuke(loaded);
  remove(fname);
  free(fname);
}

/* 20 */
static void
test_nrrd_special_float_gzip(void) {
  Nrrd *n = nrrdNew();
  Nrrd *loaded = NULL;
  size_t s = 5;
  float *d, *ld;
  int ret;
  char *fname = teemTestTmpPath("test754_gzip.nrrd");

  nrrdAlloc_nva(n, nrrdTypeFloat, 1, &s);
  d = (float *)n->data;
  d[0] = AIR_NAN;
  d[1] = AIR_POS_INF;
  d[2] = AIR_NEG_INF;
  d[3] = 0.0f;
  d[4] = -0.0f;

  ret = _save_load_float(n, &loaded, fname, nrrdEncodingGzip);
  if (ret) {
    fprintf(stderr, "    (skipping gzip: not available)\n");
    nrrdNuke(n);
    if (loaded)
      nrrdNuke(loaded);
    remove(fname);
    free(fname);
    return;
  }
  ld = (float *)loaded->data;
  ASSERT_TRUE(memcmp(&d[0], &ld[0], sizeof(float)) == 0);
  ASSERT_TRUE(memcmp(&d[1], &ld[1], sizeof(float)) == 0);
  ASSERT_TRUE(memcmp(&d[2], &ld[2], sizeof(float)) == 0);
  ASSERT_TRUE(memcmp(&d[3], &ld[3], sizeof(float)) == 0);
  ASSERT_TRUE(memcmp(&d[4], &ld[4], sizeof(float)) == 0);

  nrrdNuke(n);
  nrrdNuke(loaded);
  remove(fname);
  free(fname);
}

/* 21 */
static void
test_nrrd_special_double_ascii(void) {
  Nrrd *n = nrrdNew();
  Nrrd *loaded = NULL;
  size_t s = 5;
  double *d, *ld;
  NrrdIoState *nio;
  char *fname = teemTestTmpPath("test754_dbl_ascii.nrrd");

  nrrdAlloc_nva(n, nrrdTypeDouble, 1, &s);
  d = (double *)n->data;
  d[0] = AIR_NAN;
  d[1] = AIR_POS_INF;
  d[2] = AIR_NEG_INF;
  d[3] = 0.0;
  d[4] = 3.14159265358979;

  nio = nrrdIoStateNew();
  nrrdIoStateEncodingSet(nio, nrrdEncodingAscii);
  ASSERT_EQ(0, nrrdSave(fname, n, nio));
  nrrdIoStateNix(nio);

  loaded = nrrdNew();
  ASSERT_EQ(0, nrrdLoad(loaded, fname, NULL));
  ld = (double *)loaded->data;
  ASSERT_TRUE(airIsNaN(ld[0]));
  ASSERT_EQ(1, airIsInf_d(ld[1]));
  ASSERT_EQ(-1, airIsInf_d(ld[2]));
  ASSERT_DOUBLE_EQ(0.0, ld[3], 0.0);
  ASSERT_DOUBLE_EQ(3.14159265358979, ld[4], 1e-12);

  nrrdNuke(n);
  nrrdNuke(loaded);
  remove(fname);
  free(fname);
}

/* 22 */
static void
test_nrrd_denorm_value_preservation_raw(void) {
  Nrrd *n = nrrdNew();
  Nrrd *loaded = NULL;
  size_t s = 3;
  float *d, *ld;
  char *fname = teemTestTmpPath("test754_denorm.nrrd");

  nrrdAlloc_nva(n, nrrdTypeFloat, 1, &s);
  d = (float *)n->data;
  d[0] = airFPGen_f(airFP_POS_DENORM);
  d[1] = airFPGen_f(airFP_NEG_DENORM);
  d[2] = FLT_MIN / 2.0f;

  ASSERT_EQ(0, _save_load_float(n, &loaded, fname, nrrdEncodingRaw));
  ld = (float *)loaded->data;
  ASSERT_TRUE(memcmp(&d[0], &ld[0], sizeof(float)) == 0);
  ASSERT_TRUE(memcmp(&d[1], &ld[1], sizeof(float)) == 0);
  ASSERT_TRUE(memcmp(&d[2], &ld[2], sizeof(float)) == 0);

  nrrdNuke(n);
  nrrdNuke(loaded);
  remove(fname);
  free(fname);
}

/* ================================================================
 * Group 8: Negative Zero (1)
 * ================================================================ */

/* 23 */
static void
test_negative_zero_properties(void) {
  float nz = airFPGen_f(airFP_NEG_ZERO);
  unsigned int bits;

  ASSERT_EQ(airFP_NEG_ZERO, airFPClass_f(nz));

  memcpy(&bits, &nz, sizeof(bits));
  ASSERT_TRUE((bits >> 31) & 1);

  ASSERT_TRUE(nz == 0.0f);

  ASSERT_TRUE(AIR_EXISTS(nz));
}

/* ================================================================
 * Group 9: JSF RNG (1)
 * ================================================================ */

/* 24 */
static void
test_jsfrand_sanity(void) {
  ASSERT_TRUE(airJSFRandSanity());
  airJSFRand *rng = airJSFRandNew(42);
  ASSERT_NOT_NULL(rng);
  float f = airJSFRandUni_f(rng);
  ASSERT_TRUE(f >= 0.0f && f < 1.0f);
  double d = airJSFRandUni_d(rng);
  ASSERT_TRUE(d >= 0.0 && d < 1.0);
  airJSFRandNix(rng);
}

/* ================================================================ */

int
main(void) {
  printf("test_ieee754:\n");

  RUN_TEST(test_airSanity_passes);

  RUN_TEST(test_gen_class_roundtrip_float);
  RUN_TEST(test_gen_class_roundtrip_double);
  RUN_TEST(test_float_to_double_class_preservation);

  RUN_TEST(test_parts_roundtrip_float_normal);
  RUN_TEST(test_parts_roundtrip_float_special);
  RUN_TEST(test_parts_roundtrip_double_normal);
  RUN_TEST(test_parts_roundtrip_double_special);

  RUN_TEST(test_airIsNaN);
  RUN_TEST(test_airIsInf);
  RUN_TEST(test_airExists);
  RUN_TEST(test_AIR_EXISTS_macro);

  RUN_TEST(test_AIR_NAN_constant);
  RUN_TEST(test_AIR_INF_constants);

  RUN_TEST(test_airSinglePrintf_special_values);
  RUN_TEST(test_airSingleSscanf_special_strings);
  RUN_TEST(test_printf_sscanf_roundtrip);

  RUN_TEST(test_nrrd_all_special_float_ascii);
  RUN_TEST(test_nrrd_special_float_raw);
  RUN_TEST(test_nrrd_special_float_gzip);
  RUN_TEST(test_nrrd_special_double_ascii);
  RUN_TEST(test_nrrd_denorm_value_preservation_raw);

  RUN_TEST(test_negative_zero_properties);

  RUN_TEST(test_jsfrand_sanity);

  TEST_SUMMARY();
}
