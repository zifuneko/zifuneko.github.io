#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1010
#define eps 1e-6
int n;
double val[N][N];
bool gauss(int n)
{
    for(int i = 1;i <= n;++i) {
        for(int j = i;j <= n;++j)
            if(fabs(val[j][i]) > eps) {swap(val[i],val[j]);break;}
                //剩余行的对应绝对值列，换到对应行。

        if(fabs(val[i][i]) < eps) return false;//找不到，无解。
        
        for(int j = n + 1;j >= i;--j) val[i][j] /= val[i][i];//系数变 1。

        for(int j = 1;j <= n;++j)
            for(int k = n + 1;k >= i;--k) 
                if(j != i) val[j][k] -= val[j][i] * val[i][k];
                    //其他剩余行对应列化 0。
    }

    return true;
}
signed main()
{
    ios::sync_with_stdio(false);
    
    cin>>n;
    for(int i = 1;i <= n;++i)
        for(int j = 1;j <= n + 1;++j) cin>>val[i][j];

    if(gauss(n) == false) cout<<"No Solution"<<endl;
    else for(int i = 1;i <= n;++i) cout<<fixed<<setprecision(2)<<val[i][n + 1]<<endl;

    return 0;
}