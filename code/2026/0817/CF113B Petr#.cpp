#include<bits/stdc++.h>
using namespace std;
#define int long long
#define base 13331
int n;
string s,a,b;
struct Hash
{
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
} ss;
int get_hash(string s)
{
    int res = 0;
    for(int i = 0;s[i];++i) res = res * base + s[i];
    return res;
}
int work()
{
    ss.init_hash(s);

    vector<int> lpos;
    unordered_set<int> sk;

    int ls = s.size(),la = a.size(),lb = b.size(),ha = get_hash(a),hb = get_hash(b);
    for(int l = 1,ar = la,br = lb;s[l - 1];++l,++ar,++br) {
        if(ar <= ls && ss.get_hash(l,ar) == ha) lpos.push_back(l);
        if(br <= ls && ss.get_hash(l,br) == hb)
            for(auto x : lpos)
                if(x + max(la,lb) - 1 > br) break;
                else sk.insert(ss.get_hash(x,br));
    }
    return sk.size();
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>s>>a>>b;
    cout<<work()<<endl;

    return 0;
}