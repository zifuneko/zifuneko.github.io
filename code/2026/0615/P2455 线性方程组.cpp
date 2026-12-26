#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1010
#define eps 1e-6
int n;
double val[N][N];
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
signed main()
{
    ios::sync_with_stdio(false);
    
    cin>>n;
    for(int i = 1;i <= n;++i)
        for(int j = 1;j <= n + 1;++j) cin>>val[i][j];

    int res = gauss(n,n);
    if(res == 2) cout<<0<<endl;
    else if(res == 0) cout<<-1<<endl;
    else for(int i = 1;i <= n;++i) cout<<"x"<<i<<"="<<fixed<<setprecision(2)<<val[i][n + 1]<<endl;

    return 0;
}