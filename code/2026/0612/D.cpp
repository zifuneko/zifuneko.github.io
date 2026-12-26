#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
    cin.tie(0)->ios::sync_with_stdio(false);
    int T; cin >> T;
    while(T--) {
        int n, k; cin >> n >> k;
        vector<int> a(n), r(n);
        for(int i = 0; i < n; i++) cin >> a[i];
        sort(a.begin(), a.end());
        for(int i = 0, j = 0; i < n; i++) {
            while (j + 1 < n && a[j + 1] - a[i] <= k) ++j;
            r[i] = j;
        }
        vector<int> lose(n, 0), q(n + 1, 0);
        int flag = 0;
        for(int i = n - 1; i >= 0; i--) {
            if(q[i + 1] == q[r[i] + 1]) lose[i] = 1;
            else flag = 1;
            q[i] = q[i + 1] + lose[i];
        }
        cout << (flag ? "Yes" : "No") << endl;
    }
    return 0;
}