
#include<bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    // freopen("check4.in", "r", stdin);
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int T; cin >> T;
    while(T--) {
        int n; cin >> n;
        vector<int> a(n);
        for(int i = 0; i < n; i++) cin >> a[i];
        int flag = 0, pre = -1e10, sum = 0;
        for(int i = 0; i < n; i++) {
            if(i != n - 1 && a[i] > 0 && a[i + 1] > 0) { flag = 1; break;}
            if(a[i] <= 0) sum += a[i];
            else {
                if(pre == -1e10) pre = a[i];
                else if(-sum < min(pre, a[i])) { flag = 1; break; }
                pre = a[i], sum = 0;
            }
        }
        cout << (flag ? "NO" : "YES") << "\n";
    }
    return 0;
}