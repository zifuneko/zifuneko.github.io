#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000010
int n,m,x,y;
int scc_cnt,scc_id[N],scc_num[N];
bool kos_vis[N];
vector<int> kos_queue,kos_edge1[N],kos_edge2[N];

void kos_dfs1(int u)
{
    kos_vis[u] = true;
    for(auto v : kos_edge1[u])
        if(kos_vis[v] == false) kos_dfs1(v);
    kos_queue.push_back(u);
}
void kos_dfs2(int u,int id)
{
    scc_id[u] = id;//找到该强连通分量的一个新结点
    scc_num[id]++;
    for(auto v : kos_edge2[u])
        if(scc_id[v] == 0) kos_dfs2(v,id);
}
void kosaraju()
{ 
    for(int i = 1;i <= n;++i)
        if(kos_vis[i] == false) kos_dfs1(i);

    reverse(kos_queue.begin(),kos_queue.end());

    scc_cnt = 0;
    for(auto x : kos_queue)
        if(scc_id[x] == 0) kos_dfs2(x,++scc_cnt);
}

signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>m;
    for(int i = 1;i <= m;++i) {
        cin>>x>>y;
        kos_edge1[x].push_back(y);
        kos_edge2[y].push_back(x);
    }

    kosaraju();

    int ans = 0;
    for(int i = 1;i <= scc_cnt;++i)
        if(scc_num[i] > 1) ans++;
    cout<<ans<<endl;

    return 0;
}