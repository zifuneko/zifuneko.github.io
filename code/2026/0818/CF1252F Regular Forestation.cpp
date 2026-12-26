#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 2000010
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
int t,n,x,y,siz[N],cent[N],hval[N],mask = rnd();
vector<int> edge[N];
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
int dfs2(int u,int pre)
{
    int sum = hval[u];
    for(int v : edge[u])
        if(v != pre) {
            hval[u] -= shift(hval[v]);
            hval[v] += shift(hval[u]);
            sum += dfs2(v,u);
            hval[v] -= shift(hval[u]);
            hval[u] += shift(hval[v]);
        }
    return sum;
}
void get_cent(int u,int pre) 
{
    siz[u] = 1;

    int maxx = 0;
    for(auto v : edge[u])
        if(v != pre) get_cent(v, u),siz[u] += siz[v],maxx = max(maxx,siz[v]);
    if(max(maxx,n - siz[u]) <= n / 2) cent[cent[0] != 0] = u;
}
bool judge(int x)
{
    set<int> sk;
    for(auto v : edge[x]) dfs1(v,x),sk.insert(dfs2(v,x));
    return sk.size() == 1;
}
int work() 
{
    get_cent(1,0);

    if(judge(cent[0]) == true) return edge[cent[0]].size();
    else if(judge(cent[1]) == true) return edge[cent[1]].size();
    else return -1;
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