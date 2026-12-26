
#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    ios::sync_with_stdio(false);
    int t; cin >> t;
    while(t--) {
        int n; cin >> n;
        vector<int> a(n);
        for(int i = 0; i < n; i++) cin >> a[i];
        vector<pair<int, int>> stk;
        for(int i = n - 1; i >= 0; i--) {
            int sum = a[i];
            while(!stk.empty() && sum > stk.back().first)
                sum += stk.back().second, stk.pop_back();
            stk.push_back({a[i], sum});
        }
        int ans = 0;
        for(auto [t, s] : stk) ans = max(ans, s);
        cout << ans << endl;
    }
    return 0;
}