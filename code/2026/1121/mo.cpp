#include<bits/stdc++.h>
using namespace std;
#define int long long
#define mid ((l + r) >> 1)
#define ls(u) (u << 1)
#define rs(u) (u << 1 | 1)

const int N = 3e5 + 5;
struct Qry { int i, j, k, id; } q[N];
int n, m, a[N], len, ans[N], t[N], num;

struct Seg {
    int s[N << 2];
    void pushup(int u) { s[u] = s[ls(u)] + s[rs(u)]; }
    void update(int u, int l, int r, int k, int x) {
        if(l == r) { s[u] += x; return; }
        if(k <= mid) update(ls(u), l, mid, k, x);
        else update(rs(u), mid + 1, r, k, x);
        pushup(u);
    }
    int query(int u, int l, int r, int k) {
        if(l == r) return l;
        if(s[ls(u)] >= k) return query(ls(u), l, mid, k);
        else return query(rs(u), mid + 1, r, k - s[ls(u)]);
    }
} sk;

void add(int u) { 
    int x = lower_bound(t + 1, t + num + 1, a[u]) - t;
    sk.update(1, 1, num, x, 1); 
} 

void del(int u) { 
    int x = lower_bound(t + 1, t + num + 1, a[u]) - t;
    sk.update(1, 1, num, x, -1); 
}

signed main() {
    cin.tie(0)->ios::sync_with_stdio(false);
    cin >> n >> m;
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i <= m; i++) cin >> q[i].i >> q[i].j >> q[i].k, q[i].id = i;

    copy(a + 1, a + n + 1, t);
    sort(t + 1, t + n + 1);
    num = unique(t + 1, t + n + 1) - (t + 1);

    len = sqrt(n);
    sort(q + 1, q + m + 1, [](Qry a, Qry b) {
        if(a.i / len != b.i / len) return a.i / len < b.i / len;
        else if((a.i / len) % 2 == 0) return a.j < b.j;
        else return a.j > b.j;
    });
    int l = 1, r = 0; // [l, r]
    for(int i = 1; i <= m; i++) {
        while(l > q[i].i) add(--l);
        while(r < q[i].j) add(++r);
        while(l < q[i].i) del(l++);
        while(r > q[i].j) del(r--);
        ans[q[i].id] = t[sk.query(1, 1, num, q[i].k)];
    }
    for(int i = 1; i <= m; i++) cout << ans[i] << '\n';

    return 0;
}