// Source: https://github.com/matsumoto2004/icpc2026
/**
 * Binomial coefficients modulo a prime, using factorials and inverse factorials.
 * Requires 0 <= max_n < the prime modulus.
 * Define Mod first.
 * Precomputation: O(max_n + log MOD) time, O(max_n) space. C(n, r): O(1).
 * Valid queries require n <= max_n. Negative n/r or r > n return 0.
 */
#pragma once

#include <cassert>
#include <vector>

struct Combination {
	vector<Mod> fact, ifact;

	explicit Combination(int n) {
		assert(n >= 0);
		fact.assign((size_t)n + 1, 1);
		ifact = fact;
		for (int i = 1; i <= n; ++i) fact[i] = fact[i - 1] * i;
		ifact[n] = Mod(1) / fact[n];
		for (int i = n; i > 0; --i) ifact[i - 1] = ifact[i] * i;
	}

	Mod C(int n, int r) const {
		if (n < 0 || r < 0 || r > n) return 0;
		assert(n < (int)fact.size());
		Mod res = fact[n];
		return res * ifact[r] * ifact[n - r];
	}
};

/* 用例（main 内）
    Combination cb(5); // 上限は法（素数）未満
    Mod x = cb.C(5, 2); // 10
*/
