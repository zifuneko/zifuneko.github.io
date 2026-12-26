#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct BIT {
    int n;
    vector<ll> tree;
    BIT(int sz) : n(sz), tree(sz + 2) {}
    void add(int idx, ll delta) {
        for (int i = idx + 1; i <= n + 1; i += i & -i)
            tree[i] += delta;
    }
    ll query(int idx) {
        if (idx < 0) return 0;
        ll res = 0;
        for (int i = idx + 1; i > 0; i -= i & -i)
            res += tree[i];
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N, Q;
    cin >> N >> Q;
    
    BIT bit_row(Q), bit_col(Q);
    bit_row.add(0, N);
    bit_col.add(0, N);
    
    vector<int> row_time(N + 1, 0), col_time(N + 1, 0);
    ll ans = 0;
    
    for (int i = 1; i <= Q; ++i) {
        int type, x;
        cin >> type >> x;
        if (type == 1) {
            int old = row_time[x];
            int nw = i;
            if (old != nw) {
                ll cnt = bit_col.query(nw - 1) - bit_col.query(old - 1);
                ans += cnt;
                bit_row.add(old, -1);
                bit_row.add(nw, 1);
                row_time[x] = nw;
            }
        } else {
            int old = col_time[x];
            int nw = i;
            if (old != nw) {
                ll cnt = bit_row.query(nw) - bit_row.query(old);
                ans -= cnt;
                bit_col.add(old, -1);
                bit_col.add(nw, 1);
                col_time[x] = nw;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}

