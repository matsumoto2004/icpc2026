// Source: https://github.com/matsumoto2004/icpc2026
// Minimum at registered x. Segment additions use [l,r). Requires a*x+b to fit in T.
// Build O(N log N), add/get O(log N), add_segment O(log^2 N), space O(N).
#pragma once
#include <algorithm>
#include <cassert>
#include <optional>
#include <utility>
#include <vector>

template<class T = long long>
class LiChao {
	struct Line {
		T a, b;
		T operator()(T x) const { return a * x + b; }
	};
	vector<T> xs;
	vector<optional<Line>> t;

	int id(T x) const { return lower_bound(xs.begin(), xs.end(), x) - xs.begin(); }

	void add(Line f, int k, int l, int r) {
		if (!t[k]) {
			t[k] = f;
			return;
		}
		int m = l + (r - l) / 2;
		bool lef = f(xs[l]) < (*t[k])(xs[l]);
		bool mid = f(xs[m]) < (*t[k])(xs[m]);
		if (mid) swap(f, *t[k]);
		if (r - l == 1) return;
		if (lef != mid) add(f, 2 * k, l, m);
		else add(f, 2 * k + 1, m, r);
	}

	void seg(int L, int R, Line f, int k, int l, int r) {
		if (R <= l || r <= L) return;
		if (L <= l && r <= R) return add(f, k, l, r);
		int m = l + (r - l) / 2;
		seg(L, R, f, 2 * k, l, m);
		seg(L, R, f, 2 * k + 1, m, r);
	}

public:
	explicit LiChao(vector<T> x) : xs(move(x)) {
		sort(xs.begin(), xs.end());
		xs.erase(unique(xs.begin(), xs.end()), xs.end());
		t.resize(4 * xs.size());
	}

	void add(T a, T b) {
		if (!xs.empty()) add({a, b}, 1, 0, (int)xs.size());
	}

	void add_segment(T l, T r, T a, T b) {
		int L = id(l), R = id(r);
		if (L < R) seg(L, R, {a, b}, 1, 0, (int)xs.size());
	}

	optional<T> get(T x) const {
		int p = id(x), k = 1, l = 0, r = (int)xs.size();
		assert(p < r && xs[p] == x);
		optional<T> res;
		while (true) {
			if (t[k]) {
				T y = (*t[k])(x);
				if (!res || y < *res) res = y;
			}
			if (r - l == 1) return res;
			int m = l + (r - l) / 2;
			if (p < m) r = m, k *= 2;
			else l = m, k = 2 * k + 1;
		}
	}
};

/* 用例（main 内）
LiChao lc(vector<ll>{-2, 0, 5});
lc.add(2, 1);                    // y = 2*x + 1
lc.add_segment(0, 6, -1, 2);      // y = -x + 2, 0 <= x < 6
auto y = lc.get(5);               // -3。候補がなければ nullopt
*/
