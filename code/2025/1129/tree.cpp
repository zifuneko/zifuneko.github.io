#include <bits/stdc++.h>
using namespace std;
#define int long long
int t,n,m,p,d[8005],a[8005],ans;
vector<int> mp[8005];
void dfs(int x,int dep)
{
    d[x]=dep;
    for (auto i:mp[x]) dfs(i,dep+1);
}
void dp(int x)
{
    if (mp[x].size()==0) a[x]=1;
    for (auto i:mp[x]) dp(i),a[x]=max(a[x],a[i]+1);
}
signed main()
{
    freopen("tree.in","r",stdin);
    freopen("tree.out","w",stdout);
    scanf("%lld",&t);
    while (t--)
    {
        ans=0;
        for (int i=1;i<=n;i++) a[i]=0;
        for (int i=1;i<=n;i++) mp[i].clear();
        scanf("%lld%lld",&n,&m);
        for (int i=2;i<=n;i++) scanf("%lld",&p),mp[p].push_back(i);
        dfs(1,0),dp(1);
        for (int i=1;i<=n;i++) ans+=a[i];
        printf("%lld\n",ans);
    }
    return 0;
}
// 0pt :)
/*
zhe'ci'zong'neng'shang'mi'huo'xing'wei'da'shang'le'ba,sui'ran'ye'mei'you'hen'chou'xiang.

And in that light, I find deliverance. -- Aegleseeker

Dear Judge,
I'm ***, a student deeply interested in OI. You are so beautiful and handsome, so please give me more scores. Thank you!
*/