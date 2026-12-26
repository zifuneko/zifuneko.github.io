
#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<int> a(n), b(n);
        for (int i = 0; i < n; i++) cin >> a[i];
        for (int i = 0; i < n; i++) cin >> b[i];
        int ans = 0, am = 0;
        for (int i = 0; i < n; i++) {
            ans += max(a[i], b[i]);
            am = max(am, min(a[i], b[i]));
        }
        cout << ans + am << endl;
    }

    return 0;
}