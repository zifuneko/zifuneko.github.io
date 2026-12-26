#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2e6 + 5;
int n, col, m, x[N], c[N], l, r, last[N], llast[N], ans[N];
void update(int x, int k) { for(; x <= n; x += x&-x) c[x] += k; }
int query(int x) { int res = 0; while(x) res += c[x], x -= x&-x; return res; }
struct Qry { int l, r, id; } q[N];
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n >> col >> m;
    for(int i = 1; i <= n; i++) cin >> x[i];
    for(int i = 1; i <= m; i++) cin >> l >> r, q[i] = {l, r, i};
    sort(q + 1, q + m + 1, [](Qry a, Qry b) { return a.r < b.r; });
    r = 0; for(int i = 1; i <= m; i++) {
        while(r < q[i].r) {
            r++;
            if(llast[x[r]]) {
                update(llast[x[r]], -1);
                llast[x[r]] = last[x[r]];
                last[x[r]] = r;
                update(llast[x[r]], 1);
            } else if(last[x[r]]) {
                update(last[x[r]], 1);
                llast[x[r]] = last[x[r]];
                last[x[r]] = r;
            } else {
                last[x[r]] = r;
            }
        } ans[q[i].id] = query(q[i].r) - query(q[i].l - 1);
    } for(int i = 1; i <= m; i++) cout << ans[i] << "\n";
    return 0;
}