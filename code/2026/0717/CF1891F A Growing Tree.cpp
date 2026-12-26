#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 500100
#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
#define mid ((l + r) >> 1)
int t,n = 1,q,op[N],x[N],w[N],ans[N],lpos[N],rpos[N],dfn;
vector<int> edge[N];
struct Seg_tree
{
    int sum[N << 2],lazy[N << 2];
    void pushup(int now)
    {
        sum[now] = sum[ls(now)] + sum[rs(now)];
    }
    void pushdown(int now)
    {
        if(lazy[now] != 0) {
            lazy[ls(now)] += lazy[now];
            lazy[rs(now)] += lazy[now];
            sum[ls(now)] += lazy[now];
            sum[rs(now)] += lazy[now];
            lazy[now] = 0;
        }
    }
    void build(int now,int l,int r)
    {
        lazy[now] = 0;
        if(l == r) {sum[now] = 0;return;}
        build(ls(now),l,mid);
        build(rs(now),mid + 1,r);
        pushup(now);
    }
    int query(int now,int l,int r,int ql,int qr)
    {
        if(ql <= l && r <= qr) return sum[now];
        pushdown(now);

        int res = 0;
        if(ql <= mid) res += query(ls(now),l,mid,ql,qr);
        if(mid < qr) res += query(rs(now),mid + 1,r,ql,qr);
        return res;
    }
    void modify(int now,int l,int r,int ql,int qr,int val)
    {
        if(ql <= l && r <= qr) {sum[now] += val,lazy[now] += val;return;}
        pushdown(now);

        if(ql <= mid) modify(ls(now),l,mid,ql,qr,val);
        if(mid < qr) modify(rs(now),mid + 1,r,ql,qr,val);
        pushup(now);
    }
} sk;
void dfs(int u,int pre)
{
    lpos[u] = ++dfn;
    for(auto v : edge[u])
        if(v != pre) dfs(v,u);
    rpos[u] = dfn;
}
void work()
{
    dfs(1,0);
    sk.build(1,1,n);

    for(int i = q;i >= 1;--i)
        if(op[i] == 1) ans[w[i]] = sk.query(1,1,n,lpos[w[i]],lpos[w[i]]);
        else sk.modify(1,1,n,lpos[x[i]],rpos[x[i]],w[i]);
    ans[1] = sk.query(1,1,n,lpos[1],lpos[1]);
}
signed main()
{
    ios::sync_with_stdio(false);
        
    cin>>t;
    while(t--) {
        cin>>q;
        for(int i = 1;i <= q;++i) {
            cin>>op[i];
            if(op[i] == 1) cin>>x[i],w[i] = ++n,edge[x[i]].push_back(w[i]);
            else cin>>x[i]>>w[i];
        }

        work();

        for(int i = 1;i <= n;++i) cout<<ans[i]<<" ";
        cout<<endl;

        for(int i = 1;i <= n;++i) edge[i].clear();
        n = 1,dfn = 0;
    }

    return 0;
}