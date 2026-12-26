#include<bits/stdc++.h>
using namespace std;
#define N 81
#define M 6401
int n,m,q,u[M],v[M],dis[N][N],val[N] = {1},dp[2][N][M],tmp[2][N][M];
void floyd()
{
    memset(dis,0x3f,sizeof(dis));
    for(int i = 1;i <= m;++i) dis[u[i]][v[i]] = 1;
    for(int i = 1;i <= n;i++) dis[i][i] = 0;

    for(int k = 1;k <= n;++k)
        for(int i = 1;i <= n;++i)
            for(int j = 1;j <= n;++j) dis[i][j] = min(dis[i][j],dis[i][k] + dis[k][j]);
}
void chmin(int &x,int y) {x = min(x,y);}
int work()
{
    floyd();

    memset(dp,0x3f,sizeof(dp));
    dp[0][1][0] = dp[1][1][0] = 0;
    for(int tc = 0;tc < q;++tc) {
        memset(tmp,0x3f,sizeof(tmp));
        for(int i = 0;i < 2;++i)
            for(int j = 1;j <= n;++j)
                for(int k = 0;k <= n * q;++k)
                    if(dp[i][j][k] < 1e9) {
                        chmin(tmp[i][j][k + dis[val[tc]][val[tc + 1]]],dp[i][j][k]);
                        chmin(tmp[!i][val[tc]][dp[i][j][k] + dis[j][val[tc + 1]]],k);
                    }
        memcpy(dp,tmp,sizeof(tmp));
    } 

    int ans = 1e9;
    for(int i = 0;i < 2;++i)
        for(int j = 1;j <= n;++j) 
            for(int k = 0;k <= q * n;++k) ans = min(ans,max(dp[i][j][k],k));
    return ans;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>m;
    for(int i = 1;i <= m;++i) cin>>u[i]>>v[i];
    cin>>q;
    for(int i = 1;i <= q;++i) cin>>val[i];
    cout<<work()<<endl;

    return 0;
}