#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000010
int n,m,h,x,y,val[N],out_num[N];
int scc_cnt,scc_id[N];
bool kos_vis[N];
vector<int> kos_queue,kos_edge1[N],kos_edge2[N],kos_scc[N];
void kos_dfs1(int u)
{
    kos_vis[u] = true;
    for(auto v : kos_edge1[u])
        if(kos_vis[v] == false) kos_dfs1(v);
    kos_queue.push_back(u);
}
void kos_dfs2(int u,int id)
{
    scc_id[u] = id;
    kos_scc[id].push_back(u);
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

   	for(int u = 1;u <= n;++u)
   		for(auto v : kos_edge1[u])
   		if(scc_id[u] != scc_id[v]) out_num[scc_id[u]]++;
}
void work()
{
	int minn = 1e9,id;
	for(int i = 1;i <= scc_cnt;++i)
		if(out_num[i] == 0 && kos_scc[i].size() < minn) 
			minn = kos_scc[i].size(),id = i;

	cout<<kos_scc[id].size()<<endl;
	for(auto x : kos_scc[id]) cout<<x<<" ";
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>m>>h;
    for(int i = 1;i <= n;++i) cin>>val[i];
    for(int i = 1;i <= m;++i) {
        cin>>x>>y;
        if((val[x] + 1) % h == val[y]) {
            kos_edge1[x].push_back(y);
            kos_edge2[y].push_back(x);
        }
        if((val[y] + 1) % h == val[x]) {
            kos_edge1[y].push_back(x);
            kos_edge2[x].push_back(y);
        }
    }

    kosaraju();

    work();

    return 0;
}