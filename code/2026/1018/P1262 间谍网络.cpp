#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000010
int n,p,m,x,y,val[N],minn[N];
int scc_cnt,scc_id[N],scc_num[N],in_num[N];
bool kos_vis[N],vis[N];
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
    minn[id] = min(minn[id],val[u]);
    for(auto v : kos_edge2[u])
        if(scc_id[v] == 0) kos_dfs2(v,id);
        else if(scc_id[v] != scc_id[u]) in_num[scc_id[u]]++;
}
set<int> edge[N];
void get_graph()
{
    for(int u = 1;u <= n;++u) {
        int x = scc_id[u];
        for(auto v : kos_edge1[u]) {
            int y = scc_id[v];
            if(x != y) edge[x].insert(y),in_num[y]++;
        }
    }
}
void kosaraju()
{ 
    for(int i = 1;i <= n;++i)
        if(kos_vis[i] == false) kos_dfs1(i);

    reverse(kos_queue.begin(),kos_queue.end());

    scc_cnt = 0;
    for(auto x : kos_queue)
        if(scc_id[x] == 0) {
            minn[++scc_cnt] = val[x];
            kos_dfs2(x,scc_cnt);
        }
}
void dfs(int u)
{
    vis[u] = true;
    for(auto v : edge[u])
        if(vis[v] == false) dfs(v);
}
void work()
{
    int sum = 0;
    for(int i = 1;i <= scc_cnt;++i)
        if(in_num[i] == 0) sum += minn[i];

    if(sum < 1e15) cout<<"YES"<<endl<<sum<<endl;
    else {
        cout<<"NO"<<endl;
        for(int i = 1;i <= scc_cnt;++i)
            if(vis[i] == false && minn[i] < 1e15) dfs(i);
        for(int i = 1;i <= n;++i)
            if(vis[scc_id[i]] == false) {cout<<i<<endl;return;}
    }
}

signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i <= n;++i) val[i] = 1e15;
    cin>>p;
    for(int i = 1;i <= p;++i) cin>>x>>y,val[x] = y;
    cin>>m;
    for(int i = 1;i <= m;++i) {
        cin>>x>>y;
        kos_edge1[x].push_back(y);//正向图建边
        kos_edge2[y].push_back(x);//反向图建边
    }

    kosaraju();

    get_graph();

    work();

    return 0;
}