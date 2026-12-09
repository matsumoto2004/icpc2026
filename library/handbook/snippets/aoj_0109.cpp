#include <cassert>
#include <iostream>
#include <limits>
#include <string>
using namespace std;

string s;
int pos;

bool take(char c) {
    if (s[pos] != c) return false;
    ++pos;
    return true;
}

int expression();

// number = digit+
int number() {
    int x = 0;
    while ('0' <= s[pos] && s[pos] <= '9') {
        x = x * 10 + (s[pos] - '0');
        ++pos;
    }
    return x;
}

// factor = number | '(' expression ')' | ('+' | '-') factor
int factor() {
    if (take('+')) return factor();
    if (take('-')) return -factor();
    if (take('(')) {
        int x = expression();
        assert(s[pos] == ')');
        ++pos;
        return x;
    }
    return number();
}

// term = factor (('*' | '/') factor)*
int term() {
    int x = factor();
    while (true) {
        if (take('*')) x *= factor();
        else if (take('/')) x /= factor();
        else return x;
    }
}

// expression = term (('+' | '-') term)*
int expression() {
    int x = term();
    while (true) {
        if (take('+')) x += term();
        else if (take('-')) x -= term();
        else return x;
    }
}

int main() {
    int n;
    if (!(cin >> n)) return 0;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (n--) {
        getline(cin, s);
        pos = 0;
        int ans = expression();
        assert(s[pos] == '=');
        cout << ans << '\n';
    }
}
