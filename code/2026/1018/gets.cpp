#include<bits/stdc++.h>
using namespace std;
#define int long long
// f[i][j] 表示前 i 项且 A 工作了 j 个时间，B 工作的最短时间
const int N = 6e3 + 5;
int t1[N], t2[N], t3[N], f[5 * N];
signed main() {
    int n; cin >> n;
    for(int i = 1; i <= n; i++) cin >> t1[i] >> t2[i] >> t3[i];
    memset(f, 0x3f, sizeof(f));
    f[0] = 0;
    for(int i = 1; i <= n; i++)
        for(int j = n * 5; j >= 0; j--)  {
            if(t2[i] != 0) f[j] = f[j] + t2[i];
            else f[j] = INT_MAX;
            if(j >= t1[i] && t1[i] != 0) f[j] = min(f[j], f[j - t1[i]]);
            if(j >= t3[i] && t3[i] != 0) f[j] = min(f[j], f[j - t3[i]] + t3[i]);
        }
    int ans = 1e9;
    for(int i = 0; i <= n * 5; i++) 
        ans = min(ans, max(i, f[i]));
    cout << ans;
    return 0;
}