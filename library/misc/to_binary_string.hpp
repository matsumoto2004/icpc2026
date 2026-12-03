// Source: https://github.com/matsumoto2004/icpc2026
/**
 * Converts a non-negative integer to base 2.
 * min_width pads the result with leading zeroes.
 */
#pragma once

#include <algorithm>
#include <cassert>
#include <concepts>
#include <string>
#include <type_traits>

template<integral T>
requires (!same_as<remove_cv_t<T>, bool>)
string to_binary_string(T v, int w = 0) {
	assert(w >= 0);
	if constexpr (signed_integral<T>) assert(v >= 0);
	auto x = v;
	string s;
	do {
		s.push_back(char('0' + x % 2));
		x /= 2;
	} while (x);
	while ((int)s.size() < w) s.push_back('0');
	reverse(s.begin(), s.end());
	return s;
}

/* 用例（main 内）
string s = to_binary_string(5, 5); // "00101"
*/
