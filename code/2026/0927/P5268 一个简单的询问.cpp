#include<bits/stdc++.h>
using namespace std;
#define N 200010
int n,q,val[N],l1,l2,r1,r2,cnt,ans[N],len,res,numl[N],numr[N];
struct Qry {int l,r,id,sta;} qry[N];
bool cmp(Qry a,Qry b) 
{
    int ida = (a.l - 1) / len + 1;
    int idb = (b.l - 1) / len + 1;
    return ida < idb || (ida == idb && a.r < b.r);
}
void add(int pos,int op) 
{
    if(op == 0) res -= numr[val[pos + 1]],numl[val[pos + 1]]--;
    else res += numl[val[pos]],numr[val[pos]]++;
}
void del(int pos,int op) 
{
    if(op == 0) res += numr[val[pos + 1]],numl[val[pos + 1]]++;
    else res -= numl[val[pos]],numr[val[pos]]--;
}
void mo() 
{
    len = sqrt(n);
    
    sort(qry + 1,qry + cnt + 1,cmp);

    res = 0;
    for(int i = 1,l = 1,r = 0;i <= cnt;++i) {
        while(l > qry[i].l) add(--l,0);
        while(r < qry[i].r) add(++r,1);
        while(r > qry[i].r) del(r--,1);
        while(l < qry[i].l) del(l++,0);
        ans[qry[i].id] += qry[i].sta * res;
    }
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i <= n;++i) cin>>val[i];
    cin>>q;
    for(int i = 1;i <= q;++i) {
        cin>>l1>>r1>>l2>>r2;
        qry[++cnt] = {r1,r2,i,1};
        qry[++cnt] = {r1,l2 - 1,i,-1};
        qry[++cnt] = {l1 - 1,r2,i,-1};
        qry[++cnt] = {l1 - 1,l2 - 1,i,1};
    }

    mo();

    for(int i = 1;i <= q;++i) cout<<ans[i]<<'\n';

    return 0;
} 