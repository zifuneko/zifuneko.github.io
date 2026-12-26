#include<bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    freopen("A.out", "w", stdout);
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    for(int a = 1; a <= 50; a++) 
        for(int b = 1; b <= 50; b++) {
        cout << a << ' ' << b << ' ';
        for(int x = a + b + 1; ; x++)
            if(x % a == b % a && x % b == a % b) {
                cout << x << ' ' << x*1.0 / a << ' ' << x *1.0 / b << ' ' << __gcd(a, b) << '\n';
                break;
            }
    }
    return 0;
}