// Source: https://github.com/matsumoto2004/icpc2026
// w[v] = x[v] - x[p[v]] for a non-root. Operations are amortized O(alpha(N)).
#pragma once
#include <cassert>
#include <utility>
#include <vector>

template<class T = long long>
struct WeightedUF {
	vector<int> p;
	vector<T> w;

	explicit WeightedUF(int n) : p(n, -1), w(n, T(0)) {}

	int root(int v) {
		if (p[v] < 0) return v;
		int r = root(p[v]);
		w[v] = w[v] + w[p[v]];
		return p[v] = r;
	}

	bool same(int u, int v) { return root(u) == root(v); }

	T diff(int u, int v) {
		bool ok = same(u, v);
		assert(ok);
		(void)ok;
		return w[v] - w[u];
	}

	// Add x[v] - x[u] = d. Returns false on contradiction.
	bool merge(int u, int v, T d) {
		int a = root(u), b = root(v);
		d = d + w[u] - w[v]; // x[b] - x[a]
		if (a == b) return d == T(0);
		if (p[a] > p[b]) {
			swap(a, b);
			d = T(0) - d;
		}
		p[a] += p[b];
		p[b] = a;
		w[b] = d;
		return true;
	}
};

/* 用例（main 内）
WeightedUF uf(3);
uf.merge(0, 1, 5);
uf.merge(1, 2, -2);
ll d = uf.diff(0, 2);             // 3
bool ok = uf.merge(0, 2, 4);       // false
*/
