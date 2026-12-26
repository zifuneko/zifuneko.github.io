#include <iostream>
#include <map>
#define int long long
using namespace std;

const int MAXN = 20;
int n, m, u, v;
bool edge[MAXN][MAXN];
int dp[1 << MAXN][MAXN];
map<int, int> sk;

int lowbit(int x) { return x & -x; }
int work()
{
    for (int i = 1, w = 1; i <= n; ++i, w <<= 1)
        dp[w][i] = 1, sk[w] = i;

    for (int i = 0; i < (1 << n); ++i)
        for (int u = 1; u <= n; ++u)
            if (dp[i][u] > 0)
                for (int v = 1, wv = 1; v <= n; ++v, wv <<= 1)
                    if (edge[u][v] == 1 && lowbit(i) <= wv && (wv & i) == 0)
                        dp[i + wv][v] += dp[i][u];

    int ans = 0;
    for (int i = 0; i < (1 << n); ++i)
        for (int u = 1; u <= n; ++u)
            if (dp[i][u] > 0 && edge[u][sk[lowbit(i)]] == true)
                ans += dp[i][u];
    return (ans - m) / 2;
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        cin >> u >> v;
        edge[u][v] = edge[v][u] = true;
    }
    cout << work() << endl;
    return 0;
}
