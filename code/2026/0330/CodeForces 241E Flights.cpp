#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 5010
int n,m,x[N],y[N],state[N],dis[N],cnt[N];
bool vis[N];
struct Edge {int v,id;};
vector<Edge> edge[N];
void dfs(int u,int w)
{
    vis[u] = true;
    for(auto [v,id] : edge[u]) {
        state[id] |= w;
        if(vis[v] == false) dfs(v,w);
    }
}
bool SPFA(int start)
{
    queue<int> sk;

    for(int i = 1;i <= n;++i) dis[i] = 1e17;

    dis[start] = -1;
    vis[start] = true;

    sk.push(start);
    while(sk.empty() == false) {
        int u = sk.front();
        sk.pop();
        vis[u] = false;
        for(auto [v,w] : edge[u])
            if(dis[v] > dis[u] + w) {
                dis[v] = dis[u] + w;
                cnt[v] = cnt[u] + 1;
                if(cnt[v] >= n) return false;
                if(vis[u] == false) sk.push(v),vis[v] = true;
            }
    }

    return true;
}
bool work()
{
    for(int i = 1;i <= m;++i) edge[x[i]].push_back({y[i],i});
    dfs(1,1);
    for(int i = 1;i <= n;++i) edge[i].clear(),vis[i] = false;
        
    for(int i = 1;i <= m;++i) edge[y[i]].push_back({x[i],i});
    dfs(n,2);
    for(int i = 1;i <= n;++i) edge[i].clear(),vis[i] = false;

    for(int i = 1;i <= m;++i)
        if(state[i] == 3) edge[y[i]].push_back({x[i],2}),edge[x[i]].push_back({y[i],-1});

    return SPFA(1);
}
signed main() 
{
    ios::sync_with_stdio(false);

    cin>>n>>m;
    for(int i = 1;i <= m;++i) cin>>x[i]>>y[i];
    
    if(work() == false) cout<<"No"<<endl;
    else {
        cout<<"Yes"<<endl;
        for(int i = 1;i <= m;++i) cout<<(state[i] == 3 ? dis[x[i]] - dis[y[i]] : 1)<<endl;
    }

    return 0;
}