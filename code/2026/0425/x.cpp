#include<bits/stdc++.h>
#define int long long
using namespace std;
int n, t, m, p[100010], a[100010];
vector<int> mp[100010];
const long long mod = 1e9 + 7;

int dfs(int x, int f) {
    int o = 0;
    for (auto v : mp[x]) {
        if (v != f) {
            o += dfs(v, x);
        }
    }
    o++;
    a[x] = o * (n - o);
    return o;
}

signed main() {
    cin >> t;
    while (t--) {
        cin >> n;
        for (int i = 1; i <= n; i++) {
            mp[i].clear();
        }
        int ans = 0;
        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            mp[u].push_back(v);
            mp[v].push_back(u);
        }
        cin >> m;
        for (int i = 1; i <= m; i++) {
            cin >> p[i];
        }
        dfs(1, 0);
        if (n > 1) {
            sort(a + 1, a + n);
        }
        sort(p + 1, p + m + 1);
        if (m <= n - 1) {
            for (int i = m; i >= 1; i--) {
                ans += a[n - m + i - 1] * p[i];
                ans %= mod;
            }
            for (int i = n - m; i >= 1; i--) {
                ans += a[i];
                ans %= mod;
            }
            cout << ans << endl;
        } else {
            int extra = m - (n - 1);

            long long te = 1;
            for (int i = m; i >= m - extra; i--) {
                te = te * p[i] % mod;
            }
            int j = n - 1;
            ans = (ans + a[j] % mod * te % mod) % mod;
            j--;
            for (int i = m - extra - 1; i >= 1; i--) {
                ans = (ans + a[j] % mod * p[i] % mod) % mod;
                j--;
            }

            cout << ans << endl;
        }
    }
    return 0;
}