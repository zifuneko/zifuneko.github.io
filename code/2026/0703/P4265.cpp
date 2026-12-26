
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 305;
const int INF = 1e9;
// dp[i][j] 表示第 j 双靴子可以走到 i 地砖是否可行
int f[N], s[N], d[N], dp[N][N];
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int n, b; cin >> n >> b;
    for(int i = 1; i <= n; i++) cin >> f[i];
    for(int i = 1; i <= b; i++) cin >> s[i] >> d[i];
    dp[1][1] = 1;
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= b; j++)
            if(dp[i][j])
                for(int k = j; k <= b; k++)
                    if(f[i] <= s[k])
                        for(int l = i + 1; l <= min(n, i + d[k]); l++) 
                            if(f[l] <= s[k])
                                dp[l][k] = 1;
    for(int j = 1; j <= b; j++) if(dp[n][j]) cout << j - 1, exit(0);
    
    return 0;
}