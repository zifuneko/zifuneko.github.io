#include<bits/stdc++.h>
using namespace std; 
#define int long long
#define N 1000010
int n;
string s;
set<int> sk;
int str_hash(string s) 
{
    int res = 0,base = 13331,mod = 1000000009;
    for(int i = 0;s[i];++i) res = (res * base + s[i]) % mod;
    return res;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i <= n;++i) cin>>s,sk.insert(str_hash(s));
    cout<<sk.size()<<endl;

    return 0;
}