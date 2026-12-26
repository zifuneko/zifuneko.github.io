#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 200010
int n,q,val[N],ans1[N],ans2[N],num[N],sum1,sum2,len;
struct Qry {int l,r,id;} qry[N];
bool cmp(Qry a,Qry b) 
{
    int ida = (a.l - 1) / len + 1;
    int idb = (b.l - 1) / len + 1;
    return ida < idb || (ida == idb && a.r < b.r);
}
void add(int pos) 
{
    sum1 += num[val[pos]];
    ++num[val[pos]];
}
void del(int pos) 
{
    --num[val[pos]];
    sum1 -= num[val[pos]];
}
void mo() 
{
    len = sqrt(n);
    
    sort(qry + 1,qry + q + 1,cmp);

    for(int i = 1,l = 1,r = 0;i <= q;++i) {
        while(l < qry[i].l) del(l++);
        while(l > qry[i].l) add(--l);
        while(r < qry[i].r) add(++r);
        while(r > qry[i].r) del(r--);
        ans1[qry[i].id] = sum1;
        ans2[qry[i].id] = (r - l + 1) * (r - l) / 2;
        if(ans1[qry[i].id] == 0) ans2[qry[i].id] = 1;
        else {
            int g = __gcd(ans1[qry[i].id],ans2[qry[i].id]);
            ans1[qry[i].id] /= g;
            ans2[qry[i].id] /= g;
        }
    }
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>q;
    for(int i = 1;i <= n;++i) cin>>val[i];
    for(int i = 1;i <= q;++i) cin>>qry[i].l>>qry[i].r,qry[i].id = i;

    mo();

    for(int i = 1;i <= q;++i) cout<<ans1[i]<<'/'<<ans2[i]<<endl;

    return 0;
} 