#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 * 8 + 5;
int a[N], b[12] = {0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0};
int c[5][N], q[5][N];
int main()
{
    int T; cin >> T;
    while(T--) {
        int e; cin >> e;
        string s; cin >> s;
        int n = s.size();
        for (int i = 0; i < s.size(); i++) {
            a[i + 1] = s[i] - '0';
            a[i + n + 1] = s[i] - '0';
        }
        for (int i = 1; i <= n; i++)
        {
            int flag = 0;
            if (a[i] == 0) {
                for (int u = 0; u < 12; u++) {
                    if (a[i + u] == b[u]) continue;
                    flag = 1; break;
                } if (flag == 0) {
                    c[i % 4][1]++;
                    c[i % 4][i]--;
                    c[i % 4][i + 12]++;
                }
            }
        }
        for(int i = 1; i <= n; i++) {
            q[0][i] = q[0][i - 1] + c[0][i];
            q[1][i] = q[1][i - 1] + c[1][i];
            q[2][i] = q[2][i - 1] + c[2][i];
            q[3][i] = q[3][i - 1] + c[3][i];
        }
        int ans = 0;
        for(int i = 1; i <= n; i++)
            if(q[i % 4][i]) ans++;
        cout << ans << endl;
    }
    return 0;
}