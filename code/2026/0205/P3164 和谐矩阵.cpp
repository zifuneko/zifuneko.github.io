#include<bits/stdc++.h>
using namespace std;
#define int long long
#define p(x,y) ((x - 1) * m + y)
#define N 2010
int n,m,x,y,ans[N];
bitset<N> val[N];
void cal(int id,int x,int y)
{
    if(1 <= x && x <= n && 1 <= y && y <= m) val[id][p(x,y)] = val[p(x,y)][id] = true;
}
int gauss(int n,int m)
{
    int cur = 1;
    for(int i = 1;i <= n;++i) {
        for(int j = cur;j <= m;++j)
            if(val[j][i] == true) {swap(val[cur],val[j]);break;}
        
        if(val[cur][i] == false) { 
            for(int j = 1;j <= m;++j)
                if(val[j][i] == true) val[j][i] = val[j][i] ^ true,val[j][n + 1] = val[j][n + 1] ^ true;
        }

        for(int j = 1;j <= m;++j)
            if(j != cur && val[j][i] == true) val[j] ^= val[cur];
        cur++;
    }

    for(int i = cur;i <= m;++i)
        if(val[i][n + 1] == true) return 0;
    return (cur <= n ? 2 : 1);
}
void work()
{
    for(int i = 1;i <= n;++i) 
        for(int j = 1;j <= m;++j) {
            cal(p(i,j),i,j);
            cal(p(i,j),i + 1,j);
            cal(p(i,j),i - 1,j);
            cal(p(i,j),i,j + 1);
            cal(p(i,j),i,j - 1);
        }

    gauss(n * m,n * m);

    for(int i = 1,id = 1;i <= n;++i) {
        for(int j = 1;j <= m;++j,++id) 
            if(val[id][id] == true) cout<<val[id][n * m + 1]<<" ";
            else cout<<1<<" ";
        cout<<endl;
    }
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>m;
    work();

    return 0;
}