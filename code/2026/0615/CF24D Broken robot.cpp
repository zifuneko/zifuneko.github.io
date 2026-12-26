#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1010
int n,m,x,y;
double val[N][N];
void gauss(int n)
{
    for(int i = 1;i <= n;++i) { 
        if(i < n) val[i][i + 1] /= val[i][i];
        val[i][n + 1] /= val[i][i];
        val[i][i] /= val[i][i];
        val[i + 1][i + 1] -= val[i][i + 1] * val[i + 1][i];
        val[i + 1][n + 1] -= val[i][n + 1] * val[i + 1][i];
        val[i + 1][i] -= val[i][i] * val[i + 1][i];
    } 
    for(int i = n - 1;i >= 1;--i) val[i][n + 1] -= val[i][i + 1] * val[i + 1][n + 1];
}
double work()
{
    n -= x;
    if(m == 1) return 2 * n;
    while(n--) {
        for(int i = 1;i <= m;++i)
            if(i == 1) val[i][i] = 2,val[i][i + 1] = -1,val[i][m + 1] += 3;
            else if(i == m) val[i][i] = 2,val[i][i - 1] = -1,val[i][m + 1] += 3;
            else val[i][i] = 3,val[i][i - 1] = val[i][i + 1] = -1,val[i][m + 1] += 4;
        gauss(m);
    } 
    return val[y][m + 1];
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>m>>x>>y;
    cout<<fixed<<setprecision(9)<<work()<<endl;
}