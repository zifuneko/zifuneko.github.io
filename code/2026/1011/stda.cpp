#include<bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int T; cin >> T;
    while(T--) {
        int a, b; cin >> a >> b;
        cout << a * b / __gcd(a, b) + a + b << '\n';
    }
    return 0;
}