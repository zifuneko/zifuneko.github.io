#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
int t,n,val[N],basis[N],ans;
void add(int x,int w)
{
    for(int i = 60;i >= 0;--i)
        if((x & (1ll << i)) == 0) continue;
        else if(basis[i] > 0) x ^= basis[i];
        else {basis[i] = x;break;}
    if(x == 0) ans += w; 
}
signed main()
{
    ios::sync_with_stdio(false);
    
    cin>>n;
    for(int i = 1;i <= n;++i) cin>>val[i];
    sort(val + 1,val + n + 1,greater<int>());
    for(int i = 1;i <= n;++i) add(val[i],val[i]);
    cout<<ans<<endl;
    
    return 0;
}