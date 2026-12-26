#include<bits/stdc++.h>
using namespace std;
#define N 1000010
int n,q,l,r,k,val[N],ans[N],num[N],minn[N],len,block[N];
struct Qry {int l,r,k,id;} qry[N];
bool cmp(Qry a,Qry b) {return block[a.l] < block[b.l] || (block[a.l] == block[b.l] && a.r < b.r);}
struct His {int w,pre_minn;};
stack<His> his;
void add(int pos,bool save) 
{
    int w = val[pos];
    ++num[w];
    if(save == true) his.push({w,minn[num[w]]});
    minn[num[w]] = min(minn[num[w]],w);
}
void clear()
{
    for(int i = 1;i <= n;++i) num[i] = 0,minn[i] = 1e9;
}
void roll_back()
{
    while(his.empty() == false) {
        auto [w,pre_minn] = his.top();
        his.pop();
        minn[num[w]] = pre_minn;
        num[w]--;
    }
}
void roll_back_mo() 
{
    len = sqrt(n);
    for(int i = 1;i <= n;++i) block[i] = (i - 1) / len + 1;
    sort(qry + 1,qry + q + 1,cmp);
    clear();

    for(int i = 1,l,r;i <= q;++i) {
        if(block[qry[i].l] != block[qry[i - 1].l]) r = min(n,block[qry[i].l] * len),l = r + 1,clear();

        if(block[qry[i].l] != block[qry[i].r]) {
            while(r < qry[i].r) add(++r,false);
            int ori_l = l;
            while(l > qry[i].l) add(--l,true);
            l = ori_l; 
        }
        else for(int j = qry[i].l;j <= qry[i].r;++j) add(j,true);

        ans[qry[i].id] = minn[qry[i].k] < 1e9 ? minn[qry[i].k] : -1;

        roll_back();
    }
}
signed main()
{
    ios::sync_with_stdio(false);
    
    cin>>n>>q;
    for(int i = 1;i <= n;++i) cin>>val[i];
    for(int i = 1;i <= q;++i) cin>>l>>r>>k,qry[i] = {l,r,(r - l + 1) / k + 1,i};
    
    roll_back_mo();
    
    for(int i = 1;i <= q;++i) cout<<ans[i]<<'\n';
    
    return 0;
}