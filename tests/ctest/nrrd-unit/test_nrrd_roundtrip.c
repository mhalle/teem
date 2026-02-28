/*
 * test_nrrd_roundtrip.c -- End-to-end integration test.
 * Adapted for Teem 2.0.0 CTest infrastructure.
 */
#include <teem/nrrd.h>
#include "test_harness.h"
#include "testutil.h"

/* Create a 10x10 float nrrd, fill with sin values, save, load back, verify */
static void
test_full_roundtrip(void) {
  Nrrd *n = nrrdNew();
  size_t sizes[2] = {10, 10};
  ASSERT_EQ(0, nrrdAlloc_nva(n, nrrdTypeFloat, 2, sizes));

  float *data = (float *)n->data;
  int i;
  for (i = 0; i < 100; i++) {
    data[i] = (float)sin(i * 0.1);
  }

  n->axis[0].spacing = 1.0;
  n->axis[1].spacing = 1.0;
  nrrdAxisInfoSet_nva(n, nrrdAxisInfoLabel, (const char *[]){"x", "y"});

  char *path = teemTestTmpPath("roundtrip_test.nrrd");
  ASSERT_EQ(0, nrrdSave(path, n, NULL));

  Nrrd *n2 = nrrdNew();
  ASSERT_EQ(0, nrrdLoad(n2, path, NULL));

  /* Verify dimensions */
  ASSERT_EQ(2, n2->dim);
  ASSERT_EQ(nrrdTypeFloat, n2->type);
  ASSERT_EQ(10, n2->axis[0].size);
  ASSERT_EQ(10, n2->axis[1].size);

  /* Verify data matches */
  float *data2 = (float *)n2->data;
  ASSERT_EQ(0, memcmp(data, data2, 100 * sizeof(float)));

  nrrdNuke(n);
  nrrdNuke(n2);
  remove(path);
  free(path);
}

static void
test_airSanity(void) {
  int sane = airSanity();
  ASSERT_EQ(airInsane_not, sane);
}

int
main(void) {
  printf("test_nrrd_roundtrip:\n");
  RUN_TEST(test_airSanity);
  RUN_TEST(test_full_roundtrip);
  TEST_SUMMARY();
}
