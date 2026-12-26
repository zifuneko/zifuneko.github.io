#include<bits/stdc++.h>
using namespace std; 
#define int long long
#define N 1510
int k;
string s,good;
struct Hash
{
    int M,base1 = 13331,base2 = 6151,mod1 = 1000000009,mod2 = 1000000007;
    vector<int> h1,h2,p1,p2,sum;
    void init_hash(string s) {
        h1.assign(s.length() + 1,0);
        h2.assign(s.length() + 1,0);
        p1.assign(s.length() + 1,0);
        p2.assign(s.length() + 1,0);
        sum.assign(s.length() + 1,0);

        p1[0] = p2[0] = 1;
        for(int i = 0;s[i];++i) {
            p1[i + 1] = (p1[i] * base1) % mod1;
            p2[i + 1] = (p2[i] * base2) % mod2;
            h1[i + 1] = (h1[i] * base1 + s[i]) % mod1;
            h2[i + 1] = (h2[i] * base2 + s[i]) % mod2;
            sum[i + 1] = sum[i] + (good[s[i] - 'a'] == '0');
        }
    }
    pair<int,int> get_hash(int l,int r) {
        int res1 = ((h1[r] - h1[l - 1] * p1[r - l + 1]) % mod1 + mod1) % mod1;
        int res2 = ((h2[r] - h2[l - 1] * p2[r - l + 1]) % mod2 + mod2) % mod2;
        if(sum[r] - sum[l - 1] <= k) return {res1,res2};
        else return {-1,-1};
    }
} ss;
int work()
{
    ss.init_hash(s);

    vector<pair<int,int>> sk;
    for(int l = 1;l <= s.length();++l)
        for(int r = l;r <= s.length();++r) {
            auto [x,y] = ss.get_hash(l,r);
            if(x != -1 || y != -1) sk.push_back({x,y});
        }   

    sort(sk.begin(),sk.end());
    return unique(sk.begin(),sk.end()) - sk.begin();
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>s>>good>>k;
    cout<<work()<<endl;

    return 0;
}