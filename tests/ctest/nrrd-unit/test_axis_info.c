/*
 * test_axis_info.c -- Axis metadata get/set (12 tests)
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
test_set_get_label(void) {
  Nrrd *n = make_3d();
  nrrdAxisInfoSet_nva(n, nrrdAxisInfoLabel, (const char *[]){"X", "Y", "Z"});
  ASSERT_STR_EQ("X", n->axis[0].label);
  ASSERT_STR_EQ("Y", n->axis[1].label);
  ASSERT_STR_EQ("Z", n->axis[2].label);
  nrrdNuke(n);
}

/* 2 */
static void
test_set_get_units(void) {
  Nrrd *n = make_3d();
  nrrdAxisInfoSet_nva(n, nrrdAxisInfoUnits, (const char *[]){"mm", "mm", "mm"});
  ASSERT_STR_EQ("mm", n->axis[0].units);
  ASSERT_STR_EQ("mm", n->axis[1].units);
  ASSERT_STR_EQ("mm", n->axis[2].units);
  nrrdNuke(n);
}

/* 3 */
static void
test_set_get_kind(void) {
  Nrrd *n = make_3d();
  int kinds[3] = {nrrdKindSpace, nrrdKindSpace, nrrdKindSpace};
  nrrdAxisInfoSet_nva(n, nrrdAxisInfoKind, kinds);
  ASSERT_EQ(nrrdKindSpace, n->axis[0].kind);
  ASSERT_EQ(nrrdKindSpace, n->axis[1].kind);
  ASSERT_EQ(nrrdKindSpace, n->axis[2].kind);
  nrrdNuke(n);
}

/* 4 */
static void
test_set_get_center_cell(void) {
  Nrrd *n = make_3d();
  int centers[3] = {nrrdCenterCell, nrrdCenterCell, nrrdCenterCell};
  nrrdAxisInfoSet_nva(n, nrrdAxisInfoCenter, centers);
  ASSERT_EQ(nrrdCenterCell, n->axis[0].center);
  nrrdNuke(n);
}

/* 5 */
static void
test_set_get_center_node(void) {
  Nrrd *n = make_3d();
  int centers[3] = {nrrdCenterNode, nrrdCenterNode, nrrdCenterNode};
  nrrdAxisInfoSet_nva(n, nrrdAxisInfoCenter, centers);
  ASSERT_EQ(nrrdCenterNode, n->axis[0].center);
  nrrdNuke(n);
}

/* 6 */
static void
test_set_get_min_max(void) {
  Nrrd *n = make_3d();
  double mins[3] = {0.0, 0.0, 0.0};
  double maxs[3] = {1.0, 2.0, 3.0};
  nrrdAxisInfoSet_nva(n, nrrdAxisInfoMin, mins);
  nrrdAxisInfoSet_nva(n, nrrdAxisInfoMax, maxs);
  ASSERT_DOUBLE_EQ(0.0, n->axis[0].min, 1e-15);
  ASSERT_DOUBLE_EQ(3.0, n->axis[2].max, 1e-15);
  nrrdNuke(n);
}

/* 7 */
static void
test_set_get_spacing(void) {
  Nrrd *n = make_3d();
  double sp[3] = {0.5, 0.5, 1.0};
  nrrdAxisInfoSet_nva(n, nrrdAxisInfoSpacing, sp);
  ASSERT_DOUBLE_EQ(0.5, n->axis[0].spacing, 1e-15);
  ASSERT_DOUBLE_EQ(1.0, n->axis[2].spacing, 1e-15);
  nrrdNuke(n);
}

/* 8 */
static void
test_set_get_thickness(void) {
  Nrrd *n = make_3d();
  double th[3] = {0.4, 0.4, 0.9};
  nrrdAxisInfoSet_nva(n, nrrdAxisInfoThickness, th);
  ASSERT_DOUBLE_EQ(0.4, n->axis[0].thickness, 1e-15);
  ASSERT_DOUBLE_EQ(0.9, n->axis[2].thickness, 1e-15);
  nrrdNuke(n);
}

/* 9 */
static void
test_nrrdAxisInfoCopy(void) {
  Nrrd *src = make_3d();
  double sp[3] = {1.0, 2.0, 3.0};
  nrrdAxisInfoSet_nva(src, nrrdAxisInfoSpacing, sp);
  nrrdAxisInfoSet_nva(src, nrrdAxisInfoLabel, (const char *[]){"A", "B", "C"});

  Nrrd *dst = make_3d();
  nrrdAxisInfoCopy(dst, src, NULL, NRRD_AXIS_INFO_NONE);
  ASSERT_DOUBLE_EQ(1.0, dst->axis[0].spacing, 1e-15);
  ASSERT_DOUBLE_EQ(3.0, dst->axis[2].spacing, 1e-15);
  ASSERT_STR_EQ("A", dst->axis[0].label);
  ASSERT_STR_EQ("C", dst->axis[2].label);
  nrrdNuke(src);
  nrrdNuke(dst);
}

/* 10 */
static void
test_set_get_spaceDirection(void) {
  Nrrd *n = make_3d();
  n->spaceDim = 3;
  n->axis[0].spaceDirection[0] = 1.0;
  n->axis[0].spaceDirection[1] = 0.0;
  n->axis[0].spaceDirection[2] = 0.0;
  ASSERT_DOUBLE_EQ(1.0, n->axis[0].spaceDirection[0], 1e-15);
  ASSERT_DOUBLE_EQ(0.0, n->axis[0].spaceDirection[1], 1e-15);
  nrrdNuke(n);
}

/* 11 */
static void
test_label_special_chars(void) {
  Nrrd *n = make_3d();
  nrrdAxisInfoSet_nva(n, nrrdAxisInfoLabel, (const char *[]){"X (mm)", "Y/Z", "dim#3"});
  ASSERT_STR_EQ("X (mm)", n->axis[0].label);
  ASSERT_STR_EQ("Y/Z", n->axis[1].label);
  ASSERT_STR_EQ("dim#3", n->axis[2].label);
  nrrdNuke(n);
}

/* 12 */
static void
test_per_axis_survives_copy(void) {
  Nrrd *src = make_3d();
  int kinds[3] = {nrrdKindSpace, nrrdKindSpace, nrrdKindTime};
  nrrdAxisInfoSet_nva(src, nrrdAxisInfoKind, kinds);
  nrrdAxisInfoSet_nva(src, nrrdAxisInfoLabel, (const char *[]){"X", "Y", "T"});

  Nrrd *dst = nrrdNew();
  nrrdCopy(dst, src);
  ASSERT_EQ(nrrdKindTime, dst->axis[2].kind);
  ASSERT_STR_EQ("T", dst->axis[2].label);
  nrrdNuke(src);
  nrrdNuke(dst);
}

int
main(void) {
  printf("test_axis_info:\n");
  RUN_TEST(test_set_get_label);
  RUN_TEST(test_set_get_units);
  RUN_TEST(test_set_get_kind);
  RUN_TEST(test_set_get_center_cell);
  RUN_TEST(test_set_get_center_node);
  RUN_TEST(test_set_get_min_max);
  RUN_TEST(test_set_get_spacing);
  RUN_TEST(test_set_get_thickness);
  RUN_TEST(test_nrrdAxisInfoCopy);
  RUN_TEST(test_set_get_spaceDirection);
  RUN_TEST(test_label_special_chars);
  RUN_TEST(test_per_axis_survives_copy);
  TEST_SUMMARY();
}
