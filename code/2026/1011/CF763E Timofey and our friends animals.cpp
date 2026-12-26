#include<bits/stdc++.h>
using namespace std;
#define N 1000010
int n,q,k,m,x,y,l,r,res,ans[N],len,block[N];
vector<int> fri[N];
struct Qry {int l,r,id;} qry[N];
bool cmp(Qry a,Qry b) {return block[a.l] < block[b.l] || (block[a.l] == block[b.l] && a.r < b.r);}
stack<int> his;
struct Dsu
{
    int M;
    vector<int> f,siz;
    stack<pair<int,int>> his;
    void set(int x) 
    {
        M = x;
        f.assign(M + 1,0);
        siz.assign(M + 1,0);
        for(int i = 1;i <= M;++i) f[i] = i,siz[i] = 1;
    }
    int find(int x) {return (x == f[x]) ? x : find(f[x]);}
    void merge(int x,int y,bool save = true) 
    {
        int X = find(x),Y = find(y);
        if(X == Y) return;
        if(siz[X] < siz[Y]) swap(X,Y);
        if(save == true) his.push({X,Y});
        f[Y] = find(X);
        siz[X] += siz[Y];
    }
    void undo()
    {
        if(his.empty() == true) return;
        auto [fa,son] = his.top();
        his.pop();
        siz[fa] -= siz[son];
        f[son] = son;
    }
    void back(int t = 0) {while(his.size() > t) undo();}
    void clear() {for(int i = 1;i <= M;++i) f[i] = i,siz[i] = 1;}
} sk;
void add(int u,int l,int r,bool save) 
{
    if(save == true) his.push(res);
    res++;
    for(auto v : fri[u])
        if(l <= v && v <= r && sk.find(u) != sk.find(v)) sk.merge(u,v,save),res--;
}
void clear()
{
    sk.clear();
    res = 0;
}
void roll_back()
{
    while(his.empty() == false) res = his.top(),his.pop();
    sk.back();
}
void roll_back_mo() 
{
    sk.set(n);

    len = sqrt(n);
    for(int i = 1;i <= n;++i) block[i] = (i - 1) / len + 1;
    sort(qry + 1,qry + q + 1,cmp);

    for(int i = 1,l,r;i <= q;++i) {
        if(block[qry[i].l] != block[qry[i - 1].l]) r = min(n,block[qry[i].l] * len),l = r + 1,clear();

        if(block[qry[i].l] != block[qry[i].r]) {
            while(r < qry[i].r) add(++r,l,r,false);
            int ori_l = l;
            while(l > qry[i].l) add(--l,l,r,true);
            l = ori_l; 
        }
        else for(int j = qry[i].l;j <= qry[i].r;++j) add(j,qry[i].l,j,true);
        
        ans[qry[i].id] = res;

        roll_back();
    }
}
signed main()
{
    ios::sync_with_stdio(false);
    
    cin>>n>>k>>m;
    for(int i = 1;i <= m;++i) {
        cin>>x>>y;
        fri[x].push_back(y);
        fri[y].push_back(x);
    }
    cin>>q;
    for(int i = 1;i <= q;++i) cin>>l>>r,qry[i] = {l,r,i};
    
    roll_back_mo();
    
    for(int i = 1;i <= q;++i) cout<<ans[i]<<endl;
    
    return 0;
}