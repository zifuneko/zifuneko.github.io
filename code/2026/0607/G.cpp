#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<int> t;

    SegTree(int n = 0) { init(n); }

    void init(int N) {
        n = N;
        t.assign(4 * n + 4, 0);
    }

    void update(int p, int v, int id, int l, int r) {
        if (l == r) {
            t[id] = v;
            return;
        }

        int mid = (l + r) >> 1;

        if (p <= mid)
            update(p, v, id << 1, l, mid);
        else
            update(p, v, id << 1 | 1, mid + 1, r);

        t[id] = max(t[id << 1], t[id << 1 | 1]);
    }

    void update(int p, int v) {
        update(p, v, 1, 1, n);
    }

    int query(int L, int R, int id, int l, int r) {
        if (L > R) return 0;

        if (L <= l && r <= R)
            return t[id];

        int mid = (l + r) >> 1;
        int res = 0;

        if (L <= mid)
            res = max(res, query(L, R, id << 1, l, mid));

        if (R > mid)
            res = max(res, query(L, R, id << 1 | 1, mid + 1, r));

        return res;
    }

    int query(int L, int R) {
        if (L > R) return 0;
        return query(L, R, 1, 1, n);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<long long> a(n + 1);
        for (int i = 1; i <= n; i++)
            cin >> a[i];

        vector<long long> mx(n + 1);

        mx[1] = 1;
        for (int i = 2; i <= n; i++)
            mx[i] = mx[i - 1] + a[i - 1];

        vector<int> f(n + 2, 0);

        SegTree seg(n);

        for (int i = n; i >= 1; i--) {
            long long reach = mx[i] + a[i];

            if (reach >= n + 1 - i) {
                f[i] = 1;
            } else {
                int R = min<long long>(n, i + reach);

                bool hasLose = seg.query(i + 1, R);

                f[i] = hasLose;
            }

            if (!f[i]) seg.update(i, 1);
        }

        cout << (f[1] ? 1 : 2) << '\n';
    }

    return 0;
}