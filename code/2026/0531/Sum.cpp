#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
    int n, k, p;
    cin >> n >> k >> p;
    set<int> s; s.insert(0);
    vector<int> v(n + 1), q(n + 1);
    int ans = 1e18 + 1;
    for(int i = 1; i <= n; i++)
    {
        cin >> v[i];
        q[i] = q[i - 1] + v[i];
        q[i] %= p;
        if(q[i] >= k) ans = min(ans, q[i] - (*--s.upper_bound(q[i] - k)));
        else ans = min(ans, q[i] + p - (*--s.upper_bound(q[i] + p - k)));
        s.insert(q[i]);
    }
    cout << ans << endl;
    return 0;
}