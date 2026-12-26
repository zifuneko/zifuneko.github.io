#include <bits/stdc++.h>
using namespace std;
#define int long long
struct Node{int x,y;}a[100005];
struct Nd
{
    int num,id;
    bool operator<(const Nd &a)const{return this->num>a.num;}
};
int n,m,mn=1000000000000000010,d,ans,x[100005],y,dp[100005],s[100005];
bool book[100005];
bool cmp(Node a,Node b){return a.x<b.x;}
priority_queue<Nd> q;
signed main()
{
    freopen("candy.in","r",stdin);
    freopen("candy.out","w",stdout);
    scanf("%lld%lld",&n,&m);
    if (n<=1000 && m<=10000)
    {
        for (int i=1;i<=n;i++) scanf("%lld%lld",&x[i],&y),s[i]=x[i]+y;
        for (int i=1;i<=n;i++) for (int j=m;j>=x[i];j--) dp[j]=max(dp[j],dp[j-x[i]]+1);
        for (int i=1;i<=n;i++) for (int j=s[i];j<=m;j++) dp[j]=max(dp[j],dp[j-s[i]]+2);
        printf("%lld",dp[m]);
        return 0;
    }
    for (int i=1;i<=n;i++) scanf("%lld%lld",&a[i].x,&a[i].y),mn=min(mn,a[i].x+a[i].y);
    d=mn/2,sort(a+1,a+n+1,cmp);
    for (int i=1;i<=n;i++)
    {
        if (a[i].x<=d && m>=a[i].x)
        {
            if (m>=mn && m-a[i].x<mn) continue;
            m-=a[i].x,ans++,book[i]=1;
        }
        else break;
    }
    ans+=m/mn*2,m%=mn;
    for (int i=1;i<=n;i++) q.push({book[i]?a[i].y:a[i].x,i});
    for (int i=1;i<=n;i++)
    {
        if (!q.empty() && m>=q.top().num)
        {
            Nd t=q.top();
            q.pop();
            m-=t.num,ans++;
            if (t.num==a[t.id].x) q.push({a[t.id].y,t.id});
            else q.push({a[t.id].x,t.id});
        }
        else break;
    }
    printf("%lld",ans);
    return 0;
}
// duo'gei'dian'fen'ba,qiu'qiu'le
// [70,100]pt