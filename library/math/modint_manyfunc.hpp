// Source: https://github.com/matsumoto2004/icpc2026
/**
 * Mod with compound assignment and stream I/O.
 * Division is valid when the divisor and MOD are coprime.
 */
#pragma once

#include <cassert>
#include <iostream>
#include <utility>

struct Mod {
	static constexpr int MOD = 998244353;
	static_assert(1 <= MOD);

	int x;
	Mod(long long v = 0) : x(v % MOD) {
		if (x < 0) x += MOD;
	}

	static constexpr int mod() { return MOD; }
	int value() const { return x; }

	Mod& operator+=(Mod b) {
		if (x >= MOD - b.x) x -= MOD - b.x;
		else x += b.x;
		return *this;
	}

	Mod& operator-=(Mod b) {
		x -= b.x;
		if (x < 0) x += MOD;
		return *this;
	}

	Mod& operator*=(Mod b) {
		x = (int)((long long)x * b.x % MOD);
		return *this;
	}

	Mod& operator/=(Mod b) {
		return *this *= b.inv();
	}

	Mod operator+() const { return *this; }
	Mod operator-() const { return Mod(-x); }

	friend Mod operator+(Mod a, Mod b) { return a += b; }
	friend Mod operator-(Mod a, Mod b) { return a -= b; }
	friend Mod operator*(Mod a, Mod b) { return a *= b; }
	friend Mod operator/(Mod a, Mod b) { return a /= b; }
	friend bool operator==(Mod a, Mod b) { return a.x == b.x; }
	friend bool operator!=(Mod a, Mod b) { return !(a == b); }

	Mod pow(long long k) const {
		assert(k >= 0);
		Mod a = *this, r = 1;
		while (k) {
			if (k & 1) r *= a;
			a *= a;
			k >>= 1;
		}
		return r;
	}

	Mod inv() const {
		long long a = x, b = MOD, u = 1, v = 0;
		while (b) {
			long long q = a / b;
			a -= q * b;
			swap(a, b);
			u -= q * v;
			swap(u, v);
		}
		assert(a == 1);
		return Mod(u);
	}

	Mod operator^(long long k) const { return pow(k); }
	// Same calling convention as KACTL's Mod::invert(a).
	Mod invert(Mod a) const { return a.inv(); }

	friend ostream& operator<<(ostream& os, Mod v) {
		return os << v.x;
	}
	friend istream& operator>>(istream& is, Mod& v) {
		long long x;
		if (is >> x) v = Mod(x);
		return is;
	}
};

/* 用例（main 内）
    Mod x = 2;
    x += 3;
    cout << x << '\n'; // 5
*/
