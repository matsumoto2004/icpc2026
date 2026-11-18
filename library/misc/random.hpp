// Source: https://github.com/matsumoto2004/icpc2026
#pragma once

#include <algorithm>
#include <cassert>
#include <ctime>
#include <random>

// rng(): unsigned 64-bit value; rng.seed(123): fixed seed.
// std::shuffle(a.begin(), a.end(), rng): shuffle a range.
inline std::mt19937_64 rng(std::time(nullptr));

// Uniform integer in [l, r], including both endpoints.
inline long long rnd(long long l, long long r) {
	assert(l <= r);
	return std::uniform_int_distribution<long long>(l, r)(rng);
}

// Uniform integer in [0, n).
inline long long rnd(long long n) {
	assert(n > 0);
	return rnd(0, n - 1);
}

// Uniform real in [l, r).
inline double rnd_real(double l = 0, double r = 1) {
	assert(l < r);
	return std::uniform_real_distribution<double>(l, r)(rng);
}
