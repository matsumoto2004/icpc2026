// Source: https://github.com/matsumoto2004/icpc2026
/**
 * Dynamic forest on N vertices with initially zero vertex values.
 * Supports link, cut, connectivity, point assignment, path sum/max/add,
 * k-th vertex on a path, and rooted subtree sum. Indices are 0-based.
 * Path and subtree operations require endpoints in the same tree.
 * Time is amortized O(log N) per operation. Space is O(N).
 * Adapted from Simon Lindholm's KACTL LinkCutTree.h.
 * https://github.com/kth-competitive-programming/kactl/blob/fb67e471a878eb06ad9ed036c38c76b6c913847c/content/graph/LinkCutTree.h
 * https://github.com/ngthanhtrung23/ACM_Notebook_new/blob/master/DataStructure/LinkCutTree.h
 */
#pragma once

#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

class LinkCutTree {
	struct Node {
		Node *p = nullptr, *pp = nullptr, *c[2]{};
		bool flip = false;
		int cnt = 1;
		ll val = 0, sum = 0, mx = 0, lz = 0;
		ll vir = 0, tot = 0; // Virtual children and total including virtual children.

		void fix() {
			cnt = 1;
			sum = mx = val;
			tot = val + vir;
			for (Node* x : c) if (x) {
				x->p = this;
				cnt += x->cnt;
				sum += x->sum;
				mx = max(mx, x->mx);
				tot += x->tot;
			}
		}
		void add(ll d) {
			val += d;
			sum += d * cnt;
			mx += d;
			tot += d * cnt;
			lz += d;
		}
		void push() {
			if (flip) {
				flip = false;
				swap(c[0], c[1]);
				for (Node* x : c) if (x) x->flip ^= 1;
			}
			if (lz == 0) return;
			for (Node* x : c) if (x) x->add(lz);
			lz = 0;
		}
		int up() { return p ? p->c[1] == this : -1; }
		void rot(int i, int b) {
			int h = i ^ b;
			Node *x = c[i], *y = b == 2 ? x : x->c[h], *z = b ? y : x;
			if ((y->p = p)) p->c[up()] = y;
			c[i] = z->c[i ^ 1];
			if (b < 2) {
				x->c[h] = y->c[h ^ 1];
				y->c[h ^ 1] = x;
			}
			z->c[i ^ 1] = this;
			fix(); x->fix(); y->fix();
			if (p) p->fix();
			swap(pp, y->pp);
		}
		void splay() {
			vector<Node*> st;
			for (Node* x = this; x; x = x->p) st.push_back(x);
			for (auto it = st.rbegin(); it != st.rend(); ++it) (*it)->push();
			while (p) {
				int c1 = up(), c2 = p->up();
				if (c2 == -1) p->rot(c1, 2);
				else p->p->rot(c2, c1 != c2);
			}
		}
		Node* first() {
			Node* x = this;
			x->push();
			while (x->c[0]) {
				x = x->c[0];
				x->push();
			}
			x->splay();
			return x;
		}
	};

	vector<Node> node;

	Node* access(Node* x) {
		Node* last = nullptr;
		for (Node* y = x; y; y = y->pp) {
			y->splay();
			if (Node* r = y->c[1]) {
				y->vir += r->tot;
				r->p = nullptr;
				r->pp = y;
			}
			if (last) {
				y->vir -= last->tot;
				last->pp = nullptr;
			}
			y->c[1] = last;
			y->fix();
			last = y;
		}
		x->splay();
		return x;
	}
	void makeRoot(Node* x) {
		access(x);
		x->flip ^= 1;
	}
	Node* path(int u, int v) {
		makeRoot(&node[u]);
		return access(&node[v]);
	}

public:
	explicit LinkCutTree(int N) : node(N) {}
	LinkCutTree(const LinkCutTree&) = delete;
	LinkCutTree& operator=(const LinkCutTree&) = delete;

	bool connected(int u, int v) {
		Node* r = access(&node[u])->first();
		return r == access(&node[v])->first();
	}
	void link(int u, int v) {
		assert(!connected(u, v));
		Node *x = &node[u], *y = &node[v];
		makeRoot(x);
		access(y);
		x->pp = y;
		y->vir += x->tot;
		y->fix();
	}
	void cut(int u, int v) {
		Node *y = path(u, v), *x = &node[u];
		assert(y->c[0] == x && x->cnt == 1);
		y->c[0] = x->p = nullptr;
		y->fix();
	}
	void set(int v, ll a) {
		Node* x = access(&node[v]);
		x->val = a;
		x->fix();
	}
	ll pathSum(int u, int v) { return path(u, v)->sum; }
	ll pathMax(int u, int v) { return path(u, v)->mx; }
	void pathAdd(int u, int v, ll d) { path(u, v)->add(d); }
	ll subtreeSum(int r, int v) {
		Node* x = path(r, v);
		return x->val + x->vir;
	}
	int kth(int u, int v, int k) {
		Node* x = path(u, v);
		assert(0 <= k && k < x->cnt);
		for (;;) {
			x->push();
			int left = x->c[0] ? x->c[0]->cnt : 0;
			if (k == left) {
				x->splay();
				return int(x - node.data());
			}
			if (k < left) x = x->c[0];
			else {
				k -= left + 1;
				x = x->c[1];
			}
		}
	}
};

/* 用例（main 内。0 -- 1 -- 2 と 1 -- 3）
LinkCutTree t(4);
t.link(0, 1); t.link(1, 2); t.link(1, 3);
for (int v = 0; v < 4; ++v) t.set(v, v + 1);
ll s = t.pathSum(0, 2); // 6
ll m = t.pathMax(0, 2); // 3
int v = t.kth(2, 0, 0); // 2。2 から数えて 0 番目
t.pathAdd(0, 2, 10);
ll sub = t.subtreeSum(0, 1); // 根 0 での部分木和は 29
*/
