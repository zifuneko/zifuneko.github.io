#include <bits/stdc++.h>
using namespace std;
#define int long long
#define mid ((wl + wr) >> 1)
#define endl '\n'
#define lowbit(x) (x & -x)
const int N = 6e4 + 5;
int n, q, d, u, l, r, w, ans[N];
struct Qry { int d, l, u, r, w, op; };
vector<Qry> qry;
struct BIT {
    int H, W;
    vector<vector<int>> node;
    void set(int x, int y) {
        H = x, W = y;
        node.assign(H + 1, vector<int>(W + 1, 0));
    }
    void upd(int posx, int posy, int k) {
        for (int i = posx; i <= H; i += lowbit(i))
            for (int j = posy; j <= W; j += lowbit(j)) 
                node[i][j] += k;
    }
    int qry(int posx, int posy) {
        int res = 0;
        for (int i = posx; i > 0; i -= lowbit(i))
            for (int j = posy; j > 0; j -= lowbit(j)) 
                res += node[i][j];
        return res;
    }
    int qry_area(int d, int u, int l, int r) {
        return qry(u, r) - qry(u, l - 1) - qry(d - 1, r) + qry(d - 1, l - 1);
    }
} sk;

void solve(int wl, int wr, vector<Qry>& qry)
{
    if (qry.empty()) return;
    if (wl == wr) { for (auto [d, l, u, r, w, id] : qry) ans[id] = wl; return; }

    for (auto [d, l, u, r, w, id] : qry) if (id == 0 && w <= mid) sk.upd(d, l, 1);
    vector<Qry> qryl, qryr;
    for (auto [d, l, u, r, w, id] : qry)
        if (id == 0) {
            if (w > mid) qryr.push_back({ d, l, u, r, w, id });
            else qryl.push_back({ d, l, u, r, w, id });
        } else {
            int num = sk.qry_area(d, u, l, r);
            if (num >= w) qryl.push_back({ d, l, u, r, w, id });
            else qryr.push_back({ d, l, u, r, w - num, id });
        }

    for (auto [d, l, u, r, w, id] : qry) if (id == 0 && w <= mid) sk.upd(d, l, -1);
    solve(wl, mid, qryl);
    solve(mid + 1, wr, qryr);
}
signed main()
{
    ios::sync_with_stdio(false);

    cin >> n >> q;
    for (int i = 1;i <= n;++i)
        for (int j = 1;j <= n;++j) 
            cin >> w, qry.push_back({ i, j, 0, 0, w, 0 });
    for (int i = 1;i <= q;++i) cin >> d >> l >> u >> r >> w, qry.push_back({ d, l, u, r, w, i });
    sk.set(n, n);
    solve(0, 1e9, qry);
    for (int i = 1;i <= q;++i) cout << ans[i] << endl;
    return 0;
}
