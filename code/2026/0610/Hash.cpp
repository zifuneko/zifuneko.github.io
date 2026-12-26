#include <bits/stdc++.h>
using namespace std;

using ull = unsigned long long;
struct Hash {
    const int base = 13331;
    vector<ull> h, p;
    // p：基数的幂次数组
    // h：前缀哈希数组
    void init_hash(string s) {
        h.assign(s.size() + 1, 0);
        p.assign(s.size() + 1, 0);
        p[0] = 1;
        for(int i = 0; s[i]; i++) {
            p[i + 1] = p[i] * base;
            h[i + 1] = h[i] * base + s[i];
        }
    }
    ull get_hash(int l, int r) { 
        return h[r] - h[l - 1] * p[r - l + 1];
    }
} h1, h2;

int main()
{
    ios::sync_with_stdio(false);
    string s1, s2;
    cin >> s1 >> s2;
    h1.init_hash(s1);
    h2.init_hash(s2);
    for(int len = min(s1.size(), s2.size()); len >= 1; len--)
    if(h1.get_hash(1, len) == h2.get_hash(s2.size() - len +1 , s2.size()) ||
       h1.get_hash(s1.size() - len + 1, s1.size()) == h2.get_hash(1, len))
    { cout << len; return 0; }
    cout << 0;
    return 0;
}