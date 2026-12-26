#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
vector<int> G[N];
int dfn[N], in[N], out[N], ans[N], cnt = 0;
int n, m, bit[N];
struct dis { int d, id; } dep[N];
void dfs(int u, int pre) {
    dfn[++cnt] = u; in[u] = cnt;
    dep[u] = {dep[pre].d + 1, u};
    for(int v : G[u])
        if(v != pre) dfs(v, u);
    out[u] = cnt;
}
void modify(int x, int k) { for(int i = x; i <= n; i += i&-i) bit[i] += k; }
int query(int x) { int res = 0; while(x) res += bit[x], x -= x&-x; return res; }
struct deepthk { int x, id; };
struct Node {
    int op, x;
    vector<deepthk> a;
    bool operator< (const Node &f) const { return f.x < x; } 
} Qry[N];
int main() {
    cin >> n >> m;
    for(int i = 1; i < n; i++) {
        int x, y; cin >> x >> y;
        G[x].push_back(y);
        G[y].push_back(x);
    }
    int idx = 0, qryi = 0;
    for(int i = 1; i <= m; i++) {
        int op, x; cin >> op >> x;
        if(op == 1) Qry[++idx].op = op, Qry[idx].x = x;  
        else Qry[idx].a.push_back({x, ++qryi});    
    }
    dfs(1, 0);
    sort(Qry + 1, Qry + idx + 1);
    sort(dep + 1, dep + n + 1, [](dis a, dis b) { return a.d > b.d; });
    int p = 0;
    for(int i = 1; i <= idx; i++) {
        while(p + 1 <= n && dep[p + 1].d >= Qry[i].x) ++p, modify(in[dep[p].id], 1);
        for(auto &[x, id] : Qry[i].a) ans[id] = query(out[x]) - query(in[x] - 1);
    }
    for(int i = 1; i <= qryi; i++) cout << ans[i] << "\n";
    return 0;
}
 