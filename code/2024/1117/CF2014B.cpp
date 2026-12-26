
#include<bits/stdc++.h>
using namespace std;

void solve()
{
    int n, k;
    cin >> n >> k;
    int ans=0;
    if(n % 2 == 1 && (n-k) % 2 == 1) ans = (n - (n-k+1) +1) /2;
    else ans = (n - (n-k+1)) /2;
    if(ans % 2 == 0) cout << "YES" << endl;
    else cout << "NO" << endl;
}

int main()
{
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
