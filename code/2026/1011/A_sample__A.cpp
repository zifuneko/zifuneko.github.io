#include<bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    freopen("game.in", "r", stdin);
    freopen("game.out", "w", stdout);
    int T; cin >> T;
    while(T--) {
        int a, b; cin >> a >> b;
        int x = max(a, b);
        cout << fixed << setprecision(5) << (x * (x - 1) * 2 * 1.0 / (2 * x) / (2 * x - 1)) << '\n';
    }
    return 0;
}