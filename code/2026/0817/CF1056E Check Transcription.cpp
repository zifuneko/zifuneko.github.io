#include<bits/stdc++.h>
using namespace std; 
#define int long long
#define N 1000100
int dp[N];
string s,t;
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
} ss;
bool judge(int len0,int len1)
{
    if(len0 == 0 || len1 == 0) return false;
    
    pair<int,int> val0 = {-1,-1},val1 = {-1,-1};
    for(int i = 0,pre = 0;s[i];++i)
        if(s[i] == '0') {
            pair<int,int> w = ss.get_hash(pre + 1,pre + len0);
            if(val0.first == -1 || val0 == w) val0 = w;
            else return false;
            pre += len0;
        }
        else {
            pair<int,int> w = ss.get_hash(pre + 1,pre + len1);
            if(val1.first == -1 || val1 == w) val1 = w;
            else return false;
            pre += len1;
        }
    return val0 != val1;
}
int work() 
{
    ss.init_hash(t);

    int num0 = 0,num1 = 0,n = t.length();
    for(int i = 0;s[i];++i) (s[i] == '0' ? num0++ : num1++);

    if(num0 < num1) {
        swap(num0,num1);
        for(int i = 0;s[i];++i) s[i] = '0' + '1' - s[i];
    }

    int ans = 0;
    for(int i = 1;i <= n / num0;++i)
        if((n - num0 * i) % num1 != 0) continue;
        else if(judge(i,(n - num0 * i) / num1) == true) ans++;
    return ans;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>s>>t;
    cout<<work()<<endl;

    return 0;
}