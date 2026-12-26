#include<bits/stdc++.h>
using namespace std;
#define int long long

// int C(int n, int m) {
//     int ans = 1;
//     for(int i = 1; i <= n; i++) ans *= i;
//     for(int i = 1; i <= m; i++) ans /= i;
//     for(int i = 1; i <= n - m; i++) ans /= i;
//     return ans;
// }
int C(int n, int m) {
    __int128 c = 1;
    for(int i = 1; i <= m; i++) 
        c = c * (n - i + 1) / i;
    return (long long)c;
}

signed main() {
    int n, l, r; cin >> n >> l >> r;
    int ans = 0;
    for(int x = l; x <= r; x++) {
        for(int k = 1; k <= n; k++) {
            int flag = 1;
            for(int i = 1; i <= k; i++) {
                if(__gcd(C(k, i), x) > 1) { flag = 0; break; }
            } ans += flag;
        } 
    } cout << ans;
    return 0;
}