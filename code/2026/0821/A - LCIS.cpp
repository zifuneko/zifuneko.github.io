//O(n^3)
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 510
int n,m,x,y,a[N],b[N],dp[N][N];
void print_ans(int x,int y)
{
    if(dp[x][y] == 1) cout<<b[y]<<" ";
    else if(x == 0 || y == 0);
    else if(dp[x][y] == dp[x - 1][y]) print_ans(x - 1,y);
    else {
        for(int i = y - 1;i >= 1;--i) {
            if(b[i] < b[y] && dp[x][y] == dp[x - 1][i] + 1) {
                print_ans(x,i);
                cout<<b[y]<<" ";
                return;
            }
        }
    }
}
int work()
{
    a[0] = b[0] = -1e15;

    int maxx = 0;
    for(int i = 1;i <= n;++i)
        for(int j = 1;j <= m;++j)
            if(a[i] == b[j]) {
                for(int k = 0;k < j;++k)
                    if(b[k] < a[i]) dp[i][j] = max(dp[i][j],dp[i - 1][k] + 1);
                if(maxx < dp[i][j]) maxx = dp[i][j],x = i,y = j;
            }
            else dp[i][j] = dp[i - 1][j];
    return maxx;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i <= n;++i) cin>>a[i];
    cin>>m;
    for(int i = 1;i <= m;++i) cin>>b[i];

    cout<<work()<<endl;
    print_ans(x,y);

    return 0;
}
//O(n^2)
#include<bits/stdc++.h>
using namespace std;
const int N = 505;
int a[N],b[N];
int f[N][N];
int pre[N][N];
signed main()
{
    int n;
    scanf("%d",&n);
    for(int i = 1;i<=n;i++)
    {
        scanf("%d",&a[i]);
    }
    int m;
    scanf("%d",&m);
    for(int i = 1;i<=m;i++)
    {
        scanf("%d",&b[i]);
    }
    for(int i = 1;i<=n;i++)
    {
        int maxx = 0;
        int x = 0;
        for(int j = 1;j<=m;j++)
        {
            f[i][j] = f[i-1][j];
            pre[i][j] = j;
            if(a[i] == b[j])
            {
                if(f[i][j]<maxx+1)
                {
                    f[i][j] = maxx+1;
                    pre[i][j] = x;
                }
            }
            if(b[j]<a[i])
            {
                if(f[i-1][j]>maxx)
                {
                    maxx = f[i-1][j];
                    x = j;
                }
            }
        }
    }
    int ji = 0,maxx = 0;
    for(int i = 1;i<=m;i++)
    {
        if(f[n][i]>maxx)
        {
            maxx = f[n][i];
            ji = i;
        }
    }
    int l = n,r = ji;
    printf("%d\n",maxx);
    if(!maxx)
    {
        return 0;
    }
    int ans[N],cnt = 0;
    while(l||r)
    {
        if(pre[l][r]!=r)
        {
            ans[++cnt] = b[r];
        }
        r = pre[l][r];
        l--;
    }
    for(int i = cnt;i;i--)
    {
        printf("%d ",ans[i]);
    }
    return 0;
}