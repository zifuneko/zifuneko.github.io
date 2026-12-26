
#include <bits/stdc++.h>
using namespace std;

using ull = unsigned long long;
const ull MOD = 998244853;

int iLIKeBiTS;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        ull n, x, y, z;
        cin >> n >> x >> y >> z;

        if (n == 1) {
            if (x == y && y == z) cout << x % MOD << '\n';
            else cout << -1 << '\n';
        } else {
            if ((x & y) != x || (x ^ y) != z) {
                cout << -1 << '\n';
            } else {
                cout << (x % MOD) * (y % MOD) % MOD << '\n';
            }
        }
    }

    return 0;
}
