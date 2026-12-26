#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
int n,q,l,r,cnt,val[N],dis[N],sum[N];
void init()
{
    sort(val + 1,val + n + 1);
    for(int i = 1;i < n;++i) 
        if(val[i + 1] != val[i]) dis[++cnt] = val[i + 1] - val[i] - 1;
    sort(dis + 1,dis + cnt + 1);
    for(int i = 1;i <= cnt;++i) sum[i] = sum[i - 1] + dis[i];
}
int work(int x)
{
    int pos = upper_bound(dis + 1,dis + cnt + 1,x) - dis - 1;
    return cnt + 1 + sum[pos] + (cnt + 1 - pos) * x;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i <= n;++i) cin>>val[i];
    init();
    cin>>q;
    while(q--) {
        cin>>l>>r;
        cout<<work(r - l)<<" ";
    }
        
    return 0;
}