// Source: https://github.com/matsumoto2004/icpc2026
// Connected undirected tree. Build O(N log N), memory O(N log N).
// par[c] is the centroid parent (-1 at the root).
// anc[v] contains (centroid ancestor, distance), root first, including v.
#pragma once
#include <cassert>
#include <utility>
#include <vector>

template<class T = long long>
class CentroidDecomp {
	vector<vector<pair<int, T>>> g;
	vector<int> p, sub;
	vector<bool> cut;

	void decomp(int r, int pc) {
		vector<int> ord{r};
		p[r] = -1;
		for (int i = 0; i < (int)ord.size(); ++i) {
			int v = ord[i];
			sub[v] = 1;
			for (auto [u, w] : g[v]) {
				if (cut[u] || u == p[v]) continue;
				p[u] = v;
				ord.push_back(u);
			}
		}
		int n = ord.size(), c = -1;
		for (int i = n - 1; i >= 0; --i) {
			int v = ord[i];
			// The deepest subtree with more than half the vertices is centered at c.
			if (c == -1 && sub[v] > n / 2) c = v;
			if (p[v] != -1) sub[p[v]] += sub[v];
		}
		vector<pair<int, T>> q{{c, T(0)}};
		p[c] = -1;
		for (int i = 0; i < (int)q.size(); ++i) {
			auto [v, d] = q[i];
			anc[v].push_back({c, d});
			for (auto [u, w] : g[v]) {
				if (cut[u] || u == p[v]) continue;
				p[u] = v;
				q.push_back({u, d + w});
			}
		}
		cut[c] = true;
		par[c] = pc;
		for (auto [u, w] : g[c]) {
			if (!cut[u]) decomp(u, c);
		}
	}

public:
	vector<int> par;
	vector<vector<pair<int, T>>> anc;

	explicit CentroidDecomp(int n) : g(n), p(n), sub(n), cut(n), par(n), anc(n) {}

	void add_edge(int u, int v, T w = 1) {
		g[u].push_back({v, w});
		g[v].push_back({u, w});
	}

	void build(int r = 0) {
		if (g.empty()) return;
		assert(0 <= r && r < (int)g.size());
		cut.assign(g.size(), false);
		for (auto& a : anc) a.clear();
		decomp(r, -1);
	}
};

/* 用例（main 内。辺の重みは非負、赤頂点の追加と最短距離）
CentroidDecomp cd(3);
cd.add_edge(0, 1, 2); cd.add_edge(1, 2, 3);
cd.build();
const ll INF = 1LL << 60;
vector<ll> best(3, INF);
auto paint = [&](int v) {
	for (auto [c, d] : cd.anc[v]) best[c] = min(best[c], d);
};
auto nearest = [&](int v) {
	ll res = INF;
	for (auto [c, d] : cd.anc[v]) if (best[c] != INF) res = min(res, best[c] + d);
	return res;
};
paint(0);
ll dist = nearest(2); // 5
*/
