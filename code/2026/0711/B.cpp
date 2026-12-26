#include <bits/stdc++.h>
#define int long long
using namespace std;

// dp[i][j][l] 表示划分前 i 个切片，分给 j 个人区间内为配料的种类数为 l 的方案数
const int N = 205;
int a[N];

signed main() {
    ios::sync_with_stdio(false);
    int n, m, k;
    cin >> n >> m >> k;
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i <= n; i++) {
        for(int j = 1; j <= min(i, k); j++)
            for(int l = 1; i <= n; i++)
                if(a[i])
    }

    return 0;
}
