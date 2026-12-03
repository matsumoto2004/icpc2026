// Source: https://github.com/matsumoto2004/icpc2026
/**
 * Description: Coordinate compression shared by multiple inputs.
 * Add every value before build(). rank(x) returns the zero-based compressed
 * value, and value(i) or operator[] restores the original value.
 * Time: O(N log N) to build, O(log N) per rank lookup.
 */
#pragma once

#include <algorithm>
#include <cassert>
#include <concepts>
#include <initializer_list>
#include <iterator>
// Protect the template's all(x) macro while including <ranges>.
#pragma push_macro("all")
#undef all
#include <ranges>
#pragma pop_macro("all")
#include <vector>

template<class T>
struct Compress {
	Compress() = default;

	explicit Compress(const vector<T>& a) { add(a); build(); }

	void add(const T& x) { assert(!ok); v.push_back(x); }

	template<class It>
	void add(It l, It r) {
		assert(!ok);
		v.insert(v.end(), l, r);
	}

	template<ranges::input_range R>
	requires convertible_to<ranges::range_reference_t<R>, T>
	void add(const R& a) {
		assert(!ok);
		ranges::copy(a, back_inserter(v));
	}

	void add(initializer_list<T> a) { add(a.begin(), a.end()); }

	void build() {
		assert(!ok);
		sort(v.begin(), v.end());
		v.erase(unique(v.begin(), v.end()), v.end());
		ok = true;
	}

	int size() const { assert(ok); return (int)v.size(); }

	bool empty() const { assert(ok); return v.empty(); }

	// Number of registered values strictly smaller than x.
	int lower_rank(const T& x) const {
		assert(ok);
		return (int)(lower_bound(v.begin(), v.end(), x) - v.begin());
	}

	// Number of registered values smaller than or equal to x.
	int upper_rank(const T& x) const {
		assert(ok);
		return (int)(upper_bound(v.begin(), v.end(), x) - v.begin());
	}

	bool contains(const T& x) const {
		assert(ok);
		int i = lower_rank(x);
		return i < size() && !(x < v[i]);
	}

	// Exact rank of a value registered before build().
	int rank(const T& x) const {
		int i = lower_rank(x);
		assert(i < size() && !(x < v[i]));
		return i;
	}

	const T& value(int b) const {
		assert(ok);
		assert(0 <= b && b < (int)v.size());
		return v[b];
	}

	const T& operator[](int b) const { return value(b); }

	template<ranges::input_range R>
	requires convertible_to<ranges::range_reference_t<R>, T>
	vector<int> compress(const R& a) const {
		assert(ok);
		vector<int> res;
		for (const T& x : a) res.push_back(rank(x));
		return res;
	}

	vector<T> restore(const vector<int>& b) const {
		assert(ok);
		vector<T> res;
		res.reserve(b.size());
		for (int i : b) res.push_back(value(i));
		return res;
	}

	const vector<T>& values() const { assert(ok); return v; }

private:
	vector<T> v;
	bool ok = false;
};

/* 用例（main 内）
vl a{50, -2, 50}, b{12};

// 1配列だけなら、ソートしたコピーで順位を引く。
vl xs = a;
sort(all(xs)); xs.erase(unique(all(xs)), xs.end());
int i = lower_bound(all(xs), 50) - xs.begin(); // 1

// 複数の配列に共通の順位を付ける場合。
Compress<ll> c;
c.add(a); c.add(b);
c.build();
vi ca = c.compress(a); // {2, 0, 2}
ll x = c[ca[0]];        // 50
*/
