#include <bits/stdc++.h>
using namespace std;
#define int long long
constexpr int MOD=998244353;
struct Node{int a,w,id;}b[5005];
int c,t,n,m,book[5005],a[5005],ans;
bool cmp(Node a,Node b)
{
    double ia=(double)(a.a)/a.w,ib=(double)(b.a)/b.w;
    if (ia!=ib) return ia>ib;
    if (a.a!=b.a) return a.a>b.a;
    return a.id<b.id;
}
int dfs(int x)
{
    if (x>n)
    {
        for (int i=1;i<=n;i++) b[i]={a[i],book[i],i};
        sort(b+1,b+n+1,cmp);
        int mm=m,sum=0;
        for (int i=1;i<=n;i++) if (mm>=b[i].w) mm-=b[i].w,sum+=b[i].a;
        vector<int> dp(m+1);
        for (int i=1;i<=n;i++) for (int j=m;j>=b[i].w;j--) dp[j]=max(dp[j],dp[j-b[i].w]+b[i].a);
        return dp[m]==sum;
    }
    int res=0;
    book[x]=1,res=(res+dfs(x+1))%MOD;
    book[x]=2,res=(res+dfs(x+1))%MOD;
    return res;
}
signed main()
{
    freopen("sale.in","r",stdin);
    freopen("sale.out","w",stdout);
    scanf("%lld%lld",&c,&t);
    if (c<=6)
    {
        while (t--)
        {
            scanf("%lld%lld",&n,&m);
            for (int i=1;i<=n;i++) scanf("%lld",&a[i]);
            printf("%lld\n",dfs(1));
        }
    }
    else if (c==7||c==8||c==9||c==14||c==15)//
    {
        while (t--)
        {
            ans=1;
            scanf("%lld%lld",&n,&m);
            for (int i=1;i<=n;i++) scanf("%lld",&a[i]);
            for (int i=1;i<=n;i+=2) ans=ans*2%MOD;
            printf("%lld\n",ans);
        }
    }
    else if (c==18)
    {
        while (t--)
        {
            scanf("%lld%lld",&n,&m);
            for (int i=1;i<=n;i++) scanf("%lld",&a[i]);
            ans=1;
            for (int i=1;i<=n;i++) ans=ans*2%MOD;
            printf("%lld\n",ans);
        }
    }
    return 0;
}
// 20pt+4pt