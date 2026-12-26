
#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    int T; cin >> T;
    while (T--) {
        string s; cin >> s;
        int cnt[30] = {0};
        for(char c : s) cnt[c - 'a']++;
        int mx = 0; for(int i = 0; i < 26; i++) mx = max(mx, cnt[i]);
        int nx = (s.size() + 1) / 2;
        if(mx > nx) { cout << "No" << endl; continue; }

        priority_queue<pair<int, char>> q; // 个数，字符
        for(int i = 0; i < 26; i++)
            if(cnt[i]) q.push({cnt[i], (char)(i + 'a')});

        string ans = "";
        while (!q.empty()) {
            auto [num, cr] = q.top(); q.pop();
            if(ans.empty() || ans.back() != cr) {
                ans += cr, num--;
                if(num) q.push({num, cr});
            } else {
                auto [num2, cr2] = q.top(); q.pop();
                ans += cr2, num2--;
                if(num2) q.push({num2, cr2});
                q.push({num, cr});
            }
        }
        cout << "Yes" << endl;
        cout << ans << endl;
    }

    return 0;
}