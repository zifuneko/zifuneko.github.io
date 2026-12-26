#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
#define mid ((l + r) >> 1)
int n,q,val[N],l,r,x,y,op;
struct Seg_tree
{
    int node[N << 2];
    void pushup(int now)
    {
        node[now] = node[ls(now)] | node[rs(now)];
    }
    void build(int now,int l,int r)
    {
        if(l == r) {node[now] = (1ll << val[l]);return;}
        build(ls(now),l,mid);
        build(rs(now),mid + 1,r);
        pushup(now);
    }
    int query(int now,int l,int r,int ql,int qr)
    {
        if(ql <= l && r <= qr) return node[now];
        if(qr <= mid) return query(ls(now),l,mid,ql,qr);
        if(ql > mid) return query(rs(now),mid + 1,r,ql,qr);
        return query(ls(now),l,mid,ql,qr) | query(rs(now),mid + 1,r,ql,qr);
    }
    void modify(int now,int l,int r,int pos,int val)
    {
        if(l == r) {node[now] = (1ll << val);return;}
        if(pos <= mid) modify(ls(now),l,mid,pos,val);
        if(mid < pos) modify(rs(now),mid + 1,r,pos,val);
        pushup(now);
    }
} sk;
int cal(int w)
{
    int res = 0;
    while(w > 0) w -= (w & -w),res++;
    return res;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>q;
    for(int i = 1;i <= n;++i) cin>>val[i];
    sk.build(1,1,n);
    while(q--) {
        cin>>op;
        if(op == 1) {
            cin>>l>>r;
            cout<<cal(sk.query(1,1,n,l,r))<<endl;
        }
        else {
            cin>>x>>y;
            sk.modify(1,1,n,x,y);
        }
    }

    return 0;
}