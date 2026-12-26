#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 2010
#define M 210
int n,m,pos,ans = -1,x[N],y[N],op[N],dis[M][M];
void floyd()
{
    for(int k = 1;k <= n;++k)
        for(int i = 1;i <= n;++i)
            for(int j = 1;j <= n;++j) 
                dis[i][j] = min(dis[i][j],dis[i][k] + dis[k][j]);
}
bool work()
{
    memset(dis,0x3f,sizeof(dis));
    for(int i = 1;i <= n;++i) dis[i][i] = 0;

    for(int i = 1;i <= m;++i)
        if(op[i] == 1) dis[x[i]][y[i]] = 1,dis[y[i]][x[i]] = -1;
        else dis[x[i]][y[i]] = 1,dis[y[i]][x[i]] = 1;

    floyd();

    for(int i = 1;i <= n;++i)
        for(int j = 1;j <= m;++j)
            if(dis[i][x[j]] == dis[i][y[j]]) return false;

    for(int i = 1;i <= n;++i) {
        if(dis[i][i] < 0) return false;
        int max_dis = *max_element(dis[i] + 1,dis[i] + n + 1) - *min_element(dis[i] + 1,dis[i] + n + 1);
        if(ans < max_dis) ans = max_dis,pos = i;
    }
    return ans != -1;
}
signed main() 
{
    ios::sync_with_stdio(false);

    cin>>n>>m;
    for(int i = 1;i <= m;++i) cin>>x[i]>>y[i]>>op[i];
    
    if(work() == false) cout<<"NO"<<endl;
    else {
        cout<<"YES"<<endl<<ans<<endl;
        for(int i = 1;i <= n;++i) cout<<dis[pos][i] + 1000<<" ";
        cout<<endl;
    }

    return 0;
}