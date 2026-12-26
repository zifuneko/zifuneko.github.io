
#include<bits/stdc++.h>
using namespace std;

// dp[i][j] 表示斗争前 i 座城堡使用 j 名士兵得到的最大分数。
// 设 t[i][j] 表示第 i 个城堡使用 j 个士兵可以得到最大分数
// dp[i][j] = maxs{ dp[i - 1][j - k] + t[i][k] };
const int N = 105;
int a[N][N];
int main() {
    int s, n, m;
    cin >> s >> n >> m;
    for(int i = 1; i <= s; i++)
        for(int j = 1; j <= n; j++)
            cin >> a[i][j];
    return 0;
}