#include<bits/stdc++.h>
using namespace std; 
#define int long long
#define N 1001000
int n,W,dp[N];
struct Food {int a,b,c;} food[N];
bool cmp(Food x,Food y) {return x.c * y.b < y.c * x.b;}
int work()
{
    sort(food + 1,food + n + 1,cmp);

    for(int i = 1;i <= n;++i)
        for(int j = W;j >= food[i].c;--j)
            dp[j] = max(dp[j],dp[j - food[i].c] + food[i].a - j * food[i].b);
    return *max_element(dp,dp + W + 1);
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>W>>n;
    for(int i = 1;i <= n;++i) cin>>food[i].a;
    for(int i = 1;i <= n;++i) cin>>food[i].b;
    for(int i = 1;i <= n;++i) cin>>food[i].c;
    cout<<work()<<endl;

    return 0;
}
