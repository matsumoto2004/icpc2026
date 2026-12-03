// Source: https://github.com/matsumoto2004/icpc2026
/**
 * Counts pairs (i, j) such that i < j and values[i] > values[j].
 * Duplicate values are not counted as inversions.
 * Time: O(N log N), Memory: O(N).
 */
#pragma once

#include <algorithm>
#include <vector>

template<class T>
long long inversion_count(const vector<T>& v) {
	vector<T> a = v, b = v;
	auto dfs = [&](auto&& self, int l, int r) -> long long {
		if (r - l < 2) return 0;
		int m = l + (r - l) / 2;
		long long res = self(self, l, m) + self(self, m, r);
		int i = l, j = m;
		for (int k = l; k < r; ++k) {
			if (j == r || (i < m && !(a[j] < a[i]))) b[k] = a[i++];
			else {
				b[k] = a[j++];
				res += m - i;
			}
		}
		copy(b.begin() + l, b.begin() + r, a.begin() + l);
		return res;
	};
	return dfs(dfs, 0, (int)a.size());
}

/* 用例（main 内）
ll inv = inversion_count(vi{3, 1, 1, 2}); // 3
*/
