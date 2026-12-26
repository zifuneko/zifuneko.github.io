
#include <bits/stdc++.h>
using namespace std;

signed main()
{
    cin.tie(0)->ios::sync_with_stdio(false);
    int T; cin >> T;
    while(T--) {
        int n; cin >> n;
        int maxs = 0, mins = INT_MAX;
        for(int i = 1; i <= n; i++) {
            int a; cin >> a;
            maxs = max(maxs, a);
            mins = min(mins, a);
        }
        cout << maxs - mins + 1 << endl;
    }
    return 0;
}