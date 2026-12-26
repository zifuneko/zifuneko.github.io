#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    int T; cin >> T;
    while(T--) {
        int n; cin >> n;
        vector<int> p(n + 1), c(n + 2), q(n + 2);
        for(int i = 1; i <= n; i++) cin >> p[i];
        for(int i = 1; i <= n; i++) {
            if(p[i] == i) continue;
            c[min(p[i], i)]++;
            c[max(p[i], i) + 1]--;
        }
        int ans = 0;
        for(int i = 1; i <= n; i++) {
            q[i] = q[i - 1] + c[i];
            if(q[i]) ans++;
        }
        cout << ans << endl;
    }

    return 0;
}