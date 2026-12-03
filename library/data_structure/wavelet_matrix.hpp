// Source: https://github.com/matsumoto2004/icpc2026
// Static array, half-open intervals, zero-based kth.
// Build O(N log(N+1)), query O(log(sigma+1)), memory O(N log(sigma+1)) ints.
#pragma once
#include <algorithm>
#include <cassert>
#include <vector>

template<class T>
class WaveletMatrix {
	vector<T> xs;
	vector<int> mid;
	vector<vector<int>> pre; // pre[b][i] counts zero bits before i on level b.
	int n, h = 0;

	int id(const T& x) const { return lower_bound(xs.begin(), xs.end(), x) - xs.begin(); }

	// Count ranks strictly below x.
	int less(int l, int r, int x) const {
		if (x == 0) return 0;
		if (x == (int)xs.size()) return r - l;
		int res = 0;
		for (int b = h - 1; b >= 0; --b) {
			int a = pre[b][l], c = pre[b][r];
			if (x >> b & 1) {
				res += c - a;
				l += mid[b] - a;
				r += mid[b] - c;
			} else l = a, r = c;
		}
		return res;
	}

public:
	explicit WaveletMatrix(const vector<T>& v) : xs(v), n((int)v.size()) {
		sort(xs.begin(), xs.end());
		xs.erase(unique(xs.begin(), xs.end()), xs.end());
		while ((1LL << h) < (long long)xs.size()) ++h;
		vector<int> a, nxt(n);
		a.reserve(n);
		for (const T& x : v) a.push_back(id(x));
		mid.resize(h);
		pre.resize(h, vector<int>(n + 1));
		for (int b = h - 1; b >= 0; --b) {
			auto& p = pre[b];
			for (int i = 0; i < n; ++i) p[i + 1] = p[i] + !(a[i] >> b & 1);
			int l = 0, r = mid[b] = p[n];
			for (int x : a) nxt[(x >> b & 1) ? r++ : l++] = x;
			a.swap(nxt);
		}
	}

	T kth(int l, int r, int k) const {
		assert(0 <= l && l <= r && r <= n && 0 <= k && k < r - l);
		int x = 0;
		for (int b = h - 1; b >= 0; --b) {
			int a = pre[b][l], c = pre[b][r];
			if (k < c - a) l = a, r = c;
			else {
				k -= c - a;
				x |= 1 << b;
				l += mid[b] - a;
				r += mid[b] - c;
			}
		}
		return xs[x];
	}

	int freq(int l, int r, const T& lo, const T& hi) const {
		assert(0 <= l && l <= r && r <= n && !(hi < lo));
		return less(l, r, id(hi)) - less(l, r, id(lo));
	}
};

/* 用例（main 内）
WaveletMatrix wm(vector<int>{7, -2, 7, 4});
int x = wm.kth(0, 4, 1);      // 4
int cnt = wm.freq(1, 4, 0, 8); // 2
*/
