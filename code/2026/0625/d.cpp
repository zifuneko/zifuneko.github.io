#include <bits/stdc++.h>
using namespace std;

const int MAX = 1.1e5 + 5;
int d[2 * MAX];
int get_radius(string s,int *radi) 
{
    string w = "(#";
    for(auto c : s) w += c,w += '#';
    w += ')';

    for(int i = 0,l = 0,r = -1;i < w.length();++i) {
        int len = (i > r) ? 1 : min(radi[l + r - i],r - i + 1);
        while(w[i - len] == w[i + len]) len++;
        radi[i] = --len;
        if(i + len > r) l = i - len,r = i + len;
    }
}

signed main() {
    string s; cin >> s;
    get_radius(s, d);
    return 0;
}