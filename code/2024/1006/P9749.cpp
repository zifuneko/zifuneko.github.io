
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 1e5+5;
const int INF = 1e15+5;
int v[MAX], a[MAX], d;

signed main()
{
    freopen("P9749.in", "r", stdin);
    int n;
    cin >> n >> d;
    for(int i=1; i<=n-1; i++) cin >> v[i];

    int ans=0, dis=0, m=INF;
    for(int i=1; i<n; i++)
    {
        cin >> a[i];
        dis += v[i];
        m = min(m, a[i]);
        if(dis > 0)
        {
            ans += (dis + d-1) /d * m;
            dis -= (dis + d-1) /d * d;
        }
    }
    cout << ans;
    return 0;
}
