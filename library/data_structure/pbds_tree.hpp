// Source: https://github.com/matsumoto2004/icpc2026
/**
 * Ordered set with zero-based find_by_order(k) and order_of_key(x).
 * Unique keys only; use pair<value, unique_id> for duplicates.
 * Compare must be a strict weak ordering (never use less_equal).
 * Time: O(log N) per insert/erase/find/rank/select. Memory: O(N).
 * Requires GNU libstdc++ (PBDS); see pbds_tree.md for examples.
 */
#pragma once

#include <functional>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

template<class T, class Compare = std::less<T>>
using OrderedSet = __gnu_pbds::tree<T, __gnu_pbds::null_type, Compare,
    __gnu_pbds::rb_tree_tag, __gnu_pbds::tree_order_statistics_node_update>;

/* 使い方（main内。以下の例は上から順に実行する）
OrderedSet<int> st;
st.insert(-1);
st.insert(2);
st.insert(3);  // st = {-1, 2, 3}
st.insert(2);  // 重複は増えない

// 順位・k番目：st[k]は使えない。find_by_orderはiteratorを返す。
int x = *st.find_by_order(1); // 0始まりで1番目の値 = 2
int lt = st.order_of_key(2); // 2未満の個数 = 1
int n = st.order_of_key(4);  // 未登録の値でもよい。4未満の個数 = 3
// find_by_order(k)はk >= st.size()ならend()。負のkは渡さない。

// 検索：見つからなければend()。参照外しする前に確認する。
bool found = st.find(2) != st.end(); // true
auto it = st.lower_bound(2);        // 2以上の最初の要素
if (it != st.end()) x = *it;        // 2
it = st.upper_bound(2);             // 2より大きい最初の要素
if (it != st.end()) x = *it;        // 3

// 半開区間[l, r)に含まれる個数（l <= r）
int l = 0, r = 3;
int cnt = (int)st.order_of_key(r) - (int)st.order_of_key(l); // 1

int size = st.size();    // 3
bool empty = st.empty(); // false
for (auto v : st) { } // vは-1, 2, 3の順

// 追加・削除
st.insert(5);  // {-1, 2, 3, 5}
st.erase(2);   // {-1, 3, 5}
st.erase(100); // 存在しなければ何もしない
int k = 2;    // 小さい方からk番目を削除（1始まり）
if (1 <= k && k <= (int)st.size()) {
    auto it = st.find_by_order(k - 1);
    st.erase(it); // 3を削除 → {-1, 5}
}
st.clear(); // 全削除

// 降順：order_of_key(x)はxより大きい個数になる。
OrderedSet<int, std::greater<int>> desc;

// 重複する値は{値, 一意なID}で持つ。less_equalは使わない。
OrderedSet<std::pair<int, int>> dup;
dup.insert({5, 0});
dup.insert({5, 1}); // 同じ値5を2個登録
dup.erase({5, 0}); // IDを指定して1個削除

// size/emptyはO(1)、全走査/clearはO(N)、上記の他の操作はO(log N)。
*/
