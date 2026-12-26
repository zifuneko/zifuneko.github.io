#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MOD = 10007;

int qpow(int a, int p) { 
    int res = 1;
    for(; p; p >>= 1, (a *= a) %= MOD) 
        if(p & 1) (res *= a) %= MOD;
    return res;
}
int inv(int a) { return qpow(a, MOD - 2); }
signed main() {
    int a, b, k, n, m;
    cin >> a >> b >> k >> n >> m;
    int ans = 1, res = 1;
    // for(int i = 1; i <= n; i++) ans = ans * a % MOD;
    // for(int i = 1; i <= m; i++) ans = ans * b % MOD;
    (ans *= qpow(a, n)) %= MOD;
    (ans *= qpow(b, m)) %= MOD;
    for(int i = 1; i <= k; i++) res = res * i % MOD;
    (ans *= res) %= MOD; res = 1;cout << res << ' ';
    for(int i = 1; i <= n; i++) res = res * i % MOD;
    (ans *= inv(res)) %= MOD; res = 1;cout << res << ' ';
    for(int i = 1; i <= k - n; i++) res = res * i % MOD;
    (ans *= inv(res)) %= MOD;
    cout << res << ' ';
    return 0;
}