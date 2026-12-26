#include<bits/stdc++.h>
using namespace std;
#define N 1000010
#define int long long
int n,q,val[N],len,num[N],sum,ans[N],tot,p[N],c[N],tmp[N],cnt;
char op;
struct Qry {int l,r,t,id;} qry[N];
bool cmp(Qry a,Qry b) 
{
    int ida1 = (a.l - 1) / len + 1,idb1 = (b.l - 1) / len + 1;
    int ida2 = (a.r - 1) / len + 1,idb2 = (b.r - 1) / len + 1;

    if(ida1 != idb1) return ida1 < idb1;
    else if(ida2 != idb2) return ida2 < idb2;
    else return a.t < b.t;
}
void add(int pos) 
{
    sum += (++num[val[pos]] == 1);
}
void del(int pos) 
{
    sum -= (--num[val[pos]] == 0);
}
void addt(int l,int r,int id)
{
    if(p[id] < l || r < p[id]) tmp[id] = val[p[id]],val[p[id]] = c[id];
    else del(p[id]),tmp[id] = val[p[id]],val[p[id]] = c[id],add(p[id]);
}
void delt(int l,int r,int id)
{
    if(p[id] < l || r < p[id]) val[p[id]] = tmp[id];
    else del(p[id]),val[p[id]] = tmp[id],add(p[id]);
}
void mo() 
{
    len = pow(n,2.0 / 3);
    
    sort(qry + 1,qry + cnt + 1,cmp);

    for(int i = 1,l = 1,r = 0,t = 0;i <= q;++i) {
        while(l < qry[i].l) del(l++);
        while(l > qry[i].l) add(--l);
        while(r < qry[i].r) add(++r);
        while(r > qry[i].r) del(r--);
        while(t < qry[i].t) addt(l,r,++t);
        while(t > qry[i].t) delt(l,r,t--);
        ans[qry[i].id] = sum;
    }
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>q;
    for(int i = 1;i <= n;++i) cin>>val[i];
    for(int i = 1;i <= q;++i) {
        cin>>op;
        if(op == 'R') cin>>p[++tot]>>c[tot];
        else cin>>qry[++cnt].l>>qry[cnt].r,qry[cnt].id = cnt,qry[cnt].t = tot;
    }

    mo();

    for(int i = 1;i <= cnt;++i) cout<<ans[i]<<'\n';

    return 0;
} 