#include<bits/stdc++.h>
using namespace std;

int main()
{
    long long a,b;
    long long ans=1;
    cin >> a >> b;
    while(b)
    {
        if(b & 1) ans *= a;
        a *= a;
        b >>= 1;
        if(ans > 1e9 && a > 1e9)
        {
            cout << -1;
            return 0;
        }
    }
    cout << ans;
    return 0;
}
