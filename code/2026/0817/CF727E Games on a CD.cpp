#include<bits/stdc++.h>
using namespace std; 
#define int long long
#define N 2000010
#define base1 13331
#define base2 6151
#define mod1 1000000009
#define mod2 1000000007
int n,m,k;
pair<int,int> hval[N];
string s,w;
vector<int> ans;
map<pair<int,int>,queue<int>> sk;
struct Hash
{
    int M;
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
            h1[i + 1] = (h1[i] * base1 + s[i] - 'a') % mod1;
            h2[i + 1] = (h2[i] * base2 + s[i] - 'a') % mod2;
        }
    }
    pair<int,int> get_hash(int l,int r) {
        int res1 = ((h1[r] - h1[l - 1] * p1[r - l + 1]) % mod1 + mod1) % mod1;
        int res2 = ((h2[r] - h2[l - 1] * p2[r - l + 1]) % mod2 + mod2) % mod2;
        return {res1,res2};
    }
} ss;
pair<int,int> get_hash(string s)
{
    int h1 = 0,h2 = 0,p1 = 1,p2 = 1;
    for(int i = 0;s[i];++i) {
        p1 = (p1 * base1) % mod1;
        p2 = (p2 * base2) % mod2;
        h1 = (h1 * base1 + s[i] - 'a') % mod1;
        h2 = (h2 * base2 + s[i] - 'a') % mod2;
    }   
    return {h1,h2};
}
bool judge(int x)
{
    for(int i = 1,pos = x;i <= n;++i,pos += k) {
        auto w = ss.get_hash(pos,pos + k - 1);
        queue<int> &que = sk[w];
        if(que.empty() == false) ans.push_back(que.front()),que.pop();
        else return false;
    }

    cout<<"YES"<<endl;
    for(auto x : ans) cout<<x<<" ";
    cout<<endl;

    return true;
}
void work()
{
    ss.init_hash(s + s.substr(0,k));
    for(int i = 1;i <= k;++i)
        if(judge(i) == true) return;
        else {
            for(auto x : ans) sk[hval[x]].push(x);
            ans.clear();
        }
    cout<<"NO"<<endl;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>k>>s>>m;
    for(int i = 1;i <= m;++i) cin>>w,sk[hval[i] = get_hash(w)].push(i);
    work();

    return 0;
}