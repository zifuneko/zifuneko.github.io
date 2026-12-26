#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1010
#define eps 1e-15
int n,m,x,y,deg[N];
bool edge[N][N];
double p,q,val[N][N];
int gauss(int n,int m)
{
    int cur = 1;
    for(int i = 1;i <= n;++i) {
        for(int j = cur;j <= m;++j)
            if(fabs(val[j][i]) > eps) {swap(val[cur],val[j]);break;}
        if(fabs(val[cur][i]) < eps) continue;
        
        for(int j = n + 1;j >= i;--j) val[cur][j] /= val[cur][i];

        for(int j = 1;j <= m;++j)
            if(j != cur)
                for(int k = n + 1;k >= i;--k) val[j][k] -= val[j][i] * val[cur][k];
        ++cur;
    }

    for(int i = cur;i <= n;++i)
        if(fabs(val[i][n + 1]) > eps) return 0;
    return (cur <= n ? 2 : 1);
}
void work()
{
    val[1][n + 1] = p / q;
    for(int i = 1;i <= n;++i) {
        val[i][i] = 1;
        for(int j = 1;j <= n;++j)
            if(edge[i][j] == true) val[i][j] = -(1 - p / q) / deg[j];
    }

    gauss(n,n);

    for(int i = 1;i <= n;++i) cout<<fixed<<setprecision(9)<<val[i][n + 1]<<endl;
}
signed main()
{
    ios::sync_with_stdio(false);
    
    cin>>n>>m>>p>>q;
    for(int i = 1;i <= m;++i) {
        cin>>x>>y;
        edge[x][y] = edge[y][x] = true;
        deg[x]++,deg[y]++;
    }

    work();

    return 0;
}