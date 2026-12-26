#include<bits/stdc++.h>
using namespace std; 
#define int long long
#define N 2000010
int n,val[N],st = 1;
map<int,vector<int>> pos;
struct Hash
{
    int base1 = 13331,base2 = 6151,mod1 = 1000000009,mod2 = 1000000007;
    vector<int> h1,h2,p1,p2;
    void init_hash(int m) {
        h1.assign(m + 1,0);
        h2.assign(m + 1,0);
        p1.assign(m + 1,0);
        p2.assign(m + 1,0);

        p1[0] = p2[0] = 1;
        for(int i = 1;i <= n;++i) {
            p1[i] = (p1[i - 1] * base1) % mod1;
            p2[i] = (p2[i - 1] * base2) % mod2;
            h1[i] = (h1[i - 1] * base1 + val[i]) % mod1;
            h2[i] = (h2[i - 1] * base2 + val[i]) % mod2;
        }
    }
    pair<int,int> get_hash(int l,int r) {
        int res1 = ((h1[r] - h1[l - 1] * p1[r - l + 1]) % mod1 + mod1) % mod1;
        int res2 = ((h2[r] - h2[l - 1] * p2[r - l + 1]) % mod2 + mod2) % mod2;
        return {res1,res2};
    }
} ss;
void work()
{
    ss.init_hash(n);
    for(int i = 1;i <= n;++i) {
        for(auto x : pos[val[i]]) 
            if(x - st + 1 >= i - x && ss.get_hash(x + 1,i) == ss.get_hash(x - (i - x) + 1,x)) st = x + 1;
        pos[val[i]].push_back(i);
    }
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i <= n;++i) cin>>val[i];

    work();

    cout<<n - st + 1<<endl;
    for(int i = st;i <= n;++i) cout<<val[i]<<" ";
    cout<<endl;

    return 0;
}