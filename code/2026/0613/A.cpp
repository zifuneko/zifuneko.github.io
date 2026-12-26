
#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main()
{
    ios::sync_with_stdio(false);
    int T; cin >> T;
    while(T--) {
        int n, m; cin >> n >> m;
        vector<int> a(n + 1), s(n + 1);
        for(int i = 1; i <= n; ++i) cin >> a[i];
        for(int i = 1; i <= n; ++i) cin >> s[i];
        for(int i = 1; i <= n; ++i) {
            int mas = (250 - s[i]) * (a[i] / 250);
            if(max(3 * a[i] / 10, mas) < m) { cout << 0 << ' '; continue; }
            if(3 * a[i] / 10 >= m) { cout << "inf" << ' '; continue; }
            cout << (mas - m) / 50 + 1 << ' ';
        }
        cout << endl;
    }
    return 0;
}
