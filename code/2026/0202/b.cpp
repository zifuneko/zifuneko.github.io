
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 3005;
const int MOD = 1000000007;
int n, m, w[N], b[N], siz[N];
pair<int,int> dp[N][N], tmp[N];
vector<int> edge[N];

void dfs(int u,int pre)
{
    siz[u] = 1;
    dp[u][1] = {0, b[u]};
    for(auto v : edge[u])
        if(v != pre)
        {
            dfs(v, u);
            for(int i = 1; i <= siz[u] + siz[v]; ++i) tmp[i] = {0, -1e18};
            for(int i = siz[u]; i >= 1; --i)
                for(int j = siz[v]; j >= 1; --j)
                {
                    pair<int, int> now = { dp[u][i].first + dp[v][j].first + (dp[v][j].second > 0), dp[u][i].second };
                    tmp[i + j] = max(tmp[i + j], now);
                    now = { dp[u][i].first + dp[v][j].first, dp[u][i].second + dp[v][j].second };
                    tmp[i + j - 1] = max(tmp[i + j - 1], now);
                }
            for(int i = 1; i <= siz[u] + siz[v]; ++i) dp[u][i] = tmp[i];
            siz[u] += siz[v];
        }
}

void solve()
{
	cin >> n >> m;
	for(int i=1; i<=n; i++) cin >> b[i];
	for(int i=1; i<=n; i++) cin >> w[i], b[i] = w[i] - b[i];
	for(int i=1; i<n; i++)
	{
		int x, y; cin >> x >> y;
		edge[x].push_back(y);
		edge[y].push_back(x);
	}
	dfs(1, 0);
	cout << dp[1][m].first + (dp[1][m].second > 0) << endl;

	memset(dp, 0, sizeof(dp));
	memset(siz, 0, sizeof(siz));
	for(int i=0; i<=n; i++) edge[i].clear();
}

signed main()
{
	int T; cin >> T;
	while(T--) solve();

	return 0;
}