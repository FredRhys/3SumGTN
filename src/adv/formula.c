#include "formula.h"

#define SMALL_PRIMES_PRODUCT 5005
const static struct libmontmul_t SMALL_PRIMES_PRODUCT_MODULUS = {5005, 12682366904622291131ULL, 256, 2880}; // pre-calculated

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
	return submod(
		montmul(
			4,
			addmod(
				divisor % SMALL_PRIMES_PRODUCT,
				absDividand % SMALL_PRIMES_PRODUCT,
				SMALL_PRIMES_PRODUCT
			)
		),
		powmod(divisor, 3, SMALL_PRIMES_PRODUCT_MODULUS),
		SMALL_PRIMES_PRODUCT
	)
}

bool checkFormulaResults(__int128_t dividand, uint64_t divisor, libdivide_u64_t* tripleDivisor, uint64_t k, int64_t z) {
	const __uint128_t absDividand = abs128(dividand);
	const uint64_t DIVISOR_TIMES_3 = divisor * 3;
	if (!isQrModSmallPrimes(disc * DIVISOR_TIMES_3)) {return false;}

	__int128_t disc = 4 * (divisor+abs128(dividand)) - (__int128_t)divisor * divisor * divisor;
	if (disc < 0) {return false;}
	const int64_t RADICAND = disc <= UINT64_MAX ? libdivide_u64_do(disc, tripleDivisor) : disc / DIVISOR_TIMES_3;
	if (RADICAND * DIVISOR_TIMES_3 != disc) {return false;}
	if ((divisor & 1) != (RADICAND & 1)) {return false;}
	uint64_t formulaSqrt;
    if (!iSqrt128(RADICAND, &formulaSqrt)) {return false;}

	int64_t x = (divisor+formulaSqrt)/2;
	int64_t y = ((int64_t)divisor - (int64_t)formulaSqrt)/2;
	if (dividand > 0) {
		x = -x;
		y = -y;
	}
	(void)fprintfResults(x, y, z, k);	
	return true;
}
