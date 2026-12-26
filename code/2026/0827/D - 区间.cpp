#include<bits/stdc++.h>
using namespace std;
#define N 1000100
#define M 4000010
#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
#define mid ((l + r) >> 1)
int n,m,b[2 * N];
struct Reg {int l,r,len;} reg[N];
struct Seg_tree
{
    int maxx[M],lazy[M];
    void pushup(int now)
    {
        maxx[now] = max(maxx[ls(now)],maxx[rs(now)]);
    }
    void pushdown(int now)
    {
        if(lazy[now] != 0) {
            lazy[ls(now)] += lazy[now];
            lazy[rs(now)] += lazy[now];
            maxx[ls(now)] += lazy[now];
            maxx[rs(now)] += lazy[now];
            lazy[now] = 0;
        }
    }
    int query(int now,int l,int r,int ql,int qr)
    {
        if(ql <= l && r <= qr) return maxx[now];
        pushdown(now);

        int res = 0;
        if(ql <= mid) res = max(res,query(ls(now),l,mid,ql,qr));
        if(mid < qr) res = max(res,query(rs(now),mid + 1,r,ql,qr));
        return res;
    }
    void modify(int now,int l,int r,int ql,int qr,int val)
    {
        if(ql <= l && r <= qr) {maxx[now] += val,lazy[now] += val;return;}
        pushdown(now);

        if(ql <= mid) modify(ls(now),l,mid,ql,qr,val);
        if(mid < qr) modify(rs(now),mid + 1,r,ql,qr,val);
        pushup(now);
    }
} sk;
int Discretize() 
{
    for(int i = 1;i <= n;++i) b[i] = reg[i].l,b[i + n] = reg[i].r;
            
    sort(b + 1,b + 2 * n + 1);
    int len = unique(b + 1,b + 2 * n + 1) - b - 1;
    for(int i = 1;i <= n;++i) {
        reg[i].l = lower_bound(b + 1,b + len + 1,reg[i].l) - b;
        reg[i].r = lower_bound(b + 1,b + len + 1,reg[i].r) - b;
    }
    return len;
}
int two_pointer()
{
    sort(reg + 1,reg + n + 1,[](Reg a,Reg b) {return a.len > b.len;});

    int len = Discretize() + 1; 
    
    int minn = 2e9;
    for(int l = 1,r = 0;l <= n;++l) {
        while((r < l) || (r < n && sk.query(1,1,len,1,len) < m)) {
            r++;
            sk.modify(1,1,len,reg[r].l,reg[r].r,1);
        }

        if(sk.query(1,1,len,1,len) >= m) minn = min(minn,reg[l].len - reg[r].len); 
        sk.modify(1,1,len,reg[l].l,reg[l].r,-1);
    }
    return minn < 2e9 ? minn : -1;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>m;
    for(int i = 1;i <= n;++i) cin>>reg[i].l>>reg[i].r,reg[i].len = reg[i].r - reg[i].l + 1;
    cout<<two_pointer()<<endl;

    return 0;
}