#include <iostream>
#include <limits>
#include <random>
#include <string>

using namespace std;
using ll = long long;
#include "library/data_structure/lazy_seg.hpp"

// The header must not reserve the name M for an example policy.
struct M {
	using S = ll;
	using F = ll;
	static S op(S a, S b) { return std::min(a, b); }
	static S e() { return std::numeric_limits<S>::max() / 4; }
	static S map(F f, S x, int) { return x == e() ? x : x + f; }
	static F comp(F f, F g) { return f + g; }
};

struct AffineSum {
	static constexpr ll mod = 998244353;
	struct S { ll sum; int len; };
	struct F { ll a, b; };
	static S op(S a, S b) { return {(a.sum + b.sum) % mod, a.len + b.len}; }
	static S e() { return {0, 0}; }
	static S map(F f, S x, int) { return {(f.a * x.sum + f.b * x.len) % mod, x.len}; }
	static F comp(F f, F g) {
		return {f.a * g.a % mod, (f.a * g.b + f.b) % mod};
	}
};

struct Concat {
	using S = std::string;
	using F = bool;
	static S op(S a, S b) { return a + b; }
	static S e() { return {}; }
	static S map(F f, S x, int) { return f ? S{} : x; }
	static F comp(F f, F g) { return f || g; }
};

void check_min_add(std::mt19937& rng) {
	for (int test = 0; test < 150; ++test) {
		int n = 1 + rng() % 100;
		vector<ll> a(n);
		for (ll& x : a) x = (int)(rng() % 201) - 100;
		LazySeg<M> seg(a);
		for (int q = 0; q < 400; ++q) {
			int l = rng() % (n + 1), r = rng() % (n + 1);
			if (l > r) swap(l, r);
			if (rng() % 2) {
				ll f = (int)(rng() % 21) - 10;
				seg.apply(l, r, f);
				for (int i = l; i < r; ++i) a[i] += f;
			} else {
				ll mn = M::e();
				for (int i = l; i < r; ++i) mn = min(mn, a[i]);
				assert(seg.query(l, r) == mn);
			}
			assert(seg.query(0, n) == *min_element(a.begin(), a.end()));
		}
		for (int i = 0; i < n; ++i) assert(seg.query(i, i + 1) == a[i]);
	}
}

void check_affine_sum(std::mt19937& rng) {
	for (int test = 0; test < 100; ++test) {
		int n = 1 + rng() % 100;
		std::vector<ll> values(n);
		std::vector<AffineSum::S> initial;
		for (ll& value : values) {
			value = rng() % 1000;
			initial.push_back({value, 1});
		}
		LazySeg<AffineSum> seg(initial);
		for (int query = 0; query < 400; ++query) {
			int l = rng() % (n + 1), r = rng() % (n + 1);
			if (l > r) std::swap(l, r);
			if (rng() % 2) {
				AffineSum::F f{rng() % 4, rng() % 10};
				seg.apply(l, r, f);
				for (int i = l; i < r; ++i)
					values[i] = (f.a * values[i] + f.b) % AffineSum::mod;
			} else {
				ll expected = 0;
				for (int i = l; i < r; ++i) expected = (expected + values[i]) % AffineSum::mod;
				auto actual = seg.query(l, r);
				assert(actual.sum == expected && actual.len == r - l);
			}
		}
		for (int i = 0; i < n; ++i) assert(seg.query(i, i + 1).sum == values[i]);
	}
}

void check_order() {
	LazySeg<Concat> seg(vector<string>{"a", "b", "c", "d", "e"});
	assert(seg.query(1, 4) == "bcd");
	seg.apply(1, 4, true);
	assert(seg.query(0, 5) == "ae");
	assert(seg.query(1, 2).empty());
}

int main() {
	LazySeg<M> empty({});
	assert(empty.query(0, 0) == M::e());
	empty.apply(0, 0, 10);
	mt19937 rng(20231025);
	check_min_add(rng);
	check_affine_sum(rng);
	check_order();
	cout << "LazySeg tests passed\n";
}
