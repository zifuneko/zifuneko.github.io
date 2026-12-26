
#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        int maxx = 0, minn = 1e9;
        for (int i = 1; i <= n; i++) {
            int x; cin >> x;
            maxx = max(maxx, x);
            minn = min(minn, x);
        }
        cout << (maxx - minn + 1) / 2 << endl;
    }

    return 0;
}