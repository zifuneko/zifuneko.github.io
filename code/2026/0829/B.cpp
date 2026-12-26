
#include<bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e4 + 15;
struct Edge { int u, v, w, id; };
vector<Edge> E, G;
int f[15][N], c[15], fa[N];
int find(int x) { return (fa[x] == x) ? x : fa[x] = find(fa[x]); }
void merge(int x, int y) { fa[find(x)] = find(y); }
void init(int x) { for(int i = 0; i <= x; i++) fa[i] = i; }

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int n, m, k; cin >> n >> m >> k;
    for(int i = 1; i <= m; i++) {
        int u, v, w; cin >> u >> v >> w;
        E.push_back({u, v, w, 0});
    }
    init(n);
    sort(E.begin(), E.end(), [](Edge x, Edge y) { return x.w < y.w; });
    int tot = 0, ans = 0;
    for(auto [u, v, w, id] : E) {
        if(tot == n - 1) break;
        if(find(u) == find(v)) continue;
        merge(u, v); G.push_back({u, v, w, 0}); 
        ans += w; tot++;
    }

    for(int i = 1; i <= k; i++) {
        cin >> c[i];
        for(int j = 1; j <= n; j++) {
            cin >> f[i][j];
            G.push_back({n + i, j, f[i][j], i});
        }
    } sort(G.begin(), G.end(), [](Edge x, Edge y) { return x.w < y.w; });
    for(int i = 1; i < (1ll << k); i++) {
        int sum = 0, cnt = 0; 
        int vis[11] = {0}; vis[0] = 1;
        for(int a = 1, wa = 1; a <= k; a++, wa <<= 1) 
            if(i & wa) {
                vis[a] = 1; cnt++;
                sum += c[a];
            }
        init(n + k);
        tot = 0; 
        for(auto [u, v, w, id] : G) {
            if(tot == n + cnt - 1) break;
            if(vis[id] == 0 || find(u) == find(v)) continue;
            merge(u, v);
            sum += w; tot++;
        }
        ans = min(sum, ans);
    }
    cout << ans;
    return 0;
}