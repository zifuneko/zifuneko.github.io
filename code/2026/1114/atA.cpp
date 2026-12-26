#include<bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int B, R; cin >> B >> R;
    cout << (30 - B) * (30 - R);
    return 0;
}