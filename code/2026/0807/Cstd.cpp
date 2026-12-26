
#include<bits/stdc++.h>
using namespace std;

signed main() {
    int n; cin >> n;
    vector<int> a(n);
    for(int i = 0; i < n; i++) cin >> a[i];
    sort(a.begin(), a.end());
    int ans = 0;
    for(int k = n - 1; k >= 0; k--) {
        if(a[k] - 1 <= ans) break;
        vector<int> tmp;
        for(int i = 0; i < n; i++) if(i != k) tmp.push_back(a[i] % a[k]);
        sort(tmp.begin(), tmp.end());
        ans = max(ans, (tmp[tmp.size() - 1] + tmp[tmp.size() - 2]) % a[k]);
        for(int i = 0; i < n; i++) {
            auto it = upper_bound(tmp.begin(), tmp.end(), a[k] - 1 - a[i]);
            if(it != tmp.begin()) {
                --it;
                ans = max(ans, a[i] + (*it));
            }
        }
    }
    cout << ans;
    return 0;
}