/*
  Teem: Tools to process and visualize scientific data and images
  Copyright (C) 2009--2026  University of Chicago
  Copyright (C) 2005--2008  Gordon Kindlmann
  Copyright (C) 1998--2004  University of Utah

  This library is free software; you can redistribute it and/or modify it under the terms
  of the GNU Lesser General Public License (LGPL) as published by the Free Software
  Foundation; either version 2.1 of the License, or (at your option) any later version.
  The terms of redistributing and/or modifying this software also include exceptions to
  the LGPL that facilitate static linking.

  This library is distributed in the hope that it will be useful, but WITHOUT ANY
  WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A
  PARTICULAR PURPOSE.  See the GNU Lesser General Public License for more details.
  You should have received a copy of the GNU Lesser General Public License
  along with this library; if not, see <https://www.gnu.org/licenses/>.
*/

#ifdef __cplusplus
extern "C" {
#endif

#include <assert.h> /* at least for miscAir.c/airSinglePrintf */
#include <string.h> /* for memcpy in FP bit helpers below */

/* NOTE: these FP bit helpers copy-pasta'd to other private<Lib>.h files.
   memcpy-based IEEE 754 type punning: well-defined in C99/C11, replacing
   union member access that causes miscompilation on ARM64 with strict
   aliasing. */
static inline unsigned int
_airFloat2Bits(float f) {
  unsigned int bits;
  memcpy(&bits, &f, sizeof(bits));
  return bits;
}
static inline float
_airBits2Float(unsigned int bits) {
  float f;
  memcpy(&f, &bits, sizeof(f));
  return f;
}
static inline airULLong
_airDouble2Bits(double d) {
  airULLong bits;
  memcpy(&bits, &d, sizeof(bits));
  return bits;
}
static inline double
_airBits2Double(airULLong bits) {
  double d;
  memcpy(&d, &bits, sizeof(d));
  return d;
}

/* NOTE: these SN_,ASP1_ string macros copy-pasta'd to other private<Lib>.h files:
   SN_INCR: safely increments STR arg to point '\0'-termination of STR
   SN_COPY: safely copies SRC to DST, then increments DST
   SN_PRINTF: snprintf's into DST then increments DST
   ASP1_X: short version of AIR_STRLEN_X + 1 */
#define SN_INCR(STR, SIZE)                                                              \
  do {                                                                                  \
    size_t tmp_str_len_##STR = strlen(STR);                                             \
    STR += tmp_str_len_##STR;                                                           \
    SIZE -= tmp_str_len_##STR;                                                          \
  } while (0)
#define SN_COPY(DST, DST_SIZE, SRC)                                                     \
  do {                                                                                  \
    airStrcpy((DST), (DST_SIZE), (SRC));                                                \
    SN_INCR(DST, DST_SIZE);                                                             \
  } while (0)
/* ---- BEGIN non-NrrdIO */
#define SN_PRINTF(DST, DST_SIZE, FMT, ...)                                              \
  do {                                                                                  \
    snprintf((DST), (DST_SIZE), (FMT), __VA_ARGS__);                                    \
    SN_INCR(DST, DST_SIZE);                                                             \
  } while (0)
/* ---- END non-NrrdIO */
#define ASP1_S (AIR_STRLEN_SMALL + 1)
#define ASP1_M (AIR_STRLEN_MED + 1)
#define ASP1_L (AIR_STRLEN_LARGE + 1)
#define ASP1_H (AIR_STRLEN_HUGE + 1)

typedef unsigned int uint; /* uint is just more concise */

/* miscAir.c */
extern double air__SanityHelper(double val);

#ifdef __cplusplus
}
#endif
