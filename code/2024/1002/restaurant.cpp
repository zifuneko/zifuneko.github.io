
#include<bits/stdc++.h>
using namespace std;
#define int long long

int a[(int)1e5+5];
int b[(int)1e5+5];
signed main()
{
    freopen("restaurant1.in", "r", stdin);
//    freopen("restaurant.out", "w", stdout);
    int n, m, l, r;
    cin >> n >> m >> l >> r;
    for(int i=1; i<=n; i++) cin >> a[i];
    for(int i=1; i<=m; i++) cin >> b[i];
    sort(a+1, a+n+1);
    a[n+1] = 1e9+7;

    int ans=0;
    for(int i=1; i<=m; i++)
        ans += upper_bound(a+1, a+n+1, r-b[i]) - lower_bound(a+1, a+n+1, l-b[i]);
    cout << ans;
    return 0;

}
