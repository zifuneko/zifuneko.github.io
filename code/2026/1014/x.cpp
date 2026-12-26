#include<bits/stdc++.h>
using namespace std;
#define int long long 

const int N = 1e3 + 5;
const int MOD = 19650827;
// f[i][j][0/1] 表示区间 [i, j] 把 i 放在左边0 或把 j 放在右边1 的最大方案数
int n, a[N], f[N][N][2];
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n;
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i <= n; i++) f[i][i][0] = 1;
    for(int len = 2; len <= n; len++)
        for(int i = 1, j = i + len - 1; j <= n; i++, j++) {
            if(a[i] < a[i + 1]) (f[i][j][0] += f[i + 1][j][0]) %= MOD;
            if(a[i] < a[j]) (f[i][j][0] += f[i + 1][j][1]) %= MOD;
            if(a[j] > a[j - 1]) (f[i][j][1] += f[i][j - 1][1]) %= MOD;
            if(a[j] > a[i]) (f[i][j][1] += f[i][j - 1][0]) %= MOD;
        }
    cout << (f[1][n][0] + f[1][n][1]) % MOD;
    return 0;
}