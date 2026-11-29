#include "basic.h"

bool checkFormulaDividend(dividendInfo_t dividendInfo, libdivide_u64_t* three_gen, uint64_t k, int64_t z) {
	int primeFactorCount, exponents[15];
	uint64_t primeFactors[15];
	const __uint128_t absDividend = dividendInfo.absDividend;
	if (absDividend > UINT64_MAX) {
		return false;
	}
	if (absDividend == 1) {
		return checkFormulaResults((dividendInfo_t){1, true}, (divisorInfo_t){1, 3, three_gen}, k, z);
	}
	primeFactorCount = factor64(primeFactors, exponents, absDividend);
	uint64_t divisorList[DIVISOR_LIM], nextDivisor, nextDivisorTimes3, base, prime;
	libdivide_u64_t nextDivisorTimes3Gen;
	divisorList[0] = 1;
	uint32_t lastDivisorIndex = 0, multiplicandLimIndex;

	for (uint8_t primeIndex = 0; primeIndex < primeFactorCount; primeIndex++) {
		multiplicandLimIndex = lastDivisorIndex;
		prime = primeFactors[primeIndex];
		base = 1;
		for (int primePower = 1; primePower <= exponents[primeIndex]; primePower++) {
			base *= prime;
			for (uint32_t multiplicandIndex = 0; multiplicandIndex <= multiplicandLimIndex; multiplicandIndex++) {
				nextDivisor = base * divisorList[multiplicandIndex];
        nextDivisorTimes3 = nextDivisor * 3;
				nextDivisorTimes3Gen = libdivide_u64_gen(nextDivisorTimes3);
        divisorInfo_t divisorInfo = {nextDivisor, nextDivisorTimes3, &nextDivisorTimes3Gen};
				if (checkFormulaResults(dividendInfo, divisorInfo, k, z)) {return true;}
				if (lastDivisorIndex == DIVISOR_LIM - 1) {
					printf("Filled divisiors.\n");
					return false;
				}
				divisorList[++lastDivisorIndex] = nextDivisor;
			}
		}
	}
	return false;
}

bool tryBasic(uint64_t k) {
  libdivide_u64_t THREE_GEN = libdivide_u64_gen(3);
  int64_t negBound = -2 * sqrtl(k);
  int64_t _6k = 6 * k;
  __int128_t dividend = -1;
	for (int64_t z = negBound; dividend <= 0; z++) {
		dividend = (__int128_t)z * z * z - z - _6k;
		dividendInfo_t dividendInfo = {abs128(dividend), dividend >= 0};
		if (checkFormulaDividend(dividendInfo, &THREE_GEN, k, z)) {return true;}
	}
	return false;
}
