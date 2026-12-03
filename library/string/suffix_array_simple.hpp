// Source: https://github.com/matsumoto2004/icpc2026
// 空接尾辞を含む。sa[0] = s.size(), lcp[r] = LCP(sa[r-1], sa[r]) (r > 0)。
// SA は O(N log^2 N)、LCP は O(N)、メモリは O(N)。
#pragma once
#include <algorithm>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

struct SuffixArraySimple {
	vector<int> sa, lcp;

	explicit SuffixArraySimple(const string& s)
		: sa(build_sa(s)), lcp(build_lcp(s, sa)) {}

	static vector<int> build_sa(const string& s) {
		int n = s.size();
		vector<int> sa(n + 1), rank(n), next_rank(n);
		sa[0] = n;
		iota(sa.begin() + 1, sa.end(), 0);
		for (int i = 0; i < n; ++i) rank[i] = (unsigned char)s[i];

		// rank[i] は位置 i から len 文字分の順位。前半と後半の順位で 2*len 文字を比較する。
		for (long long len = 1; len < n; len *= 2) {
			auto key = [&](int i) {
				int back = i + len < n ? rank[i + len] : -1; // 文字列の外は最小順位。
				return pair{rank[i], back};
			};
			sort(sa.begin() + 1, sa.end(), [&](int i, int j) { return key(i) < key(j); });
			int r = 0;
			next_rank[sa[1]] = r;
			for (int j = 2; j <= n; ++j) {
				if (key(sa[j - 1]) != key(sa[j])) ++r;
				next_rank[sa[j]] = r;
			}
			rank.swap(next_rank);
			if (r == n - 1) break;
		}
		return sa;
	}

	// Kasai 法。sa は空接尾辞を先頭に含む。次の i では h-1 文字分を再利用できる。
	static vector<int> build_lcp(const string& s, const vector<int>& sa) {
		int n = s.size(), h = 0;
		vector<int> pos(n + 1), lcp(n + 1);
		for (int r = 0; r <= n; ++r) pos[sa[r]] = r;
		for (int i = 0; i < n; ++i) {
			int r = pos[i], j = sa[r - 1];
			while (i + h < n && j + h < n && s[i + h] == s[j + h]) ++h;
			lcp[r] = h;
			if (h > 0) --h;
		}
		return lcp;
	}
};

/* 用例（main 内）
SuffixArraySimple sa("aba");
// sa.sa = {3, 2, 0, 1}, sa.lcp = {0, 0, 1, 0}
// SA だけ使うなら SuffixArraySimple::build_sa(s)。
*/
