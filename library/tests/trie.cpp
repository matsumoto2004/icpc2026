#include "../string/trie.hpp"

#include <iostream>
#include <map>
#include <random>
#include <set>

using namespace std;

int main() {
	Trie trie;
	map<string, int> words;
	set<string> prefixes{""};
	auto check = [&](const string& s) {
		int v = trie.find(s);
		assert((v != -1) == (prefixes.count(s) != 0));
		auto it = words.find(s);
		int cnt = it == words.end() ? 0 : it->second;
		assert(trie.count(s) == cnt && trie.contains(s) == (cnt != 0));
		if (v != -1) assert(trie.N[v].cnt == cnt);
	};
	auto insert = [&](const string& s) {
		int v = trie.insert(s);
		++words[s];
		for (int n = 0; n <= (int)s.size(); ++n) prefixes.insert(s.substr(0, n));
		assert(v == trie.find(s) && trie.N[v].cnt == words[s]);
		assert(trie.N.size() == prefixes.size());
	};
	check("");
	check("a");
	insert("apple");
	int v = trie.find("apple");
	check("ap");
	check("apples");
	insert("app");
	insert("apple");
	insert("");
	insert("");
	assert(trie.N[0].cnt == 2);

	mt19937 rng(123);
	for (int i = 0; i < 1000; ++i) {
		string s(rng() % 11, 'a');
		for (char& c : s) c = "amz"[rng() % 3];
		insert(s);
		check(s);
		check(s + 'b');
	}
	assert(trie.find("apple") == v); // node indices survive vector growth
	for (const auto& s : prefixes) check(s);
	for (const auto& [s, cnt] : words) check(s + 'z');

	Trie large;
	string s(100000, 'z');
	large.insert(s);
	large.insert(s);
	assert(large.N.size() == s.size() + 1 && large.count(s) == 2);
	s.pop_back();
	assert(large.find(s) != -1 && !large.contains(s));
	assert(large.find(s + 'a') == -1);
	cout << "trie checks passed\n";
}
