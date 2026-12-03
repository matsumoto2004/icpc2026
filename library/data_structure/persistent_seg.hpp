// Source: https://github.com/matsumoto2004/icpc2026
// M defines S, associative op(S,S), and identity e(). Ranges are [l,r).
// Build O(N); query O(log N); set amortized O(log N) with O(log N) new nodes.
#pragma once
#include <cassert>
#include <vector>

template<class M>
class PersSeg {
	using S = typename M::S;
	struct Node { S x; int l = -1, r = -1; };
	vector<Node> t;
	int n;

	int put(Node v) {
		t.push_back(v);
		return (int)t.size() - 1;
	}

	int join(int l, int r) { return put({M::op(t[l].x, t[r].x), l, r}); }

	int build(const vector<S>& a, int l, int r) {
		if (r - l == 1) return put({a[l]});
		int m = l + (r - l) / 2;
		int u = build(a, l, m), v = build(a, m, r);
		return join(u, v);
	}

	int set(int k, int p, const S& x, int l, int r) {
		if (r - l == 1) return put({x});
		int m = l + (r - l) / 2;
		int u = t[k].l, v = t[k].r;
		if (p < m) u = set(u, p, x, l, m);
		else v = set(v, p, x, m, r);
		return join(u, v);
	}

	S query(int k, int L, int R, int l, int r) const {
		if (R <= l || r <= L) return M::e();
		if (L <= l && r <= R) return t[k].x;
		int m = l + (r - l) / 2;
		return M::op(query(t[k].l, L, R, l, m), query(t[k].r, L, R, m, r));
	}

public:
	int root; // Initial version. Keep the root returned by each set().

	explicit PersSeg(const vector<S>& a) : n(a.size()), root(-1) {
		if (n) root = build(a, 0, n);
	}

	int set(int k, int p, const S& x) {
		assert(0 <= p && p < n);
		return set(k, p, x, 0, n);
	}

	S query(int k, int l, int r) const {
		assert(0 <= l && l <= r && r <= n);
		return l == r ? M::e() : query(k, l, r, 0, n);
	}
};

/* 用例（Sum は main の前に置く）
struct Sum {
	using S = ll;
	static S op(S a, S b) { return a + b; }
	static S e() { return 0; }
};

PersSeg<Sum> seg(vector<ll>{1, 2, 3});
int v1 = seg.set(seg.root, 1, 10);
ll before = seg.query(seg.root, 0, 3); // 6
ll after = seg.query(v1, 0, 3);        // 14
*/
