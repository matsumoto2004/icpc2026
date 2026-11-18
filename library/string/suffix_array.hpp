struct SuffixArray {
    vector<int> sa, lcp;

    explicit SuffixArray(const string& s) {
        int m = int(s.size());
        int n = m + 1;  // 位置 m に最小の番兵があるとみなす
        sa.resize(n);
        lcp.resize(n, 0);

        vector<int> rank(n), next_rank(n), shifted(n);
        vector<int> cnt(max(n, 257));
        int classes = 257;

        for (int i = 0; i < m; ++i) {
            rank[i] = static_cast<unsigned char>(s[i]) + 1;
        }
        rank[m] = 0;

        // shifted を rank で安定ソートし、結果を sa に入れる
        auto counting_sort = [&] {
            fill(cnt.begin(), cnt.begin() + classes, 0);
            for (int i : shifted) ++cnt[rank[i]];
            for (int c = 1; c < classes; ++c) cnt[c] += cnt[c - 1];
            for (int j = n - 1; j >= 0; --j) {
                int i = shifted[j];
                sa[--cnt[rank[i]]] = i;
            }
        };

        iota(shifted.begin(), shifted.end(), 0);
        counting_sort();  // 長さ 1 のブロックで並べる

        for (int len = 1; len < n; len *= 2) {
            // 1. 長さ 2*len のブロックを、後半の順位で並べる
            for (int j = 0; j < n; ++j) {
                int i = sa[j] - len;
                shifted[j] = i < 0 ? i + n : i;
            }

            // 2. 前半の順位で安定ソートする
            counting_sort();

            // 3. (前半の順位, 後半の順位) が同じなら同じ新順位
            auto key = [&](int i) {
                int second = i + len;
                if (second >= n) second -= n;
                return pair{rank[i], rank[second]};
            };

            classes = 1;
            next_rank[sa[0]] = 0;
            for (int j = 1; j < n; ++j) {
                if (key(sa[j - 1]) != key(sa[j])) ++classes;
                next_rank[sa[j]] = classes - 1;
            }
            rank.swap(next_rank);
            if (classes == n) break;
        }

        // Kasai 法。ここでは rank[i] が接尾辞 i の最終順位
        int common = 0;
        for (int i = 0; i < m; ++i) {
            int r = rank[i];
            int j = sa[r - 1];  // 空接尾辞が最初なので r >= 1
            while (i + common < m && j + common < m &&
                   s[i + common] == s[j + common]) {
                ++common;
            }
            lcp[r] = common;
            if (common > 0) --common;
        }
    }
};