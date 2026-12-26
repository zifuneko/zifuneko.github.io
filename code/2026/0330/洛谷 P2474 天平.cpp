#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 110
int n,a,b,minn[N][N],maxx[N][N],ans1,ans2,ans3;
char re[N][N];
void floyd()
{
    for(int k = 1;k <= n;++k)
        for(int i = 1;i <= n;++i)
            for(int j = 1;j <= n;++j) {
                minn[i][j] = min(minn[i][j],minn[i][k] + minn[k][j]);
                maxx[i][j] = max(maxx[i][j],maxx[i][k] + maxx[k][j]);
            }
}
void work()
{
    for(int i = 1;i <= n;++i) 
        for(int j = 1;j <= n;++j)
            if(i == j || re[i][j] == '=') minn[i][j] = maxx[i][j] = 0;
            else if(re[i][j] == '-') minn[i][j] = -1,maxx[i][j] = -2;
            else if(re[i][j] == '+') minn[i][j] = 2,maxx[i][j] = 1;
            else minn[i][j] = 2,maxx[i][j] = -2;
    
    floyd();

    for(int c = 1;c <= n;++c) 
        for(int d = c + 1;d <= n;++d)
            if(d == a || d == b || c == a || c == b) continue;
            else if(maxx[a][d] > minn[c][b]) ans1++;
            else if(maxx[a][c] > minn[d][b]) ans1++;
            else if(minn[a][d] < maxx[c][b]) ans3++;
            else if(minn[a][c] < maxx[d][b]) ans3++;
            else if(maxx[a][d] == minn[a][d] && minn[a][d] == maxx[c][b] && maxx[c][b] == minn[c][b]) ans2++;
            else if(maxx[a][c] == minn[d][b] && minn[d][b] == minn[a][c] && minn[a][c] == maxx[d][b]) ans2++;
}
signed main() 
{
    ios::sync_with_stdio(false);

    cin>>n>>a>>b;
    for(int i = 1;i <= n;++i) 
        for(int j = 1;j <= n;++j) cin>>re[i][j];

    work();

    cout<<ans1<<" "<<ans2<<" "<<ans3<<endl;

    return 0;
}