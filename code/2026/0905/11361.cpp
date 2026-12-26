#include<bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    
    int T; cin >> T;
    while(T--) {
        int n; cin >> n;
        string s1, s2, t1, t2;
        cin >> s1 >> s2 >> t1 >> t2;
        int r1 = -1, r2 = -1, ans = 0;
        vector<int> n1(2, 0), n2(2, 0);
        while(r1 < n - 1 || r2 < n - 1) {
            while(t1[++r1] == '1') n1[s1[r1] - '0']++;
            if(r1 < n - 1) n1[s1[++r1] - '0']++;
            ans += min(n1[0], n2[0]),
            ans += min(n1[1], n2[1]);
            n1[0] -= min(n1[0], n2[0]),
            n2[0] -= min(n1[0], n2[0]),
            n1[1] -= min(n1[1], n2[1]),
            n2[1] -= min(n1[1], n2[1]);
            if(r1 < r2) n1[0] = n1[1] = 0;
            else if(r2 < r1) n2[0] = n2[1] = 0;
            else n1[0] = n1[1] = 0, n2[0] = n2[1] = 0;

            while(t2[++r2] == '1') n2[s2[r2] - '0']++;
            if(r2 < n - 1) n2[s2[++r2] - '0']++;
            ans += min(n1[0], n2[0]),
            ans += min(n1[1], n2[1]);
            n1[0] -= min(n1[0], n2[0]),
            n2[0] -= min(n1[0], n2[0]),
            n1[1] -= min(n1[1], n2[1]),
            n2[1] -= min(n1[1], n2[1]);
            if(r1 < r2) n1[0] = n1[1] = 0;
            else if(r2 < r1) n2[0] = n2[1] = 0;
            else n1[0] = n1[1] = 0, n2[0] = n2[1] = 0;
        }
        cout << ans << "\n";
    }
    return 0;
}