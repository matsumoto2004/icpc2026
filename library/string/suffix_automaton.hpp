// Source: https://github.com/matsumoto2004/icpc2026
/**
 * Suffix automaton with map<char, int> transitions (strings are byte sequences).
 * State 0 is the root; link is the suffix link; len is the maximum length.
 * cnt stores prefix endpoints: 1 for new states, 0 for clones and the root.
 * Build: O(N log(Sigma + 1)) time, O(N) memory.
 * find/contains: O(|pattern| log(Sigma + 1)).
 * distinct_substrings/occurrences: O(N). Counts use long long.
 * occurrences() returns a snapshot; recompute it after extend().
 * The empty string is present and has N + 1 occurrences.
 */
#pragma once

#include <map>
#include <string>
#include <vector>

struct SuffixAutomaton {
	struct State {
		int len = 0, link = -1, cnt = 0;
		std::map<char, int> next;
	};
	std::vector<State> st;
	int last = 0;

	explicit SuffixAutomaton(const std::string& s = "") : st(1) {
		st.reserve(2 * s.size() + 1);
		for (char c : s) extend(c);
	}

	int extend(char c) {
		int cur = (int)st.size(), p = last;
		st.push_back({});
		st[cur].len = st[last].len + 1;
		st[cur].cnt = 1;
		while (p != -1 && !st[p].next.count(c)) {
			st[p].next[c] = cur;
			p = st[p].link;
		}
		if (p == -1) st[cur].link = 0;
		else {
			int q = st[p].next[c];
			if (st[p].len + 1 == st[q].len) st[cur].link = q;
			else {
				int clone = (int)st.size();
				st.push_back(st[q]);
				st[clone].len = st[p].len + 1;
				st[clone].cnt = 0;
				while (p != -1) {
					auto it = st[p].next.find(c);
					if (it == st[p].next.end() || it->second != q) break;
					it->second = clone;
					p = st[p].link;
				}
				st[q].link = st[cur].link = clone;
			}
		}
		return last = cur;
	}

	// State reached by pattern, or -1 if pattern is not a substring.
	int find(const std::string& pattern) const {
		int v = 0;
		for (char c : pattern) {
			auto it = st[v].next.find(c);
			if (it == st[v].next.end()) return -1;
			v = it->second;
		}
		return v;
	}

	bool contains(const std::string& pattern) const { return find(pattern) != -1; }

	// Number of distinct nonempty substrings.
	long long distinct_substrings() const {
		long long res = 0;
		for (int v = 1; v < (int)st.size(); ++v)
			res += st[v].len - st[st[v].link].len;
		return res;
	}

	// res[find(pattern)] is its occurrence count, including overlaps.
	// Check find(pattern) != -1 before indexing. res[0] counts the empty string.
	std::vector<long long> occurrences() const {
		int n = st[last].len, m = (int)st.size();
		std::vector<int> bucket(n + 1), ord(m);
		std::vector<long long> res(m);
		for (const auto& s : st) ++bucket[s.len];
		for (int i = 1; i <= n; ++i) bucket[i] += bucket[i - 1];
		for (int v = 0; v < m; ++v) {
			ord[--bucket[st[v].len]] = v;
			res[v] = st[v].cnt;
		}
		for (int i = m - 1; i > 0; --i) {
			int v = ord[i];
			res[st[v].link] += res[v];
		}
		res[0] = (long long)n + 1;
		return res;
	}
};
