
#include<bits/stdc++.h>
using namespace std;
#define int long long

int __lcm(int a, int b) {return a*b / __gcd(a, b);}
signed main()
{
    freopen("pair2.in", "r", stdin);
//    freopen("pair2.out", "w", stdout);
    int l, r;
    cin >> l >> r;

    int ans=0;
    for(int i=l; i<=r; i++)
        for(int j=1; j<=log(r); j++)
        {
            if(j == 1) ans ++;
            else if(i % j == 0)
                if(i/j >= l &&  i <= r)
                    ans++;
            else if(i >= l && i * j <= r) ans ++;
        }


    cout << ans;
    return 0;
}
