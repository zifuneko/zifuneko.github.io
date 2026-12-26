#include<bits/stdc++.h>
using namespace std;
#define int long long
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
int n,q,x,y,len,mask = rnd();
string s;
struct Hash
{
    int base = 163,mod = 998244853;
    vector<int> h,p;
    void init_hash(string s,char c) {
        h.assign(s.length() + 1,0);
        p.assign(s.length() + 1,0);

        p[0] = 1;
        for(int i = 0;s[i];++i) {
            p[i + 1] = (p[i] * base) % mod;
            h[i + 1] = (h[i] * base + (s[i] == c)) % mod;
        }
    }
    int get_hash(int l,int r) {
        return ((h[r] - h[l - 1] * p[r - l + 1]) % mod + mod) % mod;
    }
} sk[26];
int shift(int x)
{
    x ^= mask;
    x ^= (x << 13);
    x ^= (x >> 7);
    x ^= (x << 17);
    x ^= mask;
    return x;
}
bool work()
{
    int dis = 0;
    for(char c = 'a';c <= 'z';++c) {
        dis += shift(sk[c - 'a'].get_hash(x,x + len - 1));
        dis -= shift(sk[c - 'a'].get_hash(y,y + len - 1));
    }
    return dis == 0;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>q>>s;

    for(char c = 'a';c <= 'z';++c) sk[c - 'a'].init_hash(s,c);

    while(q--) {
        cin>>x>>y>>len;
        cout<<(work() == true ? "YES" : "NO")<<'\n';
    }

    return 0;
}