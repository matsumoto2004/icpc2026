// Source: https://github.com/matsumoto2004/icpc2026
// Based on Simon Lindholm's KACTL LazySegmentTree.h (CC0).
// https://github.com/kth-competitive-programming/kactl/blob/bac6e8aaa1febd88e003c62f6bae6dfa96dcf279/content/data-structures/LazySegmentTree.h
// M defines S, F, op(S,S), e(), map(F,S,len), comp(F,F).
// comp(f,g) applies g first, then f. Ranges are [l,r).
#pragma once

#include <algorithm>
#include <cassert>
#include <optional>
#include <vector>

template<class M>
class LazySeg {
	using S = typename M::S;
	using F = typename M::F;
	int n, m = 1;
	vector<S> d;
	vector<optional<F>> lz;

	void pull(int k) { d[k] = M::op(d[2 * k], d[2 * k + 1]); }
	void put(int k, int len, const F& f) {
		d[k] = M::map(f, d[k], len);
		if (k < m) lz[k] = lz[k] ? M::comp(f, *lz[k]) : f;
	}
	int split(int k, int lo, int hi) { // 遅延を子に配り、左右の境界を返す
		int half = (hi - lo) / 2;
		if (lz[k]) {
			put(2 * k, half, *lz[k]);
			put(2 * k + 1, half, *lz[k]);
			lz[k].reset();
		}
		return lo + half;
	}
	S query(int l, int r, int k, int lo, int hi) {
		if (r <= lo || hi <= l) return M::e();
		if (l <= lo && hi <= r) return d[k];
		int mid = split(k, lo, hi);
		return M::op(query(l, r, 2 * k, lo, mid), query(l, r, 2 * k + 1, mid, hi));
	}
	void apply(int l, int r, const F& f, int k, int lo, int hi) {
		if (r <= lo || hi <= l) return;
		if (l <= lo && hi <= r) return put(k, hi - lo, f);
		int mid = split(k, lo, hi);
		apply(l, r, f, 2 * k, lo, mid);
		apply(l, r, f, 2 * k + 1, mid, hi);
		pull(k);
	}

public:
	explicit LazySeg(const vector<S>& a) : n(a.size()) {
		while (m < n) m *= 2;
		d.assign(2 * m, M::e());
		lz.resize(m);
		copy_n(a.begin(), n, d.begin() + m);
		for (int k = m - 1; k; --k) pull(k);
	}
	S query(int l, int r) {
		assert(0 <= l && l <= r && r <= n);
		return l == r ? M::e() : query(l, r, 1, 0, m);
	}
	void apply(int l, int r, const F& f) {
		assert(0 <= l && l <= r && r <= n);
		if (l < r) apply(l, r, f, 1, 0, m);
	}
};

/* 用例（区間代入・区間和。各 struct は main の前、操作例は main 内）
struct SumSet {
	typedef ll S, F;
	static S op(S a, S b) { return a + b; }
	static S e() { return 0; }
	static S map(F f, S, int len) { return f * len; }
	static F comp(F f, F) { return f; }
};

// main 内。
LazySeg<SumSet> seg(vl{1, 1, 1, 1});
seg.apply(1, 3, 0); // [1,3) に 0 を代入
ll sum = seg.query(0, 4); // 2

// 区間代入・区間積なら op(a, b) = a * b % MOD、e() = 1、
// map(f, x, len) = modpow(f, len) に変える。
// 繰り返し二乗法を使う場合、更新とクエリは最悪 O(log² N)。
*/

/* 用例（区間加算・区間和）
struct SumAdd {
	typedef ll S, F;
	static S op(S a, S b) { return a + b; }
	static S e() { return 0; }
	static S map(F f, S sum, int len) { return sum + f * len; }
	static F comp(F f, F g) { return f + g; }
};

// main 内。半開区間 [1,4) の各要素に 5 を足す。
LazySeg<SumAdd> seg(vl{2, 1, 3, 0});
seg.apply(1, 4, 5); // {2, 6, 8, 5}
assert(seg.query(0, 3) == 16);
*/

/* 用例（区間加算・区間最小値）
struct MinAdd {
	typedef ll S, F;
	static S op(S a, S b) { return min(a, b); }
	static S e() { return LLONG_MAX; }
	static S map(F f, S x, int) { return x == e() ? x : x + f; }
	static F comp(F f, F g) { return f + g; }
};

// main 内。最大値なら op を max、e() を LLONG_MIN にする。
// e() は空区間用に予約。実データと加算後の値は e() 以外。
LazySeg<MinAdd> seg(vl{6, 2, 7});
seg.apply(0, 2, -3); // {3, -1, 7}
assert(seg.query(1, 3) == -1);
assert(seg.query(2, 2) == MinAdd::e());
*/

/* 用例（0/1列の区間反転・1の個数）
struct FlipCount {
	using S = int;
	using F = bool;
	static S op(S a, S b) { return a + b; }
	static S e() { return 0; }
	static S map(F f, S ones, int len) { return f ? len - ones : ones; }
	static F comp(F f, F g) { return f != g; } // XOR
};

// main 内。2回反転した部分は元に戻る。
LazySeg<FlipCount> seg(vi{1, 0, 0, 1});
seg.apply(0, 3, true); // {0, 1, 1, 1}
seg.apply(1, 4, true); // {0, 0, 0, 0}
assert(seg.query(0, 4) == 0);
*/

/* 用例（区間アフィン変換・区間和。初期値と係数は [0,mod)）
struct AffineSum {
	static constexpr ll mod = 998244353;
	using S = ll;
	struct F { ll a, b; }; // x -> a*x+b
	static S e() { return 0; }
	static S op(S x, S y) { return (x + y) % mod; }
	static S map(F f, S sum, int len) {
		return (f.a * sum + f.b * len) % mod;
	}
	static F comp(F f, F g) { // g の後に f
		return {f.a*g.a % mod, (f.a*g.b + f.b) % mod};
	}
};
// main 内。加算は {1,b}、乗算は {a,0}、代入は {0,b}。
LazySeg<AffineSum> seg(vl{1, 2, 3, 4});
seg.apply(0, 4, {2, 1});
seg.apply(0, 4, {3, 4});
assert(seg.query(1, 3) == 44); // 19 + 25
seg.apply(0, 4, {0, 5}); // 全要素を 5 に代入
seg.apply(0, 4, {1, 2}); // 全要素に 2 を加算
assert(seg.query(1, 2) == 7); // 順序を逆にすると 5
*/

/* 用例（0/1列の区間反転・区間内の転倒数）
struct FlipInv {
	struct S { ll zero, one, inv; };
	using F = bool;
	static S e() { return {0, 0, 0}; }
	static S op(S l, S r) {
		return {l.zero + r.zero, l.one + r.one,
		        l.inv + r.inv + l.one * r.zero};
	}
	static S map(F f, S x, int) {
		if (!f) return x;
		return {x.one, x.zero, x.zero * x.one - x.inv};
	}
	static F comp(F f, F g) { return f != g; }
};

// main 内。転倒は i < j かつ a[i]=1, a[j]=0 の組。
vector<FlipInv::S> a;
for (int x : vi{1, 0, 1, 0}) a.push_back({1-x, x, 0});
LazySeg<FlipInv> seg(a);
assert(seg.query(0, 4).inv == 3);
seg.apply(1, 4, true); // {1, 1, 0, 1}
assert(seg.query(0, 4).inv == 2);
assert(seg.query(1, 4).inv == 1);
*/
