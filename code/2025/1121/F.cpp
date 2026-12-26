#include<bits/stdc++.h>
using namespace std;

int a[365][365];
signed main()
{
    int n; cin >> n;
    memset(a, 0x3f, sizeof(a));
    for(int i=1; i<=n; i++)
    {
        int r, b, c;
        cin >> r >> b >> c;
        a[b][c] = min(a[b][c], r);
    }
    int ans = 0;
    for(int i=0; i<360; i++)
        for(int j=0; j<360; j++)
            if(a[i][j] != 0x3f3f3f3f)
                ans = max(ans, a[i][j]);
    cout << ans;
    return 0;
}