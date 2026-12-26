#include<bits/stdc++.h>
#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
#define mid ((l + r) >> 1)
#define int long long
using namespace std;

const int N = 3e5 + 5;
const int lim = 1e5 + 5;
int n, q, ans[N], pos;
struct Node {int sum, num, id;};
struct Juice {int d, p, cnt;} dr[N];
vector<Node> qry;

struct Segment_tree {
    int num[N << 2], sum[N << 2];
    void pushup(int u) {
        num[u] = num[ls(u)] + num[rs(u)];
        sum[u] = sum[ls(u)] + sum[rs(u)];
    }
    pair<int, int> query(int u, int l, int r, int cnt) {
        if(l == r) return { min(num[u], cnt), min(num[u], cnt) * l };
        if(num[ls(u)] >= cnt) return query(ls(u), l, mid, cnt);
        else {
            pair<int,int> tmp = query(rs(u), mid + 1, r, cnt - num[ls(u)]);
            return { num[ls(u)] + tmp.first, sum[ls(u)] + tmp.second };
        }
    }
    void modify(int u, int l, int r, int pos, int val) {
        if(l == r) { num[u] += val, sum[u] += val * l; return; }
        if(pos <= mid) modify(ls(u), l, mid, pos, val);
        if(mid < pos) modify(rs(u), mid + 1, r, pos, val);
        pushup(u);
    }
} sk;

void solve(int l, int r, vector<Node> &qry) {
    if(qry.empty()) return;
    if(l == r) {
        for(auto [p, cnt, id] : qry) ans[id] = l;
        return;
    }
    while(pos <= n && dr[pos].d <= mid) sk.modify(1, 1, lim, dr[pos].p, -dr[pos].cnt), pos++;
    while(pos > 1 && dr[pos - 1].d > mid) sk.modify(1, 1, lim, dr[pos - 1].p, dr[pos - 1].cnt), pos--;

    vector<Node> qryl, qryr;
    for(auto [p, cnt, id] : qry) {
        auto [num, sum] = sk.query(1, 1, lim, cnt);
        if(num >= cnt && sum <= p) qryr.push_back({p, cnt, id});
        else qryl.push_back({p, cnt, id});
    }
    solve(mid + 1, r, qryr);
    solve(l, mid, qryl);
}

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n >> q;
    for(int i = 1; i <= n; i++) {
        int d, p, cnt; cin >> d >> p >> cnt;
        dr[i] = {d, p, cnt};
    }
    for(int i = 1; i <= q; i++) {
        int p, cnt; cin >> p >> cnt;
        qry.push_back({p, cnt, i});
    }
    sort(dr + 1, dr + n + 1, [](Juice a, Juice b) { return a.d < b.d; });
    pos = n + 1;
    solve(0, lim, qry);
    for(int i = 1; i <= q; i++) cout << (ans[i] ? ans[i] : -1) << "\n";
    return 0;
}