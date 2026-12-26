#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000010
int n,q,num,x,y,dfn,dep[N],lpos[N],rpos[N],fa[N],val[N];
vector<int> edge[N];
void dfs(int u,int pre,int depth)
{
    dep[u] = depth;
    fa[u] = pre;
    lpos[u] = ++dfn;
    for(auto v : edge[u])
        if(v != pre) dfs(v,u,depth + 1);
    rpos[u] = dfn;
}
bool work()
{
    sort(val + 1,val + num + 1,[](int x,int y) {return dep[x] > dep[y];});

    for(int i = 1;i < num;++i) {
        int x = fa[val[i]],y = fa[val[i + 1]];
        if(lpos[x] < lpos[y] || lpos[x] > rpos[y] - 1) return false;
    }
    return true;
}
signed main()
{
    ios::sync_with_stdio(false);
    
    cin>>n>>q;
    for(int i = 1;i < n;++i) {
        cin>>x>>y;
        edge[x].push_back(y);
        edge[y].push_back(x);
    }   

    dfs(1,1,1);

    while(q--) {
        cin>>num;
        for(int i = 1;i <= num;++i) cin>>val[i];
        cout<<(work() == true ? "YES" : "NO")<<endl;
    }

    return 0;
}