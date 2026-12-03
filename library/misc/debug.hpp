// Source: https://github.com/matsumoto2004/icpc2026
#pragma once

#include <iostream>
#include <type_traits>
#include <utility>
#include <vector>

namespace debug_detail {

template<class A, class B>
void print(const pair<A, B>& a);

template<class T>
void print(const vector<T>& v);

template<class T>
void print(const T& a) {
	if constexpr (requires { cerr << a; }) {
		cerr << a;
	} else if constexpr (requires { a.x; }) {
		// KACTL's Mod exposes x but has no stream insertion operator.
		static_assert(is_arithmetic_v<decltype(a.x)>);
		cerr << a.x;
	} else {
		static_assert(sizeof(T) == 0, "Unsupported debug value type");
	}
}

template<class A, class B>
void print(const pair<A, B>& a) {
	cerr << '(';
	print(a.first);
	cerr << ", ";
	print(a.second);
	cerr << ')';
}

template<class T>
void print(const vector<T>& v) {
	cerr << '[';
	for (int i = 0; i < (int)v.size(); ++i) {
		if (i) cerr << ", ";
		print(v[i]);
	}
	cerr << ']';
}

} // namespace debug_detail

#ifdef LOCAL
#define debug(x) \
	(cerr << #x << " = ", debug_detail::print(x), cerr << '\n')
#else
#define debug(x) ((void)0)
#endif

/* 用例（main 内。-DLOCAL で表示する）
vi a{2, 3};
debug(a); // a = [2, 3]
*/
