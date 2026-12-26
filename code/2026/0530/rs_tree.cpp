#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e6 + 10;
int n, m, x, y, dfn[N], low[N], tar_index, tar_stack[N], wgh[N], top, cnt, num;
vector<int> tar_edge[N], rs_edge[N];
void rs_add(int x, int y) { rs_edge[x].push_back(y); rs_edge[y].push_back(x); }
void rs_tarjan(int u, int pre) {
    // 1 - n: 圆点；n + 1 - cnt: 方点
    low[u] = dfn[u] = ++tar_index;
    tar_stack[++top] = u;
    ++num; // 统计当前连通块的圆点数量
    for(auto v : tar_edge[u]) 
        if(v == pre) continue;
        else if(dfn[v] == 0) {
            rs_tarjan(v, u);
            low[u] = min(low[u], low[v]);
            if(low[v] >= dfn[u]) { // 方点
                wgh[++cnt] = 0; // 方点权重初始为 0，后续根据方点连接的圆点数量更新
                do { rs_add(tar_stack[top], cnt); ++wgh[cnt]; } while(tar_stack[top--] != v);
                rs_add(u, cnt); ++wgh[cnt];
            }
        } else low[u] = min(low[u], dfn[v]);
}

// 只需要记录每个子树的圆点数量 siz[u]，以及每个方点的权重 wgh[u]（即连接的圆点数量），就可以在 dfs 中计算答案了
int siz[N], ans = 0;
void dfs(int u, int pre) {
    siz[u] = (u <= n); // 圆点权重为 1，方点权重为 0
    for(auto v : rs_edge[u]) 
        if(v != pre) {
            dfs(v, u);
            // u 是割点，已经遍历过的 u 的子树 siz[u] 和正在遍历的 v 的子树 siz[v] 以及 u 的权重 wgh[u] 贡献答案
            // 乘 2 是因为每条边会被计算两次（u->v 和 v->u），所以乘以 2 来统计
            ans += 2 * siz[u] * siz[v] * wgh[u]; 
            // 更新 u 的子树大小，继续往上回溯计算答案
            siz[u] += siz[v];
    }
    // 考虑 u 非根的情况，u 的子树 siz[u] 和剩余圆点 num - siz[u] 以及 u 的权重 wgh[u] 贡献答案
    ans += 2 * siz[u] * (num - siz[u]) * wgh[u];
}

void get_rs() {
    cnt = n;
    for(int u = 1; u <= N; ++u) wgh[u] = -1;
    for(int i = 1; i <= n; ++i) 
        if(!dfn[i]) {
            num = 0, top = 0;
            rs_tarjan(i, 0);
            dfs(i, 0);
        }
}

signed main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    cin >> n >> m;
    for(int i = 1; i <= m; ++i) {
        cin >> x >> y;
        tar_edge[x].push_back(y);
        tar_edge[y].push_back(x);
    }
    get_rs();
    cout << ans << '\n';
    return 0;
}
