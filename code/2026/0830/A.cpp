#include<bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    // ifstream cin("num.in");
    // ofstream cout("num.out");
    freopen("num.in", "r", stdin);
    freopen("num.out", "w", stdout);
    int B, q, sum = 0;
    cin >> B >> q;
    vector<int> a(B), f(B);
    for(int i = 0; i < B; i++) cin >> a[i], sum += i * a[i];
    if(sum % (B - 1)) a[sum % (B - 1)]--;
    f[0] = a[0];
    for(int i = 1; i < B; i++) f[i] = f[i - 1] + a[i];
    while(q--) {
        int k; cin >> k;
        if(k >= f[B - 1]) cout << -1 << "\n";
        else cout << upper_bound(f.begin(), f.end(), k) - f.begin() << "\n";
    }
    return 0;
}