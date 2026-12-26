#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2e5 + 5;
int n, a[N], t[N];
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n;
    for(int i = 1; i <= n; i++) cin >> a[i];
    int ans = 0;
    for(int i = 1; i <= n; i++) {
        if(a[i] != a[i - 1]) ans += i - 1 - t[a[i]];
        t[a[i]]++;
    } cout << ans + 1;
    return 0;
}