#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1e5 + 5;
int n, q, k, t1[MAX], t2[MAX];
int lowbit(int x) { return x & -x; }
void add(int *t, int x, int v) {
    for(int i = x; i <= n; i += lowbit(i)) t[i] += v;
}
int sum(int *t, int x) {
    int res = 0;
    for(int i = x; i > 0; i -= lowbit(i)) res += t[i];
    return res;
}

signed main()
{
    cin >> n >> k;
    for(int i = 1; i <= n; i++) {
        int x; cin >> x;
        add(t1, i, x);
        add(t2, i, x * i);
    }
    cin >> q;
    while(q--) {
        int opt; cin >> opt;
        if(opt == 1) {
            vector<int> v(k);
            for(int i = 0; i < k; i++) cin >> v[i];
            for(int i = 0; i < k; i++) {
                if(i == k - 1) {
                    add(t1, v[i], sum(t1, v[0]) - (sum(t1, v[k - 1]) - sum(t1, v[k - 1] - 1)));
                    add(t2, v[i], (sum(t1, v[0]) - (sum(t1, v[k - 1]) - sum(t1, v[k - 1] - 1))) * v[i]);
                } else {
                    add(t1, v[i], sum(t1, v[i + 1]) - sum(t1, v[i + 1] - 1) - (sum(t1, v[i]) + sum(t1, v[i] - 1)));
                    add(t2, v[i], (sum(t2, v[i + 1]) - sum(t2, v[i + 1] - 1)) - (sum(t2, v[i]) + sum(t2, v[i] - 1)) * v[i]);
                }
            }
        } else {
            int l, r, m; cin >> l >> r >> m;
            int res1 = (sum(t2, l + m - 1) - sum(t2, l - 1) - (sum(t1, l + m - 1) - sum(t1, l - 1)) * (l - 1));
            int res2 = (sum(t1, r) - sum(t1, l - 1)) * max(0ll, (r - l + 1 - 2 * (m - 1)));
            int res3 = (sum(t2, r) - sum(t2, r - m)) - (sum(t1, r) - sum(t1, r - m)) * (r - m);
            cout << res1 + res2 + res3 << endl;
        }
    }

    return 0;
}