
#include<bits/stdc++.h>
using namespace std;

const int MAX = 1.1e7 + 10;
int d[2 * MAX], ans;
int main() {
    string c; cin >> c;
    string s = "(#";
    for(auto t : c) s += t, s += '#'; s += ')';
    for(int i = 1, l = 0, r = -1; i < s.size() - 1; i++) {
        int len = (i > r) ? 1 : min(d[l + r - i], r - i + 1);
        while(s[i - len] == s[i + len]) ++len;
        d[i] = --len;
        if(r - i < d[i]) r = i + d[i], l = i - d[i];
        ans = max(ans, d[i]);
    }
    cout << ans;
    return 0;
}