// Source: https://github.com/matsumoto2004/icpc2026
#pragma once
#include <algorithm>
#include <cassert>
#include <vector>

// op は結合律を満たせばよい。単位元・可換性は不要。
// 構築 O(n log n)、クエリ O(1)。
template<class T, class F>
struct DST {
    vector<vector<T>> t;
    F op;

    DST(const vector<T>& a, F f) : t{a}, op(f) {
        int n = a.size();
        for (int h = 2; h < n; h *= 2) {
            auto& b = t.emplace_back(a);
            for (int l = 0; l + h < n; l += 2 * h) {
                int m = l + h, r = min(l + 2 * h, n);
                for (int i = m - 2; i >= l; --i) b[i] = op(a[i], b[i + 1]);
                for (int i = m + 1; i < r; ++i) b[i] = op(b[i - 1], a[i]);
            }
        }
    }

    T query(int l, int r) const { // 空でない半開区間 [l, r)
        assert(0 <= l && l < r && r <= (int)t[0].size());
        --r;
        if (l == r) return t[0][l];
        int k = 31 - __builtin_clz(l ^ r);
        return op(t[k][l], t[k][r]);
    }
};

/* 使用例（C++17、main 内）
vector<int> a{1, 2, 4, 8};
DST dst(a, [](int x, int y) { return x ^ y; });
int ans = dst.query(1, 4); // 2 ^ 4 ^ 8 == 14
*/
