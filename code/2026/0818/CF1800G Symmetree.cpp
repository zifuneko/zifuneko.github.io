#include<bits/stdc++.h>
using namespace std; 
#define int long long
#define N 1000100
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
int t,n,x,y,h[N],mask = rnd();
bool sym[N];
vector<int> edge[N];
int shift(int x) {
    x ^= mask;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    x ^= mask;
    return x;
}
void dfs(int u,int pre)
{
    h[u] = 1;
    int xsum = 0;
    for(auto v : edge[u])
        if(v != pre) dfs(v,u),h[u] += shift(h[v]),xsum ^= shift(h[v]);

    if(xsum == 0) sym[u] = true;
    else {
        for(auto v : edge[u])
            if(v != pre && xsum == shift(h[v]) && sym[v] == true) sym[u] = true;
    }
}
signed main()
{
    ios::sync_with_stdio(false);
 
    cin>>t;
    while(t--) {
        cin>>n;
        for(int i = 1;i < n;++i) {
            cin>>x>>y;
            edge[x].push_back(y);
            edge[y].push_back(x);
        }

        dfs(1,0);

        cout<<(sym[1] == true ? "YES" : "NO")<<endl;

        for(int i = 1;i <= n;++i) edge[i].clear(),h[i] = sym[i] = 0;
    }

    return 0;
}