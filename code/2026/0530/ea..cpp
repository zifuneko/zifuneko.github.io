#include <bits/stdc++.h>
using namespace std;
#define int unsigned long long

const int MOD = 998244353;
signed main()
{
    int T; cin >> T;
    vector<int> p(20);
    p[0] = 1; for(int i = 1; i <= 19; i++) p[i] = p[i - 1] * 10;
    while(T--)
    {
        int N, M, ans = 0; 
        cin >> N >> M;
        for(int k = 1; k <= 19; k++)
        {
            if(p[k - 1] > N) break;
            int cntX = N / (M / __gcd(M, p[k] - 1));
            int cntY = min(N, p[k] - 1) - p[k - 1] + 1;
            ans = (ans + (__int128)cntX * cntY % MOD) % MOD;
        }
        cout << ans << endl;
    }
    return 0;
}