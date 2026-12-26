#include <bits/stdc++.h>
using namespace std;
const int N = 1e4+5;
vector<int> g[N];
int ts, dfn[N], low[N], id, scc[N];
stack<int> st;
bool inst[N];
void tarjan(int u)
{
    low[u] = dfn[u] = ++ts;
    st.push(u);
    inst[u] = true;
    for(auto v : g[u])
    {
        if(!dfn[v]) // 树边
        {
            tarjan(v);
            low[u] = min(low[u], low[v]);
        }
        else if(inst[v]) low[u] = min(low[u], dfn[v]); // 返祖边
    }
    if(low[u]==dfn[u]) // 回溯到一个强连通分量的入口结点
    {
        id++;
        int v;
        do
        {
            v = st.top();
            scc[v] = id;
            inst[v] = false;
            st.pop();
        }
        while(v!=u);
    }
}
int main()
{
    cin.tie(nullptr)->sync_with_stdio(false);
    int n, m;
    cin>>n>>m;
    while(m--)
    {
        int u, v;
        cin>>u>>v;
        g[u].push_back(v);
    }
    for(int i=1;i<=n;i++) if(!dfn[i]) tarjan(i);
    vector<vector<int>> groups(id+1);
    for(int i=1;i<=n;i++) groups[scc[i]].push_back(i);
    for(int i=1;i<=id;i++) sort(groups[i].begin(), groups[i].end());
    sort(groups.begin()+1, groups.end());
    for(int i=1;i<=id;i++)
    {
        for(auto x : groups[i]) cout<<x<<' ';
        cout<<'\n';
    }
}

