#include<bits/stdc++.h>
using namespace std;

string tostr(__int128 x) {
    if (x == 0) return "0";
    string s;
    while (x) {
        s += '0' + (x % 10);
        x /= 10;
    }
    reverse(s.begin(), s.end());
    return s;
}

void print(__int128 x) {
    string s = tostr(x);
    if (s.size() <= 17) cout << s;
    else {
        cout << s.substr(0, 17);
        cout << string(s.size() - 17, '0');
    }
}

int main() {
    int n, m; cin >> n >> m; // C(m, n + m)
    __int128 ans = 1;
    for(int i = n + m; i >= n + 1; i--) ans *= i;
    for(int i = m; i >= 1; i--) ans /= i;
    print(ans);
    return 0;
}