#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 2010
int t,n,m,x,y,deg[N];
bitset<N> val[N];
void gauss(int n,int m)
{
    for(int i = 1;i <= n;++i) {
        for(int j = i;j <= m;++j)
            if(val[j][i] == true) {swap(val[i],val[j]);break;}
        
        if(val[i][i] == false) continue;

        for(int j = 1;j <= m;++j)
            if(j != i && val[j][i] == true) val[j] ^= val[i];
    }
}
void work()
{
    for(int i = 1;i <= n;++i)
        if(deg[i] % 2 == 1) val[i][i] = val[i][n + 1] = true;

    gauss(n,n);

    int maxx = 0;
    for(int i = 1;i <= n;++i) maxx = max(maxx,(int)val[i][n + 1] + 1);
    cout<<maxx<<endl;
    for(int i = 1;i <= n;++i) cout<<val[i][n + 1] + 1<<" ";
    cout<<endl;
}
signed main()
{
    ios::sync_with_stdio(false);    

    cin>>t;
    while(t--) {
        cin>>n>>m;
        for(int i = 1;i <= m;++i) {
            cin>>x>>y;
            val[x][y] = val[y][x] = true;
            deg[x]++;deg[y]++;
        }

        work();

        for(int i = 1;i <= n;++i) {
            deg[i] = 0;
            for(int j = 1;j <= n + 1;++j) val[i][j] = false;
        }
    }
    
    return 0;
}