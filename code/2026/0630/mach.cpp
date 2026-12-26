
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 2e6;
const int MOD = 19930726;

int d[N + 5], num[N + 5], c[N + 5];
void m(string f, int *d, int n)
{
    string s = "(#";
    for(auto c : f) s += c, s += '#';
    s += ')';
    for(int i = 1, l = -1, r = 0; i < s.size() - 1; i++) {
        int len = (i > r) ? 1 : min(d[l + r - i], r - i + 1);
        while(s[i - len] == s[i + len]) ++len;
        d[i] = --len;
        if(i + len > r) r = i + len, l = i - len;
        if(i % 2 == 0) c[1]++, c[d[i] + 2]--;
    }
    int cnt = 0;
    for(int i = 1; i <= n; i += 2)
        cnt += c[i], num[i] = cnt;
}

int qpow(int a, int p) {
    int res = 1;
    for(; p; p >>= 1, a = (a * a) % MOD) 
        if(p & 1) res = (res * a) % MOD;
    return res;
}

signed main() {
    cin.tie(0)->ios::sync_with_stdio(0);
    int n, K;
    cin >> n >> K;
    string s; cin >> s; m(s, d, n);

    int ans = 1;
    for(int i = n; i >= 1 && K; i--) {
        if(!num[i]) continue;
        ans = (ans * qpow(i, min(K, num[i]))) % MOD;
        K -= min(K, num[i]);
    }
    if(K) cout << -1;
    else cout << ans;
    return 0;
}