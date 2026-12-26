#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 200010
int t,n,m,f,k,x,y,W,dis[N],dp[N] = {true},num[N],fri[N];
bool state[N];
map<int,int> mp;
queue<int> sk;
vector<int> edge[N];
set<int> w[N];
void bfs(int start)
{
    for(int i = 2;i <= n;++i) dis[i] = -1;

    w[1].insert(0);
    sk.push(start);
    while(sk.empty() == false) {
        int u = sk.front();
        sk.pop();

        for(auto v : edge[u])
            if(dis[v] == -1) dis[v] = dis[u] + 1,sk.push(v);
            else if(dis[v] == dis[u] - 1)
                for(auto a : w[v]) w[u].insert(a + mp[u]);
    }
}
void add_item(int u)
{
    for(int i = W;i >= 0;--i)
        if(dp[i] == true)
            for(auto x : w[u]) dp[i | x] = true;
}
int work()
{
    W = (1ll << k) - 1;
    for(int i = 1;i <= W;++i) dp[i] = false;

    for(int i = 1;i <= f;++i)
        if(fri[i] > 0) add_item(fri[i]);

    int ans = 1e9;
    for(int i = W ;i >= 0;--i)
        if(dp[i] == true) ans = min(ans,k - num[i]);
    return ans;
}
signed main()
{
    ios::sync_with_stdio(false);

    for(int i = 1;i < 64;++i) num[i] = num[i - (i & -i)] + 1;

    cin>>t;
    while(t--) {
        cin>>n>>m;
        for(int i = 1;i <= m;++i) {
            cin>>x>>y;
            edge[x].push_back(y);
            edge[y].push_back(x);
        }
        cin>>f;
        for(int i = 1;i <= f;++i) cin>>fri[i];

        cin>>k;
        for(int i = 0;i < k;++i) cin>>x,mp[fri[x]] |= (1ll << i),fri[x] = 0;

        bfs(1);

        cout<<work()<<endl;

        for(int i = 1;i <= n;++i) edge[i].clear(),w[i].clear();
        mp.clear();
    }

    return 0;
}