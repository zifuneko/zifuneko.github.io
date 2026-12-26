#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef unsigned long long ull;
int n,a[50005],q,lt,rt,s[50005],st[50005][30],lg[50005];
void init()
{
    for (int i=1;i<=n;i++) st[i][0]=s[i],lg[i+1]=lg[(i+1)>>1]+1;
    for (int j=1;(1<<j)<=n;j++)
        for (int i=1;i+(1<<j)-1<=n;i++)
            st[i][j]=max(st[i][j-1],st[i+(1<<(j-1))][j-1]);
}
int ask(int l,int r)
{
    int x=lg[r-l+1];
    return max(st[l][x],st[r-(1<<x)+1][x]);
}
signed main()
{
    freopen("query.in","r",stdin);
    freopen("query.out","w",stdout);
    scanf("%lld",&n);
    for (int i=1;i<=n;i++) scanf("%lld",&a[i]),s[i]=s[i-1]+a[i];
    init();
    scanf("%lld",&q);
    while (q--)
    {
        ull ans=0;
        scanf("%lld%lld",&lt,&rt);
        for (int i=1;i<=n;i++)
        {
            int mx=-1e18;
            ull mm;
            for (int l=max(1ll,i-rt+1);l<=i;l++)
            {
                int rl=max(i,l+lt-1),rr=min(n,l+rt-1);
                if (rl>rr) continue;
                mx=max(mx,ask(rl,rr)-s[l-1]);
            }
            mm=mx,mm*=i,ans^=mm;
        }
        printf("%llu\n",ans);
    }
    return 0;
}
// 15pt