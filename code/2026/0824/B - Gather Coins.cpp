#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
#define lowbit(x) (x & -x)
int h,w,n,dp[N],pre[N];
struct Coin {int r,c;} coin[N];
struct BIT
{
    int M;
    vector<int> node,idx;
    BIT(int x): M(x) {
        node.assign(M + 1,0);
        idx.assign(M + 1,0);
    }
    void upd(int pos,int w,int id) {
        for(int i = pos;i <= M;i += lowbit(i)) 
            if(node[i] < w) node[i] = w,idx[i] = id;
    }
    pair<int,int> qry(int pos) {
        int res = 0,id = 0;
        for(int i = pos;i > 0;i -= lowbit(i)) 
            if(node[i] > res) res = node[i],id = idx[i];
        return {res,id};
    }
};
void dfs(int p)
{
    if(pre[p] == -1) return;
    dfs(pre[p]);
    for(int i = coin[pre[p]].r;i < coin[p].r;++i) cout<<'D';
    for(int i = coin[pre[p]].c;i < coin[p].c;++i) cout<<'R';
}
void work()
{
    coin[++n] = {h,w};
    coin[++n] = {1,1};

    sort(coin + 1,coin + n + 1,[](Coin a,Coin b){return a.r < b.r || (a.r == b.r && a.c < b.c);});
    dp[1] = 1;
    pre[1] = -1;

    BIT sk(w);
    sk.upd(1,1,1);
    for(int i = 2;i <= n;++i) {
        auto [maxx,id] = sk.qry(coin[i].c);
        dp[i] = maxx + 1;
        pre[i] = id;
        sk.upd(coin[i].c,dp[i],i);
    }

    cout<<dp[n] - 2<<endl;
    dfs(n);
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>h>>w>>n;
    for(int i = 1;i <= n;++i) cin>>coin[i].r>>coin[i].c;
    work();

    return 0;
}