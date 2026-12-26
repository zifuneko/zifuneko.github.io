#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000010
int n,m,u,v,w,val[N],dis[N];
struct Edge {int v,w;};
vector<Edge> edge[N];
void Dijkstra(int start)
{
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<>> sk;

    for(int i = 1;i <= n;++i) dis[i] = 1e17;
    dis[start] = 0;

    sk.push({0,start});
    while(sk.empty() == false) {
        auto [d,u] = sk.top();
        sk.pop();
        
        if(d > dis[u]) continue;

        for(auto [v,w] : edge[u])
            if(dis[v] > dis[u] + w) dis[v] = dis[u] + w,sk.push({dis[v],v});
    }
}
int work()
{
    Dijkstra(1);

    int ans = 0;
    for(int i = 1;i <= n;++i) ans += val[i] * dis[i];
    return ans;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>m;
    for(int i = 1;i <= n;++i) cin>>val[i];
    for(int i = 0;i < m;++i) {
        cin>>u>>v>>w;
        edge[u].push_back({v,w});
        edge[v].push_back({u,w});
    }
    cout<<work()<<endl;

    return 0;
}