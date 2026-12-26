#include <bits/stdc++.h>
using namespace std;

const int MAX = 1e5 + 5;
int n, a[MAX], dp[30];
signed main()
{
    cin.tie(0)->ios::sync_with_stdio(false);
    cin >> n;
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i <= n; i++) {
        int mx = 0;
        int x = a[i], k = 1; 
        while(x) {
            if((x & 1) == 1) mx = max(mx, dp[k]);
            x >>= 1; ++k;
        }
        x = a[i], k = 1; while(x) {
            if((x & 1) == 1) dp[k] = mx + 1;
            x >>= 1; ++k;
        }
    }
    cout << *max_element(dp + 1, dp + 30) << endl;
    return 0;
}