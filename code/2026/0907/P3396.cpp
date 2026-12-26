#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1.5e5 + 5;
int a[N], t[1005][1005], B = 400;
signed main() {
    cin.tie(0)->ios::sync_with_stdio(0);
    int n, m; cin >> n >> m;
    // B = sqrt(n);
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int p = 1; p <= B; p++) // mod p
        for(int i = 1; i <= n; i += 1)
            t[p][i % p] += a[i];
    while(m--) {
        char cmd; int x, y;
        cin >> cmd >> x >> y;
        if(cmd == 'A') {
            if(x <= B) cout << t[x][y] << '\n';
            else {
                int res = 0;
                for(int i = y % x; i <= n; i += x)
                    res += a[i];
                cout << res << '\n';
            }
        } else {
            for(int p = 1; p <= B; p++)
                t[p][x % p] = t[p][x % p] - a[x] + y;
            a[x] = y;
        }
    }
    return 0;
}