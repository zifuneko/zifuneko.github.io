#include<bits/stdc++.h>
using namespace std;

const int N = 1e6 + 5;
struct Operation {
    // t = 0：update a[i] += w
    // t = 1：query i 令 ans[i] += w * 位置p的前缀和
    int t, id, w, p;
} q[N * 3];

int n, m, a[N], cnt;
bool vis[N]; int ans[N];

void cdqsort(int l, int r) {
    if(l == r) return;
    int mid = (l + 1) >> 1;
    










}
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n >> m;
    for(int i = 1; i <= n; i++) cin >> a[i], q[++cnt] = {0, i, a[i], 0};
    for(int i = 1; i <= m; i++) {
        int x, y, opt;
        cin >> opt >> x >> y;
        if(opt == 1) q[++cnt] = {0, x, y, 0};
        else {
            vis[i] = 1;
            q[++cnt] = {1, i, -1, x-1};
            q[++cnt] = {q, i, +1, y};
        }
    }

    return 0;
}