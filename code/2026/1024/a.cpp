
#include<bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    ios::sync_with_stdio(false);
    int n; cin >> n;
    if(n <= 4) { cout << -1; return 0; }
    for(int i = 1; i <= n; i += 2) cout << i << ' ';
    for(int i = 2; i <= n; i += 2) cout << i << ' ';
    cout << endl;
    for(int i = 3; i <= n; i += 2) cout << i << ' '; cout << 1 << ' ';
    for(int i = 4; i <= n; i += 2) cout << i << ' '; cout << 2;
    return 0;
}