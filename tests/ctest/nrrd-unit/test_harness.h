/*
 * test_harness.h -- Minimal C test framework for NRRD unit tests.
 *
 * Each test file has its own main().  Tests are void functions that
 * use ASSERT_* macros.  On failure the macro prints a message and
 * returns immediately.  RUN_TEST() tracks pass/fail counts.
 * TEST_SUMMARY() prints the totals and returns an exit code.
 */

#ifndef TEST_HARNESS_H
#define TEST_HARNESS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

static int _th_pass = 0;
static int _th_fail = 0;
static int _th_current_failed = 0;

#define _TH_FAIL(fmt, ...)                                                               \
  do {                                                                                   \
    fprintf(stderr, "  FAIL %s:%d: " fmt "\n", __FILE__, __LINE__, ##__VA_ARGS__);       \
    _th_current_failed = 1;                                                              \
    return;                                                                              \
  } while (0)

#define ASSERT_TRUE(expr)                                                                \
  do {                                                                                   \
    if (!(expr))                                                                         \
      _TH_FAIL("ASSERT_TRUE(%s)", #expr);                                                \
  } while (0)

#define ASSERT_FALSE(expr)                                                               \
  do {                                                                                   \
    if ((expr))                                                                          \
      _TH_FAIL("ASSERT_FALSE(%s)", #expr);                                               \
  } while (0)

#define ASSERT_EQ(a, b)                                                                  \
  do {                                                                                   \
    if ((a) != (b))                                                                      \
      _TH_FAIL("ASSERT_EQ(%s, %s) -- values differ", #a, #b);                            \
  } while (0)

#define ASSERT_NEQ(a, b)                                                                 \
  do {                                                                                   \
    if ((a) == (b))                                                                      \
      _TH_FAIL("ASSERT_NEQ(%s, %s) -- values equal", #a, #b);                            \
  } while (0)

#define ASSERT_INT_EQ(a, b)                                                              \
  do {                                                                                   \
    long long _a = (long long)(a);                                                       \
    long long _b = (long long)(b);                                                       \
    if (_a != _b)                                                                        \
      _TH_FAIL("ASSERT_INT_EQ(%s, %s) -- %lld != %lld", #a, #b, _a, _b);                 \
  } while (0)

#define ASSERT_UINT_EQ(a, b)                                                             \
  do {                                                                                   \
    unsigned long long _a = (unsigned long long)(a);                                     \
    unsigned long long _b = (unsigned long long)(b);                                     \
    if (_a != _b)                                                                        \
      _TH_FAIL("ASSERT_UINT_EQ(%s, %s) -- %llu != %llu", #a, #b, _a, _b);                \
  } while (0)

#define ASSERT_STR_EQ(a, b)                                                              \
  do {                                                                                   \
    const char *_a = (a);                                                                \
    const char *_b = (b);                                                                \
    if (_a == NULL && _b == NULL)                                                        \
      break;                                                                             \
    if (_a == NULL || _b == NULL || strcmp(_a, _b) != 0)                                 \
      _TH_FAIL("ASSERT_STR_EQ(%s, %s) -- \"%s\" != \"%s\"", #a, #b, _a ? _a : "(null)",  \
               _b ? _b : "(null)");                                                      \
  } while (0)

#define ASSERT_NULL(p)                                                                   \
  do {                                                                                   \
    if ((p) != NULL)                                                                     \
      _TH_FAIL("ASSERT_NULL(%s) -- got %p", #p, (void *)(p));                            \
  } while (0)

#define ASSERT_NOT_NULL(p)                                                               \
  do {                                                                                   \
    if ((p) == NULL)                                                                     \
      _TH_FAIL("ASSERT_NOT_NULL(%s) -- got NULL", #p);                                   \
  } while (0)

#define ASSERT_DOUBLE_EQ(a, b, eps)                                                      \
  do {                                                                                   \
    double _da = (double)(a);                                                            \
    double _db = (double)(b);                                                            \
    if (fabs(_da - _db) > (eps))                                                         \
      _TH_FAIL("ASSERT_DOUBLE_EQ(%s, %s, %s) -- %.17g != %.17g", #a, #b, #eps, _da,      \
               _db);                                                                     \
  } while (0)

#define RUN_TEST(func)                                                                   \
  do {                                                                                   \
    _th_current_failed = 0;                                                              \
    printf("  %-50s ", #func);                                                           \
    func();                                                                              \
    if (_th_current_failed) {                                                            \
      _th_fail++;                                                                        \
      printf("FAIL\n");                                                                  \
    } else {                                                                             \
      _th_pass++;                                                                        \
      printf("ok\n");                                                                    \
    }                                                                                    \
  } while (0)

#define TEST_SUMMARY()                                                                   \
  do {                                                                                   \
    printf("\n  %d passed, %d failed, %d total\n", _th_pass, _th_fail,                   \
           _th_pass + _th_fail);                                                         \
    return _th_fail ? EXIT_FAILURE : EXIT_SUCCESS;                                       \
  } while (0)

#endif /* TEST_HARNESS_H */
