#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 201000
int n,m,op,x,y,w,dis[N],cnt[N];
bool vis[N];
struct Edge {int v,w;};
vector<Edge> edge[N];
bool SPFA(int start)
{
    queue<int> sk;

    for(int i = 1;i <= n;++i) dis[i] = 1e17;

    dis[start] = 0;
    vis[start] = true;

    sk.push(start);
    while(sk.empty() == false) {
        int u = sk.front();
        sk.pop();
        vis[u] = false;
        for(auto e : edge[u])
            if(dis[e.v] > dis[u] + e.w) {
                dis[e.v] = dis[u] + e.w;
                cnt[e.v] = cnt[u] + 1;
                if(cnt[e.v] >= n) return false;
                if(vis[u] == false) sk.push(e.v),vis[e.v] = true;
            }
    }

    return true;
}
signed main() 
{
    ios::sync_with_stdio(false);

    cin>>n>>m;
    n++;
    for(int i = 1;i < n;++i) edge[n].push_back({i,0});
    for(int i = 1;i <= m;++i) {
        cin>>op>>x>>y;
        if(op == 1) cin>>w,edge[x].push_back({y,-w});
        else if(op == 2) cin>>w,edge[y].push_back({x,w});
        else edge[y].push_back({x,0}),edge[x].push_back({y,0});
    }

    cout<<(SPFA(n) == true ? "Yes" : "No")<<endl;
    
    return 0;
}