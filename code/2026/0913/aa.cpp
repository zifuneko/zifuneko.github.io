#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MOD = 1e9 + 7;
int p[(int)1e6 + 5];
int dfs(int n, int k) {
    if(n == 0) return 0;
    if(k & 1) return (p[n - 1] + dfs(n - 1, k >> 1)) % MOD;
    else return dfs(n - 1, k >> 1);
} signed main() {
    freopen("tree.in", "r", stdin);
    freopen("tree.out", "w", stdout);
    int n, k; cin >> n >> k;
    p[0] = 1; for(int i = 1; i <= (int)1e6; i++) p[i] = p[i - 1] * 2 % MOD;
    cout << dfs(n, k - 1) + 1;
    return 0;
}