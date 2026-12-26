#include<bits/stdc++.h>
using namespace std;
#define int long long

struct Node { int d, v, a; };
struct Seg { int l, r; };
int p[(int)1e6 + 5];
void solve() {
    int n, m, L, V;
    cin >> n >> m >> L >> V;
    vector<Node> c;
    vector<Seg> q;
    for(int i = 1; i <= n; i++) {
        int d, v, a; cin >> d >> v >> a;
        c.push_back({d, v, a});
    } for(int i = 1; i <= m; i++) cin >> p[i];
    for(auto &[d, v, a] : c) {
        int l, r;
        if(a > 0) {
            if(v > V) l = d, r = L;
            else l = d + (V * V - v * v) / (2 * a) + 1, r = L;
        } else if (v <= V) {
            continue;
        } else if(a == 0) {
            if(v > V) l = d, r = L;
        } else if(v > V) {
            l = d, r = d + (v * v - V * V - 1) / (-2 * a);
        }
        int X = lower_bound(p + 1, p + m + 1, l) - p, Y = upper_bound(p + 1, p + m + 1, r) - p - 1;
        if(X <= Y) q.push_back({X, Y});
    }
    sort(q.begin(), q.end(), [](Seg a, Seg b) { return a.r < b.r; });
    int lst = 0, ans = 0;
    for(auto [l, r] : q) if(lst < l) ans++, lst = r;
    cout << q.size() << ' ' << m - ans << endl;
}

signed main() {
    int T; cin >> T;
    while(T--) solve();
    return 0;
}