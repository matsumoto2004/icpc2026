// Source: https://github.com/matsumoto2004/icpc2026
/**
 * Trie adapted from the Trie portion of KACTL's AhoCorasick.
 * Original author: Simon Lindholm. License: CC0.
 * Original source: marian's (TC) code.
 * Source: https://github.com/kth-competitive-programming/kactl/blob/fb67e471a878eb06ad9ed036c38c76b6c913847c/content/strings/AhoCorasick.h
 * Alphabet: 'a'..'z'; change alpha/first for another contiguous alphabet.
 * Node 0 is the root; missing transitions are -1; cnt counts word endings.
 * insert(s) returns the terminal node. find(s) returns the prefix node or -1.
 * count/contains test complete words. Duplicates and empty strings are allowed.
 * Time: insert O(alpha * |s|) amortized; find/count/contains O(|s|).
 * Memory: O(alpha * V), where V is the number of nodes.
 */
#pragma once

#include <algorithm>
#include <cassert>
#include <string>
#include <vector>

struct Trie {
	enum { alpha = 26, first = 'a' }; // change this!
	struct Node {
		int next[alpha], cnt = 0;
		Node() { fill(next, next + alpha, -1); }
	};
	vector<Node> N;

	Trie() : N(1) {}

	int insert(const string& s) {
		int n = 0;
		for (unsigned char c : s) {
			int i = c - first;
			assert(0 <= i && i < alpha);
			int m = N[n].next[i];
			if (m == -1) {
				m = (int)N.size();
				N[n].next[i] = m;
				N.emplace_back();
			}
			n = m;
		}
		++N[n].cnt;
		return n;
	}

	int find(const string& s) const {
		int n = 0;
		for (unsigned char c : s) {
			int i = c - first;
			assert(0 <= i && i < alpha);
			n = N[n].next[i];
			if (n == -1) return -1;
		}
		return n;
	}

	int count(const string& s) const {
		int n = find(s);
		return n == -1 ? 0 : N[n].cnt;
	}

	bool contains(const string& s) const { return count(s) != 0; }
};

/* 用例（main 内）
Trie trie;
int v = trie.insert("apple"); // 終端ノードの番号を返す
trie.insert("apple");        // 重複も登録できる
trie.insert("app");
cout << trie.contains("apple") << '\n'; // 1（完全一致）
cout << trie.count("apple") << '\n';    // 2（登録回数）
cout << trie.contains("ap") << '\n';    // 0（単語としては未登録）
cout << (trie.find("ap") != -1) << '\n'; // 1（接頭辞として存在）
cout << trie.N[v].cnt << '\n';           // 2（終端の登録回数）
*/
