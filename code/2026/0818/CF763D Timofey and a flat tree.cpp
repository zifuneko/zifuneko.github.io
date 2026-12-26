// LUOGU_RID: 161734808
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 2000010
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
int t,n,x,y,hval[N],mask = rnd(),maxx,sum,ans_pos = 1;
vector<int> edge[N];
map<int,int> sk;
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
    sum -= (--sk[hval[u]] == 0);
    sum -= (--sk[hval[v]] == 0);
    hval[u] -= shift(hval[v]);
    hval[v] += shift(hval[u]);
    sum += (++sk[hval[u]] == 1);
    sum += (++sk[hval[v]] == 1);
}
void dfs2(int u,int pre)
{
    if(maxx < sum) maxx = sum,ans_pos = u;

    for(int v : edge[u])
        if(v != pre) u_to_v(u,v),dfs2(v,u),u_to_v(v,u);
}
int work()
{
    dfs1(1,0);

    for(int i = 1;i <= n;++i) sum += (++sk[hval[i]] == 1);

    dfs2(1,0);

    return ans_pos;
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