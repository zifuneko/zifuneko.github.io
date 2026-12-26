#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
int n,l[N],r[N];
vector<bitset<N + 1>>dp(2);
int work()
{
    dp[0][0] = 1;
    for(int i = 1,state = 1;i <= n;++i,state = !state) {
        dp[state].reset();
        for(int j = l[i];j <= r[i];++j) dp[state] |= dp[!state] << (j * j);
    }
    return dp[n & 1].count();
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i <= n;++i) cin>>l[i]>>r[i];
    cout<<work()<<endl;

    return 0;
}