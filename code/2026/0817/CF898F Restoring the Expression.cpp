#include<bits/stdc++.h>
using namespace std; 
#define int long long
#define N 1000100
#define mod1 1000000007
#define mod2 1000000009
string s;
struct Hash
{
    int M,base1 = 10,base2 = 10;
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
            h1[i + 1] = (h1[i] * base1 + s[i] - '0') % mod1;
            h2[i + 1] = (h2[i] * base2 + s[i] - '0') % mod2;
        }
    }
    pair<int,int> get_hash(int l,int r) {
        int res1 = ((h1[r] - h1[l - 1] * p1[r - l + 1]) % mod1 + mod1) % mod1;
        int res2 = ((h2[r] - h2[l - 1] * p2[r - l + 1]) % mod2 + mod2) % mod2;
        return {res1,res2};
    }
} ss;
bool judge(int a,int b,int c)
{
    if(a < 0 || b < 0 || b > c || a > c) return false;
    if((a > 1 && s[0] == '0') || (b > 1 && s[a] == '0')) return false;
    pair<int,int> x = ss.get_hash(1,a),y = ss.get_hash(a + 1,a + b),z = ss.get_hash(a + b + 1,a + b + c);
    pair<int,int> res = {(x.first + y.first) % mod1,(x.second + y.second) % mod2};

    if(res == z) cout<<s.substr(0,a)<<"+"<<s.substr(a,b)<<"="<<s.substr(a + b,c)<<endl;
    return res == z;
}
void work() 
{
    ss.init_hash(s);
    for(int c = 1,b = s.length() - 2;c <= s.length();++c,b -= 2)
        if(judge(c,b,c) == true) return;
        else if(judge(b,c,c) == true) return;
        else if(judge(c - 1,b + 1,c) == true) return;
        else if(judge(b + 1,c - 1,c) == true) return;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>s;
    work();

    return 0;
}