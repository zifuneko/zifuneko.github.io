#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 2000010
int n,q,k,val[N],ans[N],num[N],sum[N],res,len,l,r;
struct Qry {int l,r,id;} qry[N];
bool cmp(Qry a,Qry b) 
{
    int ida = (a.l - 1) / len + 1;
    int idb = (b.l - 1) / len + 1;
    return ida < idb || (ida == idb && a.r < b.r);
}
void add(int pos) 
{
    res += num[sum[pos] ^ k];
    ++num[sum[pos]];
}
void del(int pos) 
{
    --num[sum[pos]];
    res -= num[sum[pos] ^ k];
}
void mo() 
{
    len = sqrt(n);
    
    sort(qry + 1,qry + q + 1,cmp);

    l = 0,r = 0;

    num[0]++;
    for(int i = 1;i <= q;++i) {
        while(l < qry[i].l) del(l++);
        while(l > qry[i].l) add(--l);
        while(r < qry[i].r) add(++r);
        while(r > qry[i].r) del(r--);
        ans[qry[i].id] = res;
    }
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>q>>k;
    for(int i = 1;i <= n;++i) cin>>val[i],sum[i] = sum[i - 1] ^ val[i];
    for(int i = 1;i <= q;++i) cin>>qry[i].l>>qry[i].r,qry[i].id = i,qry[i].l--;

    mo();

    for(int i = 1;i <= q;++i) cout<<ans[i]<<endl;

    return 0;
}