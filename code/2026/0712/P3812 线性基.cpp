#include<bits/stdc++.h>
using namespace std;
#define int long long
int t,n,x;
struct Basis 
{
    vector<int> basis;
    void init() {basis.clear();}
    void add(int w) {
        for(auto x : basis) w = min(w,w ^ x);
        for(auto &x : basis) x = min(x,x ^ w);
        if(w > 0) basis.push_back(w);
    }
    int cal_max() {
        int ans = 0;
        for(auto x : basis)
            if((ans ^ x) > ans) ans ^= x;
        return ans;
    }
} sk;
signed main()
{
    ios::sync_with_stdio(false);
    
    cin>>n;
    for(int i = 1;i <= n;++i) cin>>x,sk.add(x);
    cout<<sk.cal_max()<<endl;
    
    return 0;
}