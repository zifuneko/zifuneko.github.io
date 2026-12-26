
#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    int t; cin >> t;
    while (t--) 
    {
        int n, a, b; cin >> n >> a >> b;
        if(a * 3 <= b) cout << n * a << endl;
        else {
            if((n % 3) * a > b) cout << (n / 3) * b + b << endl;
            else cout << (n / 3) * b + (n % 3) * a << endl;
        }
    }

    return 0;
}