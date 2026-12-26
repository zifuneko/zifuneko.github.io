#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 110
int n,m,num,x,out_num[N],in_num[N];
bool vis[N][N];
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
    scc_id[u] = id;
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

    for(int x = 1;x <= n;++x)
        for(int y = 1;y <= n;++y)
            if(vis[x][y] == true && scc_id[x] != scc_id[y]) {
                out_num[scc_id[x]]++;
                in_num[scc_id[y]]++;
            }
}

signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i <= n;++i) {
        while(cin>>x,x > 0) {
            kos_edge1[i].push_back(x);
            kos_edge2[x].push_back(i);
            vis[i][x] = true;
        }
    }

    kosaraju();

    int num1 = 0,num2 = 0;
    for(int i = 1;i <= scc_cnt;++i) {
        num1 += in_num[i] == 0;
        num2 += out_num[i] == 0;
    }
    cout<<num1<<endl<<(scc_cnt == 1 ? 0 : max(num1,num2))<<endl;

    return 0;
}