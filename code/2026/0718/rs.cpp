#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e6 + 10;
int n, m, dfn[N], low[N], tar_index, tar_stack[N], top, tot, wgh[N], cnt;
vector<int> tar_edge[N], rs_edge[N];
void dfs(int u, int pre);
void build(int x, int y) { rs_edge[x].push_back(y), rs_edge[y].push_back(x); }
void rs_tarjan(int u, int pre) {
    dfn[u] = low[u] = ++tar_index;
    tar_stack[++top] = u;
    ++tot;
    for(int v : tar_edge[u]) {
        if(v == pre) continue;
        if(dfn[v] == 0) {
            rs_tarjan(v, u);
            low[u] = min(low[u], low[v]);
            if(low[v] >= dfn[u]) {
                wgh[++cnt] = 0;
                do { build(tar_stack[top], cnt), wgh[cnt]++; } while(tar_stack[top--] != v);
                build(u, cnt); wgh[cnt]++;
            }
        } else low[u] = min(low[u], dfn[v]);
    }
}

void get_rs() {
    cnt = n;
    memset(wgh, -1, sizeof wgh);
    for(int i = 1; i <= n; i++) 
        if(!dfn[i]) {
            tot = 0, top = 0;
            rs_tarjan(i, 0);
            dfs(i, 0);
        }
}

int siz[N], ans = 0;
void dfs(int u, int pre) {
    siz[u] = (u <= n);
    for(auto v : rs_edge[u]) 
    if(v != pre) {
        dfs(v, u);
        ans += 2 * siz[u] * siz[v] * wgh[u];
        siz[u] += siz[v];
    } ans += 2 * siz[u] * (tot - siz[u]) * wgh[u];
}

signed main()
{
    cin.tie(nullptr)->sync_with_stdio(false);
    cin >> n >> m;
    for (int u = 1; u <= N; ++u) wgh[u] = -1;
    for(int i = 1; i <= m; ++i) {
        int x, y; cin >> x >> y;
        tar_edge[x].push_back(y);
        tar_edge[y].push_back(x);
    }
    get_rs();
    cout << ans << '\n';
    return 0;
}