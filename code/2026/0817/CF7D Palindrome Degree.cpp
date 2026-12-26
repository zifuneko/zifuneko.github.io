#include<bits/stdc++.h>
using namespace std; 
#define N 5000100
int dp[N] = {0,1};
string s;
struct Hash
{
    int M,base = 13331;
    vector<int> h,p;
    void init_hash(string s) {
        h.assign(s.length() + 1,0);
        p.assign(s.length() + 1,0);

        p[0] = 1;
        for(int i = 0;s[i];++i) {
            p[i + 1] = p[i] * base;
            h[i + 1] = h[i] * base + s[i];
        }
    }
    int get_hash(int l,int r) {
        return h[r] - h[l - 1] * p[r - l + 1];
    }
} ss1,ss2;
bool judge(int x,int n)
{
    return ss1.get_hash(1,x / 2) == ss2.get_hash(n - x + 1,n - x + x / 2);
}
int work() 
{
    ss1.init_hash(s);
    reverse(s.begin(),s.end());
    ss2.init_hash(s);

    int ans = 1;
    for(int i = 2;s[i - 1];++i)
        if(judge(i,s.length()) == true) ans += dp[i] = dp[i / 2] + 1;
    return ans;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>s;
    cout<<work()<<endl;

    return 0;
}