#include <bits/stdc++.h>
using namespace std;
#define int long long
#define N 201
#define M 2
int n, dp[N][N][M], num[N];
int dfs(int pos, bool lim, int sum)
// pos及更高位的数码和为 sum，限制为 lim 时（自由/受限），其所有可能数对于答案的贡献。
{
    if (pos == 0)
        return sum; // 找到一种情况，此时数码和为 sum
    else if (dp[pos][sum][lim] != -1)
        return dp[pos][sum][lim];

    int ans = 0, up = (lim == true ? num[pos] : 9);
    // up 是当前位的取值上限，如果受限不能超过原本的位值，否则可以自由选取。
    for (int x = 0; x <= up; ++x)
        ans += dfs(pos - 1, (x == up) && lim, sum + x);
    return dp[pos][sum][lim] = ans;
}
int work(int x)
{
    memset(dp, -1, sizeof(dp)); // 计数性 DP，可以使用 -1 来标记。

    int len = 0;
    while (x > 0)
        num[++len] = x % 10, x /= 10;
    // 拆位 + 计算位数。

    return dfs(len, true, 0);
}
signed main()
{
    ios::sync_with_stdio(false);

    cin >> n;
    cout << work(n) << endl;

    return 0;
}