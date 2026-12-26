
#include<bits/stdc++.h>
using namespace std;

// dpl[i] 表示以 i 为结尾的最长回文串长度
// dpr[i] 表示以 i 为开头的最长回文串长度
const int M = 1e5 + 5;
int d[M << 1], dpl[M << 1], dpr[M << 1];
void manacher(string f, int *d) {
    string s = "(#";
    for(auto t : f) s += t, s += '#';
    s += ')';
    for(int i = 1, l = -1, r = 0; i < s.size() - 1; i++) {
        int len = i > r ? 1 : min(d[l + r - i], r - i + 1);
        while(s[i - len] == s[i + len]) len++;
        d[i] = --len;
        if(i + len > r) r = i + len, l = i - len;
        dpl[i - len] = max(dpl[i - len], d[i]);
        dpr[i + len] = max(dpr[i + len], d[i]); 
    }
}

int main() {
    string s; cin >> s;
    manacher(s, d);
    int n = s.size() * 2 + 3;
    for(int i = 3; i < n - 1; i += 2) dpl[i] = max(dpl[i], dpl[i - 2] - 2);
    for(int i = n - 2; i >= 3; i -= 2) dpr[i] = max(dpr[i], dpr[i + 2] - 2);
    int ans = 0;
    for(int i = 1; i < n; i += 2)
        if(dpl[i] && dpr[i]) ans = max(ans, dpl[i] + dpr[i]);
    cout << ans << endl;
    return 0;
}