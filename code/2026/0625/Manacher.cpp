#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1.1e7 + 5;
int d[2 * MAX];
void Manacher(string s, int *d) {
    string w = "(#";
    for(auto c : s) w += c, w += '#';
    w += ')';

    for(int i = 1, l = 0, r = -1; i < w.size() - 1; i++) {
        int len = (i > r) ? 1 : min(d[r + l - i], r - i + 1);
        while(w[i - len] == w[i + len]) len++;
        d[i] = --len;
        if(i + len > r) l = i - len, r = i + len;
    }
    int ans = 0;
    for (int i = 1; i < w.size() - 1; i++) ans = max(ans, d[i]);
    cout << ans;
}

signed main() {
    string s; cin >> s;
    Manacher(s, d);
    return 0;
}