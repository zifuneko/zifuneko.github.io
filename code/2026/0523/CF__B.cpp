
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while (t--) 
    {
        string s; cin >> s;
        int ans = 0, n = s.size();
        for(int i = 0; i < n; i++) if(s[i] == '4') ans++;

        vector<int> pre(n + 1, 0), suf(n + 1, 0);
        for(int i = 0; i < n; i++) pre[i + 1] = (s[i] == '1' || s[i] == '3') + pre[i];
        for(int i = n - 1; i >= 0; i--) suf[i] = (s[i] == '2') + suf[i + 1];
        
        int cnt = INT_MAX;
        for(int i = 0; i < n; i++) cnt = min(cnt, pre[i] + suf[i + 1]);
        ans += cnt;
        
        cout << ans << endl;
    }

    return 0;
}