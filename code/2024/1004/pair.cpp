
#include<bits/stdc++.h>
using namespace std;
#define int long long

int __lcm(int a, int b) {return a*b / __gcd(a, b);}
signed main()
{
    freopen("pair.in", "r", stdin);
    freopen("pair.out", "w", stdout);
    int l, r;
    cin >> l >> r;

    int ans=0;
    for(int i=l; i<=r; i++)
        for(int j=l; j<=r; j++)
            if(__gcd(i, j) >= l &&  __lcm(i, j) <= r)
                ans++;
    cout << ans;
    return 0;
}
