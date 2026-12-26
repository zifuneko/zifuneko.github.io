#include<bits/stdc++.h>
using namespace std;
#define N 200010
#define int long long
int t,n,val[N],a[N],dp[N][30];
void ST_ini(int n)
{
    for(int i = 1;i <= n;++i) dp[i][0] = val[i];
    
    for(int l = 1;(1 << l) <= n;++l)
        for(int j = 1;j + (1 << l) - 1 <= n;++j) 
            dp[j][l] = __gcd(dp[j][l - 1],dp[j + (1 << l - 1)][l - 1]);
}
int ST_q(int l,int r)
{
    int k = log(r - l + 1) / log(2.0);
    return __gcd(dp[l][k],dp[r - (1 << k) + 1][k]);
}
bool judge(int x)
{
    if(x == 0) return true;
    for(int l = 1,r = x;r < n;++l,++r)
        if(ST_q(l,r) > 1) return true;
    return false;
}
int binary_search_max(int left,int right)
{
    while(left <= right) {
        int mid = left + (right - left >> 1);
        if(judge(mid) == true) left = mid + 1;
        else right = mid - 1;
    }
    return right;
}
signed main()
{   
    ios::sync_with_stdio(false);

    cin>>t;
    while(t--) {
        cin>>n;
        for(int i = 1;i <= n;++i) cin>>a[i];
        for(int i = 1;i < n;++i) val[i] = abs(a[i + 1] - a[i]);
        
        ST_ini(n);
        
        cout<<binary_search_max(0,n - 1) + 1<<endl;
    }

    return 0;
}