// Source: https://github.com/matsumoto2004/icpc2026
// sa[0] = s.size(); lcp[i] is the LCP of sa[i-1] and sa[i]. Build O(N log N).
#pragma once
#include <algorithm>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

struct SuffixArray {
    vector<int> sa, lcp;

    explicit SuffixArray(const string& s) {
        int m = s.size();
        int n = m + 1;  // 位置 m に最小の番兵があるとみなす
        sa.resize(n);
        lcp.resize(n, 0);

        vector<int> rank(n), nr(n), ord(n);
        vector<int> cnt(max(n, 257));
        int cls = 257;

        for (int i = 0; i < m; ++i) {
            rank[i] = (unsigned char)s[i] + 1;
        }
        rank[m] = 0;

        // ord を rank で安定ソートし、結果を sa に入れる
        auto csort = [&] {
            fill(cnt.begin(), cnt.begin() + cls, 0);
            for (int i : ord) ++cnt[rank[i]];
            for (int c = 1; c < cls; ++c) cnt[c] += cnt[c - 1];
            for (int j = n - 1; j >= 0; --j) {
                int i = ord[j];
                sa[--cnt[rank[i]]] = i;
            }
        };

        iota(ord.begin(), ord.end(), 0);
        csort();  // 長さ 1 のブロックで並べる

        for (int len = 1; len < n; len *= 2) {
            // 1. 長さ 2*len のブロックを、後半の順位で並べる
            for (int j = 0; j < n; ++j) {
                int i = sa[j] - len;
                ord[j] = i < 0 ? i + n : i;
            }

            // 2. 前半の順位で安定ソートする
            csort();

            // 3. (前半の順位, 後半の順位) が同じなら同じ新順位
            auto key = [&](int i) {
                int j = i + len;
                if (j >= n) j -= n;
                return pair{rank[i], rank[j]};
            };

            cls = 1;
            nr[sa[0]] = 0;
            for (int j = 1; j < n; ++j) {
                if (key(sa[j - 1]) != key(sa[j])) ++cls;
                nr[sa[j]] = cls - 1;
            }
            rank.swap(nr);
            if (cls == n) break;
        }

        // Kasai 法。ここでは rank[i] が接尾辞 i の最終順位
        int h = 0;
        for (int i = 0; i < m; ++i) {
            int r = rank[i];
            int j = sa[r - 1];  // 空接尾辞が最初なので r >= 1
            while (i + h < m && j + h < m &&
                   s[i + h] == s[j + h]) {
                ++h;
            }
            lcp[r] = h;
            if (h > 0) --h;
        }
    }
};

/* 用例（main 内）
SuffixArray sa("aba");
// sa.sa = {3, 2, 0, 1}, sa.lcp = {0, 0, 1, 0}
*/
