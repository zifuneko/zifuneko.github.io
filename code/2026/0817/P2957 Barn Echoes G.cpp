#include<bits/stdc++.h>
using namespace std; 
#define int long long
#define N 1001000
int n;
string a,b;
struct Hash
{
    int M,base1 = 13331,base2 = 6151,mod1 = 1000000009,mod2 = 1000000007;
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
};
int work() 
{
    Hash aa,bb;
    aa.init_hash(a);
    bb.init_hash(b);

    int maxx = 0,lena = a.length(),lenb = b.length();
    for(int i = 1;i <= min(lena,lenb);++i) {
        if(aa.get_hash(lena - i + 1,lena) == bb.get_hash(1,i)) maxx = i;
        if(aa.get_hash(1,i) == bb.get_hash(lenb - i + 1,lenb)) maxx = i;
    }
    return maxx;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>a>>b;
    cout<<work()<<endl;

    return 0;
}