#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000010
int n,ans[N];
string s;
struct Hash
{
    int base1 = 13331,base2 = 6151,mod1 = 1000000009,mod2 = 1000000007;
    vector<int> h1,h2,p1,p2;
    void init_hash(string s) {
        h1.assign(s.length() + 1,0);
        h2.assign(s.length() + 1,0);
        p1.assign(s.length() + 1,0);
        p2.assign(s.length() + 1,0);

        p1[0] = p2[0] = 1;
        for(int i = 0;s[i];++i) {
            p1[i + 1] = (p1[i] * base1) % mod1;
            p2[i + 1] = (p2[i] * base2) % mod2;
            h1[i + 1] = (h1[i] * base1 + s[i]) % mod1;
            h2[i + 1] = (h2[i] * base2 + s[i]) % mod2;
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
    ss.init_hash(s);

    for(int len = 1,l = (n + 1) / 2,r = n / 2 + 1;l >= 1;--l,++r,len += 2) {
        while(len >= r - l + 1) len -= 2;
        while(len >= 0 && ss.get_hash(l,l + len - 1) != ss.get_hash(r - len + 1,r)) len -= 2;
        ans[l] = len;
    }
    for(int i = 1;i <= (n + 1) / 2;++i) cout<<ans[i]<<" ";
    cout<<endl;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>s;
    work();

    return 0;
}