#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
#define mid ((l + r) >> 1)
int n,q,op,l,r,x,pos,val[N];
struct Seg_tree
{
    int sum1[N << 2],sum2[N << 2],lazy[N << 2];
    void pushup(int now,int l,int r)
    {
        sum1[now] = sum1[ls(now)] + sum1[rs(now)];
        sum2[now] = sum2[ls(now)] + sum2[rs(now)] + sum1[rs(now)] * (mid - l + 1);
    }
    void build(int now,int l,int r)
    {
        if(l == r) {
            sum1[now] = sum2[now] = val[l];
            return;
        }
        build(ls(now),l,mid);
        build(rs(now),mid + 1,r);
        pushup(now,l,r);
    }
    void addtag(int now,int x,int len)
    {
        lazy[now] += x;
        sum1[now] += x * len;
        sum2[now] += x * len * (len + 1) / 2;
    }
    void pushdown(int now,int l,int r)
    {
        if(lazy[now] > 0) {
            addtag(ls(now),lazy[now],mid - l + 1);
            addtag(rs(now),lazy[now],r - mid);
            lazy[now] = 0;
        }
    }
    int query(int now,int l,int r,int ql,int qr)
    {
        if(ql <= l && r <= qr) return sum2[now] + sum1[now] * (l - ql);
        pushdown(now,l,r);

        int res = 0;
        if(ql <= mid) res += query(ls(now),l,mid,ql,qr);
        if(mid < qr) res += query(rs(now),mid + 1,r,ql,qr);
        return res;
    }
    void modify(int now,int l,int r,int ql,int qr,int val)
    {
        if(ql <= l && r <= qr) {addtag(now,val,r - l + 1);return;}
        pushdown(now,l,r);
        if(ql <= mid) modify(ls(now),l,mid,ql,qr,val);
        if(mid < qr) modify(rs(now),mid + 1,r,ql,qr,val);
        pushup(now,l,r);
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
        if(op == 1) cin>>l>>r>>x,sk.modify(1,1,n,l,r - 1,x);
        else cin>>l>>r,cout<<sk.query(1,1,n,l,r - 1)<<endl;
    }

    return 0;
}