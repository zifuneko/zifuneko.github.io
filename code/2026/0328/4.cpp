
#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MOD = 998244353;

signed main()
{
    int T; cin >> T;
    while(T--)
    {
        int x, y; cin >> x >> y;
        y++;

        int ans = 0;
        while(x > 0) {
            if(x <= y) { ans = (ans + x) % MOD; break; }
            ans = (ans + y) % MOD;
            x /= y;
        }

        cout << ans << endl;
    }
}