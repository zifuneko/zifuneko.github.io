#include<bits/stdc++.h>
using namespace std;
#define N 50
int n,m,sg[N][N][N][N][2];
char s[N][N];
int dfs(int d,int u,int l,int r,int col)
{
    if(d > u || l > r) return 0;
    else if(sg[d][u][l][r][col] != -1) return sg[d][u][l][r][col];

    bitset<100> sk;
    sk.set();
    for(int i = 1;i <= n;++i)
        for(int j = 1,x = i + j,y = i + m - j;j <= m;++j,++x,--y)
            if(x % 2 != col || x < d || u < x || y < l || r < y) continue;
            else if(s[i][j] == 'L') sk[dfs(d,x - 1,l,r,col) ^ dfs(x + 1,u,l,r,col)] = false;
            else if(s[i][j] == 'R') sk[dfs(d,u,l,y - 1,col) ^ dfs(d,u,y + 1,r,col)] = false;
            else sk[dfs(d,x - 1,l,y - 1,col) ^ dfs(x + 1,u,l,y - 1,col) ^ dfs(d,x - 1,y + 1,r,col) ^ dfs(x + 1,u,y + 1,r,col)] = false;
    return sg[d][u][l][r][col] = sk._Find_first();
}
bool work()
{
    memset(sg,-1,sizeof(sg));
    return (dfs(1,n + m,1,n + m,0) ^ dfs(1,n + m,1,n + m,1)) > 0;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>m;
    for(int i = 1;i <= n;++i) cin>>s[i] + 1;
    cout<<(work() == true ? "WIN" : "LOSE")<<endl;

    return 0;
}