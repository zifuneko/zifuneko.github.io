
#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 1e7;

bool p[N+5];
void prime()
{
    p[1] = 1;
	for(int i=2; i*i<=N; i++)
	{
	    if(p[i] == 0)
	        for(int j=i*i; j<=N; j+=i)
	        	p[j] = 1;
	}
}

signed main()
{
    int l, r, ans=0;
    cin >> l >> r;

    prime();
    for(int i=2; i<=r; i++)
    {
        if(p[i] == 0)
            for(int j=i; j<=r; j*=i)
                if(j >= l) ans ++;
    }
    if(l == 1) ans++;
    cout << ans;

    return 0;
}
