#include <bits/stdc++.h>
using namespace std;

const int MAX = 6e3 + 5;
int minpos[MAX][MAX], maxpos[MAX][MAX];
const int INF = 1e9;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n + 1);
        for(int i = 1; i <= n; i++) cin >> a[i];
        for(int i = 1; i <= n; i++)
            for(int j = 1; j <= n; j++)
                minpos[i][j] = INF, maxpos[i][j] = -INF;
        for(int l = 1; l <= n; l++) {
            vector<int> vis(n + 1, 0);
            int mins = n + 1, maxs = 0;
            for(int r = l; r <= n; r++) {
                if(vis[a[r]]) break;
                vis[a[r]] = 1;
                mins = min(mins, a[r]);
                maxs = max(maxs, a[r]);

                int len = r - l + 1;
                if(maxs - mins + 1 == len)
                    minpos[len][mins] = min(minpos[len][mins], l),
                    maxpos[len][mins] = min(minpos[len][mins], l);
            }
        }
        int ans = 0; for(int len = n / 2; len >= 1; len--) {
            bool flag = 0;
            for(int i = 1; i + 2 * len - 1 <= n; i++) {
                if(maxpos[len][i] == INF) continue;
                if(maxpos[len][i + len] == INF) continue;
                if(maxpos[len][i] - minpos[len][i + len] >= len) {flag = 1; break;}
                if(maxpos[len][i + len] - minpos[len][i] >= len) {flag = 1; break;}
            }
            if(flag == 1) {ans = len; break;}
        }
        cout << ans << endl;
}}
