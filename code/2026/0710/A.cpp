#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e5 + 5;
int a[N];
signed main() {
    int n, k; cin >> n >> k;
    for(int i = 1; i <= n; i++) cin >> a[i];
    cout << accumulate(a + 1, a + n + 1, 0);
    return 0;
}