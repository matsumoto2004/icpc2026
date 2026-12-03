// Source: https://github.com/matsumoto2004/icpc2026
// a[1..N] の約数・倍数変換。各操作は O(N log N)、追加メモリ O(1)。
#pragma once
#include <vector>

namespace div_simple {

// 約数和。元の a[d] を配り終えてから、より小さい約数の分を足す。
template<class T>
void divisor_zeta(vector<T>& a) {
	int n = (int)a.size() - 1;
	for (int d = n; d >= 1; --d)
		for (int k = 2; k <= n / d; ++k) a[d * k] = a[d * k] + a[d];
}

// 小さい d から復元し、確定した a[d] の寄与を倍数から引く。
template<class T>
void divisor_mobius(vector<T>& a) {
	int n = (int)a.size() - 1;
	for (int d = 1; d <= n; ++d)
		for (int k = 2; k <= n / d; ++k) a[d * k] = a[d * k] - a[d];
}

// 倍数和。倍数 d*k が集計される前に、その元の値を足す。
template<class T>
void multiple_zeta(vector<T>& a) {
	int n = (int)a.size() - 1;
	for (int d = 1; d <= n; ++d)
		for (int k = 2; k <= n / d; ++k) a[d] = a[d] + a[d * k];
}

// 大きい d から復元し、復元済みの倍数の元の値を引く。
template<class T>
void multiple_mobius(vector<T>& a) {
	int n = (int)a.size() - 1;
	for (int d = n; d >= 1; --d)
		for (int k = 2; k <= n / d; ++k) a[d] = a[d] - a[d * k];
}

} // namespace div_simple

/* 用例（main 内）
vi a = {0, 1, 2, 3, 4};
div_simple::divisor_zeta(a);   // {0, 1, 3, 4, 7}
div_simple::divisor_mobius(a); // {0, 1, 2, 3, 4}
*/
