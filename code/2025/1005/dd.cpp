#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e6+5;
struct Edge{int v, w;};
int n, d, dp[MAX], b, bp[MAX];;
vector<Edge> e[MAX];

void dfs(int u, int fa)
{
    for(auto t : e[u])
    {
        if(t.v == fa) continue;
        dfs(t.v, u);
        d = max(d, dp[u] + dp[t.v] + 1);
        dp[u] = max(dp[u], dp[t.v] + 1);
        b = max(b, bp[u] + bp[t.v] + t.w);
        bp[u] = max(bp[u], bp[t.v] + t.w);
    }
}

int main()
{
    cin >> n;
    for(int i=1; i<n; i++)
    {
        int u, v, w; cin >> u >> v >> w;
        e[u].push_back({v, w});
        e[v].push_back({u, w});
    }
    dfs(1, 0);
    cout << b << endl << d-1;
    
    return 0;
}