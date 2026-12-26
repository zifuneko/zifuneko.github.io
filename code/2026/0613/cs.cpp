
#include <bits/stdc++.h>
using namespace std;
#define int long long


signed main()
{
    ios::sync_with_stdio(false);

    int T, c; cin >> T >> c;
    while(T--) {
        int n, m, q;
        cin >> n >> m >> q;
        vector<int> l(n), a(m);
        for(int i = 0; i < n; i++) cin >> l[i];
        for(int i = 0; i < m; i++) cin >> a[i];
        vector<int> siz(n);
        siz[n - 1] = 1;
        for(int i = n - 2; i >= 0; i--) siz[i] = siz[i + 1] * l[i + 1];
        while(q--) {
            int op; cin >> op;
            if(op == 1) {
                int v; cin >> v;
                int s = 0; for(int i = 0; i < n; i++) {
                    int x; cin >> x;
                    s += x * siz[i];
                } a[s] = v;
            } else {
                int k; cin >> k;
                int base = 0;
                for(int i = 0; i < n - 1; i++) {
                    int x; cin >> x;
                    if(i < k) base += x * siz[i];
                    else base += x * siz[i + 1];
                }
                int ans = 0;
                for(int i = 0; i < l[k]; i++)
                    ans += a[base], base += siz[k];
                cout << ans << endl;
            }
        }
    }

    return 0;
}
