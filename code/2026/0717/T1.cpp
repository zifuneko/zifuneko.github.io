#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 105;
int a[N], b[N];
signed main() {
    int n; cin >> n;
    for(int i = 1; i <= n; i++) cin >> a[i] >> b[i];
    bitset<N> tmp, dp;
    dp[0] = 1;
    for(int i = 1; i <= n; i++) {
        tmp.reset();
        for(int j = a[i]; j <= b[i]; j++)
            tmp |= dp << (j * j);
        dp = tmp;
    }
    cout << dp.count();
    return 0;
}
