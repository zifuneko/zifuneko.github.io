#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000010
int n,m1,m2,x,y,in_num[N];
bool vis[N];
vector<pair<int,int>> edge[N],e;
map<pair<int,int>,bool> rev;
void kahn()
{
    queue<int>sk;

    for(int i = 1;i <= n;++i)
        if(in_num[i] == 0) sk.push(i);
    
    while(sk.empty() == false) {
        int u = sk.front();
        sk.pop();

        vis[u] = true;

        for(auto [v,dir] : edge[u]) 
            if(dir == true) rev[{v,u}] = vis[v];
            else if(--in_num[v] == 0) sk.push(v);
    }
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>m1>>m2;
    vector<int> d(n+1);
    for(int i = 1;i <= m1;++i) {
        cin>>x>>y;
        edge[x].push_back({y,false});
        in_num[y]++;
    }
    for(int i = 1;i <= m2;++i) {
        cin>>x>>y;
        edge[x].push_back({y,true});
        edge[y].push_back({x,true});
        e.push_back({x,y});
    }
    
    kahn();

    for(auto [u,v] : e)
        if(rev[{u,v}] == false) cout<<v<<" "<<u<<endl;
        else cout<<u<<" "<<v<<endl;

    return 0;
}