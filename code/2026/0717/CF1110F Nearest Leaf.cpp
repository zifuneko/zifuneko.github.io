#include<bits/stdc++.h>
using namespace std;
#define int long long
#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
#define mid ((l + r) >> 1)
#define N 1000100
int n,q,x,w,l,r,dfn,ans[N],lpos[N],rpos[N];
vector<pair<int,int>> edge[N];
struct Qry {int id,l,r;};
vector<Qry> qry[N];
struct Seg_tree
{
    int minn[N << 2],lazy[N << 2];
    void pushup(int now)
    {
        minn[now] = min(minn[ls(now)],minn[rs(now)]);
    }
    void pushdown(int now)
    {
        if(lazy[now] != 0) {
            lazy[ls(now)] += lazy[now];
            lazy[rs(now)] += lazy[now];
            minn[ls(now)] += lazy[now];
            minn[rs(now)] += lazy[now];
            lazy[now] = 0;
        }
    }
    int query(int now,int l,int r,int ql,int qr)
    {
        if(ql <= l && r <= qr) return minn[now];
        pushdown(now);

        int res = 1e16;
        if(ql <= mid) res = min(res,query(ls(now),l,mid,ql,qr));
        if(mid < qr) res = min(res,query(rs(now),mid + 1,r,ql,qr));
        return res;
    }
    void modify(int now,int l,int r,int ql,int qr,int val)
    {
        if(ql <= l && r <= qr) {minn[now] += val,lazy[now] += val;return;}
        pushdown(now);

        if(ql <= mid) modify(ls(now),l,mid,ql,qr,val);
        if(mid < qr) modify(rs(now),mid + 1,r,ql,qr,val);
        pushup(now);
    }
} sk;
void dfs1(int u,int len)
{
    lpos[u] = ++dfn;
    if(edge[u].size() == 0) sk.modify(1,1,n,lpos[u],lpos[u],len);
    else sk.modify(1,1,n,lpos[u],lpos[u],1e16);
    for(auto [v,w] : edge[u]) dfs1(v,len + w);
    rpos[u] = dfn;
}
void dfs2(int u)
{
    for(auto [id,l,r] : qry[u]) ans[id] = sk.query(1,1,n,l,r);

    for(auto [v,w] : edge[u]) {
        sk.modify(1,1,n,1,n,w);
        sk.modify(1,1,n,lpos[v],rpos[v],-2 * w);
        dfs2(v);
        sk.modify(1,1,n,1,n,-w);
        sk.modify(1,1,n,lpos[v],rpos[v],2 * w);
    }
}
signed main()
{
    ios::sync_with_stdio(false);
    
    cin>>n>>q;
    for(int i = 2;i <= n;++i) {
        cin>>x>>w;
        edge[x].push_back({i,w});
    }
    for(int i = 1;i <= q;++i) {
        cin>>x>>l>>r;
        qry[x].push_back({i,l,r});
    }

    dfs1(1,0);
    dfs2(1);

    for(int i = 1;i <= q;++i) cout<<(ans[i] < 1e16 ? ans[i] : 0)<<'\n';

    return 0;
}