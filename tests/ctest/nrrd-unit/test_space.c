/*
 * test_space.c -- Space/orientation (10 tests)
 */
#include <teem/nrrd.h>
#include "test_harness.h"

static Nrrd *
make_3d(void) {
  Nrrd *n = nrrdNew();
  size_t sizes[3] = {4, 5, 6};
  nrrdAlloc_nva(n, nrrdTypeFloat, 3, sizes);
  return n;
}

/* 1 */
static void
test_space_RAS(void) {
  Nrrd *n = make_3d();
  n->space = nrrdSpaceRightAnteriorSuperior;
  ASSERT_EQ(nrrdSpaceRightAnteriorSuperior, n->space);
  ASSERT_EQ(3, nrrdSpaceDimension(n->space));
  nrrdNuke(n);
}

/* 2 */
static void
test_space_LAS(void) {
  Nrrd *n = make_3d();
  n->space = nrrdSpaceLeftAnteriorSuperior;
  ASSERT_EQ(nrrdSpaceLeftAnteriorSuperior, n->space);
  ASSERT_EQ(3, nrrdSpaceDimension(n->space));
  nrrdNuke(n);
}

/* 3 */
static void
test_space_LPS(void) {
  Nrrd *n = make_3d();
  n->space = nrrdSpaceLeftPosteriorSuperior;
  ASSERT_EQ(nrrdSpaceLeftPosteriorSuperior, n->space);
  ASSERT_EQ(3, nrrdSpaceDimension(n->space));
  nrrdNuke(n);
}

/* 4 */
static void
test_space_scannerXYZ(void) {
  Nrrd *n = make_3d();
  n->space = nrrdSpaceScannerXYZ;
  ASSERT_EQ(nrrdSpaceScannerXYZ, n->space);
  ASSERT_EQ(3, nrrdSpaceDimension(n->space));
  nrrdNuke(n);
}

/* 5 */
static void
test_spaceDim_direct(void) {
  Nrrd *n = make_3d();
  n->spaceDim = 3;
  ASSERT_EQ(3, n->spaceDim);
  nrrdNuke(n);
}

/* 6 */
static void
test_spaceOrigin(void) {
  Nrrd *n = make_3d();
  n->spaceDim = 3;
  n->spaceOrigin[0] = -100.0;
  n->spaceOrigin[1] = -150.0;
  n->spaceOrigin[2] = -80.0;
  ASSERT_DOUBLE_EQ(-100.0, n->spaceOrigin[0], 1e-15);
  ASSERT_DOUBLE_EQ(-150.0, n->spaceOrigin[1], 1e-15);
  ASSERT_DOUBLE_EQ(-80.0, n->spaceOrigin[2], 1e-15);
  nrrdNuke(n);
}

/* 7 */
static void
test_spaceDim_consistency_with_space(void) {
  /* nrrdSpaceDimension should give the right dim for each space */
  ASSERT_EQ(2, nrrdSpaceDimension(nrrdSpaceRightUp));
  ASSERT_EQ(2, nrrdSpaceDimension(nrrdSpaceRightDown));
  ASSERT_EQ(3, nrrdSpaceDimension(nrrdSpaceRightAnteriorSuperior));
  ASSERT_EQ(3, nrrdSpaceDimension(nrrdSpaceLeftPosteriorSuperior));
  ASSERT_EQ(4, nrrdSpaceDimension(nrrdSpaceRightAnteriorSuperiorTime));
  ASSERT_EQ(4, nrrdSpaceDimension(nrrdSpaceLeftPosteriorSuperiorTime));
  ASSERT_EQ(3, nrrdSpaceDimension(nrrdSpaceScannerXYZ));
  ASSERT_EQ(4, nrrdSpaceDimension(nrrdSpaceScannerXYZTime));
  ASSERT_EQ(3, nrrdSpaceDimension(nrrdSpace3DRightHanded));
  ASSERT_EQ(3, nrrdSpaceDimension(nrrdSpace3DLeftHanded));
}

/* 8 */
static void
test_measurementFrame(void) {
  Nrrd *n = make_3d();
  n->spaceDim = 3;
  /* identity measurement frame */
  int i, j;
  for (i = 0; i < 3; i++)
    for (j = 0; j < 3; j++)
      n->measurementFrame[i][j] = (i == j) ? 1.0 : 0.0;
  ASSERT_DOUBLE_EQ(1.0, n->measurementFrame[0][0], 1e-15);
  ASSERT_DOUBLE_EQ(0.0, n->measurementFrame[0][1], 1e-15);
  ASSERT_DOUBLE_EQ(1.0, n->measurementFrame[2][2], 1e-15);
  nrrdNuke(n);
}

/* 9 */
static void
test_spaceDirections_set(void) {
  Nrrd *n = make_3d();
  n->spaceDim = 3;
  /* axis 0: (1,0,0), axis 1: (0,2,0), axis 2: (0,0,3) */
  n->axis[0].spaceDirection[0] = 1.0;
  n->axis[0].spaceDirection[1] = 0.0;
  n->axis[0].spaceDirection[2] = 0.0;
  n->axis[1].spaceDirection[0] = 0.0;
  n->axis[1].spaceDirection[1] = 2.0;
  n->axis[1].spaceDirection[2] = 0.0;
  n->axis[2].spaceDirection[0] = 0.0;
  n->axis[2].spaceDirection[1] = 0.0;
  n->axis[2].spaceDirection[2] = 3.0;
  ASSERT_DOUBLE_EQ(2.0, n->axis[1].spaceDirection[1], 1e-15);
  ASSERT_DOUBLE_EQ(3.0, n->axis[2].spaceDirection[2], 1e-15);
  nrrdNuke(n);
}

/* 10 */
static void
test_spaceUnits(void) {
  Nrrd *n = make_3d();
  n->spaceDim = 3;
  n->spaceUnits[0] = airStrdup("mm");
  n->spaceUnits[1] = airStrdup("mm");
  n->spaceUnits[2] = airStrdup("mm");
  ASSERT_STR_EQ("mm", n->spaceUnits[0]);
  ASSERT_STR_EQ("mm", n->spaceUnits[2]);
  nrrdNuke(n);
}

int
main(void) {
  printf("test_space:\n");
  RUN_TEST(test_space_RAS);
  RUN_TEST(test_space_LAS);
  RUN_TEST(test_space_LPS);
  RUN_TEST(test_space_scannerXYZ);
  RUN_TEST(test_spaceDim_direct);
  RUN_TEST(test_spaceOrigin);
  RUN_TEST(test_spaceDim_consistency_with_space);
  RUN_TEST(test_measurementFrame);
  RUN_TEST(test_spaceDirections_set);
  RUN_TEST(test_spaceUnits);
  TEST_SUMMARY();
}
