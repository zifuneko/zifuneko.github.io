#include<bits/stdc++.h>
using namespace std;
#define int unsigned int

signed main()
{
    freopen("b.out", "w", stdout);
    // int T; cin >> T;
    int k=0; while(k++ <= 1024)
    {
        // int n; cin >> n;
        int n = k; int ans = 0;
        for(int i=0; i<=n; i++)
            for(int j=0; j<=n; j++)
                if((i ^ j) == n) ans = max(ans, i+j);
        cout << k;
        bitset<10> bits(k);
        cout << "(" << bits << "):  ";
        cout << ans << endl;
    }
    return 0;
}