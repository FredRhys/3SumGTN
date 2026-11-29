#include "formula.h"

uint8_t myBitWidth(__uint128_t operand) {
    if (operand <= UINT64_MAX) {return __builtin_stdc_bit_width((uint64_t)operand);}
    return 64 + __builtin_stdc_bit_width(operand >> 64);
}

bool iSqrt128(__uint128_t operand, uint64_t *result) {
	if (operand <= 1) {
		if (result != NULL) {*result = operand;}
		return true;
	}
	const uint8_t bitWidth = myBitWidth(operand);
	const uint8_t excessBitWidth = bitWidth - 64;
	uint64_t root = (uint64_t)sqrtl((long double)operand);
	__uint128_t sq = (__uint128_t)root * root;
	if (bitWidth <= 64 || (operand & ((1LL << excessBitWidth)-1)) == 0) {
		if (sq == operand) {
			if (result != NULL) {*result = root;}
			return true;
		}
		return false;
	}
	const uint8_t exponent = ((excessBitWidth & 1) == 0) ? (excessBitWidth/2) : (excessBitWidth+1)/2;
	uint64_t high = root + (1LL<<exponent);
	uint64_t low = root - (1LL<<exponent);
	while (low <= high) {
		if (sq > operand) {
			high = root - 1;
		}
		else if (sq < operand) {
			low = root + 1;
		}
		else {
      if (result != NULL) {*result = root;}
			return true;
		}
		root = (high + low) / 2;
		sq = (__uint128_t)root * root;
	}
	return false;
}

__uint128_t abs128(__int128_t operand) {
	return operand >= 0 ? operand : -operand;
}

int64_t adjustSolutions(int64_t operand) {
	return (operand == 0 || operand == 1) ? 0 : operand + 1;
}

void fprintfResults(int64_t x, int64_t y, int64_t z, uint64_t k) {
	z = adjustSolutions(z);
	x = adjustSolutions(x);
	y = adjustSolutions(y);
	(void)fprintf(resultsDotTxt, "%"PRIu64" : %"PRId64" / %"PRId64" / %"PRId64"\n", k, x, y, z);
}

uint64_t calcDiscModSmallPrimesProduct(__uint128_t absDividand, uint64_t divisor) {
	const uint64_t hi = (uint64_t)(absDividand >> 64);
  const uint64_t lo = (uint64_t)absDividand;
  const uint32_t absDividandMod = ((hi % SMALL_PRIMES_PRODUCT) * QR_TWO_POW_64_MOD + lo % SMALL_PRIMES_PRODUCT) % SMALL_PRIMES_PRODUCT;
	const uint32_t divisorMod = divisor % SMALL_PRIMES_PRODUCT;
	return submod(
		(4 * (divisorMod + absDividandMod)) % SMALL_PRIMES_PRODUCT,
		(divisorMod * (divisorMod * divisorMod) % SMALL_PRIMES_PRODUCT) % SMALL_PRIMES_PRODUCT,
		SMALL_PRIMES_PRODUCT
	);
}

bool checkFormulaResults(dividendInfo_t dividendInfo, divisorInfo_t divisorInfo, uint64_t k, int64_t z) {
	const uint64_t DIVISOR = divisorInfo.divisor;
	const uint64_t DIVISOR_TIMES_3 = divisorInfo.divisorTimes3;
	__int128_t disc = 4 * (DIVISOR+dividendInfo.absDividend) - (__int128_t)DIVISOR * DIVISOR * DIVISOR;
	if (disc < 0) {return false;}
	if (!isQrModSmallPrimes128Bit(disc * DIVISOR_TIMES_3)) {return false;}
	const int64_t RADICAND = disc <= UINT64_MAX ? libdivide_u64_do(disc, divisorInfo.divisorTimes3Gen) : disc / DIVISOR_TIMES_3;
	if (RADICAND * DIVISOR_TIMES_3 != disc) {return false;}
	if ((DIVISOR & 1) != (RADICAND & 1)) {return false;}
	uint64_t formulaSqrt;
  if (!iSqrt128(RADICAND, &formulaSqrt)) {return false;}

	int64_t x = (DIVISOR+formulaSqrt)/2;
	int64_t y = ((int64_t)DIVISOR - (int64_t)formulaSqrt)/2;
	if (dividendInfo.isDividendNonNegative) {
		x = -x;
		y = -y;
	}
	(void)fprintfResults(x, y, z, k);	
	return true;
}
