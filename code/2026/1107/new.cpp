#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e6 + 5;
int a[N], n, m;

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    freopen("crystal.in", "r", stdin);
    freopen("crystal.out", "w", stdout);
    cin >> n >> m;
    for(int i = 1; i <= n; i++) cin >> a[i];
    sort(a + 1, a + n + 1);
    int cnt = 0, ans = 0;
    for(int l = 1, r = 2; r <= n; r++) {
        // cout << l << ' ' << r << ' ' << cnt << endl;
        cnt += (a[r] - a[r - 1]) * (r - l);
        while(l <= r && cnt > m) {
            cnt -= a[r] - a[l]; l++;
        } ans = max(ans, r - l + 1);
    }
    cout << ans;
    return 0;
}