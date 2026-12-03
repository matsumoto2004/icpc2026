// Source: https://github.com/matsumoto2004/icpc2026
#pragma once

#include <algorithm>
#include <cassert>
#include <ctime>
#include <random>

// rng(): unsigned 64-bit value; rng.seed(123): fixed seed.
// shuffle(a.begin(), a.end(), rng): shuffle a range.
inline mt19937_64 rng(time(nullptr));

// Uniform integer in [l, r], including both endpoints.
inline long long rnd(long long l, long long r) {
	assert(l <= r);
	return uniform_int_distribution<long long>(l, r)(rng);
}

// Uniform integer in [0, n).
inline long long rnd(long long n) {
	assert(n > 0);
	return rnd(0, n - 1);
}

// Uniform real in [l, r).
inline double rnd_real(double l = 0, double r = 1) {
	assert(l < r);
	return uniform_real_distribution<double>(l, r)(rng);
}

/* 用例（main 内）
auto h = rng();                // 符号なし64bit。hashの重みなど
int x = rnd(10);               // 0〜9
ll y = rnd(-100, 100);          // -100〜100（両端を含む）。64bit整数に対応
double p = rnd_real();         // [0, 1)
double q = rnd_real(-2, 3);     // [-2, 3)
bool b = rnd(2);               // false / true を等確率で選ぶ
vi a{0, 1, 2};
shuffle(all(a), rng);          // 配列aをシャッフル
*/
