#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define mid ((l + r) >> 1)
const int N = 5e6 + 5;
int op, x, y, num, u, l, d, r, n, c[N], ans[N], q, W;
struct Node { int op, cnt, x, y, num, id; } val[N], ori[N];
void update(int x, int k) { for(; x <= W + 1; x += x&-x) c[x] += k; }
int query(int x) { int res = 0; while(x) res += c[x], x -= x&-x; return res; }
void cdq_sort(int l, int r) {
    if(l + 1 == r) return;
    cdq_sort(l, mid);
    sort(val + l, val + mid, [](Node a, Node b) { return a.x < b.x; });
    sort(val + mid, val + r, [](Node a, Node b) { return a.x < b.x; });

    int pos = l;
    for(int i = mid; i < r; i++) {
        for(; pos < mid && val[pos].x <= val[i].x; pos++)
            if(val[pos].op == 1) update(val[pos].y, val[pos].num);
        if(val[i].op == 2) ans[val[i].id] += query(val[i].y);
        else if(val[i].op == 3) ans[val[i].id] -= query(val[i].y);
    }
    for(int i = l; i < pos; i++)
        if(val[i].op == 1) update(val[i].y, -val[i].num);
    copy(ori + l, ori + r, val + l);
    cdq_sort(mid, r);
}

signed main() {
    cin >> op >> W;
    while(cin >> op) {
        if(op == 1) cin >> x >> y >> num, val[++n] = {1, n, x + 1, y + 1, num, 0};
        else if(op == 2) {
            cin >> u >> l >> d >> r;
            val[++n] = {2, n, d + 1, r + 1, 0, ++q};
            val[++n] = {3, n, u, r + 1, 0, q};
            val[++n] = {3, n, d + 1, l, 0, q};
            val[++n] = {2, n, u, l, 0, q};
        } else break;
    }
    copy(val + 1, val + n + 1, ori + 1);
    cdq_sort(1, n + 1);
    for(int i = 1; i <= q; i++) cout << ans[i] << endl;
    return 0;
}