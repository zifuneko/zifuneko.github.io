
#include<iostream>
#include<cstring>
#include<algorithm>
#include<vector>
#define mid ((l + r) >> 1)
#define ls(u) (u << 1)
#define rs(u) (u << 1 | 1)
using namespace std;

const int N = 2e5 + 5;
const int mod = 998244353;
int n, k, val[N], dpr[N][105], dpl[N][105], ans[N];
struct Qry { int l, r, id; };
void get_ans(vector<Qry> &qry, int l, int r) {
    if(qry.empty()) return;
    for(int i = l - 1; i <= r + 1; i++) 
        for(int j = 0; j < k; j++)
            dpr[i][j] = dpl[i][j] = 0;
    // memset(dpr[mid], 0, k * sizeof(int));
    // memset(dpl[mid + 1], 0, k * sizeof(int));
    dpr[mid][0] = 1;
    for(int i = mid + 1; i <= r; i++) {
        for(int j = 0; j < k; j++) dpr[i][j] = dpr[i - 1][j];
        for(int j = 0; j < k; j++) (dpr[i][(j + val[i]) % k] += dpr[i - 1][j]) %= mod;
    }
    dpl[mid + 1][0] = 1;
    for(int i = mid; i >= l; i--) {
        for(int j = 0; j < k; j++) dpl[i][j] = dpl[i + 1][j];
        for(int j = 0; j < k; j++) (dpl[i][(j + val[i]) % k] += dpl[i + 1][j]) %= mod;
    }
    int lim = qry.size();
    for(int i = 0; i < lim; i++)  {
        int l = qry[i].l, r = qry[i].r, id = qry[i].id;
        for(int i = 0; i < k; i++)
            (ans[id] += dpl[l][i] * dpr[r][(k - i) % k] % mod) %= mod;
    }
}

struct Segment {
    vector<Qry> qry[N << 2];
    void add(int u, int l, int r, int ql, int qr, int id) {
        if(ql <= mid && mid <= qr) qry[u].push_back({ql, qr, id});
        else if(qr <= mid) add(ls(u), l, mid, ql, qr, id);
        else add(rs(u), mid + 1, r, ql, qr, id);
    }
    void solve(int u, int l, int r) {
        get_ans(qry[u], l, r);
        if(l == r) return;
        solve(ls(u), l, mid);
        solve(rs(u), mid + 1, r);
    }
} sk;

signed main() {
    // cin.tie(nullptr)->ios::sync_with_stdio(false);
    scanf("%d%d", &n, &k);
    for(int i = 1; i <= n; i++) scanf("%d", &val[i]);
    int q; scanf("%d", &q);
    for(int i = 1; i <= q; i++) {
        int l, r; scanf("%d%d", &l, &r);
        sk.add(1, 1, n, l, r, i);
    } sk.solve(1, 1, n);
    for(int i = 1; i <= q; i++) printf("%d ", ans[i]);

    return 0;
}