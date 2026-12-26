#include <bits/stdc++.h>
using namespace std;

signed main()
{
    cin.tie(0)->ios::sync_with_stdio(false);
    int T; cin >> T;
    while(T--) {
        int n, k; cin >> n >> k;
        string s; cin >> s;
        int flag = 0;
        for(int i = 0; i < k; i++) {
            int cnt = 0;
            for(int j = i; j < n; j += k) cnt += (s[j] == '1');
            if(cnt % 2 == 1) { flag = 1; break; }
        }
        cout << (flag ? "No" : "Yes") << endl;
    }
    return 0;
}