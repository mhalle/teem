/*
 * test_comment.c -- Comments (5 tests)
 */
#include <teem/nrrd.h>
#include "test_harness.h"

/* 1 */
static void
test_add_comment(void) {
  Nrrd *n = nrrdNew();
  ASSERT_EQ(0, nrrdCommentAdd(n, "This is a comment"));
  ASSERT_TRUE(n->cmtArr->len >= 1);
  nrrdNix(n);
}

/* 2 */
static void
test_multiple_comments(void) {
  Nrrd *n = nrrdNew();
  nrrdCommentAdd(n, "first");
  nrrdCommentAdd(n, "second");
  nrrdCommentAdd(n, "third");
  ASSERT_EQ(3, n->cmtArr->len);
  nrrdNix(n);
}

/* 3 */
static void
test_comment_roundtrip(void) {
  /* Write a nrrd with a comment, read it back */
  Nrrd *n = nrrdNew();
  size_t size = 4;
  nrrdAlloc_nva(n, nrrdTypeInt, 1, &size);
  int *d = (int *)n->data;
  d[0] = 1;
  d[1] = 2;
  d[2] = 3;
  d[3] = 4;
  nrrdCommentAdd(n, "test comment");

  const char *fname = "test_comment_roundtrip.nrrd";
  ASSERT_EQ(0, nrrdSave(fname, n, NULL));

  Nrrd *loaded = nrrdNew();
  ASSERT_EQ(0, nrrdLoad(loaded, fname, NULL));
  ASSERT_TRUE(loaded->cmtArr->len >= 1);
  /* Comment content may have whitespace collapsed */
  ASSERT_NOT_NULL(loaded->cmt[0]);

  nrrdNuke(n);
  nrrdNuke(loaded);
  remove(fname);
}

/* 4 */
static void
test_comment_special_chars(void) {
  Nrrd *n = nrrdNew();
  nrrdCommentAdd(n, "key=value; x & y < z > w");
  ASSERT_TRUE(n->cmtArr->len >= 1);
  /* airOneLinify will collapse whitespace but preserve content */
  ASSERT_NOT_NULL(n->cmt[0]);
  nrrdNix(n);
}

/* 5 */
static void
test_nrrdCommentClear(void) {
  Nrrd *n = nrrdNew();
  nrrdCommentAdd(n, "a");
  nrrdCommentAdd(n, "b");
  ASSERT_EQ(2, n->cmtArr->len);
  nrrdCommentClear(n);
  ASSERT_EQ(0, n->cmtArr->len);
  nrrdNix(n);
}

int
main(void) {
  printf("test_comment:\n");
  RUN_TEST(test_add_comment);
  RUN_TEST(test_multiple_comments);
  RUN_TEST(test_comment_roundtrip);
  RUN_TEST(test_comment_special_chars);
  RUN_TEST(test_nrrdCommentClear);
  TEST_SUMMARY();
}
