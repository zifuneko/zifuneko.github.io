#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 100
int n,m,x,y,ans[N];
bitset<N> val[N],tmp[N];
int gauss(int n,int m)
{
    for(int i = 1;i <= n;++i) {
        for(int j = i;j <= m;++j)
            if(val[j][i] == true) {swap(val[i],val[j]);break;}
        if(val[i][i] == false) continue;

        for(int j = 1;j <= m;++j)
            if(j != i && val[j][i] == true) val[j] ^= val[i];
    }
    return (val[m][n + 1] == false);
}
bool work()
{
    for(int i = 1,w = 1;i <= n;++i,w <<= 1) {
        for(int j = 1;j <= n;++j) val[j] = tmp[j];
        for(int j = 1;j <= n;++j) val[n + 1][j] = false;
        val[n + 1][i] = val[n + 1][n + 1] = true;

        if(gauss(n,n + 1) == 0) return false;
        for(int j = 1;j <= n;++j)
            if(val[j][n + 1] == true) ans[j] |= w;
    }
    return true;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>m;
    for(int i = 1;i <= m;++i) {
        cin>>x>>y;
        tmp[x][y] = tmp[y][x] = true;
    }

    if(work() == false) cout<<"No"<<endl;
    else {
        cout<<"Yes"<<endl;
        for(int i = 1;i <= n;++i) cout<<ans[i]<<" ";
    }

    return 0;
}