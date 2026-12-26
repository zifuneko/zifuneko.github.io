
#include<bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    // freopen("check2.in", "r", stdin);
    int T; cin >> T;
    while(T--) {
        int n; cin >> n;
        vector<int> a(n + 1);
        for(int i = 1; i <= n; i++) cin >> a[i];
        int flag = 0;
        for(int l = 1; l <= n; l++)
            for(int r = l; r <= n; r++) {
                int maxs = -1e9, sum = 0;
                for(int i = l; i <= r; i++)
                    sum += a[i], maxs = max(maxs, a[i]);
                if(sum - maxs > 0) { flag = 1; break; }
            }
        cout << (flag ? "NO" : "YES") << "\n";
    }
    return 0;
}