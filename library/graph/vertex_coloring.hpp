// Source: https://github.com/matsumoto2004/icpc2026
/**
 * Given N vertices and an edge list eds of a simple undirected graph,
 * returns the color of each vertex. Vertices and colors are 0-indexed.
 * vertexColoring uses at most max degree + 1 colors.
 * twoColor uses at most two colors. The result has size N on success.
 * Both take O(N+M) time and space.
 * minColor uses the minimum number of colors in O(3^N) time and O(2^N)
 * space. Intended for N around 15.
 */
#pragma once

#include <cassert>
#include <queue>
#include <utility>
#include <vector>

inline vi vertexColoring(int N, vector<pii> eds) {
	vector<vi> g(N);
	for (auto [u, v] : eds) {
		if (u > v) swap(u, v);
		g[v].push_back(u);
	}
	vi col(N), used(N, -1);
	for (int v = 0; v < N; ++v) {
		for (int u : g[v]) used[col[u]] = v;
		while (used[col[v]] == v) ++col[v];
	}
	return col;
}

inline vi twoColor(int N, vector<pii> eds) {
	vector<vi> g(N);
	for (auto [u, v] : eds) {
		g[u].push_back(v);
		g[v].push_back(u);
	}
	vi col(N, -1);
	queue<int> q;
	for (int s = 0; s < N; ++s) {
		if (col[s] != -1) continue;
		col[s] = 0;
		q.push(s);
		while (!q.empty()) {
			int v = q.front();
			q.pop();
			for (int u : g[v]) {
				if (col[u] == col[v]) return {};
				if (col[u] == -1) {
					col[u] = col[v] ^ 1;
					q.push(u);
				}
			}
		}
	}
	return col;
}

inline vi minColor(int N, vector<pii> eds) {
	assert(0 <= N && N < 31);
	int end = 1 << N;
	vi adj(N), dp(end), take(end);
	vector<char> indep(end);
	for (auto [u, v] : eds) {
		adj[u] |= 1 << v;
		adj[v] |= 1 << u;
	}
	indep[0] = true;
	for (int s = 1; s < end; ++s) {
		int v = __builtin_ctz(s), b = 1 << v, rem = s ^ b;
		indep[s] = indep[rem] && !(adj[v] & rem);
		if (indep[s]) {
			dp[s] = 1;
			take[s] = s;
			continue;
		}
		// Enumerate the independent color class containing v.
		dp[s] = dp[rem] + 1;
		take[s] = b;
		int cand = rem & ~adj[v];
		for (int t = cand; t; t = (t - 1) & cand) {
			if (indep[t] && dp[rem ^ t] + 1 < dp[s]) {
				dp[s] = dp[rem ^ t] + 1;
				take[s] = t | b;
			}
		}
	}
	vi col(N);
	for (int s = end - 1, c = 0; s; s ^= take[s], ++c) {
		for (int t = take[s]; t; t &= t - 1) col[__builtin_ctz(t)] = c;
	}
	return col;
}

/* 用例（main 内。パス 0 -- 2 -- 3 -- 1）
vector<pii> eds{{0, 2}, {2, 3}, {3, 1}};
vi col = vertexColoring(4, eds); // col[v] は頂点 v の色
vi two = twoColor(4, eds); // 2彩色不可なら空
vi opt = minColor(4, eds);
int k = opt.empty() ? 0 : *max_element(all(opt)) + 1;
cout << k << '\n'; // 2
*/
