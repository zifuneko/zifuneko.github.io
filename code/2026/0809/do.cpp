#include<bits/stdc++.h>
#define int long long
using namespace std;

const int N = 2e5 + 5;
struct Square {
    int n, len, val[N], pos[N], num[N], cnt[N];
    int front(int x) { return (pos[x] - 1) * len + 1; }
    int back(int x) { return min(n, pos[x] * len); }
    void change(int x, int k) {
        if(k == 1) num[pos[x]] += (++val[x] == 1), ++cnt[pos[x]];
        else num[pos[x]] -= (--val[x] == 0), --cnt[pos[x]];
    }
    pair<int, int> query(int l, int r) {
        int ans1 = 0, ans2 = 0;
        if(pos[l] == pos[r]) {
            for(int i = l; i <= r; i++)
                ans1 += val[i],
                ans2 += (val[i] > 0);
        } else {
            for(int i = l; i <= back(l); i++)
                ans1 += val[i],
                ans2 += (val[i] > 0);
            for(int i = pos[l] + 1; i < pos[r]; i++)
                ans1 += cnt[i],
                ans2 += num[i];
            for(int i = front(r); i <= r; i++)
                ans1 += val[i],
                ans2 += (val[i] > 0);
        }
        return {ans1, ans2};
    }
    void init(int a) {
        n = a;
        len = sqrt(n);
        for(int i = 0; i <= n; i++) pos[i] = (i - 1) / len + 1;
    }
} sk;

int n, m, len, a[N];
pair<int, int> ans[N];
struct Query { int l, r, a, b, id; } q[N];
namespace mo {
    bool cmp(Query a, Query b) {
        if(a.l / len != b.l / len) return a.l / len < b.l / len;
        else return (a.l / len + 1) % 2 == 1 ? a.r < b.r : a.r > b.r;
    }
    void add(int u) { sk.change(u, 1); }
    void del(int u) { sk.change(u, -1); }
    void init() {
        len = sqrt(n);
        sort(q + 1, q + m + 1, cmp);
        int l = 1, r = 0;
        for(int i = 1; i <= m; i++) {
            while(l > q[i].l) add(a[--l]);
            while(r < q[i].r) add(a[++r]);
            while(l < q[i].l) del(a[l++]);
            while(r > q[i].r) del(a[r--]);
            ans[q[i].id] = sk.query(q[i].a, q[i].b);
        }
    }
}

signed main() {
    cin >> n >> m;
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i <= m; i++) {
        int l, r, a, b; cin >> l >> r >> a >> b;
        q[i] = {l, r, a, b, i};
    }
    sk.init(n);
    mo::init();
    for(int i = 1; i <= m; i++) cout << ans[i].first << ' ' << ans[i].second << endl;
    return 0;
}