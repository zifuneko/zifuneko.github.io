#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    int n; cin >> n;
    vector<int> d(n), t(n + 1), pre(n + 1, 0);
    for(int i = 1; i < n; i++) cin >> d[i];
    for(int i = 1; i <= n; i++) cin >> t[i];
    for(int i = 1; i < n; i++) pre[i + 1] = pre[i] + d[i];
    int s = 0, end = 1, num = 0, ans = 0;
    for(int i = 2; i <= n; i++) 
        if(t[i] == 0) {
            s = pre[i] - pre[end];
            num = i - end - 1;
            if(num) for(int j = end + 1; j < i; j++) 
                if((pre[j] - pre[end]) * (num + 1) != (j - end) * s) ans++;
            end = i;
        }
    cout << ans << endl;
    return 0;
}