
#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    mt19937 rnd(time(0));
    
    int n = 20;
    cout << "1 1\n"; // c t;
    cout << n << ' ' << 0 << "\n";
    for(int i = 1; i <= n; i++) cout << rnd() % 2;
    return 0;
}
