#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 300010
#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
#define mid ((l + r) >> 1)
int n,q,d,p,cnt,ans[N],pos,lim = 1e5 + 10;
struct Qry {int sum,num,id;};
struct Juice {int d,p,cnt;} juice[N];
vector<Qry> qry;
struct Seg_tree
{
    int num[N << 2],sum[N << 2];
    void pushup(int now)
    {
        num[now] = num[ls(now)] + num[rs(now)];
        sum[now] = sum[ls(now)] + sum[rs(now)];
    }
    void build(int now,int l,int r)
    {
        if(l == r) {num[now] = sum[now] = 0;return;}
        build(ls(now),l,mid);
        build(rs(now),mid + 1,r);
        pushup(now);
    }
    pair<int,int> query_cnt(int now,int l,int r,int cnt)
    {
        if(l == r) return {min(num[now],cnt),min(num[now],cnt) * l};
        if(num[ls(now)] >= cnt) return query_cnt(ls(now),l,mid,cnt);
        else {
            pair<int,int> res = {num[ls(now)],sum[ls(now)]};
            pair<int,int> tmp = query_cnt(rs(now),mid + 1,r,cnt - num[ls(now)]);
            return {res.first + tmp.first,res.second + tmp.second};
        }
    }
    void modify(int now,int l,int r,int pos,int val)
    {
        if(l == r) {num[now] += val,sum[now] += val * l;return;}
        if(pos <= mid) modify(ls(now),l,mid,pos,val);
        if(mid < pos) modify(rs(now),mid + 1,r,pos,val);
        pushup(now);
    }
} sk;
void solve(int l,int r,vector<Qry> &qry)
{
    if(qry.empty() == true) return;

    if(l == r) {
        for(auto [p,cnt,id] : qry) ans[id] = l;
        return;
    }

    //对于上一次维护的权值线段树：
    while(pos <= n && juice[pos].d <= mid) sk.modify(1,1,lim,juice[pos].p,-juice[pos].cnt),pos++;
    //如果果汁多了（有不满足的），那么删除。
    while(pos > 1 && juice[pos - 1].d > mid) sk.modify(1,1,lim,juice[pos - 1].p,juice[pos - 1].cnt),pos--;
    //如果果汁少了（满足的没加进来），那么加入。

    vector<Qry> qryl,qryr;
    for(auto [p,cnt,id] : qry) {
        auto [num,sum] = sk.query_cnt(1,1,lim,cnt);
        if(num >= cnt && sum <= p) qryr.push_back({p,cnt,id});
        else qryl.push_back({p,cnt,id});
    }

    solve(l,mid,qryl);
    solve(mid + 1,r,qryr);
}
signed main()
{
    cin>>n>>q;
    for(int i = 1;i <= n;++i) cin>>juice[i].d>>juice[i].p>>juice[i].cnt;
    for(int i = 1;i <= q;++i) cin>>p>>cnt,qry.push_back({p,cnt,i});

    sort(juice + 1,juice + n + 1,[](Juice a,Juice b) {return a.d < b.d;});

    sk.build(1,1,lim);

    pos = n + 1;
    solve(0,lim,qry);

    for(int i = 1;i <= q;++i)
        if(ans[i] > 0) cout<<ans[i]<<endl;
        else cout<<-1<<endl;

    return 0;
}