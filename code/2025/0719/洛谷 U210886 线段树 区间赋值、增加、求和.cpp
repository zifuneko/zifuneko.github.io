#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
#define mid ((l + r) >> 1)
int n,q,op,l,r,v,pos;
struct Seg_tree
{
    int sum[N << 2],add[N << 2],val[N << 2];
    void addtag(int x,int addt,int valt,int len)
    {
        if(valt != -1) add[x] = 0,val[x] = valt;
        else if(val[x] != -1) add[x] = 0,val[x] += addt;
        else add[x] += addt; 

        if(valt != -1) sum[x] = valt * len;
        else sum[x] += addt * len;
    }
    void pushup(int now)
    {
        sum[now] = sum[ls(now)] + sum[rs(now)];
    }
    void build(int now,int l,int r)
    {
        add[now] = 0;val[now] = -1;
        if(l == r) {sum[now] = 0;return;}
        build(ls(now),l,mid);
        build(rs(now),mid + 1,r);
        pushup(now);
    }
    void pushdown(int now,int l,int r)
    {
        if(add[now] != 0 || val[now] != -1) {
            addtag(ls(now),add[now],val[now],(mid - l + 1));
            addtag(rs(now),add[now],val[now],(r - mid));
            add[now] = 0;val[now] = -1;
        }
    }
    int query(int now,int l,int r,int ql,int qr)
    {
        if(ql <= l && r <= qr) return sum[now];
        pushdown(now,l,r);

        int res = 0;
        if(ql <= mid) res += query(ls(now),l,mid,ql,qr);
        if(mid < qr) res += query(rs(now),mid + 1,r,ql,qr);
        return res;
    }
    void modify(int now,int l,int r,int ql,int qr,int addt,int valt)
    {
        if(ql <= l && r <= qr) {
            addtag(now,addt,valt,r - l + 1);
            return;
        }
       
        pushdown(now,l,r);
        if(ql <= mid) modify(ls(now),l,mid,ql,qr,addt,valt);
        if(mid < qr) modify(rs(now),mid + 1,r,ql,qr,addt,valt);
        pushup(now);
    }
} sk;
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>q;
    sk.build(1,1,n);
    while(q--) {
        cin>>op;
        if(op == 1) cin>>l>>r>>v,sk.modify(1,1,n,l,r - 1,0,v);
        else if(op == 2) cin>>l>>r>>v,sk.modify(1,1,n,l,r - 1,v,-1);
        else cin>>l>>r,cout<<sk.query(1,1,n,l,r - 1)<<endl;
    }

    return 0;
}