/*
 * test_air.c -- Smoke tests for air + biff support libraries.
 * Adapted for Teem 2.0.0 (TeemV2 API changes)
 */

#include <teem/air.h>
#include <teem/biff.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

static int nfail = 0;
static int npass = 0;

#define CHECK(cond, msg)                                                                 \
  do {                                                                                   \
    if (!(cond)) {                                                                       \
      fprintf(stderr, "FAIL: %s (line %d)\n", msg, __LINE__);                            \
      nfail++;                                                                           \
    } else {                                                                             \
      npass++;                                                                           \
    }                                                                                    \
  } while (0)

/* ---- airSanity ---- */
static void
test_sanity(void) {
  int ret = airSanity();
  CHECK(ret == airInsane_not, "airSanity");
  if (ret != airInsane_not) {
    fprintf(stderr, "  airSanity failed: %s\n", airInsaneErr(ret));
  }
}

/* ---- airArray ---- */
static void
test_array(void) {
  int *data = NULL;
  unsigned int len = 0;
  airArray *a = airArrayNew((void **)&data, &len, sizeof(int), 8);
  CHECK(a != NULL, "airArrayNew");
  CHECK(data == NULL, "airArrayNew data NULL initially");
  CHECK(len == 0, "airArrayNew len 0 initially");

  unsigned int idx = airArrayLenIncr(a, 5);
  CHECK(idx == 0, "airArrayLenIncr first incr returns 0");
  CHECK(len == 5, "airArrayLenIncr len == 5");
  CHECK(data != NULL, "airArrayLenIncr data non-NULL");

  data[0] = 10;
  data[1] = 20;
  data[2] = 30;
  data[3] = 40;
  data[4] = 50;

  idx = airArrayLenIncr(a, 3);
  CHECK(idx == 5, "airArrayLenIncr second incr returns 5");
  CHECK(len == 8, "len == 8 after second incr");
  CHECK(data[0] == 10, "data preserved after realloc");
  CHECK(data[4] == 50, "data preserved after realloc (end)");

  airArrayLenSet(a, 3);
  CHECK(len == 3, "airArrayLenSet shrink");
  CHECK(data[2] == 30, "data preserved after shrink");

  airArrayNuke(a);
  CHECK(data == NULL, "airArrayNuke sets tracked data ptr to NULL");
}

/* ---- airMop ---- */
static void
test_mop(void) {
  airArray *mop = airMopNew();
  CHECK(mop != NULL, "airMopNew");

  char *s1 = airStrdup("hello");
  airMopAdd(mop, s1, airFree, airMopAlways);

  char *s2 = airStrdup("world");
  airMopAdd(mop, s2, airFree, airMopAlways);

  CHECK(1, "airMopAdd did not crash");

  airMopOkay(mop);
  CHECK(1, "airMopOkay completed");
}

/* ---- airEnum ---- */
static void
test_enum(void) {
  CHECK(airEnumVal(airBool, "true") == AIR_TRUE, "airEnumVal true");
  CHECK(airEnumVal(airBool, "false") == AIR_FALSE, "airEnumVal false");
  CHECK(airEnumVal(airBool, "yes") == AIR_TRUE, "airEnumVal yes");
  CHECK(airEnumVal(airBool, "no") == AIR_FALSE, "airEnumVal no");
  CHECK(airEnumVal(airBool, "1") == AIR_TRUE, "airEnumVal 1");
  CHECK(airEnumVal(airBool, "0") == AIR_FALSE, "airEnumVal 0");
  CHECK(airEnumVal(airBool, "bogus") == airEnumUnknown(airBool), "airEnumVal unknown");

  CHECK(!strcmp(airEnumStr(airBool, AIR_TRUE), "true"), "airEnumStr true");
  CHECK(!strcmp(airEnumStr(airBool, AIR_FALSE), "false"), "airEnumStr false");

  int myEndian = airMyEndian();
  CHECK(myEndian == airEndianLittle || myEndian == airEndianBig, "airMyEndian valid");
  const char *endStr = airEnumStr(airEndian, myEndian);
  CHECK(endStr != NULL && strlen(endStr) > 0, "airEnumStr(airEndian)");
}

