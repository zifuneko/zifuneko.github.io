#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 998244353;

int qpow(int a, int k) { int res = 1; for(; k; k >>= 1, a = a * a % MOD) if(k & 1) res = res * a % MOD; return res;}
int inv(int a) { return qpow(a, MOD - 2); }
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int n; cin >> n;
    vector<int> a(n + 1);
    for(int i = 0; i <= n; i++) cin >> a[i];

    vector<int> p = {1, inv(2), 0};
    int pre = p[a[0]]; // 所有交配后得到的新个体，产生 a 配子的概率和
    int sum = 0; // 所有以 i 结尾的子序列产生 aa 的概率和
    for(int i = 1, pw = 1; i <= n; i++, (pw <<= 1) %= MOD) 
        sum = (sum + pre * p[a[i]]) % MOD,
        pre = (pre + (pre + p[a[i]] * pw) % MOD * p[1]) % MOD;

    int cnt = (qpow(2, n) - 1 + MOD) % MOD;
    cout << (cnt - sum + MOD) % MOD * qpow(cnt, MOD - 2) % MOD << '\n';
    return 0;
}