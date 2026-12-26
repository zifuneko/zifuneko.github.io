
#include<bits/stdc++.h>
using namespace std;

signed main()
{
    int n, bef=0, ans=0; cin >> n;
    for(int i=1; i<=n; i++)
    {
    	int x; cin >> x;
    	if(i == 1) {bef = x; continue;}
    	if(bef % 2 != x % 2) ans ++;
    	bef = x;
    }
    cout << ans;
    return 0;
}