/* ---- IEEE 754 ---- */
static void
test_fp754(void) {
  /* NaN -- TeemV2 uses airFP_NAN (no SNAN/QNAN distinction) */
  float qnan = AIR_CAST(float, AIR_NAN);
  CHECK(airFPClass_f(qnan) == airFP_NAN, "AIR_NAN is NAN (float)");
  CHECK(airFPClass_d(AIR_NAN) == airFP_NAN, "AIR_NAN is NAN (double)");
  CHECK(!AIR_EXISTS(AIR_NAN), "AIR_NAN does not exist");
  CHECK(airIsNaN(AIR_NAN), "airIsNaN(AIR_NAN)");

  /* Infinity */
  CHECK(airFPClass_d(AIR_POS_INF) == airFP_POS_INF, "AIR_POS_INF class");
  CHECK(airFPClass_d(AIR_NEG_INF) == airFP_NEG_INF, "AIR_NEG_INF class");
  CHECK(!AIR_EXISTS(AIR_POS_INF), "+inf does not exist");
  CHECK(!AIR_EXISTS(AIR_NEG_INF), "-inf does not exist");

  /* Normal values */
  CHECK(AIR_EXISTS(1.0), "1.0 exists");
  CHECK(AIR_EXISTS(0.0), "0.0 exists");
  CHECK(AIR_EXISTS(-42.5), "-42.5 exists");

  /* airFPGen_f round-trip (now fixed with memcpy) */
  float pz = airFPGen_f(airFP_POS_ZERO);
  CHECK(airFPClass_f(pz) == airFP_POS_ZERO, "airFPGen_f POS_ZERO");
  float nz = airFPGen_f(airFP_NEG_ZERO);
  CHECK(airFPClass_f(nz) == airFP_NEG_ZERO, "airFPGen_f NEG_ZERO");
  float pi_f = airFPGen_f(airFP_POS_INF);
  CHECK(airFPClass_f(pi_f) == airFP_POS_INF, "airFPGen_f POS_INF");
  float ni_f = airFPGen_f(airFP_NEG_INF);
  CHECK(airFPClass_f(ni_f) == airFP_NEG_INF, "airFPGen_f NEG_INF");
  float qn_f = airFPGen_f(airFP_NAN);
  CHECK(airFPClass_f(qn_f) == airFP_NAN, "airFPGen_f NAN");

  /* double versions */
  double qn_d = airFPGen_d(airFP_NAN);
  CHECK(airFPClass_d(qn_d) == airFP_NAN, "airFPGen_d NAN");
  double pi_d = airFPGen_d(airFP_POS_INF);
  CHECK(airFPClass_d(pi_d) == airFP_POS_INF, "airFPGen_d POS_INF");
}

/* ---- String utils ---- */
static void
test_string(void) {
  char *s = airStrdup("Hello, World!");
  CHECK(s != NULL, "airStrdup non-NULL");
  CHECK(!strcmp(s, "Hello, World!"), "airStrdup content");
  CHECK(airStrlen(s) == 13, "airStrlen");
  CHECK(airStrlen(NULL) == 0, "airStrlen(NULL)");

  CHECK(airEndsWith("foo.nrrd", ".nrrd"), "airEndsWith true");
  CHECK(!airEndsWith("foo.nrrd", ".nhdr"), "airEndsWith false");

  airToLower(s);
  CHECK(!strcmp(s, "hello, world!"), "airToLower");

  free(s);

  char buf[8];
  airStrcpy(buf, 8, "abcdefghijklmnop");
  CHECK(!strcmp(buf, "abcdefg"), "airStrcpy truncates");
  CHECK(strlen(buf) == 7, "airStrcpy length");

  CHECK(airStrcmp(NULL, NULL) == 0, "airStrcmp(NULL,NULL) == 0");
  CHECK(airStrcmp("", NULL) == 0, "airStrcmp(\"\",NULL) == 0");
  CHECK(airStrcmp(NULL, "") == 0, "airStrcmp(NULL,\"\") == 0");
  CHECK(airStrcmp("a", "b") < 0, "airStrcmp(a,b) < 0");
}

/* ---- Parsing ---- */
static void
test_parse(void) {
  double dval = airAtod("3.14");
  CHECK(fabs(dval - 3.14) < 1e-10, "airAtod normal");

  dval = airAtod("nan");
  CHECK(airIsNaN(dval), "airAtod nan");

  dval = airAtod("inf");
  CHECK(airIsInf_d(dval) == 1, "airAtod inf");

  dval = airAtod("-inf");
  CHECK(airIsInf_d(dval) == -1, "airAtod -inf");

  int ival[3];
  unsigned int n = airParseStrI(ival, "10 20 30", " ", 3);
  CHECK(n == 3, "airParseStrI count");
  CHECK(ival[0] == 10 && ival[1] == 20 && ival[2] == 30, "airParseStrI values");
}

/* ---- Mersenne Twister ---- */
static void
test_randmt(void) {
  CHECK(airRandMTSanity(), "airRandMTSanity");

  airSrandMT(12345);
  double r = airDrandMT();
  CHECK(r >= 0.0 && r <= 1.0, "airDrandMT in [0,1]");

  unsigned int ri = airRandInt(100);
  CHECK(ri < 100, "airRandInt < N");
}

/* ---- biff ---- */
static void
test_biff(void) {
  biffAddf("test", "%s: something went wrong (%d)", "test_biff", 42);
  biffAddf("test", "%s: another error", "test_biff");

  char *msg = biffGetDone("test");
  CHECK(msg != NULL, "biffGetDone non-NULL");
  if (msg) {
    CHECK(strstr(msg, "something went wrong") != NULL,
          "biffGetDone contains first error");
    CHECK(strstr(msg, "another error") != NULL, "biffGetDone contains second error");
    free(msg);
  }

  unsigned int check = biffCheck("test");
  CHECK(check == 0, "biffCheck after GetDone is 0");
}

/* ---- Math ---- */
static void
test_math(void) {
  CHECK(fabs(airCbrt(27.0) - 3.0) < 1e-10, "airCbrt(27)");
  CHECK(fabs(airCbrt(-8.0) - (-2.0)) < 1e-10, "airCbrt(-8)");

  CHECK(fabs(airErf(0.0)) < 1e-10, "airErf(0)");
  CHECK(airErf(5.0) > 0.999, "airErf(5) ~ 1");
}

int
main(void) {
  printf("Running portlibs smoke tests...\n");

  test_sanity();
  test_array();
  test_mop();
  test_enum();
  test_fp754();
  test_string();
  test_parse();
  test_randmt();
  test_biff();
  test_math();

  printf("\nResults: %d passed, %d failed\n", npass, nfail);
  return nfail ? 1 : 0;
}
