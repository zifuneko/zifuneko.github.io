#include <bits/stdc++.h>
using namespace std;
#define int unsigned long long

const int MOD = 998244353;
signed main()
{
    int T; cin >> T;
    vector<int> po(20);
    po[0] = 1; for(int i = 1; i <= 19; i++) po[i] = po[i - 1] * 10;
    while(T--)
    {
        int N, M, ans = 0; 
        cin >> N >> M;
        for(int k = 1; k <= 19; k++)
        {
            if(po[k - 1] > N) break;
            int cntX = N / (M / __gcd(M, po[k] - 1));
            int cntY = min(N, po[k] - 1) - po[k - 1] + 1;
            ans += (__int128)cntX * cntY % MOD;
            ans %= MOD;
        }
        cout << ans << endl;
    }
    return 0;
}

