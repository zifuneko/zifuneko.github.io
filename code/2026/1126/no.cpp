#include<bits/stdc++.h>
using namespace std;
#define int long long

int lcm(int a, int b) { return a * b / __gcd(a, b); }
int max_factor(int n) { for(int i = 2; i * i <= n; i++) if (n % i == 0) return n / i; return 1; }
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int c, t; cin >> c >> t;
    while(t--) {
        int a, b; cin >> a >> b;
        if(max(a, b) % min(a, b) == 0) { cout << max(a, b) << '\n'; continue; }
        if(abs(a - b) == 1) { cout << a * b << '\n'; continue; }
        cout << abs(a - b) + max_factor(abs(a - b)) << '\n';
    }
    return 0;
}