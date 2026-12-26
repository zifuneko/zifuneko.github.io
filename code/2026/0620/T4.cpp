
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 1.5e4 + 5;
int n, k, q, a[MAX];

bool flag = false;
void dfs(int u, int v) {
    if(v > k || flag) return;
    if(v == k) { flag = true; return; }
    for(int i = u + 1; i <= n; i++) {
        dfs(i, v + a[i]);
        if(flag) return;
    }
}

signed main()
{
    freopen("superset.in", "r", stdin);
    freopen("superset.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin >> n >> k;
    for(int i = 1; i <= n; i++) cin >> a[i];
    cin >> q;
    while(q--) {
        int x, v;
        cin >> x >> v;
        a[x] = v; dfs(0, 0);
        cout << flag << endl;
        flag = false;
    }
    return 0;
}