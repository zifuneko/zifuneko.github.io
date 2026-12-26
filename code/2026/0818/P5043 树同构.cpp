#include<bits/stdc++.h>
using namespace std; 
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
#define N 1000100
int n,num,fa[N],mask = rnd(),hval[N],sk[N];
vector<int> edge[N];
int shift(int x) {
    x ^= mask;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    x ^= mask;
    return x;
}
int tree_hash(int u,int pre)
{
    hval[u] = 1;
    for(auto v : edge[u])
        if(v != pre) hval[u] += shift(tree_hash(v,u));
    return hval[u];
}
void u_to_v(int u,int v)
{
    hval[u] -= shift(hval[v]);
    hval[v] += shift(hval[u]);
}
void dfs2(int u,int pre,int &res)
{
    res += hval[u];
    for(int v : edge[u])
        if(v != pre) u_to_v(u,v),dfs2(v,u,res),u_to_v(v,u);
}
void get_hash(int id)
{
    for(int i = 1;i <= num;++i)
        if(fa[i] != 0) edge[i].push_back(fa[i]),edge[fa[i]].push_back(i);

    tree_hash(1,0);
    dfs2(1,0,sk[id]);

    for(int i = 1;i <= num;++i) edge[i].clear();
}
void work()
{
    for(int i = 1;i <= n;++i)
        for(int j = 1;j <= i;++j)
            if(sk[i] == sk[j]) {cout<<j<<endl;break;}
}
signed main()
{
    ios::sync_with_stdio(false);
 
    cin>>n;
    for(int i = 1;i <= n;++i) {
        cin>>num;
        for(int j = 1;j <= num;++j) cin>>fa[j];
        get_hash(i);
    }

    work();

    return 0;
}