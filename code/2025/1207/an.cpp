#include<bits/stdc++.h>
using namespace std;
#define int unsigned int

signed main()
{
    // freopen("b.out", "w", stdout);
    int T; cin >> T;
    while(T--)
    {
        int n; cin >> n;
        // int n = k;
        int ans = 0;
        for(int i=1; i<=n; i++)
            for(int j=1; j<=n; j++)
                if((i ^ j) == n) ans = max(ans, i+j);
        cout << ans << endl;
    }
    return 0;
}