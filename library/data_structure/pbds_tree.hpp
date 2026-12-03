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

template<class T, class Compare = less<T>>
using OrderedSet = __gnu_pbds::tree<T, __gnu_pbds::null_type, Compare,
    __gnu_pbds::rb_tree_tag, __gnu_pbds::tree_order_statistics_node_update>;

/* 用例（main 内。降順と重複）
OrderedSet<int, greater<int>> desc;
desc.insert(3); desc.insert(5);
int top = *desc.find_by_order(0); // 5。添字は 0 始まり。
int gt = desc.order_of_key(3);    // 1。降順なので 3 より大きい個数。

OrderedSet<pair<int, int>> a; // {値, 一意な ID} で重複に対応
a.insert({5, 0}); a.insert({5, 1});
auto it = a.find_by_order(1);
if (it != a.end()) a.erase(it); // ID 1 の方だけ消える
*/
