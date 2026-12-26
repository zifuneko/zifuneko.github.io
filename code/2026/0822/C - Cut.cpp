#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
#define M 21
int n,q,l,r,val[N],f[N][M];
map<int,vector<int>> fac;
map<int,int> cnt;
void init()
{   
    for(int i = 1;i <= n;++i) {
        for(int j = 2;j * j <= val[i];++j)
            if(val[i] % j == 0) {
                while(val[i] % j == 0) val[i] /= j;
                fac[i].push_back(j);
            }
        if(val[i] > 1) fac[i].push_back(val[i]);
    }

    for(int l = 1,r = 0,num = 0;l <= n;++l) {
        while((r < l) || (r <= n && num == 0))
            for(auto i : fac[++r]) num += (++cnt[i] == 2);

        f[l][0] = r;

        for(auto i : fac[l]) num -= (--cnt[i] == 1);
    }

    f[n + 1][0] = n + 1;

    for(int i = 1;i <= 20;++i)
        for(int j = 1;j <= n + 1;++j) f[j][i] = f[f[j][i - 1]][i - 1];
}
int work()
{
    int ans = 0;
    for(int i = 20;i >= 0;--i)
        if(f[l][i] <= r) l = f[l][i],ans += 1ll << i;
    return ans + 1;
}
signed main()
{
    ios::sync_with_stdio(false);
    
    cin>>n>>q;
    for(int i = 1;i <= n;++i) cin>>val[i];

    init();

    while(q--) cin>>l>>r,cout<<work()<<endl;
    
    return 0;
}