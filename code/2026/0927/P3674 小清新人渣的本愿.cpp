#include<bits/stdc++.h>
using namespace std;
#define N 100010
#define lim 100000
int n,q,val[N],ans[N],num[N],len;
struct Qry {int l,r,id,w,op;} qry[N];
bitset<N> res1,res2;
bool cmp(Qry a,Qry b)
{
    int ida = (a.l - 1) / len + 1;
    int idb = (b.l - 1) / len + 1;
    return ida < idb || (ida == idb && a.r < b.r);
}
void add(int pos) 
{
    if(++num[val[pos]] == 1) res1[val[pos]] = res2[lim - val[pos]] = true;
}
void del(int pos) 
{
    if(--num[val[pos]] == 0) res1[val[pos]] = res2[lim - val[pos]] = false;
}
void mo() 
{
    len = sqrt(n);
    
    sort(qry + 1,qry + q + 1,cmp);

    for(int i = 1,l = 1,r = 0;i <= q;++i) {
        while(l > qry[i].l) add(--l);
        while(r < qry[i].r) add(++r);
        while(r > qry[i].r) del(r--);
        while(l < qry[i].l) del(l++);

        if(qry[i].op == 1) ans[qry[i].id] = (res1 & (res1 << qry[i].w)).any();
        else if(qry[i].op == 2) ans[qry[i].id] = (res1 & (res2 >> (lim - qry[i].w))).any();
        else {
            for(int j = 1;j * j <= qry[i].w;++j)
                if(qry[i].w % j == 0 && res1[j] == true && res1[qry[i].w / j] == true) {
                    ans[qry[i].id] = true;
                    break;
                }
        }
    }
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>q;
    for(int i = 1;i <= n;++i) cin>>val[i];
    for(int i = 1;i <= q;++i) cin>>qry[i].op>>qry[i].l>>qry[i].r>>qry[i].w,qry[i].id = i;

    mo();

    for(int i = 1;i <= q;++i) cout<<(ans[i] == true ? "hana" : "bi")<<'\n';

    return 0;
} 