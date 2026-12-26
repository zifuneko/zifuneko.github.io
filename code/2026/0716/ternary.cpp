
#include <bits/stdc++.h>
#define int long long
using namespace std;

int change(string s) {
    int flag = 0, k = 0;
    string a;
    a += s[0]; a += s[1];
    do {
        flag = 0;
        for(int i = 2; i < s.size(); i++) {
            if(s[i - 2] == '0') a += s[i];
            else a += s[i - 1];
            if(s[i] != a[i]) flag = 1;
        } s = a; a = "";
        a += s[0]; a += s[1];
        if(flag) ++k;
        cout << s << " " << flag << "\n";
    } while(flag);
    return k;
}

signed main() {
    // freopen("ternary2.in", "r", stdin);
    // freopen("ternary.out", "w", stdout);
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int c, t; cin >> c >> t;
    while(t--) {
        int n, q; cin >> n >> q;
        string s; cin >> s;
        cout << "\n******************************\n";
        int ans = change(s);
        cout << ans << "\n------------------------------" << '\n';
        for(int i = 1; i <= q; i++) {
            int l, r; cin >> l >> r;
            for(int j = l - 1; j <= r - 1; j++) 
                if(s[j] == '1') s[j] = '0'; else s[j] = '1';
            int d = change(s);
            ans ^= (i + 1) * d;
            cout << d << "\n------------------------------" << '\n';
        }
        cout << ans << "\n";
    }
    return 0;
}
