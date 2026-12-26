#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 200010
int n,x,y,val[N],ans[N],num[N],cost[N],sum,maxx;
vector<int> edge[N];

void dfs1(int u,int pre)
{
    num[u] = val[u];
    for(auto v : edge[u])
        if(v != pre) {
            dfs1(v,u);
            num[u] += num[v];
            cost[u] += cost[v] + num[v];
        }
}
 
void dfs2(int u,int pre)
{
    maxx = max(maxx,ans[u]);
    for(auto v : edge[u])
        if(v != pre) {
            ans[v] = ans[u] + (sum - num[v]) - num[v];
            dfs2(v,u);
        }
}
 
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i <= n;++i) cin>>val[i],sum += val[i];
    
    for(int i = 1;i < n;++i) {
        cin>>x>>y;
        edge[x].push_back(y);
        edge[y].push_back(x);
    }
    
    dfs1(1,0);
    
    ans[1] = cost[1];
    
    dfs2(1,0);
    
    cout<<maxx<<endl;
    
    return 0;
}