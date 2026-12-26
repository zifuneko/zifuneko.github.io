
#include<bits/stdc++.h>
#define int long long
using namespace std;

const int N = 3e5 + 5;
int n, L, R, a[N], q[N], c[N], cp[N];

void add(int x, int k) { for(; x <= n + 1; x += x&-x) c[x] += k; }
int query(int x) { int res = 0; while(x) res += c[x], x -= x&-x; return res; }
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n >> L >> R;
    for (int i = 1; i <= n; i++) cin >> a[i], q[i] = q[i - 1] + a[i];
    copy(q, q + n + 1, cp);
    sort(q, q + n + 1);
    int ans = 0;
    add(lower_bound(q, q + n + 1, cp[0]) - q + 1, 1);
    for(int i = 1; i <= n; i++) {
        int l = lower_bound(q, q + n + 1, cp[i] - R) - q + 1;
        int r = upper_bound(q, q + n + 1, cp[i] - L) - q;
        ans += query(r) - query(l - 1);
        add(lower_bound(q, q + n + 1, cp[i]) - q + 1, 1);
    } cout << ans;

    return 0;
}
