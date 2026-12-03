// Source: https://github.com/matsumoto2004/icpc2026
// 構築・メモリ O(N log N)、count_less/freq O(log^2 N)、kth O(log^3 N)。
// 添字区間は [l,r)、kth は 0 始まり。
#pragma once
#include <algorithm>
#include <cassert>
#include <iterator>
#include <vector>

template<class T>
class MergeSortTree {
	int n, m = 1;
	vector<vector<T>> t; // ノードが担当する区間を昇順に並べたもの。

	static int count_less(const vector<T>& a, const T& x) {
		return lower_bound(a.begin(), a.end(), x) - a.begin();
	}

public:
	explicit MergeSortTree(const vector<T>& a) : n(a.size()) {
		while (m < n) m *= 2;
		t.resize(2 * m);
		for (int i = 0; i < n; ++i) t[m + i].push_back(a[i]);
		for (int k = m - 1; k > 0; --k) {
			const auto& l = t[2 * k];
			const auto& r = t[2 * k + 1];
			t[k].reserve(l.size() + r.size());
			merge(l.begin(), l.end(), r.begin(), r.end(), back_inserter(t[k]));
		}
	}

	int count_less(int l, int r, const T& x) const {
		assert(0 <= l && l <= r && r <= n);
		int res = 0;
		for (l += m, r += m; l < r; l /= 2, r /= 2) {
			if (l & 1) res += count_less(t[l++], x);
			if (r & 1) res += count_less(t[--r], x);
		}
		return res;
	}

	int freq(int l, int r, const T& lo, const T& hi) const {
		assert(!(hi < lo));
		return count_less(l, r, hi) - count_less(l, r, lo);
	}

	T kth(int l, int r, int k) const {
		assert(0 <= l && l <= r && r <= n && 0 <= k && k < r - l);
		// x 未満が k 個以下となる最大の x を、全体のソート済み配列から二分探索する。
		int lo = 0, hi = n;
		while (hi - lo > 1) {
			int mid = lo + (hi - lo) / 2;
			if (count_less(l, r, t[1][mid]) <= k) lo = mid;
			else hi = mid;
		}
		return t[1][lo];
	}
};

/* 用例（main 内）
MergeSortTree seg(vi{7, -2, 7, 4});
int cnt = seg.freq(1, 4, 0, 8); // 2
int x = seg.kth(0, 4, 1);       // 4
*/
