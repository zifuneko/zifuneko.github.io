#include<bits/stdc++.h>
using namespace std;
#define N 1000010
int n,q,l,r,val[N],ans[N],res,len,maxx[N],minn[N],block[N];
struct Qry {int l,r,id;} qry[N];
bool cmp(Qry a,Qry b) {return block[a.l] < block[b.l] || (block[a.l] == block[b.l] && a.r < b.r);}
struct His {int x,max_w,min_w,pre_res;};
stack<His> his;
void Discretize(int *a,int n) 
{
    vector<int> tmp;
    for(int i = 1;i <= n;++i) tmp.push_back(a[i]);
            
    sort(tmp.begin(),tmp.end());
    tmp.erase(unique(tmp.begin(),tmp.end()),tmp.end());
    for(int i = 1;i <= n;++i) a[i] = lower_bound(tmp.begin(),tmp.end(),a[i]) - tmp.begin() + 1;
}
void add(int pos,bool save) 
{
    int w = val[pos];
    if(save == true) his.push({w,maxx[w],minn[w],res});
    maxx[w] = max(maxx[w],pos);
    minn[w] = min(minn[w],pos);
    res = max(res,maxx[w] - minn[w]);
}
void clear()
{
    for(int i = 1;i <= n;++i) maxx[i] = 0,minn[i] = n + 1;
    res = 0;
}
void roll_back()
{
    while(his.empty() == false) {
        auto [x,max_w,min_w,pre_res] = his.top();
        his.pop();
        maxx[x] = max_w;
        minn[x] = min_w;
        res = pre_res;
    }
}
void rollback_mo() 
{
    Discretize(val,n);

    len = sqrt(n);
    for(int i = 1;i <= n;++i) block[i] = (i - 1) / len + 1;
    sort(qry + 1,qry + q + 1,cmp);

    for(int i = 1,l,r;i <= q;++i) {
        if(block[qry[i].l] != block[qry[i - 1].l]) r = min(n,block[qry[i].l] * len),l = r + 1,clear();

        if(block[qry[i].l] != block[qry[i].r]) {
            while(r < qry[i].r) add(++r,false);
            int ori_l = l;
            while(l > qry[i].l) add(--l,true);
            l = ori_l; 
        }
        else for(int j = qry[i].l;j <= qry[i].r;++j) add(j,true);

        ans[qry[i].id] = res;
        
        roll_back();
    }
}
signed main()
{
    ios::sync_with_stdio(false);
    
    cin>>n;
    for(int i = 1;i <= n;++i) cin>>val[i];
    cin>>q;
    for(int i = 1;i <= q;++i) cin>>l>>r,qry[i] = {l,r,i};
    
    rollback_mo();
    
    for(int i = 1;i <= q;++i) cout<<ans[i]<<'\n';
    
    return 0;
}