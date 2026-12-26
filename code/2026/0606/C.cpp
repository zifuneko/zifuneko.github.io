#include <bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 2e5 + 5;
struct Node { int c, v; } a[MAX];
int things_vis[MAX], color_vis[MAX];
signed main()
{
    int n, k, m; cin >> n >> k >> m;
    for(int i = 1; i <= n; i++) cin >> a[i].c >> a[i].v;
    sort(a + 1, a + n + 1, [](Node x, Node y) { return x.v > y.v; });
    int ans = 0, kind = 0, num = 0;
    for(int i = 1; i <= n; i++) {
        if(kind == m) break;
        if(!color_vis[a[i].c]) {
            color_vis[a[i].c] = 1;
            kind++; num++;
            things_vis[i] = 1;
            ans += a[i].v;
        }
    }
    for(int i = 1; i <= n; i++) {
        if(num == k) break;
        if(!things_vis[i]) {
            things_vis[i] = 1;
            num++;
            ans += a[i].v;
        }
    }
    cout << ans;
    return 0;
}