#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    int n, p; cin >> n >> p;
    int pow = p;
    while(n--) {
        string s; cin >> s;
        if(s.find("daishuki") != string::npos) p += 2;
        else if(s.find("shuki") != string::npos) p += 1;
        else if(s.find("kirai") != string::npos) p = (p ? 0 : p);
        else p--;
    }
    cout << (p > 0 ? to_string(p - pow) : "shuki");
    return 0;
}