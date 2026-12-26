#include<bits/stdc++.h>
using namespace std; 
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
#define N 1000100
int t,n,q,l,r,val[N],sum[N];
void init() 
{
    map<int,int> sk;
    for(int i = 1;i <= n;++i) { 
        if(sk.find(val[i]) == sk.end()) sk[val[i]] = rnd();
        val[i] = sk[val[i]];
    }
    
    for(int i = 1;i <= n;++i) sum[i] = sum[i - 1] ^ val[i];
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>t;
    while(t--) {
        cin>>n>>q;
        for(int i = 1;i <= n;++i) cin>>val[i];

        init();

        while(q--) {
            cin>>l>>r;
            cout<<(sum[r] == sum[l - 1] ? "YES" : "NO")<<endl;
        }
    }
    
    return 0;
}