// LUOGU_RID: 162561307
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 200010
int t,n,m,a,b,x,y;
bool vis[2][N];
vector<int> edge[N];
void dfs(int u,int goal,int id)
{
    if(vis[id][u] == true) return;
    else vis[id][u] = true;

    for(auto v : edge[u]) 
        if(u != goal) dfs(v,goal,id);
}
int work()
{
    dfs(a,b,0);
    dfs(b,a,1);

    int num0 = 0,num1 = 0;
    for(int i = 1;i <= n;++i)
        if(vis[0][i] == true && vis[1][i] == false) num0++;
        else if(vis[0][i] == false && vis[1][i] == true) num1++;
    return num0 * num1;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>t;
    while(t--) {
        cin>>n>>m>>a>>b;
        for(int i = 1;i <= m;++i) {
            cin>>x>>y;
            edge[x].push_back(y);
            edge[y].push_back(x);
        }
        cout<<work()<<endl;

        for(int i = 1;i <= n;++i) edge[i].clear(),vis[0][i] = vis[1][i] = false;
    }

    return 0;
}