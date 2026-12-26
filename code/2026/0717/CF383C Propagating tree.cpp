#include<bits/stdc++.h>
using namespace std;
#define int long long
#define lowbit(x) (x & -x)
#define N 1000100
int n,q,op,x,y,w,dfn,val[N],is_odd[N],lpos[N],rpos[N],node[2][N];
vector<int> edge[N];
void upd(int pos,int val,int id) 
{
    for(int i = pos;i < N;i += lowbit(i)) node[id][i] += val;
}
int qry(int pos,int id) 
{
    int res = 0;
    for(int i = pos;i > 0;i -= lowbit(i)) res += node[id][i];
    return res;
}
void dfs(int u,int pre,int state)
{
    lpos[u] = ++dfn;
    is_odd[u] = state;
    for(auto v : edge[u])
        if(v != pre) dfs(v,u,!state);
    rpos[u] = dfn;
}
signed main()
{
    ios::sync_with_stdio(false);
    
    cin>>n>>q;
    for(int i = 1;i <= n;++i) cin>>val[i];
    for(int i = 1;i < n;++i) {
        cin>>x>>y;
        edge[x].push_back(y);
        edge[y].push_back(x);
    }

    dfs(1,0,true);

    while(q--) {
        cin>>op;
        if(op == 1) {
            cin>>x>>w;
            upd(lpos[x],w,is_odd[x]);
            upd(rpos[x] + 1,-w,is_odd[x]);
        }
        else {
            cin>>x;
            cout<<val[x] + qry(lpos[x],is_odd[x]) - qry(lpos[x],!is_odd[x])<<endl;
        }
    }

    return 0;
}