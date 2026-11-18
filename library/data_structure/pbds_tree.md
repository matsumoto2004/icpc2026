# GNU PBDSのtree

`__gnu_pbds::tree` は、`set`のように値をソートして持ちながら、「小さい方からk番目」と「x未満の要素数」を O(log N) で取得できるコンテナです。
正しい名前空間は `__gnu_pbds` です。座標圧縮なしで、途中から現れる値も挿入・削除できます。

## 定義と使い始め方

[pbds_tree.hpp](pbds_tree.hpp) をincludeすると `OrderedSet<T>` を使えます。

```cpp
#include "library/data_structure/pbds_tree.hpp"

// main内
OrderedSet<long long> s;
s.insert(10);
s.insert(30);
s.insert(20);
s.insert(20); // 重複は追加されない。s = {10, 20, 30}

cout << *s.find_by_order(0) << '\n'; // 10（最小値）
cout << *s.find_by_order(1) << '\n'; // 20（小さい方から2番目）
cout << s.order_of_key(20) << '\n'; // 1（20未満の個数）
cout << s.order_of_key(25) << '\n'; // 2（未登録の値でもよい）
s.erase(20);                       // s = {10, 30}
```

提出用にコピーする場合は、ヘッダ内の2つの `<ext/pb_ds/...>` のincludeと型エイリアスをコピーします。`<bits/stdc++.h>` だけではPBDSのヘッダは入りません。
定義は次の形です。`std::less` のために `<functional>` も必要です（`<bits/stdc++.h>` を使っていれば含まれます）。

```cpp
// Source: https://github.com/matsumoto2004/icpc2026
#include <functional>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

template<class T, class Compare = std::less<T>>
using OrderedSet = __gnu_pbds::tree<T, __gnu_pbds::null_type, Compare,
    __gnu_pbds::rb_tree_tag, __gnu_pbds::tree_order_statistics_node_update>;
```

| テンプレート引数 | 役割 |
| --- | --- |
| `T` | 保存するキーの型 |
| `null_type` | キーだけを持つsetとして使う指定 |
| `Compare` | キーの並び順。既定の `std::less<T>` は昇順 |
| `rb_tree_tag` | 赤黒木を使う指定 |
| `tree_order_statistics_node_update` | 部分木の要素数を管理し、順位の取得を可能にする指定 |

## 操作の早見表

以下は既定の昇順の場合です。Nは現在の要素数です。

| 操作 | 意味 | 計算量 |
| --- | --- | --- |
| `s.insert(x)` | xを追加。同じキーは1個まで | O(log N) |
| `s.erase(x)` | xを削除。存在しなければ何もしない | O(log N) |
| `s.find(x)` | xのiterator。なければ `s.end()` | O(log N) |
| `s.lower_bound(x)` | x以上の最小の要素。なければ `s.end()` | O(log N) |
| `s.upper_bound(x)` | xより大きい最小の要素。なければ `s.end()` | O(log N) |
| `s.find_by_order(k)` | 0始まりでk番目のiterator | O(log N) |
| `s.order_of_key(x)` | x未満の要素数 | O(log N) |
| `s.size()` / `s.empty()` | 要素数 / 空かどうか | O(1) |

`find_by_order(k)` は `k >= s.size()` なら `s.end()` を返します。負のkは渡さず、返ってきたiteratorが `end()` なら参照外ししません。
小さい方からk番目を **1始まり** で指定する問題では、`find_by_order(k - 1)` を使います。

```cpp
int k = 2; // 1始まり
if (1 <= k && k <= (int)s.size()) {
    auto it = s.find_by_order(k - 1);
    cout << *it << '\n';
    s.erase(it); // 取り出した要素を削除
}

long long x = 25;
auto it = s.upper_bound(x);
int le = it == s.end() ? (int)s.size() : (int)s.order_of_key(*it);
// leはx以下の個数。x+1を使わないので整数の最大値でもオーバーフローしない。

long long l = 10, r = 30; // l <= r
int cnt = (int)s.order_of_key(r) - (int)s.order_of_key(l);
// 半開区間[l, r)にある要素数
```

順位を取得するときは `order_of_key` を使います。`distance(s.begin(), it)` や `next(s.begin(), k)` はiteratorを順に進めるので O(N) かかります。

## 重複する値を持つ：pairにする

`OrderedSet<int>` は同じ値を複数持てません。`{値, 一意なID}` をキーにすれば、値が同じでも別の要素として登録できます。
比較関数に `less_equal` を指定する方法は使いません。比較には、同じキー同士ならfalseになる厳密弱順序が必要です。

以下ではIDを非負のintにします。IDには、配列の添字などの重複しない番号を使ってください。

```cpp
OrderedSet<pair<long long, int>> s;
s.insert({5, 0});
s.insert({5, 1});
s.insert({9, 2}); // s = {(5, 0), (5, 1), (9, 2)}

cout << s.find_by_order(1)->first << '\n'; // 5（重複も数えて2番目）

long long x = 5;
int lt = s.order_of_key({x, -1}); // x未満の個数 = 0
int le = s.order_of_key({x, numeric_limits<int>::max()}); // x以下の個数 = 2
// 上のleを使う場合、実際のIDはINT_MAX未満にする。
cout << le - lt << '\n'; // xと等しい要素の個数 = 2

s.erase({5, 1}); // IDを指定して1個だけ削除

// IDを知らずに、値がxの要素をどれか1個削除する場合
auto it = s.lower_bound({x, -1});
if (it != s.end() && it->first == x) s.erase(it);
```

`pair` は値、IDの順に比較されます。同じ値の要素はID順に並びます。
`numeric_limits` には `<limits>`、`pair` には `<utility>` が必要です。`<bits/stdc++.h>` を使っていれば両方含まれます。

## 大きい順にする

```cpp
OrderedSet<int, greater<int>> s;
s.insert(10);
s.insert(30);
s.insert(20);
cout << *s.find_by_order(0) << '\n'; // 30（最大値）
cout << s.order_of_key(20) << '\n'; // 1（20より大きい要素数）
```

`order_of_key(x)` は正確には「比較順でxより前にあるキーの個数」です。`greater` に変えると大小の意味も逆になります。

## コンパイラと参照先

PBDSはGNU libstdc++の拡張です。Apple Clangとlibc++の標準環境にはありません。
この作業環境の `/usr/bin/g++` もApple Clangなので、実行にはGNU GCCの `g++` とlibstdc++を使ってください。
`./run` はmacOSでHomebrewのGNU GCCがインストール済みなら、新しい番号のものを自動選択します。
明示的に指定する場合は `CXX` を使えます。例えば `g++-16` がインストール済みなら次のようにします。

```sh
CXX=g++-16 ./run problems/example.cpp
```

- [GCC公式：treeのテンプレート引数](https://gcc.gnu.org/onlinedocs/gcc-12.1.0/libstdc%2B%2B/manual/manual/policy_data_structures_design.html)
- [GCC公式：find_by_order / order_of_key](https://gcc.gnu.org/onlinedocs/gcc-15.2.0/libstdc%2B%2B/api/a11741.html)
- 既存のKACTL版：[OrderStatisticTree.h](../../kactl/content/data-structures/OrderStatisticTree.h)（型名は `Tree<T>`、昇順固定）
