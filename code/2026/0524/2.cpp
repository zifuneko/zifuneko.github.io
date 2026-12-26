
#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 2e5 + 5; int a[MAX];
signed main() {
    int n, ans = 0; cin >> n;
    for(int i = 1; i <= n; i++) cin >> a[i], ans += a[i] * (n - a[i] + 1);
    for(int i = 1; i < n; i++) ans -= min(a[i], a[i + 1]) * (n - max(a[i], a[i + 1]) + 1);
    cout << ans;
    return 0;
}