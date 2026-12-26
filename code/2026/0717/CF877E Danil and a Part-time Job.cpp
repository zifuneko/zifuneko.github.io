#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
#define mid ((l + r) >> 1)
int n,x,q,val[N],lpos[N],rpos[N],id[N],dfn;
string op;
vector<int> edge[N];
struct Seg_tree
{
    int sum0[N << 2],sum1[N << 2];
    bool rev[N << 2];
    void pushup(int now)
    {
        sum1[now] = sum1[ls(now)] + sum1[rs(now)];
        sum0[now] = sum0[ls(now)] + sum0[rs(now)];
    }
    void pushdown(int now)
    {
        if(rev[now] != 0) {
            rev[ls(now)] ^= rev[now];
            rev[rs(now)] ^= rev[now];
            swap(sum0[ls(now)],sum1[ls(now)]);
            swap(sum0[rs(now)],sum1[rs(now)]);
            rev[now] = 0;
        }
    }
    void build(int now,int l,int r)
    {
        rev[now] = 0;
        if(l == r) {sum1[now] = val[id[l]];sum0[now] = 1 - val[id[l]];return;}
        build(ls(now),l,mid);
        build(rs(now),mid + 1,r);
        pushup(now);
    }
    int query(int now,int l,int r,int ql,int qr)
    {
        if(ql <= l && r <= qr) return sum1[now];
        pushdown(now);

        int res = 0;
        if(ql <= mid) res += query(ls(now),l,mid,ql,qr);
        if(mid < qr) res += query(rs(now),mid + 1,r,ql,qr);
        return res;
    }
    void modify(int now,int l,int r,int ql,int qr)
    {
        if(ql <= l && r <= qr) {rev[now] = !rev[now],swap(sum0[now],sum1[now]);return;}
        pushdown(now);

        if(ql <= mid) modify(ls(now),l,mid,ql,qr);
        if(mid < qr) modify(rs(now),mid + 1,r,ql,qr);
        pushup(now);
    }
} sk;
void dfs(int u,int pre)
{
    lpos[u] = ++dfn;
    id[dfn] = u;
    for(auto v : edge[u])
        if(v != pre) dfs(v,u);
    rpos[u] = dfn;
}
signed main()
{
    ios::sync_with_stdio(false);
        
    cin>>n;
    for(int i = 2;i <= n;++i) {
        cin>>x;
        edge[i].push_back(x);
        edge[x].push_back(i);
    }
    for(int i = 1;i <= n;++i) cin>>val[i];

    dfs(1,0);
    sk.build(1,1,n);

    cin>>q;
    while(q--) {
        cin>>op>>x;
        if(op == "pow") sk.modify(1,1,n,lpos[x],rpos[x]);
        else cout<<sk.query(1,1,n,lpos[x],rpos[x])<<endl;
    }

    return 0;
}