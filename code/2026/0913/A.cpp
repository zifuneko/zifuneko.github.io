#include<bits/stdc++.h>
#define int long long
using namespace std;

const int N = 3e5 + 5;
int q, n, x, w, k, ll[N], rr[N], val[N], ans[N], c[N];
vector<int> pos[N];
struct Node { int w, id; };
vector<Node> qry;

void modify(int x, int k) { for(; x <= n; x += x&-x) c[x] += k; }
int query(int x) { int res = 0; for(; x; x -= x&-x) res += c[x]; return res; }
void cal(int l, int r, int w) {
    if(l <= r) modify(l, w), modify(r + 1, -w);
    else modify(l, w), modify(n + 1, -w), modify(1, w), modify(r + 1, -w);
}

void solve(int l, int r, vector<Node> &qry) {
    if(qry.empty()) return;
    if(l == r) {
        for(auto [w, id] : qry) ans[id] = l;
        return;
    }

    int mid = l + (r - l) / 2;
    for(int i = l; i <= mid; i++) cal(ll[i], rr[i], val[i]);

    vector<Node> qryl, qryr;
    for(auto [w, id] : qry) {
        int sum = 0;
        for(int x : pos[id]) 
            if(sum < w) sum += query(x);
            else break;
        if(sum >= w) qryl.push_back({w, id});
        else qryr.push_back({w, id});
    }
    solve(mid + 1, r, qryr);
    for(int i = l; i <= mid; i++) cal(ll[i], rr[i], -val[i]);
    solve(l, mid, qryl);
}

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> q >> n;
    for(int i = 1; i <= n; i++) cin >> x, pos[x].push_back(i);
    for(int i = 1; i <= q; i++) cin >> w, qry.push_back({w, i});

    cin >> k;
    for(int i = 1; i <= k; i++) cin >> ll[i] >> rr[i] >> val[i];
    solve(1, k + 1, qry);
    for(int i = 1; i <= q; i++) 
        if(ans[i] == k + 1) cout << "NIE" << "\n";
        else cout << ans[i] << "\n";
    return 0;
}