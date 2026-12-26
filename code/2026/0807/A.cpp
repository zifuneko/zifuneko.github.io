#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int T; cin >> T;
    while(T--) {
        int n, k; cin >> n >> k;
        vector<int> a(n + 1);
        int maxs = 0, ans = 0;
        for(int i = 1; i <= n; i++) {
            cin >> a[i];
            maxs = max(maxs, a[i]);
        } if(n == 2) {
            if(k & 1) cout << a[2] + max(a[1], a[2]) << "\n";
            else cout << a[1] + max(a[1], a[2]) << "\n";
        } else if (k == 0) {
            int curmax = 0;
            for(int i = 1; i <= n; i++)
                curmax = max(a[i], curmax),
                ans += curmax;
            cout << ans << "\n";
        } else {
            ans = maxs * n;
            cout << ans << "\n";
        }
    }
    return 0;
}