#include <bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 2e5 + 5;
vector<int> G[MAX];
signed main() {
    int N, E, M, A;
    cin >> N >> E >> M >> A;
    vector<int> a(N + 1);
    for(int i = 1; i <= N; i++) cin >> a[i];
    for(int i = 1; i <= E; i++) {
        int u, v; cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }

    vector<int> maxs(N + 1, -1);
    priority_queue<pair<int, int>> q;
    for(int i = 0; i < M; i++) {
        int x; cin >> x;
        maxs[x] = max(maxs[x], a[x]);
        q.push({a[x], x});
    }
    while(!q.empty()) {
        auto [vs, u] = q.top(); q.pop();
        if(vs != maxs[u]) continue;
        if(u == A) continue;
        for(int v : G[u]) 
            if(maxs[v] < vs && a[v] <= vs)
                maxs[v] = vs, q.push({vs, v});
    }
    int ans = 0; 
    for(int i : G[A]) if(maxs[i] != -1) ans++;
    cout << ans;
    return 0;
}