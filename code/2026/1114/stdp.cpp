
#include<bits/stdc++.h>
#define int long long
using namespace std;

const int N = 2e5 + 5;

int n, L, R, a[N], s[N], c[N];

struct BIT {
    int t[N];

    void add(int x, int v) {
        for(; x <= n + 1; x += x & -x)
            t[x] += v;
    }

    int query(int x) {
        int res = 0;
        for(; x; x -= x & -x)
            res += t[x];
        return res;
    }
} tr;

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);

    cin >> n >> L >> R;

    vector<int> v;

    for(int i = 1; i <= n; i++) {
        cin >> a[i];
        s[i] = s[i - 1] + a[i];
    }

    for(int i = 0; i <= n; i++)
        v.push_back(s[i]);

    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());

    int ans = 0;

    tr.add(lower_bound(v.begin(), v.end(), s[0]) - v.begin() + 1, 1);

    for(int i = 1; i <= n; i++) {
        int l = lower_bound(v.begin(), v.end(), s[i] - R) - v.begin() + 1;
        int r = upper_bound(v.begin(), v.end(), s[i] - L) - v.begin();

        ans += tr.query(r) - tr.query(l - 1);

        int p = lower_bound(v.begin(), v.end(), s[i]) - v.begin() + 1;
        tr.add(p, 1);
    }

    cout << ans;

    return 0;
}
