// Source: https://github.com/matsumoto2004/icpc2026
// Positive indices only; a[0] is untouched. Each transform is O(N log log N).
#pragma once
#include <vector>

namespace divtr {
template<bool Mul, bool Inv, class T>
void run(vector<T>& a) {
	int n = (int)a.size() - 1;
	vector<bool> used(a.size());
	for (int p = 2; p <= n; ++p) {
		if (used[p]) continue;
		int m = n / p;
		// Along each prime power chain, reverse direction for the inverse.
		for (int j = 1; j <= m; ++j) {
			int i = Mul != Inv ? m + 1 - j : j;
			used[i * p] = true;
			int u = Mul ? i : i * p, v = Mul ? i * p : i;
			if (Inv) a[u] = a[u] - a[v];
			else a[u] = a[u] + a[v];
		}
	}
}
}

// a[i] becomes the sum over divisors of i.
template<class T> void divisor_zeta(vector<T>& a) { divtr::run<false, false>(a); }
template<class T> void divisor_mobius(vector<T>& a) { divtr::run<false, true>(a); }

// a[i] becomes the sum over multiples of i.
template<class T> void multiple_zeta(vector<T>& a) { divtr::run<true, false>(a); }
template<class T> void multiple_mobius(vector<T>& a) { divtr::run<true, true>(a); }

/* 用例（main 内。x, y が正整数である順序付きペアを GCD ごとに数える）
vector<ll> a = {0, 1, 0, 1}; // 1 と 3 が1個ずつ
multiple_zeta(a);
for (ll& x : a) x *= x;
multiple_mobius(a);          // a[1] = 3, a[3] = 1
// LCM ごとに数える場合は divisor_zeta / divisor_mobius を使う。
*/
