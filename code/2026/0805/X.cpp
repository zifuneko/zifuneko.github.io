#include<bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e6 + 5;
const int MOD = 1e9 + 7;
int n, d[N], p[N], f[N];
bool lefson[N];
vector<int> G[N];
int inv(int x, int y = MOD - 2) {
    int res = 1;
    for(; y > 0; x = (x * x) % MOD, y >>= 1)
        if(y & 1) res = (res * x) % MOD;
    return res;
}
void dfs(int u, int pre) {
    int sons = 0;
    for(int v : G[u]) if(v != pre) ++sons;
    for(int v : G[u]) 
        if(v != pre) {
            f[v] = u;
            d[v] = d[u] + 1;
            p[v] = p[u] * inv(sons) % MOD; 
            if(G[v].size() == 1u) lefson[u] = true;
            dfs(v, u);
        }
}
int bfs(int s) {
    int ret = 0;
    
    vector<int> nxt, now;
    now.push_back(s);
    while(!now.empty()) {
        int lef = 0; // 表示当前深度的节点中有叶子的数量
        for(int v : now) if(lefson[v]) ++lef;
        if(lef >= 2) {
            for(int v : now) if(G[v].size() != 1u) ret = (ret + p[v]) % MOD;
            for(int v : now) ret = (ret + bfs(v)) % MOD;
            break;
        }
        nxt.clear();
        for(int u : now) for(int v : G[u]) if(f[v] == u) nxt.push_back(v);
        now = nxt;
    }
    return ret;
}

signed main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    cin >> n;
    for(int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        G[x].push_back(y);
        G[y].push_back(x);
    }
    p[1] = 1;
    dfs(1, 0);
    
    cout << bfs(1) << endl;
    return 0;
}