#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
int n, siz[N], maxs[N];
vector<int> G[N], res;
void dfs(int u, int pre) {
    siz[u] = 1;
    for(int v : G[u])
        if(v != pre)
            dfs(v, u),
            siz[u] += siz[v],
            maxs[u] = max(maxs[u], siz[v]);
    maxs[u] = max(maxs[u], n - siz[u]);
    if(maxs[u] * 2 <= n) res.push_back(u);
}


signed main()
{
    cin.tie(0)->ios::sync_with_stdio(false);
    int n;
    cin >> n; 
    for(int i = 1; i <= n; i ++) {
        int l; cin >> l;
        while(l--) {
            string s; cin >> s;
            sk[i].insert(s);
        }
    }
    int m; cin >> m;
    while(m--) {
        string s; cin >> s;
        for(int i = 1; i <= n; i ++)
            if(sk[i].find(s)) cout << i << ' ';
        cout << endl;
    }
    return 0;
}