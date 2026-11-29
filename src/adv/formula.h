#ifndef FORMULA_H
#define FORMULA_H

#include <stdbool.h>
#include <stdio.h>
#include <math.h>
#include <inttypes.h>
#include "libdivide.h"
#include "isQr.h"
#include "montmul.h"

/*

Original AI declaration from the now-deleted isQr.h:

In writing this header file I collaborated with Claude to assist with optimization.
I affirm that all AI-generated and co-created content underwent thorough review and
evaluation. The final output actually reflects my understanding, expertise, and
intended meaning. While AI assistance was instrumental in the process, I maintain
full responsibility for the content, its accuracy, and its presentation. This
disclosure is made in the spirit of transparency and to acknowledge the role of AI
in the creation process.

I wrote an original implementation that used in-memory arrays of bools and
operations on 128-bit integers. Claude recognized these as two potential
slow-downs, which was consistent with the output of perf. Claude offered a solution
which I read through and made sure to understand, which I then accepted into the
project; see below.

N.B. the new method is not that which was described in the original paper.

*/

/*

The above declaration still applies but the only thing that survives from the AI-
generated code is the bitmasks and the return statements of the two
isQrModSmallPrimes functions.

*/

#define UINT21_MAX 0x1FFFFF
#define SMALL_PRIMES_PRODUCT 5005u

// Quadratic-residue test bitmasks: bit r is set iff r is a square (or 0) mod p.
// Mod 5: QR {0,1,4}; mod 7: {0,1,2,4}; mod 11: {0,1,3,4,5,9}; mod 13: {0,1,3,4,9,10,12}.
#define QR_MASK_5  0x13u //
#define QR_MASK_7  0x17u
#define QR_MASK_11 0x23Bu
#define QR_MASK_13 0x161Bu

// global variables
extern FILE* resultsDotTxt;
const static uint32_t QR_TWO_POW_64_MOD = (((__uint128_t)1 << 64) % SMALL_PRIMES_PRODUCT);

typedef struct libdivide_u64_t libdivide_u64_t;
typedef struct libmontmul_t libmontmul_t;

typedef struct divisorInfo_t {
    uint64_t divisor;
    uint64_t divisorTimes3;
    libdivide_u64_t* divisorTimes3Gen;
} divisorInfo_t;

typedef struct dividendInfo_t {
  __uint128_t absDividend;
  bool isDividendNonNegative;
} dividendInfo_t;

static inline bool isQrModSmallPrimes64Bit(uint64_t operand) {
  return ((QR_MASK_5 >> (operand % 5)) & 1)
    && ((QR_MASK_7 >> (operand % 7)) & 1)
    && ((QR_MASK_11 >> (operand % 11)) & 1)
    && ((QR_MASK_13 >> (operand % 13)) & 1);
}

static inline bool isQrModSmallPrimes128Bit(__uint128_t operand) {
  return ((QR_MASK_5 >> (operand % 5)) & 1)
    && ((QR_MASK_7 >> (operand % 7)) & 1)
    && ((QR_MASK_11 >> (operand % 11)) & 1)
    && ((QR_MASK_13 >> (operand % 13)) & 1);
}

__uint128_t abs128(__int128_t operand);
void fprintfResults(int64_t x, int64_t y, int64_t z, uint64_t k);
bool checkFormulaResults(dividendInfo_t dividendInfo, divisorInfo_t divisorInfo, uint64_t k, int64_t z);

#endif
