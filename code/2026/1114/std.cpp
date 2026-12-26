// Same idea as the original code (Fenwick over values, each node holds a dynamic segment
// tree over positions), but with the counting formula / initialisation fixed and with
// nodes allocated on demand instead of a 60 * N array.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 100005;

int n, m;
int posOfVal[N], delTime[N];
int root[N];

struct Node { int w, l, r; };
vector<Node> s;                       // s[0] is the null node

int newNode() { s.push_back({0, 0, 0}); return (int)s.size() - 1; }

void modify(int u, int l, int r, int pos) {          // +1 at position `pos`
    s[u].w++;
    if (l == r) return;
    int mid = (l + r) >> 1;
    if (pos <= mid) {
        if (!s[u].l) { int id = newNode(); s[u].l = id; }
        modify(s[u].l, l, mid, pos);
    } else {
        if (!s[u].r) { int id = newNode(); s[u].r = id; }
        modify(s[u].r, mid + 1, r, pos);
    }
}

int querySeg(int u, int l, int r, int ql, int qr) {
    if (!u || ql > r || qr < l) return 0;
    if (ql <= l && r <= qr) return s[u].w;
    int mid = (l + r) >> 1;
    return querySeg(s[u].l, l, mid, ql, qr) + querySeg(s[u].r, mid + 1, r, ql, qr);
}

// number of present elements with value <= x and position <= y
int query(int x, int y) {
    if (x <= 0 || y <= 0) return 0;
    int res = 0;
    for (; x > 0; x -= x & -x) res += querySeg(root[x], 1, n, 1, y);
    return res;
}

void add(int x, int y) {
    for (; x <= n; x += x & -x) {
        if (!root[x]) { int id = newNode(); root[x] = id; }
        modify(root[x], 1, n, y);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    static int a[N];
    for (int p = 1; p <= n; p++) { cin >> a[p]; posOfVal[a[p]] = p; }
    static int del[N];
    for (int t = 1; t <= m; t++) { cin >> del[t]; delTime[del[t]] = t; }

    s.reserve(1 << 22);
    s.push_back({0, 0, 0});                       // node 0 = null

    // start from the set that remains after all deletions
    static char removed[N];
    for (int t = 1; t <= m; t++) removed[del[t]] = 1;
    for (int v = 1; v <= n; v++)
        if (!removed[v]) add(v, posOfVal[v]);

    // inversions of that final set, with a plain 1-D Fenwick over values
    static int bit[N];
    auto bitAdd = [](int i) { for (; i <= n; i += i & -i) bit[i]++; };
    auto bitSum = [](int i) { int r = 0; for (; i > 0; i -= i & -i) r += bit[i]; return r; };
    vector<ll> ans(m + 2, 0);
    {
        ll inv = 0; int seen = 0;
        for (int p = 1; p <= n; p++) {
            if (removed[a[p]]) continue;
            inv += seen - bitSum(a[p]);           // previous survivors greater than a[p]
            bitAdd(a[p]);
            seen++;
        }
        ans[m + 1] = inv;
    }

    // put the deleted elements back in reverse deletion order
    for (int t = m; t >= 1; t--) {
        int v = del[t], p = posOfVal[v];
        add(v, p);
        ll contribution = (ll)query(v - 1, n) + query(n, p - 1) - 2LL * query(v - 1, p - 1);
        ans[t] = ans[t + 1] + contribution;
    }

    for (int t = 1; t <= m; t++) cout << ans[t] << '\n';
#ifdef DBG
    cerr << "nodes = " << s.size() << "\n";
#endif
    return 0;
}