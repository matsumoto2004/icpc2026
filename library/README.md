# C++ Library

必要な実装をコピペして、各自のコードに合わせて使ってください。使用条件や計算量は各ファイルのコメントを参照してください。
提出時は `// Source: https://github.com/matsumoto2004/icpc2026` を残してください。事前公開・公開範囲の運用は [ルートREADME](../README.md#atcoderでの使用と出典) を参照してください。

`kactl/` は原本として保持します。PDFに載せるKACTLの用例や補助関数は `kactl-personal/` のヘッダで編集します。KACTLにない機能や、演算・型を差し替えられる汎用版を `library/` に追加します。
ICPCで書き写しやすいよう、内部変数には `a`・`res`・`par`・`ord`・`pre` などの短い名前を使います。
ヘッダは `template.cpp` の型定義と `using namespace std;` の後に読み込むか、同じ位置に貼り付けます。用例は各ヘッダの末尾にコメントで載せています。貼り付けるときは必要な標準ヘッダも取り込みます。

## Personal KACTL PDF

KACTLと自作ライブラリをA4横・3段組にまとめます。PDFでは用例を実装と同じコード欄に `/* ... */` で囲み、1段字下げして載せています。用例を試すときはコメント内のコードを取り出してください。掲載ハッシュは実装部分の照合用です。

リポジトリのルートで次を実行すると、`output/pdf/personal-kactl.pdf` が生成されます。

```sh
python3 library/handbook/build.py --gcc gcc-16
```

Yunlin版を生成するには同じコマンドに `--yunlin` を付けます。出力先は別ファイルの [yunlin-kactl.pdf](../output/pdf/yunlin-kactl.pdf) です。KACTL原本の本文全10章を元の文字サイズで掲載し、表紙と付録Techniquesを省いています。変更済みテンプレートはContest章、自作LazySegはData structures章にあります。Various章末尾に重み付きUnion-FindとLazySegの区間アフィン変換・区間和の用例、巻末にC++早見表を掲載しています。各KACTL実装には原本の説明・使用法を載せています。章構成は [yunlin.tex](handbook/yunlin.tex) で編集でき、目次を含めて25ページ以内の場合に出力します。

初回のビルドで `kactl-personal/` を作り、[kactl_examples.txt](handbook/kactl_examples.txt) の用例を各ヘッダ末尾の `/* 用例` で始まるコメントに入れます。以降のビルドは `kactl-personal/content/` を読み込むので、KACTLの用例を更新するときはこのコピーを編集してください。コピーはGit管理外です。自作ライブラリの用例は `library/` の各ヘッダ末尾で更新できます。

Python 3.9以降、LuaLaTeX（LuaTeX-jaを含むTeX Live）、GNU GCC、`md5sum` が必要です。`--gcc` には環境にあるGNU GCCを指定します。`gcc` がGNU GCCの場合は省略できます。

## Data Structure

- [座標圧縮](data_structure/coordinate_compression.hpp)（[書き方・用例](data_structure/coordinate_compression.md)）
- [KACTLベースの短い汎用Lazy Segment Tree](data_structure/lazy_seg.hpp)
- [重み付き Union-Find](data_structure/weighted_uf.hpp) — 差の制約と矛盾判定
- [Wavelet Matrix](data_structure/wavelet_matrix.hpp) — 静的区間の順位・値域カウント
- [Merge Sort Tree](data_structure/merge_sort_tree.hpp) — 各ノードのソート済み配列を使う。値域カウント O(log² N)、区間の k 番目 O(log³ N)
- [線分追加 Li Chao Tree](data_structure/li_chao.hpp) — 登録座標での最小値
- [永続セグ木](data_structure/persistent_seg.hpp) — 版を指定した点代入と区間集約
- [Disjoint Sparse Table](data_structure/DST.hpp) — 静的区間の結合、クエリ O(1)
- [転倒数](data_structure/inversion_count.hpp)
- [GNU PBDS tree](data_structure/pbds_tree.hpp)（[使い方](data_structure/pbds_tree.md)）：順位・k番目の取得ができるset

### KACTLベースの短い汎用Lazy Segment Tree

`LazySeg<M>` は配列から構築し、半開区間 `[l, r)` を `apply(l, r, f)` で更新し、`query(l, r)` で集約します。1点に対しては `[p, p + 1)` を使います。
`op` は結合則を満たす区間の結合で、`e()` はその単位元です。`map(f, x, len)` は長さ `len` の区間の集約値 `x` に更新 `f` を反映します。左右を個別に更新して結合した値と、結合してから更新した値は一致する必要があります。`comp(f, g)` は `g` の後に `f` を適用する操作です。
構築は O(N)、更新とクエリはポリシーの各演算が O(1) なら O(log N)、メモリは O(N) です。[ヘッダ末尾の用例](data_structure/lazy_seg.hpp) から使いたい `struct` を1つ選び、`main` の前に置きます。`LazySeg<その型> seg(初期配列);` で構築します。

| やりたいこと | 型 | 更新と取得 |
| --- | --- | --- |
| 区間代入・区間和 | `SumSet` | `seg.apply(l, r, v)` で全要素を `v` に代入。0も代入できる |
| 区間加算・区間和 | `SumAdd` | `seg.apply(l, r, d)` で各要素に `d` を加算。`seg.query(l, r)` で区間和 |
| 区間加算・区間最小値 | `MinAdd` | 同じ加算で `seg.query(l, r)` が最小値。最大値にする差し替えも掲載 |
| 0/1の区間反転・1の個数 | `FlipCount` | `seg.apply(l, r, true)` で反転。`seg.query(l, r)` で1の個数 |
| 区間アフィン変換・区間和 | `AffineSum` | `{a,b}` で各要素を `a*x+b` に更新（法998244353）。加算は `{1,b}`、乗算は `{a,0}`、代入は `{0,b}` |
| 0/1の区間反転・区間内の転倒数 | `FlipInv` | `seg.apply(l, r, true)` で反転。`seg.query(l, r).inv` で「左が1・右が0」の組数 |

### KACTLの通常Segment Treeで区間境界を探す

[KACTLのSegmentTree.h](https://github.com/kth-competitive-programming/kactl/blob/fb67e471a878eb06ad9ed036c38c76b6c913847c/content/data-structures/SegmentTree.h) のTree内に、次の汎用探索を追加して使えます。KACTL原本の著者はLucian Bicsi、ライセンスはCC0です。

- `max_right(l, g)`：`g(query(l, r))` がtrueになる最大のr。全区間でtrueならn
- `min_left(r, g)`：`g(query(l, r))` がtrueになる最小のl。全区間でtrueなら0

必要な関数を解答へコピーします。`g(unit) == true` が必要で、区間を広げるにつれて判定がtrueからfalseへ変わる条件を使います。
どちらも `query` を判定に使う通常の二分探索なのでO(log² N)です。任意のnで使え、2のべき乗への丸めは不要です。

```cpp
// Source: https://github.com/matsumoto2004/icpc2026
// KACTLのTree内に追加する。
template<class G>
int max_right(int l, G g) {
    assert(0 <= l && l <= n && g(unit));
    int a = l, b = n;
    while (a < b) {
        int m = a + (b - a + 1) / 2;
        if (g(query(l, m))) a = m;
        else b = m - 1;
    }
    return a;
}

template<class G>
int min_left(int r, G g) {
    assert(0 <= r && r <= n && g(unit));
    int a = 0, b = r;
    while (a < b) {
        int m = a + (b - a) / 2;
        if (g(query(m, r))) b = m;
        else a = m + 1;
    }
    return a;
}
```

```cpp
/*
// 元の最大値用Tree：l以降で初めて値がx以上になる添字。なければn。
int p = seg.max_right(l, [&](int v) { return v < x; });
*/
```

区間和用に `unit = 0`、`f(a, b) = a + b` とした場合、非負の空き数を用いて次のようにk番目（1始まり）の空きを探せます。

```cpp
/*
int p = seg.max_right(0, [&](int v) { return v < k; });
seg.update(p, 0); // k <= 空き総数の場合。見つからなければpはn。
*/
```

ICPCでもO(log² N)の方法を使えます。探索Q回なら全体はO(Q log² N)なので、入力上限・制限時間・1回のqueryのコストを見て選びます。
区間和では、以下の `kth` で木を直接降りると O(log N) で探せます。

区間和専用の `kth(k)` は次のとおりです。解答へコピーするときは `unit = 0`、`f(a, b) = a + b` に変更し、`kth` をTree内に追加します。
この `kth` は根から左右へ降りるため、Treeの容量を実際の要素数以上の2のべき乗にします。通常の `query` 自体には、この容量の制約はありません。

```cpp
// Source: https://github.com/matsumoto2004/icpc2026
// KACTLのTree内。unitとfを次の2つに置き換え、kthを追加する。
static constexpr T unit = 0;
T f(T a, T b) { return a + b; }

int kth(T k) {
    assert(1 <= k && k <= s[1]);
    int p = 1;
    while (p < n) {
        if (k <= s[p * 2]) p *= 2;
        else k -= s[p * 2], p = p * 2 + 1;
    }
    return p - n;
}

/*
// main内。余った葉はunit=0のままにする。
int m = 1;
while (m < N) m *= 2;
Tree seg(m);
for (int i = 0; i < N; ++i) seg.update(i, 1);
int p = seg.kth(k); // kは1始まり
seg.update(p, 0);
*/
```

空き位置を1、使用済みを0として初期化し、左からk番目（1始まり）を `seg.kth(k)` で探します。使った位置は `seg.update(p, 0)` で消します。
遅延更新を持たないので `push` は不要です。探索はO(log N)です。

### KACTLのHLDとの組み合わせ

KACTL本体はそのまま保持し、解答へコピーしたHLDの `Node` としてこの汎用版を使えます。
KACTLの `LazySegmentTree.h` を含める代わりに、次のヘッダ・ポリシー・`Node`をHLDの定義より前に置きます。
既存テンプレートの型定義・マクロの後に配置してください。

```cpp
#include "library/data_structure/lazy_seg.hpp"

struct MinAdd {
    using S = int;
    using F = int;
    static S op(S a, S b) { return min(a, b); }
    static S e() { return numeric_limits<S>::max() / 4; }
    static S map(F f, S x, int) { return x == e() ? x : x + f; }
    static F comp(F f, F g) { return f + g; }
};

struct Node : LazySeg<MinAdd> {
    using LazySeg<MinAdd>::LazySeg;
    Node(int lo, int hi) : LazySeg<MinAdd>(vi(hi - lo, MinAdd::e())) { assert(lo == 0); }
    void add(int l, int r, int x) { apply(l, r, x); }
};

// この後にKACTLの template<bool VALS_EDGES> struct HLD { ... }; をコピーする。
// KACTL側の LazySegmentTree.h は含めない。
```

`Node(0, N)` と `tree->add(l, r, value)` が使えるため、コピーしたHLD本体はそのままで接続できます。
初期値はHLDの並び順に並べた配列から構築するとO(N)です。次はmain内の使用例です。

```cpp
/*
// graphは構築済みの無向木の隣接リスト。根は0。
HLD<false> hld(graph);
vector<int> a(graph.size());
for (int v = 0; v < (int)graph.size(); ++v)
    a[hld.pos[v]] = hld.siz[v]; // 例：部分木ごとの余裕
*hld.tree = Node(a);

// 根〜vの余裕の最小値
int mn = MinAdd::e();
hld.process(0, v, [&](int l, int r) {
    mn = min(mn, hld.tree->query(l, r));
});

// 根〜vの余裕を1減らす。HLD内のaddが汎用版のapplyに対応する。
if (mn > 0) hld.modifyPath(0, v, -1);

// 部分木全体の最小値
int mn_sub = hld.querySubtree(v);
*/
```

`querySubtree(v)` はvを根とする部分木の集約、`modifySubtree(v, x)` はその部分木への更新です。
`MinAdd` ではそれぞれ「部分木内の最小値」と「部分木全体への加算」になります。
KACTLのHLDには前者だけ定義されています。後者も使う場合は、解答へコピーしたHLDに次のように書けます。

```cpp
int querySubtree(int v) {
    return tree->query(pos[v] + VALS_EDGES, pos[v] + siz[v]);
}
void modifySubtree(int v, int x) {
    tree->add(pos[v] + VALS_EDGES, pos[v] + siz[v], x);
}
```

HLDのDFS順では、部分木が `[pos[v], pos[v] + siz[v])` の連続区間になります。
`VALS_EDGES` はHLDのboolテンプレート引数で、`false`（0）は頂点に、`true`（1）は辺に値を持つ指定です。
辺の値は子側の `pos` に置きます。`HLD<false>` はv自身を含み、`HLD<true>` はvと親を結ぶ辺を除外して、部分木内の辺を対象にします。
どちらの操作もO(log N)です。根からvまでのパスを更新する場合は `modifyPath(0, v, x)` を使います。

この接続例はKACTLのHLDに合わせて値型をintにしています。汎用セグ木単体ではlong longや独自structも使用できますが、HLDに接続する場合はHLD内の固定された型も合わせる必要があります。
KACTLの `queryPath` は最大値取得に固定されています。min・sumなど別の集約を使う場合は、上のように `process` と汎用版の `query` で集約します。
HLDのパス区間は通過順には並ばないため、min・max・sumなど可換な集約に使用します。
また、KACTLのHLDのDFSは再帰なので、非常に深い木ではスタック容量に注意してください。

## Graph

- [全方位木DP](graph/rerooting.hpp)
- [木のEuler Tour](graph/euler_tour.hpp)
- [重心分解](graph/centroid_decomp.hpp) — 重心木の親と各重心祖先までの距離
- [頂点彩色](graph/vertex_coloring.hpp) — `vertexColoring(N, eds)` はKACTLの `edgeColoring` と同じ引数を取り、頂点順の色を返す。2彩色は `twoColor`、小さいグラフの最小彩色は `minColor`。
- [拡張 Link-Cut Tree](graph/link_cut_tree.hpp) — 辺の追加・削除、連結判定、頂点値の代入、パス和・最大・加算・k番目、根を指定した部分木和。各操作は償却 O(log N)。

## Math

- [Mod（最小構成）](math/modint.hpp)
- [Mod（機能追加版、複合代入・比較・入出力付き）](math/modint_manyfunc.hpp)
- [二項係数](math/combination.hpp)
- [約数・倍数ゼータ／メビウス変換](math/divisor_transform.hpp) — 正整数上の集計と逆変換
- [約数・倍数変換の素直な実装](math/divisor_transform_simple.hpp) — 4つのループを個別に定義。各変換 O(N log N)、追加メモリ O(1)
- [形式的冪級数（FPS）](math/fps.hpp)：mod 998244353、`vector<Mod>` を継承した `fps` 型

最小版と機能追加版はどちらも `struct Mod` です。普段は最小版、`cin >> x` や `x += y` も使う問題では機能追加版を書きます。続けて `Combination` や `fps` を書けば、そのまま同じ `Mod` を使えます。

```cpp
#include "library/math/modint.hpp" // 機能追加版を選ぶときは modint_manyfunc.hpp に差し替える
#include "library/math/combination.hpp"

// main 内
Combination cb(5);
Mod x = cb.C(5, 2); // 10
```

### FPS

法を `998244353` にした `Mod` の後に `#include "library/math/fps.hpp"` を置きます。

係数は低次から並べます。`inv` / `div` の分母の定数項は非ゼロ、`pow` の指数は非負である必要があります。`f.pow(0, n)` は零級数でも1を返します。
`prefix` / `inv` / `div` / `log` / `exp` / `pow` はちょうど指定項数を返します。
積とNewton法を使う演算は O(n log n)、微分・積分は O(n) です。
modは998244353専用です。中間の積を含めてNTT長が2^23以下である必要があります。
`fps f(n)` と `f.resize(n)` は0埋めに対応しています。添字アクセスや反復などは `vector<Mod>` と同じで、演算結果も `fps` です。`Mod` の定義より後にincludeしてください。

## String

- [Suffix Array / LCP](string/suffix_array.hpp) — 空接尾辞を含む
- [Suffix Array / LCP の比較ソート版](string/suffix_array_simple.hpp) — 2つの順位の組をソートする。SA 構築 O(N log² N)、LCP 構築 O(N)
- [Trie](string/trie.hpp)：文字列の挿入・完全一致・接頭辞の探索
- [Suffix Automaton](string/suffix_automaton.hpp)：部分文字列の存在判定・異なる部分文字列数・出現回数

### Trie

KACTLの `AhoCorasick.h` からTrie部分を抜き出した実装です。
遷移は配列で持ち、既定では小文字 `a`〜`z` に対応します。別の連続した文字集合を使う場合は、コード内の `alpha`（文字種数）と `first`（先頭文字）を変更してください。

`find(s)` はsを根からたどったノード番号を返し、遷移がなければ `-1` です。根は0、ノード配列は `N`、各ノードの `next[c - first]` は次のノード番号（なければ `-1`）、`cnt` はそのノードで終わる単語の登録回数です。
空文字列も登録でき、`find("")` は常に0、`count("")` は空文字列の登録回数を返します。
文字種数Σ・文字列長L・ノード数Vに対して、挿入は償却O(ΣL)、探索・完全一致・登録回数の取得はO(L)、メモリはO(ΣV)です。既定のΣ=26を定数とすれば挿入も償却O(L)です。

### Suffix Automaton

`find(p)` は対応する状態番号を返し、存在しなければ `-1` です。状態は `sam.st`、初期状態は0、最後の接頭辞の状態は `sam.last` です。
各状態の `len` はその状態が表す部分文字列の最大長、`link` はsuffix link、`next` は文字から次の状態への遷移です。`st[v].cnt` は伝播前の値なので、出現回数には `occurrences()` の返り値を使います。

遷移は `map<char, int>` で持ち、小文字・大文字・数字などを混在させられます。文字列はバイト列として扱います。
長さN・文字種数Σに対して、構築O(N log(Σ+1))、存在判定・`find(p)` はO(|p| log(Σ+1))、`distinct_substrings()`・`occurrences()` は各O(N)、メモリO(N)です。
出現回数を何度も調べるときは、`occurrences()` を1回呼び、その返り値を使い回してください。空文字列は存在し、出現回数はN+1です。

## Misc

- [入出力の早見表](misc/io.md)：`ws`・`ignore`・`getline`・文字列の分解・出力書式
- [デバッグ出力](misc/debug.hpp)
- [乱数](misc/random.hpp)：整数・実数の生成、64bitの重み、シャッフル
- [2進文字列](misc/to_binary_string.hpp)

### 乱数

`random.hpp` は共通の `mt19937_64 rng` と、整数・実数を生成する短い関数です。

`rnd(n)` は `[0, n)`、`rnd(l, r)` は `[l, r]` です。整数の範囲指定には `uniform_int_distribution` を使います。
実行ごとに現在時刻をseedにします。デバッグで再現したい場合は、乱数を使う前に `rng.seed(123);` と書きます。

### priority_queueに比較関数を渡す

比較関数の型を3番目のテンプレート引数に、関数オブジェクトをコンストラクタに渡します。
次は `{コスト, 頂点番号}` をコストの小さい順、同じコストなら頂点番号の小さい順に取り出す例です。

```cpp
/*
using P = pair<ll, int>;
auto comp = [](const P& a, const P& b) {
    if (a.first != b.first) return a.first > b.first;
    return a.second > b.second;
};
priority_queue<P, vector<P>, decltype(comp)> pq(comp);
*/
```

`decltype(comp)` が比較関数の型、最後の `(comp)` が実際に渡す比較関数です。
`comp(a, b)` がtrueなら、aはbより優先度が低いと判断されます。小さい値を先に取り出す場合は `>`、大きい値を先に取り出す場合は `<` を返します。
通常のpairの辞書順なら、上の例は `priority_queue<P, vector<P>, greater<P>> pq;` と同じ動作です。

比較用のstructを定義して渡す書き方もできます。

```cpp
/*
struct Comp {
    bool operator()(const P& a, const P& b) const {
        return a.first > b.first;
    }
};
priority_queue<P, vector<P>, Comp> pq;
*/
```

このstructの例はコストだけを比較します。同じコストの要素の取り出し順は指定していません。

二項係数にはModなどの剰余演算の型も必要です。コピペ時は型の実装も取り込み、ローカルヘッダへの `#include` を外します。
