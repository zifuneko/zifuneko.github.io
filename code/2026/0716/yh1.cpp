
#include <bits/stdc++.h>
#define int long long
using namespace std;

int change(string s) {
    for(int i = 0; i < s.size() - 1; i++) 
        if(s[i] == '1' && s[i + 1] == '0' && s[i - 1] != '0')
            return s.size() - i;
    return 0;
}

signed main() {
    // freopen("ternary2.in", "r", stdin);
    // freopen("ternary.out", "w", stdout);
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int c, t; cin >> c >> t;
    while(t--) {
        int n, q; cin >> n >> q;
        string s; cin >> s;
        int ans = change(s);
        for(int i = 1; i <= q; i++) {
            int l, r; cin >> l >> r;
            for(int j = l - 1; j <= r - 1; j++) 
                if(s[j] == '1') s[j] = '0'; else s[j] = '1';
            int d = change(s);
            ans ^= (i + 1) * d;
        }
        cout << ans << "\n";
    }
    return 0;
}
