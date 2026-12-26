
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 2e5 + 5;
int a[N];
signed main() {
    freopen("interval4.in", "r", stdin);
    freopen("interval.out", "w", stdout);
    int n, not0 = 0, sum = 0; cin >> n;
    for(int i = 1; i <= n; i++) {
        cin >> a[i];
        if(a[i]) not0++; 
        sum += a[i];
    }
    cout << min(not0, sum - n + 1);
    return 0;
}