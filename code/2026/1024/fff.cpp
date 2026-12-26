

#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MOD = 998244853;
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int T; cin >> T;
    while(T--) {
        int n, x, y, z;
        cin >> n >> x >> y >> z;
        if(n == 1) {
            if(x == y && y == z) cout << x % MOD << '\n';
            else cout << -1 << '\n';
        } else {
            if((x & y) != x || (x ^ y) != z) cout << -1 << '\n';
            else cout << (x % MOD) * (y % MOD) % MOD << '\n';
        }
    }
    return 0;
}