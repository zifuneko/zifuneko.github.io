#include<bits/stdc++.h>
using namespace std;
#define N 400100
#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
#define mid ((l + r) >> 1)
int n,q,l,r,w,p,val[N],or_sum[N],max_val[N];
string op;
struct Seg_tree
{
    int max_val[N << 2],or_sum[N << 2];
    void pushup(int now)
    {
        max_val[now] = max(max_val[ls(now)],max_val[rs(now)]);
        or_sum[now] = or_sum[ls(now)] | or_sum[rs(now)];
    }
    void build(int now,int l,int r)
    {
        if(l == r) {max_val[now] = or_sum[now] = val[l];return;}
        build(ls(now),l,mid);
        build(rs(now),mid + 1,r);
        pushup(now);
    }
    void modify1(int now,int l,int r,int ql,int qr,int val)
    {
        if((or_sum[now] & val) == or_sum[now]) return;

        if(l == r) {
            max_val[now] &= val;
            or_sum[now] &= val;
            return;
        }

        if(ql <= mid) modify1(ls(now),l,mid,ql,qr,val);
        if(mid < qr) modify1(rs(now),mid + 1,r,ql,qr,val);
        pushup(now);
    }
    void modify2(int now,int l,int r,int pos,int val)
    {
        if(l == r) {
            max_val[now] = or_sum[now] = val;
            return;
        }

        if(pos <= mid) modify2(ls(now),l,mid,pos,val);
        if(mid < pos) modify2(rs(now),mid + 1,r,pos,val);
        pushup(now);
    }
    int query(int now,int l,int r,int ql,int qr)
    {
        if(ql <= l && r <= qr) return max_val[now];

        int res = -1e15;
        if(ql <= mid) res = max(res,query(ls(now),l,mid,ql,qr));
        if(mid < qr) res = max(res,query(rs(now),mid + 1,r,ql,qr));
        return res;
    }
} sk;
signed main()
{
    ios::sync_with_stdio(false);
    
    cin>>n>>q;
    for(int i = 1;i <= n;++i) cin>>val[i];

    sk.build(1,1,n);

    while(q--) {
        cin>>op;
        if(op == "AND") cin>>l>>r>>w,sk.modify1(1,1,n,l,r,w);
        else if(op == "QUE") cin>>l>>r,cout<<sk.query(1,1,n,l,r)<<'\n';
        else cin>>p>>w,sk.modify2(1,1,n,p,w);
    }
    
    return 0;
}