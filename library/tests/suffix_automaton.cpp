#include <cassert>
#include <iostream>
#include <map>
#include <string>
#include <vector>

#include "../string/suffix_automaton.hpp"

using namespace std;

void check(const SuffixAutomaton& sam, const string& s) {
	map<string, long long> expected;
	expected[""] = (long long)s.size() + 1;
	for (int i = 0; i < (int)s.size(); ++i)
		for (int n = 1; i + n <= (int)s.size(); ++n)
			++expected[s.substr(i, n)];
	assert(sam.distinct_substrings() == (long long)expected.size() - 1);
	auto cnt = sam.occurrences();
	assert(cnt == sam.occurrences()); // repeated queries must not accumulate
	for (const auto& [p, count] : expected) {
		int v = sam.find(p);
		assert(v != -1 && sam.contains(p) && cnt[v] == count);
	}
	for (int n = 0; n <= 5; ++n) {
		for (int mask = 0; mask < (1 << n); ++mask) {
			string p(n, 'a');
			for (int i = 0; i < n; ++i) p[i] += (mask >> i) & 1;
			assert(sam.contains(p) == (expected.count(p) != 0));
		}
	}
	assert(!sam.contains(s + '!'));
	assert(sam.st[0].link == -1 && sam.st[sam.last].len == (int)s.size());
	assert(sam.st.size() <= 2 * s.size() + 1);
	long long total = 0;
	for (int v = 1; v < (int)sam.st.size(); ++v) {
		int p = sam.st[v].link;
		assert(0 <= p && p < (int)sam.st.size());
		assert(sam.st[p].len < sam.st[v].len);
		total += cnt[v] * (sam.st[v].len - sam.st[p].len);
	}
	assert(total == (long long)s.size() * (s.size() + 1) / 2);
}

int main() {
	for (int n = 0; n <= 9; ++n) {
		for (int mask = 0; mask < (1 << n); ++mask) {
			string s(n, 'a');
			for (int i = 0; i < n; ++i) s[i] += (mask >> i) & 1;
			check(SuffixAutomaton(s), s);
			SuffixAutomaton sam;
			string prefix;
			for (char c : s) {
				prefix += c;
				int v = sam.extend(c);
				assert(v == sam.last && sam.st[v].len == (int)prefix.size());
				check(sam, prefix);
			}
		}
	}
	for (const string& s : vector<string>{"abcbc", "banana", "mississippi", "aA0_aA0",
			string("a\0b\0a", 5), string{char(0), char(128), char(255), char(128)}})
		check(SuffixAutomaton(s), s);

	SuffixAutomaton sam(string(100000, 'a'));
	assert(sam.distinct_substrings() == 100000);
	auto cnt = sam.occurrences();
	assert(cnt[sam.find("a")] == 100000);
	assert(cnt[sam.find(string(50000, 'a'))] == 50001);
	sam.extend('b');
	assert(sam.contains("aaaab"));
	assert(!sam.contains("ba"));
	cnt = sam.occurrences();
	assert(cnt[sam.find("a")] == 100000 && cnt[sam.find("b")] == 1);
	cout << "suffix automaton checks passed\n";
}
