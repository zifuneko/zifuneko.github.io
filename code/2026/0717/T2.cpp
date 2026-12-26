#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e5 + 5;
const int MOD = 998244353;
int odd[N], odd_son, ans = 1;
vector<int> edge[N];

void dfs(int u, int pre) {
    odd[u] = true;
    int odd_son = 0;
    for(int v : edge[u])
        if(v != pre) {
            dfs(v, u);
            odd[u] ^= odd[v];
            odd_son += odd[v];
        }
    odd_son += !odd[u];
    for(int i = odd_son - 1; i >= 2; i -= 2)
        ans = (ans * i) % MOD;
}

signed main() {
    int n; cin >> n;
    for(int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        edge[u].push_back(v);
        edge[v].push_back(u);
    }
    dfs(1, 0);
    cout << ans;
    return 0;
}
