
#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 2e5 + 5;
int n, m, tar_index, dfn[N], low[N], scc_color[N], scc_cnt, scc_num[N];
int tar_stack[N], top;
int in[N], out[N], val[N];
vector<int> G[N];

struct Node {int v, w; };
vector<Node> edge[N];
struct Edge { int u, v, w; double h; };
vector<Edge> node;
void dfs(int u) {
    low[u] = dfn[u] = ++tar_index;
    tar_stack[++top] = u;
    for(auto v : G[u]) {
        if(dfn[v] == 0) dfs(v), low[u] = min(low[u], low[v]);
        else if(scc_color[v] == 0) low[u] = min(low[u], dfn[v]);
    }
    if(low[u] == dfn[u]) {
        ++scc_cnt;
        while (true) {
            int x = tar_stack[top--];
            scc_color[x] = scc_cnt;
            if (x == u) break;
        }
    }
}

void tar_get() {
    for(int i = 1; i <= n; i++) if(dfn[i] == 0) dfs(i);
    for(int i = 1; i <= n; i++)  scc_num[scc_color[i]]++;
    for(auto [u, v, w, h] : node) 
        if(scc_color[u] != scc_color[v]) {
            in[scc_color[v]]++, out[scc_color[u]]++;
            edge[scc_color[u]].push_back({scc_color[v], w});
        } else {
            int ans = 0, remain = w;
            while(remain) ans += remain, remain = h * 10 * remain / 10;
            val[scc_color[u]] += ans;
        }
}   

// dp[i] 表示到达 i 时能收集到的最大磨菇数
int dp[N], vis[N];
int kahn(int s) {
    queue<int> q;
    memset(dp, -0x3f, sizeof dp);
    for(int i = 1; i <= scc_cnt; i++)
        if (in[i] == 0) q.push(i);
    dp[scc_color[s]] = val[scc_color[s]];
    while(!q.empty()) {
        int u = q.front(); q.pop();
        for(auto [v, w] : edge[u]) {
            dp[v] = max(dp[v], dp[u] + val[v] + w);
            if(--in[v] == 0) q.push(v);
        }
    }
    return *max_element(dp + 1, dp + scc_cnt + 1);
}

int dfsq(int u) {
    if(vis[u]) return dp[u];
    vis[u] = 1;
    dp[u] = val[u];
    for(auto [v, w] : edge[u]) 
        dp[u] = max(dp[u], val[u] + w + dfsq(v));
    return dp[u];
}

signed main() {
    cin >> n >> m;
    for(int i = 1; i <= m; i++) {
        int u, v, w; double h;
        cin >> u >> v >> w >> h;
        G[u].push_back(v);
        node.push_back({u, v, w, h});
    }
    int s; cin >> s;
    tar_get();
    cout << kahn(s) << endl;
    return 0;
}
