#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e5 + 5;
int n;
double dp1[N], dp2[N], p[N], ans[N];

signed main() {
    cin >> n;
    for(int i = 1; i <= n; i++) cin >> p[i];
    for(int i = 1; i <= n; i++)
        dp1[i] = (dp1[i - 1] + 1) * p[i],
        dp2[i] = (dp2[i - 1] + 2 * dp1[i - 1] + 1) * p[i],
        ans[i] = ans[i - 1] + (3 * dp2[i - 1] + 3 * dp1[i - 1] + 1) * p[i];
    cout << fixed << setprecision(1) << ans[n];

    return 0;
}