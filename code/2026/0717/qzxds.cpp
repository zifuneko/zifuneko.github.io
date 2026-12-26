#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 11000100
#define lim 1e7
#define mid ((l + r) >> 1)
int q,op,x;
struct Seg_tree
{
    int num[N],lson[N],rson[N],cnt = 1;
    inline int ls(int u) {return (lson[u] != 0 ? lson[u] : lson[u] = ++cnt);}
    inline int rs(int u) {return (rson[u] != 0 ? rson[u] : rson[u] = ++cnt);}
    void pushup(int now){num[now] = num[ls(now)] + num[rs(now)];}
    int query_num(int now,int l,int r,int val)
    {
        if(l == r) return num[now];
        if(ls(now) > 0 && val <= mid) return query_num(ls(now),l,mid,val);
        if(rs(now) > 0 && val > mid) return query_num(rs(now),mid + 1,r,val);
    }//找 val 的个数
    int query_rank(int now,int l,int r,int val)
    {
        if(l == r) return 1;
        if(ls(now) > 0 && val <= mid) return query_rank(ls(now),l,mid,val);
        if(rs(now) > 0 && val > mid) return num[ls(now)] + query_rank(rs(now),mid + 1,r,val);
    }//找 val 是第几小
    int query_val(int now,int l,int r,int rank)
    {
        if(l == r) return l;
        if(ls(now) > 0 && rank <= num[ls(now)]) return query_val(ls(now),l,mid,rank);
        if(rs(now) > 0) return query_val(rs(now),mid + 1,r,rank - num[ls(now)]);
    }//找第 rank 小的数
    void modify(int now,int l,int r,int pos,int val)
    {
        if(l == r) {num[now] += val;return;}
        if(ls(now) > 0 && pos <= mid) modify(ls(now),l,mid,pos,val);
        if(rs(now) > 0 && mid < pos) modify(rs(now),mid + 1,r,pos,val);
        pushup(now);
    }//修改 val 值的个数
    int query_pre(int val)
    {
        int rank = query_rank(1,-lim,lim,val);
        return query_val(1,-lim,lim,rank - 1);
    }//找 val 的前驱
    int query_nxt(int val)
    {
        int rank = query_rank(1,-lim,lim,val);
        return query_val(1,-lim,lim,rank + query_num(1,-lim,lim,val));
    }//找 val 的后继
} sk;
signed main()
{
    ios::sync_with_stdio(false);

    cin>>q;
    while(q--) {
        cin>>op>>x;
        if(op == 1) sk.modify(1,-lim,lim,x,1);
        else if(op == 2) sk.modify(1,-lim,lim,x,-1);
        else if(op == 3) {
            sk.modify(1,-lim,lim,x,1);
            cout<<sk.query_rank(1,-lim,lim,x)<<endl;
            sk.modify(1,-lim,lim,x,-1);
        }
        else if(op == 4) cout<<sk.query_val(1,-lim,lim,x)<<endl;
        else if(op == 5) {
            sk.modify(1,-lim,lim,x,1);
            cout<<sk.query_pre(x)<<endl;
            sk.modify(1,-lim,lim,x,-1);
        }
        else {
            sk.modify(1,-lim,lim,x,1);
            cout<<sk.query_nxt(x)<<endl;
            sk.modify(1,-lim,lim,x,-1);
        }
    }

    return 0;
}