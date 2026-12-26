#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
    int c, t; cin >> c >> t;
    while (t--) {
        int a, b; cin >> a >> b; if (a > b) swap(a, b);
        if (b - a == 0) { cout << a << '\n'; continue; }
        int ans = a / __gcd(a, b) * b;
        for (int i = 1; i * i <= b - a; i++) if ((b - a) % i == 0) 
            for (int g : {i, (b - a) / i}) 
                ans = min(ans, (a + g - 1) / g * ((a + g - 1) / g * g + b - a));
        cout << ans << '\n';
    }
    return 0;
}