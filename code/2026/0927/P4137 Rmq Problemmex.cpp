#include<bits/stdc++.h>
using namespace std;
#define N 200010
int n,q,val[N],ans[N],num[N],len;
bitset<N> sk;
struct Qry {int l,r,id;} qry[N];
bool cmp(Qry a,Qry b) 
{
    int ida = (a.l - 1) / len + 1;
    int idb = (b.l - 1) / len + 1;
    return ida < idb || (ida == idb && a.r < b.r);
}
void add(int pos) 
{
    if(++num[val[pos]] == 1) sk[val[pos]] = false;
}
void del(int pos) 
{
    if(--num[val[pos]] == 0) sk[val[pos]] = true;
}
void mo() 
{
    sk.set();

    len = sqrt(n);
    
    sort(qry + 1,qry + q + 1,cmp);

    for(int i = 1,l = 1,r = 0;i <= q;++i) {
        while(l > qry[i].l) add(--l);
        while(r < qry[i].r) add(++r);
        while(r > qry[i].r) del(r--);
        while(l < qry[i].l) del(l++);
        ans[qry[i].id] = sk._Find_first();
    }
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>q;
    for(int i = 1;i <= n;++i) cin>>val[i];
    for(int i = 1;i <= q;++i) cin>>qry[i].l>>qry[i].r,qry[i].id = i;

    mo();

    for(int i = 1;i <= q;++i) cout<<ans[i]<<'\n';

    return 0;
} 