#include <bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
#define mid ((l + r) >> 1)
int n,m,val[N],op,pos,x,l,r;
struct Seg_tree
{
    int minn[N << 2],num[N << 2];
    void pushup(int now)
    {
        minn[now] = min(minn[ls(now)],minn[rs(now)]);
        num[now] = (minn[now] == minn[ls(now)]) * num[ls(now)] + (minn[now] == minn[rs(now)]) * num[rs(now)];
    }
    void build(int now,int l,int r)
    {
        if(l == r) {minn[now] = val[l],num[now] = 1;return;}
        build(ls(now),l,mid);
        build(rs(now),mid + 1,r);
        pushup(now);
    }
    pair<int,int> query(int now,int l,int r,int ql,int qr)
    {
        if(ql <= l && r <= qr) return {minn[now],num[now]};
        int minn = 1e15,num = 0;
        if(ql <= mid) {
            auto [a,b] = query(ls(now),l,mid,ql,qr);
            if(minn > a) minn = a,num = b;
            else if(minn == a) minn = a,num += b;
        }
        if(mid < qr) {
            auto [a,b] = query(rs(now),mid + 1,r,ql,qr);
            if(minn > a) minn = a,num = b;
            else if(minn == a) minn = a,num += b;
        }
        return {minn,num};
    }
    void modify(int now,int l,int r,int pos,int val)
    {
        if(l == r) {minn[now] = val,num[now] = 1;return;}
        if(pos <= mid) modify(ls(now),l,mid,pos,val);
        if(mid < pos) modify(rs(now),mid + 1,r,pos,val);
        pushup(now);
    }
} sk;
signed main()
{
    cin>>n>>m;
    for(int i = 1;i <= n;++i) cin>>val[i];
    sk.build(1,1,n);
    while(m--) {
        cin>>op;
        if(op == 1) {
            cin>>pos>>x;
            sk.modify(1,1,n,pos,x);
        }
        else {
            cin>>l>>r;
            auto [a,b] = sk.query(1,1,n,l,r - 1);
            cout<<a<<" "<<b<<endl;
        }
    }

    return 0;
} 