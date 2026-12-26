
#include<bits/stdc++.h>
using namespace std;

signed main()
{
    int n, m, r, c;
    cin >> n >> m >> r >> c;
    int a, b, e, d;
    cin >> a >> b >> e >> d;
    int x = (abs(a-e)+1);
    int y = (abs(b-d)+1);

    int ans = 1;
    if(r > x) ans *= 1;
    else if(x % r == 0) ans *= (x / r);
    else ans *= (x / r) + 1;
    if(c > y) ans *= 1;
    else if(y % c == 0) ans *= (y / c);
    else ans *= (y / c) + 1;
    cout << ans;
    return 0;
}