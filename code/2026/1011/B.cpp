
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 5e3 + 5;
int a[N], b[N], q[N], p[N], f[N][N];
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int T; cin >> T;
    while(T--) {
        int n, m; cin >> n >> m;
        for(int i = 1; i <= n; i++) cin >> a[i], p[i] = p[i - 1] + a[i];
        for(int i = 1; i <= m; i++) cin >> b[i], q[i] = q[i - 1] + b[i];
        if(p[n] != q[m]) { cout << -1 << '\n'; continue; }
        for(int i = 1; i < n; i++)
            for(int j = 1; j < m; j++)
                if(p[i] == q[j]) f[i][j] = f[i - 1][j - 1] + 1;
                else f[i][j] = max(f[i - 1][j], f[i][j - 1]);
        cout << n + m - 2 - 2 * f[n - 1][m - 1] << '\n';
        memset(p, 0, sizeof p);
        memset(q, 0, sizeof q);
        memset(f, 0, sizeof f);
    }
    return 0;
}