#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
#define mid ((l + r) >> 1)
int n,q,op,l,r,x,y,pos;
struct Seg_tree
{
    int node[N << 2],lazy1[N << 2],lazy2[N << 2];
    void pushup(int now)
    {
        node[now] = node[ls(now)] + node[rs(now)];
    }
    void cal(int now,int val1,int val2,int len) {
        node[now] += val1 * len + val2 * (len - 1) * len / 2;
        lazy1[now] += val1;
        lazy2[now] += val2;
    }
    void pushdown(int now,int l,int r)
    {
        if(lazy1[now] > 0 || lazy2[now] > 0) {
            cal(ls(now),lazy1[now],lazy2[now],mid - l + 1);
            cal(rs(now),lazy1[now] + (mid - l + 1) * lazy2[now],lazy2[now],r - mid);
            lazy2[now] = lazy1[now] = 0;
        }
    }
    int query(int now,int l,int r,int ql,int qr)
    {
        if(ql <= l && r <= qr) return node[now];
        pushdown(now,l,r);

        int res = 0;
        if(ql <= mid) res += query(ls(now),l,mid,ql,qr);
        if(mid < qr) res += query(rs(now),mid + 1,r,ql,qr);
        return res;
    }
    void modify(int now,int l,int r,int ql,int qr,int val1,int val2)
    {
        if(ql <= l && r <= qr) 
        {
            cal(now,val1 + val2 * (l - ql),val2,r - l + 1);
            return;
        }
        pushdown(now,l,r);
        if(ql <= mid) modify(ls(now),l,mid,ql,qr,val1,val2);
        if(mid < qr) modify(rs(now),mid + 1,r,ql,qr,val1,val2);
        pushup(now);
    }
} sk;
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>q;
    while(q--) {
        cin>>op;
        if(op == 1) cin>>l>>r>>x>>y,sk.modify(1,1,n,l,r - 1,x,y);
        else cin>>pos,cout<<sk.query(1,1,n,pos,pos)<<endl;
    }

    return 0;
}