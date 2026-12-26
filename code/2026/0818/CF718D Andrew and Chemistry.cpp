#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 2000010
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
int n,x,y,hval[N],mask = rnd();
vector<int> edge[N];
set<int> sk;
int shift(int x)
{
    x ^= mask;
    x ^= (x << 13);
    x ^= (x >> 7);
    x ^= (x << 17);
    x ^= mask;
    return x;
}
int dfs1(int u,int pre)
{
    hval[u] = 1;
    for(int v : edge[u])
        if(v != pre) hval[u] += shift(dfs1(v,u));
    return hval[u];
}
void u_to_v(int u,int v)
{
    hval[u] -= shift(hval[v]);
    hval[v] += shift(hval[u]);
}
void dfs2(int u,int pre)
{
    if(edge[u].size() < 4)
        sk.insert(1 + shift(hval[u]));
    
    for(int v : edge[u])
        if(v != pre) u_to_v(u,v),dfs2(v,u),u_to_v(v,u);
}
int work()
{
    dfs1(1,0);
    dfs2(1,0);
    return sk.size();
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i < n;++i) {
        cin>>x>>y;
        edge[x].push_back(y);
        edge[y].push_back(x);
    }
    cout<<work()<<endl;

    return 0;
}