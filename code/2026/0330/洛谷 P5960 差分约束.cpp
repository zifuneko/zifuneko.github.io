#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 201000
int n,m,x,y,w,dis[N],cnt[N];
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
void work()
{
    if(SPFA(n) == false) cout<<"NO"<<endl;
    else {
        for(int i = 1;i <= n - 1;++i) cout<<dis[i]<<" ";
        cout<<endl;
    }
}
signed main() 
{
    ios::sync_with_stdio(false);

    cin>>n>>m;
    n++;
    for(int i = 1;i <= n;++i) edge[n].push_back({i,0});
    for(int i = 1;i <= m;++i) cin>>x>>y>>w,edge[y].push_back({x,w});
    work();
    
    return 0;
}