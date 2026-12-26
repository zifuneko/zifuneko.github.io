#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'

const int N = 1e5 + 5;
int n, q, val[N], cnt = 0, ans[N], c[N];
struct Qry { int l, r, w, op, id; };
vector<Qry> qry;
void update(int x, int k) { for(; x <= n; x += x&-x) c[x] += k; }
int query(int x) { int res = 0; while(x) res += c[x], x -= x&-x; return res; }
void solve(int wl, int wr, vector<Qry> &qry) {
    if(qry.empty()) return;
    if(wl == wr) { for(auto [l, r, w, op, id] : qry) if(op == 1) ans[id] = wl; return; }
    int mid = (wl + wr) >> 1;
    vector<Qry> qryl, qryr;
    for(auto [l, r, w, op, id] : qry) {
        if(op == 3) {
            if(w > mid) qryr.push_back({l, r, w, op, id});
            else update(l, -1), qryl.push_back({l, r, w, op, id});
        } else if(op == 2) {
            if(w > mid) qryr.push_back({l, r, w, op, id});
            else update(l, 1), qryl.push_back({l, r, w, op, id});
        } else {
            int num = query(r) - query(l - 1);
            if(w <= num) qryl.push_back({l, r, w, op, id});
            else qryr.push_back({l, r, w - num, op, id});
        }
    }
    for(auto [l, r, w, op, id] : qry)
        if(op == 3 && w <= mid) update(l, 1);
        else if(op == 2 && w <= mid) update(l, -1);
    solve(wl, mid, qryl);
    solve(mid + 1, wr, qryr);
}

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n >> q;
    for(int i = 1; i <= n; i++) cin >> val[i], qry.push_back({i ,i, val[i], 2, 0});
    for(int i = 1; i <= q; i++) {
        char c; int l, r, w; cin >> c;
        if(c == 'Q') cin >> l >> r >> w, qry.push_back({l, r, w, 1, ++cnt});
        else { cin >> l >> w;
            qry.push_back({l, l, val[l], 3, 0});
            val[l] = w;
            qry.push_back({l, l, val[l], 2, 0});
        }
    }
    solve(0, 1e9, qry);
    for(int i = 1; i <= cnt; i++) cout << ans[i] << endl;
    return 0;
}