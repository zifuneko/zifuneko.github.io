#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
#define mod 998244353
int t,n,x,fac[N],val[N];
map<int,vector<int>> sk;
void cal(int x)
{
    for(int i = 2;i * i <= x;++i) {
        int ww = 1;
        while(x % i == 0) x /= i,ww *= i;
        if(ww > 1) sk[i].push_back(ww);
    }
    if(x > 1) sk[x].push_back(x);
}
int work()
{
    for(int i = 1;i <= n;++i) val[i] = 1;
        
    for(auto [x,w] : sk) {
        sort(w.begin(),w.end(),greater<int>());
        for(int i = 0;i < w.size();++i) (val[i + 1] *= w[i]) %= mod;
    }

    int ans = 0;
    for(int i = 1;i <= n;++i) ans += val[i];
    return ans % mod;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>t;
    while(t--) {
        cin>>n;
        for(int i = 1;i <= n;++i) cin>>x,cal(x);
        cout<<work()<<endl;
        sk.clear();
    }

    return 0;
}